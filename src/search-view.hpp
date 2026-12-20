#pragma once

namespace searchView {
using namespace geode::prelude;

void prompt(CCTextInputNode* input,ko::Screen screen=ko::SearchPrompt) {
    if(!input || !input->m_textField || !input->m_textLabel) return;
    auto label=input->m_textLabel;
    if(label->getIsBatched() || vsui::Binding::find(label)) return;
    // This label may already show a saved query. Resolve the prompt only
    // while the field is empty, including after switching search modes.
    auto state=vsui::Binding::bind(label,screen);
    state->placeholder=true;
    state->bitmap=true;
}

void refresh(LevelSearchLayer* layer) {
    if(!enabled("menus") || !korean_text::get()) return;
    prompt(layer->m_searchInput);
    walk(layer,ko::Search,{});
}

// Only search the list header. The scrolling contents may contain
// player levels named "Map Packs" or "My Levels".
CCLabelBMFont* heading(CCNode* node,CCNode* list,std::string_view key,unsigned depth=0) {
    if(!node || node==list || depth>3 || typeinfo_cast<CCTextInputNode*>(node)) return nullptr;
    if(auto label=typeinfo_cast<CCLabelBMFont*>(node)) {
        auto raw=label->getString();
        return raw && !label->getIsBatched() && ko::normalize(raw)==key ? label : nullptr;
    }
    if(auto children=node->getChildren())
        for(auto child:CCArrayExt<CCNode*>(children))
            if(auto label=heading(child,list,key,depth+1)) return label;
    return nullptr;
}

// Only the cell's primary button can switch between Get It and View.
// Its label can be reused after a download, so resolve the text on draw.
void action(CCMenuItemSpriteExtra* button) {
    if(!button || !enabled("menus") || !korean_text::get()) return;
    auto sprite=typeinfo_cast<ButtonSprite*>(button->getNormalImage());
    if(sprite && sprite->m_label) vsui::bindButton(sprite->m_label,ko::BrowserAction);
}

// LevelListCell has no button field. Only match a View button owned by
// this row, never a level, list or creator whose name happens to be View.
void editorAction(TableViewCell* cell) {
    if(!enabled("menus") || !korean_text::get()) return;
    auto sprite=geode::cocos::findFirstChildRecursive<ButtonSprite>(cell,[cell](ButtonSprite* item) {
        auto button=typeinfo_cast<CCMenuItemSpriteExtra*>(item->getParent());
        if(!button || button->m_pListener!=cell || button->getNormalImage()!=item) return false;
        auto raw=item->m_label ? item->m_label->getString() : nullptr;
        return raw && !ko::translate(ko::EditorListAction,raw).empty();
    });
    if(sprite) vsui::bindButton(sprite->m_label,ko::EditorListAction);
}

void controls(CCNode* node,CCLabelBMFont* track,unsigned depth=0) {
    if(!node || node==track || depth>10 || typeinfo_cast<CCTextInputNode*>(node) ||
       typeinfo_cast<geode::TextInput*>(node) || typeinfo_cast<geode::Label*>(node) ||
       (depth && node->getID().view().find('/')!=std::string_view::npos)) return;
    if(auto label=typeinfo_cast<CCLabelBMFont*>(node)) {
        if(!label->getIsBatched()) vsui::Binding::bind(label,ko::AdvancedSearch);
        return;
    }
    // A toggler may keep its alternate image outside the active node tree.
    if(auto toggle=typeinfo_cast<CCMenuItemToggler*>(node)) {
        for(auto button:{toggle->m_offButton,toggle->m_onButton})
            if(button && button->getParent()!=node) controls(button,track,depth+1);
    }
    if(auto children=node->getChildren())
        for(auto child:CCArrayExt<CCNode*>(children)) controls(child,track,depth+1);
}

void advanced(MoreSearchLayer* layer) {
    if(!layer || !enabled("menus") || !korean_text::get()) return;
    prompt(layer->m_enterSongID);
    controls(layer,layer->m_audioTrackName);
}
}

class $modify(KoreanCreatedLevels,GJListLayer) {
    bool init(BoomListView* list,char const* title,ccColor4B color,float width,float height,int type) {
        if(!GJListLayer::init(list,title,color,width,height,type)) return false;
        if(!title || ko::translate(ko::BrowserTitle,title).empty() || !enabled("menus")) return true;
        auto key=ko::normalize(title);
        auto label=searchView::heading(this,list,key);
        if(!label) return true;
        if(key=="map packs") {
            auto frame=titleFrame(*ko::titles::find("map-packs-title"));
            if(auto art=frame ? CCSprite::createWithSpriteFrame(frame) : nullptr) {
                // Use the stock heading's coordinate space and draw above the frame.
                auto parent=label->getParent();
                auto bounds=label->boundingBox();
                // The stock font reserves space below its baseline. Center the
                // tightly cropped artwork inside the bar instead.
                art->setPosition({bounds.getMidX(),bounds.getMidY()-2.5f});
                art->setScale(std::min(1.f,30.f/art->getContentSize().height));
                art->setID("map-packs-title"_spr);
                int z=label->getZOrder();
                for(auto child:CCArrayExt<CCNode*>(parent->getChildren()))
                    z=std::max(z,child->getZOrder());
                parent->addChild(art,z);
                label->setVisible(false);
                return true;
            }
        }
        auto binding=vsui::Binding::bind(label,ko::BrowserTitle);
        // Both online headings share the same bar. Leave the end caps clear
        // and measure in the label's local units, independent of English width.
        if((key=="online levels" || key=="hyped" || key=="hyped levels") && label->getScaleX()>0)
            binding->headerWidth=width*.7f/label->getScaleX();
        return true;
    }
};

class $modify(KoreanMapPackCell,MapPackCell) {
    void loadFromMapPack(GJMapPack* pack) {
        MapPackCell::loadFromMapPack(pack);
        if(pack) searchView::action(m_viewButton);
    }
};

class $modify(KoreanAdvancedSearch,MoreSearchLayer) {
    void toggleSongNodes(bool custom,bool disable) {
        MoreSearchLayer::toggleSongNodes(custom,disable);
        if(isRunning()) searchView::advanced(this);
    }
};

class $modify(KoreanSearch,LevelSearchLayer) {
    void demonFilterSelectClosed(int filter) {
        LevelSearchLayer::demonFilterSelectClosed(filter);
        searchView::refresh(this);
    }
    void onSearchMode(CCObject* sender) {
        LevelSearchLayer::onSearchMode(sender);
        if(isRunning()) searchView::refresh(this);
    }
    void clearFilters() {
        LevelSearchLayer::clearFilters();
        if(isRunning()) searchView::refresh(this);
    }
    bool init(int type) {
        if(!LevelSearchLayer::init(type)) return false;
        searchView::refresh(this);
        return true;
    }
};
