#pragma once

// Keep the original title node and its size, transforms and entrance animation.
void collectionView(CCNode* node,ko::Screen screen,unsigned depth=0,bool card=false) {
    if(!node || depth>10 || (!depth && (!enabled("menus") || !korean_text::get()))) return;
    auto kind=geode::cocos::getObjectName(node);
    if(depth && (kind=="DailyLevelNode" || kind=="GauntletNode")) return;
    if(kind=="LevelCell" || kind=="LevelInfoLayer" ||
       kind=="CCTextInputNode" || typeinfo_cast<geode::Label*>(node)) return;
    if(auto label=typeinfo_cast<CCLabelBMFont*>(node)) {
        auto id=node->getID().view();
        if(id=="level-name" || id=="level-name-label" || id=="creator-name" || id=="song-name") return;
        auto raw=label->getString();
        if(!raw) return;
        if(card && !id.ends_with("daily-id-label") &&
            !id.ends_with("daily-level-number-label") && !id.ends_with("current-daily-text") &&
            ko::normalize(raw)!="bonus:") return;
        if(!ko::translate(screen,raw).empty())
            vsui::Binding::bind(label,screen);
        return;
    }
    // Timed titles are already localized by the frame cache. Only the
    // Lost Gauntlets heading still needs a regular font caption here.
    if(screen==ko::GauntletTitle) {
        auto sprite=typeinfo_cast<CCSprite*>(node);
        auto cache=CCSpriteFrameCache::sharedSpriteFrameCache();
        if(sprite && !sprite->getBatchNode() &&
           displaysFrame(sprite,cache->spriteFrameByName("theLostGauntletsLabel_001.png"))) {
            if(hasGdkpArt(sprite,"theLostGauntletsLabel_001.png")) return;
            auto text=ko::translate(screen,"the lost gauntlets");
            if(text.empty()) return;
            auto ink=koreanLabel(text);
            if(!ink) return;
            auto box=sprite->getContentSize(), size=ink->getContentSize();
            float scale=std::min(box.width/size.width,box.height/size.height);
            sprite->setTextureRect(CCRect(0,0,0,0),false,box);
            if(auto shade=koreanLabel(text)) {
                shade->setScale(scale);
                shade->setPosition({box.width*.5f+1,box.height*.5f-1});
                shade->setColor(ccc3(0,0,0));
                sprite->addChild(shade);
            }
            ink->setScale(scale);
            ink->setPosition({box.width*.5f,box.height*.5f});
            ink->setColor(ccc3(255,220,80));
            sprite->addChild(ink,1);
            return;
        }
    }
    if(auto children=node->getChildren())
        for(unsigned i=0,n=children->count();i<n;++i)
            collectionView(static_cast<CCNode*>(children->objectAtIndex(i)),screen,depth+1,card);
}

class $modify(KoreanGauntletCard,GauntletNode) {
    void generateNode() {
        GauntletNode::generateNode();
        collectionView(this,ko::GauntletTitle);
    }
};

class $modify(KoreanGauntletSelect,GauntletSelectLayer) {
    bool init(int value) {
        if(!GauntletSelectLayer::init(value)) return false;
        collectionView(this,ko::GauntletTitle);
        return true;
    }
};

class $modify(KoreanGauntlet,GauntletLayer) {
    bool init(GauntletType type) {
        if(!GauntletLayer::init(type)) return false;
        collectionView(this,ko::GauntletTitle);
        return true;
    }
};

class $modify(KoreanTimedPage,DailyLevelPage) {
    bool init(GJTimedLevelType type) {
        if(!DailyLevelPage::init(type)) return false;
        if(type!=GJTimedLevelType::Event && enabled("menus") && korean_text::get()) {
            collectionView(this,ko::TimedTitle);
            if(m_timeLabel) vsui::Binding::bind(m_timeLabel,ko::TimedTitle);
            Loader::get()->queueInMainThread([page=Ref<DailyLevelPage>(this)] {
                collectionView(page.data(),ko::TimedTitle);
            });
        }
        return true;
    }
};

class $modify(KoreanTimedNode,DailyLevelNode) {
    bool init(GJGameLevel* level, DailyLevelPage* page, bool fresh) {
        if(!DailyLevelNode::init(level,page,fresh)) return false;
        if(page && page->m_type!=GJTimedLevelType::Event && enabled("menus") && korean_text::get())
            Loader::get()->queueInMainThread([card=Ref<DailyLevelNode>(this)] {
                collectionView(card.data(),ko::TimedTitle,0,true);
            });
        return true;
    }
};

class $modify(KoreanTimedHistory,LevelBrowserLayer) {
    bool init(GJSearchObject* object) {
        if(!LevelBrowserLayer::init(object)) return false;
        if(object && (object->m_searchType==SearchType::DailySafe || object->m_searchType==SearchType::WeeklySafe ||
                      object->m_searchType==SearchType::DailyVault || object->m_searchType==SearchType::WeeklyVault))
            collectionView(this,ko::TimedTitle);
        return true;
    }
};

// SecretLayer can use a plain BMFont title. Only match its static heading.
class $modify(KoreanVault,SecretLayer) {
    bool init() {
        if(!SecretLayer::init()) return false;
        if(!enabled("menus") || !getChildren()) return true;
        for(auto child:CCArrayExt<CCNode*>(getChildren())) {
            auto label=typeinfo_cast<CCLabelBMFont*>(child);
            if(!label || !label->getString()) continue;
            auto key=ko::normalize(label->getString());
            if(key!="the vault" && key!="vault") continue;
            auto frame=titleFrame(*ko::titles::find("theSafeLabel_001.png"));
            auto art=frame ? CCSprite::createWithSpriteFrame(frame) : nullptr;
            if(!art) break;
            auto bounds=label->boundingBox();
            auto sz=art->getContentSize();
            art->setScale(std::min(bounds.size.width/sz.width,bounds.size.height/sz.height));
            art->setPosition({bounds.getMidX(),bounds.getMidY()});
            addChild(art,label->getZOrder());
            label->setVisible(false);
            break;
        }
        return true;
    }
};

CCSprite* findFrameSprite(CCNode* node,CCSpriteFrame* frame,unsigned depth) {
    if(auto sprite=typeinfo_cast<CCSprite*>(node); sprite && displaysFrame(sprite,frame)) return sprite;
    if(!depth || typeinfo_cast<CCLabelBMFont*>(node)) return nullptr;
    if(auto children=node->getChildren())
        for(unsigned i=0,n=children->count();i<n;++i)
            if(auto match=findFrameSprite(static_cast<CCNode*>(children->objectAtIndex(i)),frame,depth-1)) return match;
    return nullptr;
}

// SHARDS shares OF and POWER with the paths screen. Replace only the
// three matching sprites in this page, keeping the central row as anchor.
class $modify(KoreanShards,ShardsPage) {
    bool init() {
        if(!ShardsPage::init()) return false;
        if(!useGdkp(ko::gdkp::shardsTitle.frame.group)) return true;
        auto lookup=[this](char const* name) {
            auto frame=CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(name);
            return frame ? findFrameSprite(this,frame,6) : nullptr;
        };
        auto top=lookup("label_shards_001.png");
        auto middle=lookup("label_of_001.png");
        auto bottom=lookup("label_power_001.png");
        if(!top || !middle || !bottom || top->getBatchNode()) return true;
        auto frame=goldTitleFrame(ko::gdkp::shardsTitle);
        if(!frame) return true;
        auto center=middle->getParent()->convertToWorldSpace(middle->getPosition());
        auto width=top->getContentSize().width*top->getScaleX();
        top->setDisplayFrame(frame);
        top->setScale(width/top->getContentSize().width);
        top->setPosition(top->getParent()->convertToNodeSpace(center));
        middle->setVisible(false);
        bottom->setVisible(false);
        return true;
    }
};

// GD arranges PATHS / OF / POWER as three independent sprites. Use the
// middle row as the center and only hide the other rows after a full match.
class $modify(KoreanPaths,GJPathsLayer) {
    bool init() {
        if(!GJPathsLayer::init()) return false;
        if(!enabled("menus")) return true;
        auto lookup=[this](char const* name) {
            auto frame=CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(name);
            return frame ? findFrameSprite(this,frame,5) : nullptr;
        };
        auto top=lookup("label_paths_001.png");
        auto middle=lookup("label_of_001.png");
        auto bottom=lookup("label_power_001.png");
        if(!top || !middle || !bottom || top->getBatchNode()) return true;
        auto frame=titleFrame(*ko::titles::find("label_paths_001.png"),top->getContentSize());
        if(!frame) return true;
        auto center=middle->getParent()->convertToWorldSpace(middle->getPosition());
        top->setDisplayFrame(frame);
        top->setPosition(top->getParent()->convertToNodeSpace(center));
        middle->setVisible(false);
        bottom->setVisible(false);
        return true;
    }
};

// The reward chest can be reparented by menu mods. Match only its stock
// atlas frame and leave the original menu item and hit area in place.
void dailyChest(MenuLayer* menu) {
    auto frame=CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(ko::gdkp::dailyRewardKey);
    auto sprite=frame ? findFrameSprite(menu,frame,5) : nullptr;
    if(!sprite || sprite->getBatchNode()) return;
    if(hasGdkpArt(sprite,ko::gdkp::dailyRewardKey)) return;
    constexpr auto caption="일일보상";
    auto ink=koreanLabel(caption);
    if(!ink) return;
    auto size=sprite->getTextureRect().size, text=ink->getContentSize();
    auto offset=sprite->getOffsetPosition();
    auto& q=sprite->m_sQuad;
    auto crop=[](auto& bottom,auto const& top) {
        bottom.vertices.y+=(top.vertices.y-bottom.vertices.y)*.36f;
        bottom.texCoords.u+=(top.texCoords.u-bottom.texCoords.u)*.36f;
        bottom.texCoords.v+=(top.texCoords.v-bottom.texCoords.v)*.36f;
    };
    crop(q.bl,q.tl);
    crop(q.br,q.tr);
    float scale=std::min(size.width/text.width,.41f*size.height/text.height);
    ink->setScale(scale);
    ink->setPosition({offset.x+size.width*.5f,offset.y+size.height*.17f});
    ink->setColor(ccc3(255,222,69));
    if(auto shadow=koreanLabel(caption)) {
        shadow->setScale(scale);
        shadow->setPosition(ink->getPosition()+CCPoint{.6f,-.8f});
        shadow->setColor(ccc3(0,0,0));
        sprite->addChild(shadow);
    }
    sprite->addChild(ink,1);
}
