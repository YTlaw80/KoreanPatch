#pragma once

// GD 2.2091 packs the symbol and its English caption into one trimmed
// GameSheet03 frame. Retain the top rows, including the original padding.
// Dimensions and cut lines are in unrotated texture pixels at SD, HD, UHD.
namespace editorTabs {
struct Region { int width,height,rows; };
constexpr Region regions[][3]={
    {{31,30,20},{62,56,37},{121,112,75}}, // Build
    {{32,30,21},{64,57,40},{125,112,79}}, // Delete
    {{25,30,21},{50,58,39},{98,114,77}}   // Edit
};

CCSprite* findIcon(CCNode* node,CCSpriteFrame* frame,int depth=0) {
    if(!node || depth>4) return nullptr;
    if(auto sprite=typeinfo_cast<CCSprite*>(node); sprite && displaysFrame(sprite,frame)) return sprite;
    auto children=node->getChildren();
    for(unsigned i=0;children && i<children->count();++i)
        if(auto icon=findIcon(static_cast<CCNode*>(children->objectAtIndex(i)),frame,depth+1)) return icon;
    return nullptr;
}

void localizeTab(CCMenuItemSpriteExtra* button,int index,CCTexture2D* labels) {
    if(!button) return;
    auto& tab=ko::gdkp::controls[17+index].frame;
    auto stock=CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(tab.key.data());
    if(!stock) return;
    auto rect=stock->getRectInPixels();
    float scale=CC_CONTENT_SCALE_FACTOR();
    auto region=regions[index][scale==4 ? 2 : scale==2 ? 1 : 0];
    if(rect.size.width!=region.width || rect.size.height!=region.height) return;
    auto icon=findIcon(button,stock);
    if(!icon || icon->getBatchNode()) return;
    auto offset=stock->getOffsetInPixels();
    float removed=rect.size.height-region.rows;
    // A clockwise-packed frame stores its bottom rows on the left.
    if(stock->isRotated()) rect.origin.x+=removed;
    rect.size.height=region.rows;
    offset.y+=removed*.5f;
    auto cropped=CCSpriteFrame::createWithTexture(stock->getTexture(),rect,stock->isRotated(),
        offset,stock->getOriginalSizeInPixels());
    auto caption=CCSprite::createWithTexture(labels,{(tab.x+58)/4.f,(tab.y+8)/4.f,20,10});
    if(!cropped || !caption) return;
    caption->setPosition({icon->getContentSize().width*.5f,scale==1 ? 4.f : 4.65f});
    icon->setDisplayFrame(cropped);
    icon->addChild(caption);
}
}

class $modify(KoreanEditorTabs,EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if(!EditorUI::init(editor)) return false;
        auto group=ko::gdkp::Group::Trigger;
        if(useGdkp(group)) {
            if(auto labels=gdkpTexture(group)) {
                editorTabs::localizeTab(m_buildModeBtn,0,labels);
                editorTabs::localizeTab(m_deleteModeBtn,1,labels);
                editorTabs::localizeTab(m_editModeBtn,2,labels);
            }
        }
        return true;
    }
};
