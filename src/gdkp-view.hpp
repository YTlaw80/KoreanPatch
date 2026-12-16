#pragma once

// Use Geode's mod namespace and texture cache, including after quality changes.
// No disk scans or texture ownership outside Cocos.
CCTexture2D* gdkpTexture(ko::gdkp::Group group) {
    using namespace ko::gdkp;
    float scale=CC_CONTENT_SCALE_FACTOR();
    if(scale!=1 && scale!=2 && scale!=4) return nullptr;
    static char const* const files[][3]={
        {"gdkp-ui1.png"_spr,"gdkp-ui2.png"_spr,"gdkp-ui4.png"_spr},
        {"gdkp-menu1.png"_spr,"gdkp-menu2.png"_spr,"gdkp-menu4.png"_spr},
        {"gdkp-shop1.png"_spr,"gdkp-shop2.png"_spr,"gdkp-shop4.png"_spr},
        {"gdkp-classic1.png"_spr,"gdkp-classic2.png"_spr,"gdkp-classic4.png"_spr},
        {"gdkp-trigger1.png"_spr,"gdkp-trigger2.png"_spr,"gdkp-trigger4.png"_spr}
    };
    static_assert(std::size(files)==std::size(sheets));
    auto file=files[int(group)][scale==4?2:scale==2?1:0];
    auto texture=CCTextureCache::sharedTextureCache()->addImage(file,true);
    if(!texture || texture->getPixelsWide()!=width*scale/4 ||
        texture->getPixelsHigh()!=sheets[int(group)].height*scale/4) return nullptr;
    return texture;
}

bool useGdkp(ko::gdkp::Group group) {
    using G=ko::gdkp::Group;
    return enabled("gdkp") && enabled("menus") &&
        (group!=G::Trigger || (enabled("triggers") && enabled("gdkp-trigger-icons")));
}

ko::gdkp::Frame const* gdkpEntry(std::string_view key) {
    auto frame=ko::gdkp::find(key);
    if(!frame || frame->group==ko::gdkp::Group::Trigger || !useGdkp(frame->group)) return nullptr;
    return ko::gdkp::variant(frame,frame->group==ko::gdkp::Group::Classic && enabled("gdkp-classic"));
}

CCSpriteFrame* gdkpFrame(ko::gdkp::Frame const& entry,CCSize box) {
    auto texture=gdkpTexture(entry.group);
    if(!texture) return nullptr;
    float s=CC_CONTENT_SCALE_FACTOR();
    CCRect rect(entry.x*s/4,entry.y*s/4,entry.w*s/4,entry.h*s/4);
    float dx=entry.key=="theSafeLabel_001.png" ? -13.f*s : 0.f;
    return CCSpriteFrame::createWithTexture(texture,rect,false,{dx,0},{box.width*s,box.height*s});
}

// The shards title uses the classic sheet in both caption modes.
CCSpriteFrame* goldTitleFrame(ko::gdkp::Button const& title) {
    auto const& f=title.frame;
    if(!useGdkp(f.group)) return nullptr;
    return gdkpFrame(f,{f.w*.25f,f.h*.25f});
}

// Check the actual texture so missing or incompatible sheets still get the normal caption.
bool hasGdkpArt(CCSprite* sprite,std::string_view key) {
    auto entry=gdkpEntry(key);
    return entry && sprite->getTexture() &&
        sprite->getTexture()==gdkpTexture(entry->group);
}
