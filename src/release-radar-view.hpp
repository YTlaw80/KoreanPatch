#pragma once


namespace {
namespace radarView {
using namespace geode::prelude;
using namespace ko::modui;

inline void buttons(CCNode* node,unsigned depth=0) {
    if(!node || depth>6) return;
    if(auto font=typeinfo_cast<CCLabelBMFont*>(node)) {
        if(font->getString() && !ko::radar::lookup(ko::radar::labels,font->getString()).empty())
            modUI::bindBitmap(font,RadarUI);
        return;
    }
    if(auto children=node->getChildren())
        for(auto child:CCArrayExt<CCNode*>(children)) buttons(child,depth+1);
}

// The panel recycles four cards. Bind their status slots even when blank.
// Names, version strings and source paths must never enter the dictionary.
inline void panel(FLAlertLayer* popup) {
    buttons(popup->m_buttonMenu);
    for(auto node:CCArrayExt<CCNode*>(popup->m_mainLayer->getChildren())) {
        if(auto label=typeinfo_cast<CCLabelBMFont*>(node)) {
            if(label->getString() && !ko::radar::translate(label->getString()).empty())
                modUI::bindBitmap(label,RadarUI);
            continue;
        }
        if(!geode::cast::exact_cast<CCNode*>(node)) continue;
        auto status=node->getChildByType<CCLabelBMFont>(3);
        if(status && status->getPositionY()<0 && status->getPositionX()>100)
            modUI::bindBitmap(status,RadarUI);
    }
}

inline MultilineBitmapFont* body(CCNode* node,unsigned depth=0) {
    if(auto font=typeinfo_cast<MultilineBitmapFont*>(node)) return font;
    if(depth>=5 || typeinfo_cast<CCMenu*>(node) || typeinfo_cast<CCLabelBMFont*>(node)) return nullptr;
    if(auto children=node->getChildren())
        for(auto child:CCArrayExt<CCNode*>(children))
            if(auto font=body(child,depth+1)) return font;
    return nullptr;
}

inline bool prepare(FLAlertLayer* popup,View kind) {
    auto main=popup->m_mainLayer;
    if(!main) return false;
    if(popup->getID().view()==ko::radar::panelID) {
        panel(popup);
        return true;
    }
    if(kind!="FLAlertLayer" && !kind.ends_with("QuickPopup")) return false;
    auto title=main->getChildByType<CCLabelBMFont>(0);
    if(!title || !title->getString()) return false;
    View key=title->getString();
    if(key!="Restart" && key!="External update" && key!="Update stopped") return false;
    auto font=body(main);
    if(!font || !font->m_lines || font->m_lines->count()>24) return false;
    std::string raw;
    for(auto node:CCArrayExt<CCNode*>(font->m_lines)) {
        auto line=typeinfo_cast<CCLabelBMFont*>(node);
        if(!line || !line->getString()) return false;
        if(!raw.empty()) raw+=' ';
        raw+=line->getString();
    }
    auto text=ko::radar::dialog(key,raw);
    if(text.empty() || !TranslatedBlock::attach(font,ko::RadarDialog,std::move(text))) return false;
    modUI::bindBitmap(title,RadarUI);
    buttons(popup->m_buttonMenu);
    return true;
}
}
}
