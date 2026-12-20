#pragma once
#include <Geode/binding/ProfilePage.hpp>
#include <Geode/binding/GJCommentListLayer.hpp>
#include <Geode/binding/ShareCommentLayer.hpp>
#include <Geode/binding/ThreadViewPopup.hpp>
#include <Geode/binding/ThreadOptionsPopup.hpp>
#include <Geode/binding/ThreadRequestPopup.hpp>
#include <Geode/binding/GJMessageThread.hpp>
#include <Geode/binding/GJMessagePopup.hpp>
#include <Geode/binding/GJUserMessage.hpp>
#include <Geode/binding/FriendRequestPopup.hpp>
#include <Geode/binding/GJFriendRequest.hpp>
#include <Geode/binding/GJNotificationCell.hpp>
#include <Geode/binding/GJNotification.hpp>
#include <Geode/binding/ScrollableContentLayer.hpp>

namespace socialView {
using namespace geode::prelude;
using Scope=ko::social::Scope;
using View=std::string_view;
// A lifetime marker lets late results and recycled rows enter through the
// ordinary node lifecycle. No scene walk or polling while a page is open.
struct Panel final : CCObject {
    CCNode* owner;
    Scope scope;
    std::string kind;
    static auto& index() {
        static auto* panels=new std::unordered_map<CCNode*,Panel*>;
        return *panels;
    }
    Panel(CCNode* node,Scope value,View name):owner(node),scope(value),kind(name) {
        index()[node]=this;
    }
    ~Panel() override {index().erase(owner);}
};

inline void prepare(CCNode* node) {
    auto name=View(typeid(*node).name());
    if(name.find("Popup")==View::npos && name.find("Page")==View::npos &&
       name.find("SettingsLayer")==View::npos && name.find("ShareCommentLayer")==View::npos) return;
    auto kind=geode::cocos::getObjectName(node);
    auto value=ko::social::scope(kind);
    bool nested=!Panel::index().empty();
    if(kind=="ShareCommentLayer") {
        auto type=static_cast<ShareCommentLayer*>(node)->m_commentType;
        if(type==CommentType::Account) value=Scope::Post;
        else if(type==CommentType::FriendRequest) value=Scope::Panel;
    }
    if(nested && (kind=="LevelPickerPopup" ||
                  kind=="UploadActionPopup" || kind=="CommentOptionsPopup")) value=Scope::Panel;
    if(value==Scope::None || !enabled("account") || !korean_text::get() || Panel::index().contains(node)) return;
    auto marker=new Panel(node,value,kind);
    node->setUserObject("social-page"_spr,marker);
    marker->release();
}

inline bool userContent(Panel* page,CCNode* leaf,CCNode* body,View raw) {
    auto root=page->owner;
    auto const& kind=page->kind;
    if(kind=="ProfilePage") return leaf==static_cast<ProfilePage*>(root)->m_usernameLabel;
    if(kind=="ThreadViewPopup") {
        auto layer=static_cast<ThreadViewPopup*>(root);
        if(leaf==layer->m_titleLabel || (body && body==layer->m_messagesLayer)) return true;
    }
    if(kind=="GJMessagePopup") {
        auto msg=static_cast<GJMessagePopup*>(root)->m_message;
        if(msg && (raw==msg->m_title || raw==msg->m_username || raw==msg->m_content)) return true;
    }
    if(kind=="FriendRequestPopup") {
        auto req=static_cast<FriendRequestPopup*>(root)->m_request;
        if(req && raw==req->m_message) return true;
    }
    GJMessageThread* thread=nullptr;
    if(kind=="ThreadOptionsPopup") thread=static_cast<ThreadOptionsPopup*>(root)->m_thread;
    if(kind=="ThreadRequestPopup") thread=static_cast<ThreadRequestPopup*>(root)->m_thread;
    return thread && (raw==thread->m_groupName || raw==thread->m_userName ||
        raw==thread->m_description || raw==thread->m_requestMessage);
}

inline ko::Screen route(CCNode* leaf,View raw,bool block) {
    bool button=false,rows=false,notice=false;
    CCNode* body=nullptr;
    auto child=leaf;
    CCTextInputNode* input=nullptr;
    for(unsigned i=0;i<22 && child->getParent();++i) {
        auto node=child->getParent();
        auto id=child->getID().view();
        if(id.find('/')!=View::npos || id=="username-label" || id=="user-name" ||
           id=="username" || id=="level-name" || id=="comment-text") return {};
        if(auto it=Panel::index().find(node);it!=Panel::index().end()) {
            auto page=it->second;
            if(input) return !block && input->m_textLabel==leaf ? ko::SocialPrompt : ko::Screen{};
            if(page->kind=="ReportPopup" && button) return ko::ReportAction;
            if(page->scope==Scope::Post && button) return ko::SocialPost;
            if(notice) return ko::SocialNotice;
            if(rows && !button) return ko::SocialRow;
            if(userContent(page,leaf,body,raw)) return {};
            if(!button && (body || page->kind=="ThreadMessageOptionsPopup" ||
                page->kind=="MemberListPopup" || page->kind=="InvitesPopup" ||
                page->kind=="ThreadRequestPopup" || page->kind=="GJMessagePopup" ||
                page->kind=="FriendRequestPopup" || page->kind=="ReportPopup")) {
                if(block) return ko::SocialAlert;
                if(!raw.empty() && raw.find(' ')==View::npos && raw.find(':')==View::npos &&
                   raw.find('.')==View::npos) return ko::SocialRow;
            }
            return page->scope==Scope::Friends?ko::SocialFriends:
                page->scope==Scope::Privacy?ko::SocialPrivacy:ko::Social;
        }
        auto name=View(typeid(*node).name());
        if(name.find("MultilineBitmapFont")!=View::npos || name.find("CommentCell")!=View::npos ||
           name.find("CustomSongWidget")!=View::npos || name.find("LevelCell")!=View::npos ||
           name.find("LevelListCell")!=View::npos || name.find("ThreadMessageCell")!=View::npos) return {};
        if(name.find("CCTextInputNode")!=View::npos) input=typeinfo_cast<CCTextInputNode*>(node);
        if(name.find("ButtonSprite")!=View::npos) button=true;
        if(name.find("Cell")!=View::npos) {
            if(name.find("GJNotificationCell")!=View::npos) {
                auto cell=typeinfo_cast<GJNotificationCell*>(node);
                if(!block && !raw.empty() && cell && cell->m_notification && raw==cell->m_notification->m_senderName) return {};
                notice=true;
            } else rows=true;
        }
        if(name.find("ScrollableContentLayer")!=View::npos) body=node;
        if(name.find("FLAlertLayer")!=View::npos || name.find("Popup")!=View::npos) return {};
        child=node;
    }
    return {};
}
// Render the stock icon and Korean caption into one local button image.
// The game applies grayscale and opacity to the result on tab switches.
// Independent translucent layers would let the English print show through.
inline bool tabImage(CCSprite* sprite,CCSpriteFrame* frame,View text) {
    auto art=CCSprite::createWithSpriteFrame(frame);
    if(!art) return false;
    creatorBadge(art,frame,text,true);
    if(!art->getChildByID("badge"_spr)) return false;
    auto box=art->getContentSize();
    if(box.width<30 || box.width>40 || box.height<30 || box.height>40) return false;
    auto target=CCRenderTexture::create(int(std::ceil(box.width)),int(std::ceil(box.height)));
    if(!target || !target->getSprite()) return false;
    auto texture=target->getSprite()->getTexture();
    if(!texture) return false;
    art->setAnchorPoint({0,0});
    art->setPosition({0,0});
    target->beginWithClear(0,0,0,0);
    art->visit();
    target->end();
    auto scale=CC_CONTENT_SCALE_FACTOR();
    CCSize pixels{box.width*scale,box.height*scale};
    auto image=CCSpriteFrame::createWithTexture(texture,{0,0,pixels.width,pixels.height},false,{0,0},pixels);
    if(!image) return false;
    sprite->setDisplayFrame(image);
    sprite->setFlipY(true);
    return true;
}

// Look only inside the page controls. Some game builds wrap the two
// tab states in a container and swap visibility without another onEnter.
inline void tabs(CCNode* node,unsigned depth=0) {
    if(!node || depth>8 || typeinfo_cast<CCLabelBMFont*>(node) ||
       typeinfo_cast<CCTextInputNode*>(node) || typeinfo_cast<GJCommentListLayer*>(node)) return;
    static constexpr struct {char const* frame; View text;} items[]={
        {"threadBtn_friendOn_001.png","친구"},{"threadBtn_blockOn_001.png","차단"},
        {"threadBtn_followOn_001.png","팔로잉"},{"threadBtn_muteOn_001.png","알림 끔"},
        {"threadBtn_inboxOn_001.png","받은 요청"},{"threadBtn_sentOn_001.png","보낸 요청"},
        {"threadBtn_ignoreOn_001.png","무시함"},{"threadBtn_allOn_001.png","전체"},
        {"threadBtn_dm_001.png","개인"},{"threadBtn_groupOn_001.png","그룹"}
    };
    if(auto sprite=typeinfo_cast<CCSprite*>(node);sprite && !sprite->getBatchNode()) {
        auto cache=CCSpriteFrameCache::sharedSpriteFrameCache();
        for(auto const& item:items) {
            auto frame=cache->spriteFrameByName(item.frame);
            if(!displaysFrame(sprite,frame)) continue;
            if(!tabImage(sprite,frame,item.text)) creatorBadge(sprite,frame,item.text,true);
            return;
        }
    }
    if(auto children=node->getChildren())
        for(auto child:CCArrayExt<CCNode*>(children)) tabs(child,depth+1);
}
inline void entered(CCNode* node) {
    if(Panel::index().empty()) return;
    auto name=View(typeid(*node).name());
    if(name.find("Page")!=View::npos) {
        if(auto it=Panel::index().find(node);it!=Panel::index().end()) {
            auto const& kind=it->second->kind;
            if(kind=="FriendsProfilePage" || kind=="FRequestProfilePage" || kind=="MessageThreadsPage")
                tabs(node);
        }
        return;
    }
    if(name.find("MultilineBitmapFont")!=View::npos) {
        auto font=typeinfo_cast<MultilineBitmapFont*>(node);
        if(!font) return;
        auto screen=route(node,{},true);
        if(screen) TranslatedBlock::attach(font,screen);
        return;
    }
    if(name.find("LabelBMFont")==View::npos) return;
    auto label=typeinfo_cast<CCLabelBMFont*>(node);
    if(!label || label->getIsBatched() || vsui::Binding::find(label)) return;
    auto raw=label->getString();
    auto screen=route(label,raw?raw:"",false);
    if(!screen) return;
    auto state=vsui::Binding::bind(label,screen);
    state->bitmap=true;
    state->placeholder=screen==ko::SocialPrompt;
}

// A native confirmation has a separate scene parent. Require a complete
// matching body before translating any generic buttons in that popup.
inline bool bodyMatches(CCNode* node,unsigned depth=0) {
    if(!node || depth>6) return false;
    if(auto font=typeinfo_cast<MultilineBitmapFont*>(node))
        return TranslatedBlock::attach(font,ko::SocialAlert);
    if(auto children=node->getChildren())
        for(auto child:CCArrayExt<CCNode*>(children)) if(bodyMatches(child,depth+1)) return true;
    return false;
}
inline void buttons(CCNode* node,unsigned depth=0) {
    if(!node || depth>7 || typeinfo_cast<MultilineBitmapFont*>(node) || typeinfo_cast<CCTextInputNode*>(node)) return;
    if(auto label=typeinfo_cast<CCLabelBMFont*>(node)) {
        if(!label->getIsBatched()) vsui::Binding::bind(label,ko::Social);
        return;
    }
    if(auto children=node->getChildren())
        for(auto child:CCArrayExt<CCNode*>(children)) buttons(child,depth+1);
}
inline bool alert(CCNode* root) {
    if(Panel::index().empty() || !enabled("account") || !bodyMatches(root)) return false;
    buttons(root);
    return true;
}
}
