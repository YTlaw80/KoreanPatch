#pragma once

// Only walk the newly opened dialog. Preserve its buttons, checkboxes,
// callbacks and the user's selected path. No global matches on Go or Active.
void collectionPopup(CCNode* node,ko::Screen screen,unsigned depth=0) {
    if(!node || depth>10 || (!depth && (!enabled(screen==ko::SocialInfo?"account":"menus") || !korean_text::get()))) return;
    if(typeinfo_cast<CCTextInputNode*>(node) || typeinfo_cast<geode::TextInput*>(node)) return;
    if(auto label=typeinfo_cast<CCLabelBMFont*>(node)) {
        auto raw=label->getString();
        if(raw && !ko::translate(screen,raw).empty()) vsui::Binding::bind(label,screen);
        return;
    }
    if(auto label=typeinfo_cast<geode::Label*>(node)) {
        auto text=ko::translate(screen,label->getText().view());
        auto api=korean_text::get();
        if(text.empty() || !api || !api->addFonts) return;
        auto box=label->getContentSize();
        if(!api->addFonts(label)) return;
        label->setRichText(text);
        if(screen==ko::PathPage || screen==ko::SocialInfo) colorPathHelp(label,text);
        vsui::fitNative(label,box);
        auto face=label->getFont();
        glyphInk::applyPanel(label,face && face->getFontFile().view().find("goldFont")!=std::string_view::npos);
        return;
    }
    if(auto font=typeinfo_cast<MultilineBitmapFont*>(node))
        if(TranslatedBlock::attach(font,screen)) return;
    if(screen==ko::ListRewards) {
        if(auto sprite=typeinfo_cast<CCSprite*>(node);sprite && !sprite->getBatchNode()) {
            auto original=CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("rewardsLabel_001.png");
            if(displaysFrame(sprite,original)) {
                auto title=ko::titles::find("list-rewards");
                if(auto frame=titleFrame(*title,sprite->getContentSize())) sprite->setDisplayFrame(frame);
                return;
            }
        }
    }
    if(auto children=node->getChildren())
        for(unsigned i=0,n=children->count();i<n;++i)
            collectionPopup(static_cast<CCNode*>(children->objectAtIndex(i)),screen,depth+1);
}

// show() is available on all platforms, including iOS where init is inlined.
class $modify(KoreanPathPage,GJPathPage) {
    void show() {
        GJPathPage::show();
        collectionPopup(this,ko::PathPage);
    }
    void unlockAnimationFinished() {
        GJPathPage::unlockAnimationFinished();
        collectionPopup(this,ko::PathPage);
    }
};
