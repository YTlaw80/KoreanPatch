#pragma once

namespace profileView {
using namespace geode::prelude;
using View=std::string_view;
inline bool active=false;
inline void load() {
    if(!Loader::get()->isModLoaded(ko::profiles::modID)) return;
    active=enabled(ko::profiles::setting);
    listenForSettingChanges<bool>(ko::profiles::setting,[](bool value){active=value;});
}

// ProfilePicker rebuilds rows on reorder, rename, management and trash actions.
// The marker lives exactly as long as its own picker, including queued reloads.
class Picker final : public CCNode {
public:
    inline static CCNode* content=nullptr;
    CCNode* rows=nullptr;
    Ref<geode::Label> title;
    std::string shown;
    ~Picker() override {
        if(rows && content==rows) content=nullptr;
    }
    void onEnter() override {
        CCNode::onEnter();
        content=rows;
    }
    void onExit() override {
        if(content==rows) content=nullptr;
        CCNode::onExit();
    }
    void update(float) override {
        auto raw=title->getText().view();
        if(raw==shown) return;
        auto text=ko::profiles::control(raw);
        if(text.empty()) {shown=raw;return;}
        shown=text;
        title->setText(std::move(text));
        glyphInk::applyPanel(title,true);
    }
};

inline void bind(CCLabelBMFont* label) {
    if(!label->getIsBatched()) vsui::Binding::bind(label,ko::MultiProfile);
}

inline void buttons(CCNode* node,unsigned depth=0) {
    if(!node || depth>7 || typeinfo_cast<MultilineBitmapFont*>(node) ||
       typeinfo_cast<geode::TextInput*>(node) || typeinfo_cast<geode::Label*>(node)) return;
    if(auto label=typeinfo_cast<CCLabelBMFont*>(node)) {
        if(label->getString() && !ko::profiles::control(label->getString()).empty()) bind(label);
        return;
    }
    if(auto children=node->getChildren())
        for(auto child:CCArrayExt<CCNode*>(children)) buttons(child,depth+1);
}

inline void entered(CCNode* node) {
    if(View(typeid(*node).name()).find("LabelBMFont")==View::npos) return;
    auto label=typeinfo_cast<CCLabelBMFont*>(node);
    if(!label || !label->getString()) return;
    auto parent=node->getParent();
    if(!parent) return;
    if(parent->getParent()==Picker::content) {
        // Profile names occupy the upper left. The status is created as a
        // space and filled later. Account names use blue, placeholders beige.
        if(ko::profiles::rowLabel(label->getString(),
            label->getPositionX()>parent->getContentWidth()*.5f,
            label->getPositionY()>=parent->getContentHeight()*.6f)) bind(label);
        return;
    }
    if(!typeinfo_cast<ButtonSprite*>(parent)) return;
    auto ancestor=parent;
    for(unsigned i=0;ancestor && i<6;++i,ancestor=ancestor->getParent()) {
        if(ancestor==Picker::content) {bind(label);return;}
    }
}

#ifdef GEODE_IS_ARM_MAC
struct SheetObserver final : CCObject {
    void* token=observeProfileSheet();
    ~SheetObserver() override {removeProfileSheetObserver(token);}
};
inline void watchProfileEditor(CCNode* main) {
    auto observer=new SheetObserver;
    main->setUserObject("profile-sheet"_spr,observer);
    observer->release();
}
#endif

inline bool prepare(FLAlertLayer* popup,View kind) {
    auto main=popup->m_mainLayer;
    if(!main || !popup->m_buttonMenu) return false;
    bool picker=kind.ends_with("ProfilePicker") &&
        popup->m_buttonMenu->getChildByID("ytlaw80.multi_profile/manage-profiles-button");
    bool editor=kind.ends_with("ProfileEditor");
    bool confirm=kind.ends_with("NameConfirmation");
    if(!picker && !(Picker::content && (editor || confirm))) return false;
    auto title=typeinfo_cast<geode::Label*>(main->getChildByID("title-label"));
    auto api=korean_text::get();
    if(!title || !api || !api->addFonts || !api->addFonts(title)) return false;
    buttons(popup->m_buttonMenu);
    for(auto child:CCArrayExt<CCNode*>(main->getChildren())) {
        if(editor) {
            if(auto input=typeinfo_cast<geode::TextInput*>(child)) {
                auto prompt=input->getPlaceholderLabel();
                if(prompt && prompt->getText().view()=="Profile name" && api->addFonts(prompt)) {
                    input->setPlaceholder(ko::profiles::control("Profile name"));
                    glyphInk::applyPanel(prompt,false);
                }
            }
        }
        if(auto label=typeinfo_cast<CCLabelBMFont*>(child)) {
            // In the 200 pt confirmation, preserve the name at y=145 but
            // translate the slot number at y=122 just like the picker.
            if(confirm && label->getPositionY()>main->getContentHeight()*.67f) continue;
            if(label->getString() && !ko::profiles::control(label->getString()).empty()) bind(label);
        }
    }
    if(picker) {
        auto scroll=main->getChildByType<geode::ScrollLayer>(0);
        if(!scroll || !scroll->m_contentLayer) return false;
        auto watcher=new Picker;
        if(!watcher->init()) {delete watcher;return false;}
        watcher->autorelease();
        watcher->rows=scroll->m_contentLayer;
        watcher->title=title;
        watcher->update(0);
        watcher->scheduleUpdate();
        // Enter before the scroll layer, including its first set of rows.
        main->addChild(watcher,-100);
        Picker::content=watcher->rows;
    } else {
        auto text=ko::profiles::control(title->getText().view());
        if(!text.empty()) {
            title->setText(std::move(text));
            glyphInk::applyPanel(title,true);
        }
#ifdef GEODE_IS_ARM_MAC
        if(editor) watchProfileEditor(main);
#endif
    }
    return true;
}

inline bool message(CCNode* main,MultilineBitmapFont* font,View raw) {
    for(auto child:CCArrayExt<CCNode*>(main->getChildren())) {
        auto title=typeinfo_cast<CCLabelBMFont*>(child);
        if(!title || !title->getString()) continue;
        auto text=ko::profileAlert(title->getString(),raw);
        if(text.empty()) continue;
        if(!TranslatedBlock::attach(font,ko::MultiProfile,std::string(text))) return false;
        buttons(main);
        return true;
    }
    return false;
}
}
