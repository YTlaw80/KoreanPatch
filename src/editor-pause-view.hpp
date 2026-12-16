#pragma once

namespace editorPauseUI {
// Editor Music packs the arrow and text into one sprite. Retain the original
// node, its actions and bounds. Only display the arrow region of its texture.
void songHint(CCSprite* sprite) {
    if(!sprite || sprite->getBatchNode() || sprite->isTextureRectRotated()) return;
    auto rect=sprite->getTextureRect();
    auto size=sprite->getContentSize();
    auto texture=sprite->getTexture();
    if(!texture || size.width<=0 || size.height<=0) return;
    auto w=texture->getPixelsWide(), h=texture->getPixelsHigh();
    float arrowHeight=0;
    if(w==106 && h==47) arrowHeight=27.f/h;
    else if(w==212 && h==95) arrowHeight=56.f/h;
    else if(w==425 && h==190) arrowHeight=112.f/h;
    else return;
    auto label=koreanLabel("눌러서 곡 정보 보기!");
    if(!label) return;
    rect.size.height*=arrowHeight;
    auto arrow=CCSprite::createWithTexture(texture,rect);
    if(!arrow) return;
    arrow->setAnchorPoint({0,1});
    arrow->setPosition({0,size.height});
    auto box=label->getContentSize();
    label->setScale(std::min(size.width/box.width,size.height*.38f/box.height));
    label->setPosition({size.width*.5f,size.height*.19f});
    sprite->setTextureRect({0,0,0,0},false,size);
    sprite->addChild(arrow);
    sprite->addChild(label);
}

// Only walk this menu, once after the editor extensions finish init.
void bindMenu(CCNode* node,unsigned depth=0) {
    if(!node || depth>14 || typeinfo_cast<CCTextInputNode*>(node) ||
       typeinfo_cast<geode::TextInput*>(node)) return;
    auto id=node->getID().view();
    if(id=="current-song-artist-label" || id=="undefined0.editormusic/current-song-artist-label" ||
       id=="level-name-label" || id=="level-name" ||
       id=="song-name-label" || id=="song-name") return;
    if(id.find('/')!=id.npos && !id.starts_with("undefined0.editormusic/") &&
       !id.starts_with("alphalaneous.tinker/") && !id.starts_with("hjfod.betteredit/")) return;
    if(id=="song-info-hint" || id=="undefined0.editormusic/song-info-hint") {
        songHint(typeinfo_cast<CCSprite*>(node));
        return;
    }
    auto screen=(id=="current-song-label" || id=="undefined0.editormusic/current-song-label")
        ? ko::EditorSong : ko::EditorPause;
    if(auto font=typeinfo_cast<CCLabelBMFont*>(node)) {
        auto raw=font->getString();
        if(!font->getIsBatched() && (screen==ko::EditorSong ||
           (raw && !ko::translate(screen,raw).empty()))) vsui::Binding::bind(font,screen);
        return;
    }
    if(auto label=typeinfo_cast<geode::Label*>(node)) {
        auto raw=label->getString();
        if(!raw) return;
        auto text=ko::translate(screen,raw);
        auto api=korean_text::get();
        if(text.empty() || !api || !api->addFonts || !api->addFonts(label)) return;
        auto box=label->getContentSize();
        label->setText(std::move(text));
        vsui::fitNative(label,box);
        auto tint=label->getColor();
        vsui::tintGlyphs(label,{tint,tint},false,true);
        return;
    }
    auto children=node->getChildren();
    if(!children) return;
    for(unsigned i=0;i<children->count();++i)
        bindMenu(static_cast<CCNode*>(children->objectAtIndex(i)),depth+1);
}
}
