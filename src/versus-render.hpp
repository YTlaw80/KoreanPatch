#pragma once
#include <Geode/ui/ScrollLayer.hpp>
#include "versus-layout.hpp"
#include "versus-ranked.hpp"
#include <unordered_map>
#include "versus-ink.hpp"
#include "mod-ui.hpp"
#include <Geode/ui/MDTextArea.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/modify/CCNode.hpp>
#include <Geode/binding/GJAccountManager.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/modify/CCDirector.hpp>
#include <Geode/cocos/kazmath/include/kazmath/GL/matrix.h>
#include <Geode/modify/CCSpriteBatchNode.hpp>
#include <Geode/modify/CCLabelTTF.hpp>

namespace {
namespace vsui {
using namespace geode::prelude;
using View=std::string_view;
inline bool active=false;
using ko::versus::Area;
using ko::versus::Status;

// A state belongs to the original label. The index only borrows pointers,
// avoiding getUserObject() metadata allocations in unrelated draw calls.
struct Binding;
using Index=std::unordered_map<CCNode*,Binding*>;
inline Index& index() {
    static auto* entries=new Index;
    return *entries;
}

struct Binding final : CCObject {
    CCNode* owner;
    ko::Screen screen=ko::Versus;
    ko::modui::Scope domain=ko::modui::None;
    std::string original, translated;
    Ref<geode::Label> ink;
    bool blank=false, placeholder=false;
    Area area=Area::Other;
    Status status=Status::None;
    bool bitmap=false, suppressed=false;
    static CCNode* tree(CCNode* node) {
        while(node->getParent()) node=node->getParent();
        return node;
    }
    void suppress() {
        if(suppressed || (!bitmap && !owner->isVisible())) return;
        suppressed=true;
        // A bitmap needs to keep visiting so we can see a recycled string.
        if(!bitmap) owner->setVisible(false);
    }
    // The HUD and the finisher are siblings. Only compare their bound labels
    // on a result transition, never on a frame timer or across scenes.
    void updateStatus(View raw) {
        if(status==Status::None && ((area!=Area::Battle && area!=Area::Result) ||
           raw.size()<4 || raw.size()>128)) return;
        auto next=ko::versus::status(area,ko::settingsKey(raw));
        if(next==status) return;
        if(suppressed && !bitmap) owner->setVisible(true);
        suppressed=false;
        status=next;
        if(next==Status::None) return;
        auto scene=tree(owner);
        for(auto [node,item]:index()) {
            if(item->status==Status::None || item->status==next || tree(node)!=scene) continue;
            auto hide=ko::versus::overlap(next,item->status,node->isVisible());
            if(hide==ko::versus::Hide::Existing) item->suppress();
            if(hide==ko::versus::Hide::Incoming) suppress();
        }
    }
    std::string resolve(View raw) {
        if(domain!=ko::modui::None) return ko::modui::translate(domain,raw);
        if(screen!=ko::Versus) return ko::translate(screen,raw);
        updateStatus(raw);
        return ko::versus::localize(area,raw);
    }
    explicit Binding(CCNode* node):owner(node) {}
    ~Binding() override {
        auto& entries=index();
        auto it=entries.find(owner);
        if(it!=entries.end() && it->second==this) entries.erase(it);
    }
    static Binding* find(CCNode* node) {
        auto& entries=index();
        if(entries.empty()) return nullptr;
        auto it=entries.find(node);
        return it==entries.end() ? nullptr : it->second;
    }
    static Binding* bind(CCNode* node,ko::Screen screen=ko::Versus) {
        if(auto existing=find(node)) return existing;
        auto entry=new Binding(node);
        entry->screen=screen;
        index().emplace(node,entry);
        node->setUserObject("inline-text"_spr,entry);
        entry->release();
        return entry;
    }

    // BMFont uses a single sprite atlas without Hangul. Keep the game's
    // original text and metrics for logic, and substitute only its draw.
    // The ink has no parent, is never added to a menu and has no shadow.
    void setInk(View raw,std::string text,bool emptyLine=false) {
        original=raw;
        blank=emptyLine;
        if(text==translated && ink) return;
        translated=std::move(text);
        if(translated.empty()) {ink=nullptr;return;}
        gold=glyphInk::isGold(static_cast<CCLabelBMFont*>(owner));
        bool panel=domain!=ko::modui::None || glyphInk::panel(screen,owner);
        if(ink) ink->setText(translated);
        else ink=koreanLabel(translated,screen==ko::ListRewards || screen==ko::PathPage || screen==ko::SecretRoom || screen==ko::SocialNotice || screen==ko::SocialInfo,panel && gold);
        if(!ink) return;
        if(screen==ko::SecretRoom) ink->setAlignment(geode::Label::Alignment::Center);
        if(screen==ko::PathPage || screen==ko::SecretRoom || screen==ko::SocialNotice || screen==ko::SocialInfo) colorPathHelp(ink,translated);
        if(screen==ko::Versus) {
            static bool reported=false;
            if(!reported) { log::info("VERSUS bitmap translation active"); reported=true; }
        }
        if(screen==ko::Versus) {
            auto key=ko::settingsKey(raw);
            tier=key=="placement" || !ko::level::lookup(ko::level::difficulties,key).empty();
            ink->setAlignment(geode::Label::Alignment::Center);
        }
        panelInk=panel;
        if(panel) glyphInk::applyPanel(ink,gold);
        lastWidth=0;
    }
    bool gold=false,tier=false,panelInk=false;
    Palette lastPalette{};
    ccColor3B lastBase{};
    float lastWidth=0,lastHeight=0,headerWidth=0;
    bool draw(CCLabelBMFont* font) {
        auto str=font->getString();
        View raw=str ? str : "";
        // A signed-in account can literally be named Guest. The placeholder
        // is beige while the actual account is blue, set after onEnter.
        if(screen==ko::MultiProfile && raw=="Guest" && font->getColor()==ccc3(125,219,255)) return false;
        if(placeholder) {
            // The stock input reuses its bitmap for both its prompt and user text.
            // Never copy the actual text into a translation binding.
            auto parent=font->getParent();
            auto input=typeinfo_cast<CCTextInputNode*>(parent);
            bool nativePrompt=screen==ko::SearchPrompt || screen==ko::SocialPrompt || screen==ko::FormPrompt;
            if(nativePrompt) {
                // Scrollable fields can nest the bitmap under a content node.
                for(unsigned i=0;!input && parent && i<3;++i) {
                    parent=parent->getParent();
                    if(parent) input=typeinfo_cast<CCTextInputNode*>(parent);
                }
            }
            if(!input || input->m_textLabel!=font || !input->m_textField ||
               input->m_textField->getCharCount()!=0) return false;
            if(raw!=original) {
                if(!nativePrompt && domain!=ko::modui::QolUI) return false;
                setInk(raw,resolve(raw));
            }
        }
        else if(raw!=original) setInk(raw,ko::wrap(raw,resolve(raw)));
        if(blank || suppressed) return true;
        if(!ink) return false;
        auto box=font->getContentSize();
        if(!(box.width>0 && box.height>0)) return false;
        bool changed=box.width!=lastWidth || box.height!=lastHeight;
        if(changed) {
            auto size=ink->getContentSize();
            // The original short labels have more room inside their buttons
            // or confirmation line than the English glyph bounds suggest.
            auto available=headerWidth>0 ? headerWidth : box.width;
            if(screen==ko::MultiProfile && (raw=="IME" || raw=="to Trash?"))
                available*=2.f;
            auto factor=ko::versus::fit(available,box.height,size.width,size.height);
            if(!factor) return false;
            float x=box.width*.5f;
            if(screen==ko::MultiProfile && font->getAnchorPoint().x>.9f)
                x=box.width-size.width*factor*.5f;
            if((screen==ko::SocialNotice || screen==ko::MultiProfile || domain==ko::modui::RadarUI) && font->getAnchorPoint().x<.1f)
                x=size.width*factor*.5f;
            if(screen==ko::EditorPause && (raw.starts_with("Objects:") || raw.starts_with("Length:"))) {
                // These counters have different centered bounds. Align both
                // to the original left edge and clear Editor Music's 180pt card.
                if(Loader::get()->isModLoaded("undefined0.editormusic")) {
                    auto left=font->convertToWorldSpace({0,0}).x;
                    auto scale=font->convertToWorldSpace({1,0}).x-left;
                    auto space=CCDirector::sharedDirector()->getWinSize().width*.5f-90.f-6.f-left;
                    if(scale>0 && space>0) factor=std::min(factor,space/(scale*size.width));
                }
                x=size.width*factor*.5f;
            }
            ink->setPosition({x,box.height*.5f});
            ink->setScale(factor);
            lastWidth=box.width;
            lastHeight=box.height;
        }
        auto opacity=font->getDisplayedOpacity();
        if(!opacity) return true;
        auto color=font->getDisplayedColor();
        auto base=color;
        // Panel gold already comes from the font atlas and the Hangul shader.
        if(gold && !panelInk) {
            color.g=static_cast<GLubyte>(color.g*218/255);
            color.b=static_cast<GLubyte>(color.b*82/255);
        }
        bool repaint=changed || base!=lastBase || ink->getOpacity()!=opacity;
        if(ink->getOpacity()!=opacity) ink->setOpacity(opacity);
        if(ink->getColor()!=color) ink->setColor(color);
        bool editor=screen==ko::EditorPause || screen==ko::EditorSong;
        if(!(gold && panelInk) && (editor || screen==ko::Versus || screen==ko::QuitDialog ||
            (gold && (screen==ko::ListRewards || screen==ko::PathPage))) && (repaint || tier)) {
            auto colors=palette(font,base);
            if(repaint || !(colors==lastPalette)) {
                if(editor || gold || tier || colors.left!=base || colors.right!=base)
                    tintGlyphs(ink,colors,gold,!panelInk && (editor || gold || tier));
                lastPalette=colors;
                lastBase=base;
            }
        }
        // Some game builds draw the atlas directly in visit(). Apply the
        // original label's local transform once, leaving its parent intact.
        kmGLPushMatrix();
        font->transform();
        ink->visit();
        kmGLPopMatrix();
        return true;
    }
};

// Plain game button labels follow the same path, independently of VERSUS.
// Texture-based buttons and rich information rows keep their own renderers.
bool bindButton(CCLabelBMFont* label,ko::Screen screen) {
    if(label->getIsBatched()) return false;
    if(Binding::find(label)) return true;
    auto parent=label->getParent();
    for(unsigned depth=0;parent && depth<4;parent=parent->getParent(),++depth) {
        if(typeinfo_cast<CCMenuItem*>(parent) || geode::cocos::getObjectName(parent)=="ButtonSprite") {
            Binding::bind(label,screen);
            return true;
        }
        if(geode::cocos::getObjectName(parent)=="MultilineBitmapFont") break;
    }
    return false;
}

// A label can enter before it receives its text. Bind the node once and
// resolve the first bitmap string lazily. Inputs and player content are
// rejected along the entire path up to the owning VERSUS screen.
bool scoped(CCNode* node,bool custom,Area& area) {
    for(unsigned depth=0;node && depth<24;++depth,node=node->getParent()) {
        auto kind=geode::cocos::getObjectName(node);
        auto id=node->getID().view();
        if(ko::versus::skip(kind,id,custom) || typeinfo_cast<CCTextInputNode*>(node) ||
           typeinfo_cast<geode::TextInput*>(node)) return false;
        auto current=ko::versus::area(kind,id);
        if(area==Area::Other || (area==Area::Ranked && current!=Area::Other)) area=current;
        if(ko::versus::root(kind,id))
            return !custom || area!=Area::Other || ko::versus::entry(kind);
        if(ko::versus::room::alertKind(kind) && node->getUserObject("versus-alert"_spr)) {
            if(area==Area::Other) area=Area::Room;
            return true;
        }
        // Some overlays are direct children of PlayLayer, with no owning
        // VersusEntry. Stop at their explicit IDs before reaching PlayLayer.
        if(id=="tipp7.versus/player-cards" || id=="tipp7.versus/season2-return" ||
           id=="tipp7.versus/season2-result-card" || id=="tipp7.versus/season2-plaza") return true;
    }
    return false;
}

// Wrapped alert text can be split across bitmap nodes in the middle of a
// word. Translate it once and use the existing line positions and colors.
bool bindBlock(MultilineBitmapFont* font,Area area) {
    auto list=font->m_lines;
    if(!list || list->count()<2 || list->count()>24) return false;
    std::vector<CCLabelBMFont*> labels;
    std::string raw;
    for(unsigned i=0;i<list->count();++i) {
        auto label=typeinfo_cast<CCLabelBMFont*>(list->objectAtIndex(i));
        if(!label || label->getParent()!=font || !label->getString()) return false;
        if(i) raw+='\n';
        raw+=label->getString();
        if(raw.size()>1024) return false;
        labels.push_back(label);
    }
    auto lines=ko::versus::lineSlots(ko::versus::localize(area,raw),labels.size());
    if(lines.empty()) return false;
    for(size_t i=0;i<labels.size();++i) {
        auto label=labels[i];
        bool blank=lines[i].empty();
        auto state=Binding::bind(label);
        state->area=area;
        state->bitmap=true;
        state->updateStatus(raw);
        state->setInk(label->getString(),std::move(lines[i]),blank);
    }
    return true;
}

// The profile name is an anonymous CosmeticLabel. The first frame
// contains "Player" until the server fills in the actual display name.
bool profileName(CCLabelBMFont* font,Area area) {
    auto value=font->getString();
    if(!value || !*value) return false;
    View name=value;
    if(area!=Area::Other)
        return name==GJAccountManager::sharedState()->m_username || name==GameManager::sharedState()->m_playerName;
    if(name!="Player" && name!="PLAYER" && name!=GJAccountManager::sharedState()->m_username &&
       name!=GameManager::sharedState()->m_playerName) return false;
    for(auto p=font->getParent();p;p=p->getParent()) {
        if(p->getID().view()=="tipp7.versus/versus-my-player") return true;
        if(ko::versus::entry(geode::cocos::getObjectName(p))) break;
    }
    return false;
}

void enterBitmap(CCLabelBMFont* font,Area area=Area::Other) {
    if((font->getIsBatched() && font->getTargetArray()) || font->getUserObject("caption"_spr)) return;
    if(ko::versus::cosmetic(geode::cocos::getObjectName(font)) && profileName(font,area)) return;
    auto parent=font->getParent();
    if(parent && geode::cocos::getObjectName(parent)=="MultilineBitmapFont") {
        auto multi=static_cast<MultilineBitmapFont*>(parent);
        if(multi->m_lines && multi->m_lines->count() &&
           multi->m_lines->objectAtIndex(0)==font && bindBlock(multi,area)) return;
    }
    auto state=Binding::bind(font);
    state->bitmap=true;
    state->placeholder=false;
    state->area=area;
    if(auto str=font->getString()) state->updateStatus(str);
}

template<class Label>
void fitNative(Label* label,CCSize box) {
    auto now=label->getContentSize();
    float factor=ko::versus::fit(box.width,box.height,now.width,now.height);
    if(factor>0 && factor<1) {
        label->setScaleX(label->getScaleX()*factor);
        label->setScaleY(label->getScaleY()*factor);
    }
}

void enterLabel(CCNode* node) {
    // Compare runtime names across game/mod images. Comparing type_info
    // identities can miss the game's Cocos classes on Apple platforms.
    auto bitmap=geode::cast::exact_cast<CCLabelBMFont*>(node);
    // VERSUS implements nearly all entry controls as a BMFont subclass.
    // Keep the fast path for unrelated game nodes.
    bool custom=!bitmap && View(typeid(*node).name()).find("CosmeticLabel")!=View::npos &&
                ko::versus::cosmetic(geode::cocos::getObjectName(node));
    if(custom || View(typeid(*node).name()).find("Season2TierText")!=View::npos)
        bitmap=typeinfo_cast<CCLabelBMFont*>(node);
    auto systemLabel=geode::cast::exact_cast<CCLabelTTF*>(node);
    auto richLabel=geode::cast::exact_cast<geode::Label*>(node);
    if(!bitmap && !systemLabel && !richLabel) return;
    auto state=Binding::find(node);
    if(state && state->screen!=ko::Versus) return;
    Area area=Area::Other;
    if(!scoped(node,custom,area)) {
        if(state && state->suppressed && !state->bitmap) node->setVisible(true);
        if(state) {
            if(systemLabel) {
                auto ttf=systemLabel;
                if(!state->translated.empty() && ttf->getString() && ttf->getString()==state->translated) {
                    auto original=state->original;
                    node->setUserObject("inline-text"_spr,nullptr);
                    ttf->setString(original.c_str());
                    return;
                }
            }
            node->setUserObject("inline-text"_spr,nullptr);
        }
        return;
    }
    if(bitmap) return enterBitmap(bitmap,area);
    if(systemLabel) {
        auto label=systemLabel;
        auto state=Binding::bind(label);
        state->area=area;
        auto raw=label->getString();
        if(!raw || !*raw || state->translated==raw) return;
        auto text=state->resolve(raw);
        if(text.empty()) return;
        auto box=label->getContentSize();
        state->original=raw;
        state->translated=std::move(text);
        label->setString(state->translated.c_str());
        fitNative(label,box);
        return;
    }
    auto label=richLabel;
    auto raw=label->getString();
    if(!raw || !*raw) return;
    auto text=ko::versus::localize(area,raw);
    if(ko::versus::status(area,ko::settingsKey(raw))!=Status::None) {
        auto state=Binding::bind(label);
        state->area=area;
        state->updateStatus(raw);
    }
    if(text.empty()) return;
    auto api=korean_text::get();
    auto box=label->getContentSize();
    if(!api || !api->addFonts || !api->addFonts(label)) return;
    label->setText(std::move(text));
    fitNative(label,box);
}

// A lobby can reuse pre-built labels or finish assigning their IDs after
// child onEnter calls. Check just this subtree once when the lobby enters.
void lobbyLabels(CCNode* node,CCSpriteFrame* versusIcon,unsigned depth=0) {
    if(!node || depth>16) return;
    auto id=node->getID().view();
    auto kind=geode::cocos::getObjectName(node);
    // The fallback must use the same ownership and input checks as onEnter.
    if(ko::versus::skip(kind,id,true) || typeinfo_cast<CCTextInputNode*>(node) ||
       typeinfo_cast<geode::TextInput*>(node)) return;
    if(auto label=typeinfo_cast<CCLabelBMFont*>(node)) {
        if(!Binding::find(label)) enterLabel(label);
        return;
    }
    if(typeinfo_cast<CCLabelTTF*>(node) || typeinfo_cast<geode::Label*>(node)) {
        if(!Binding::find(node)) enterLabel(node);
        return;
    }
    if(auto sprite=typeinfo_cast<CCSprite*>(node); sprite && displaysFrame(sprite,versusIcon)) {
        if(!hasGdkpArt(sprite,"GJ_versusBtn_001.png")) creatorBadge(sprite,versusIcon,"versus");
        return;
    }
    auto children=node->getChildren();
    if(!children) return;
    for(unsigned i=0;i<children->count();++i)
        lobbyLabels(static_cast<CCNode*>(children->objectAtIndex(i)),versusIcon,depth+1);
}

bool lobby(CCNode* node) {
    auto name=View(typeid(*node).name());
    if(name=="N6versus12_GLOBAL__N_110LobbyLayerE") return true;
    auto id=node->getID().view();
    if(id=="tipp7.versus/versus-lobby" || id=="tipp7.versus/versus-room" ||
       id=="tipp7.versus/versus-group-room") return true;
    auto kind=geode::cocos::getObjectName(node);
    return ko::versus::entry(kind) || (ko::versus::area(kind,{})==Area::Room &&
        kind.ends_with("Layer") && ko::versus::root(kind,{}));
}

void prepareLobby(CCNode* node) {
    if(node->getUserObject("lobby-ready"_spr)) return;
    node->setUserObject("lobby-ready"_spr,CCBool::create(true));
    size_t before=index().size();
    lobbyLabels(node,CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_versusBtn_001.png"));
    log::info("VERSUS lobby ready, {} additional text bindings",index().size()-before);
}

// Only the native placeholder is eligible. The editable text, input filters
// and the value sent to VERSUS are independent of this rendering.
void roomPrompt(CCNode* node) {
    Area area=Area::Other;
    if(!scoped(node->getParent(),false,area) || area!=Area::Room) return;
    if(auto input=typeinfo_cast<CCTextInputNode*>(node)) {
        auto label=input->m_textLabel;
        if(!label || label->getParent()!=node || !input->m_textField ||
           input->m_textField->getCharCount()!=0 || !label->getString() || Binding::find(label)) return;
        auto text=ko::versus::room::placeholder(label->getString());
        if(text.empty()) return;
        auto state=Binding::bind(label);
        state->area=area;
        state->bitmap=true;
        state->placeholder=true;
        state->setInk(label->getString(),std::move(text));
    }
    else if(auto input=typeinfo_cast<geode::TextInput*>(node)) {
        auto label=input->getPlaceholderLabel();
        if(!label || !label->getString()) return;
        auto text=ko::versus::room::placeholder(label->getString());
        if(text.empty()) return;
        auto api=korean_text::get();
        if(api && api->addFonts && api->addFonts(label)) input->setPlaceholder(std::move(text));
    }
}

void entered(CCNode* node) {
    enterLabel(node);
    View name=typeid(*node).name();
    if(name.find("TextInput")!=View::npos) roomPrompt(node);
    if((name.find("VersusEntry")!=View::npos || name.find("LobbyLayer")!=View::npos ||
        name.find("RoomLayer")!=View::npos) && lobby(node))
        prepareLobby(node);
}

// Some transitions install an already running layer. Only inspect scene
// roots and immediate wrappers, once at the scene switch.
void checkLobby(CCNode* node,unsigned depth) {
    if(!node || !depth) return;
    auto children=node->getChildren();
    if(!children) return;
    for(unsigned i=0;i<children->count();++i) {
        auto child=static_cast<CCNode*>(children->objectAtIndex(i));
        if(lobby(child)) prepareLobby(child);
        else if(depth>1 && ko::versus::container(geode::cocos::getObjectName(child),child->getID().view()))
            checkLobby(child,depth-1);
    }
}
}
}

#include "mod-ui-view.hpp"
#include "release-radar-view.hpp"

#include "secret-view.hpp"
#include "social-view.hpp"
#ifdef GEODE_IS_ARM_MAC
void* observeProfileSheet();
void removeProfileSheetObserver(void*);
#endif
namespace {
#include "multi-profile-view.hpp"
}

// No scene timer. Newly attached cards go through onEnter just like the
// initial controls. Existing bitmap labels only retranslate changed strings.
class $modify(KoreanVersusEnter,CCNode) {
    void onEnter() {
        socialView::prepare(this);
        CCNode::onEnter();
        if(profileView::Picker::content) profileView::entered(this);
        socialView::entered(this);
        secretView::entered(this);
        if(modUI::anyEnabled()) modUI::entered(this);
        if(vsui::active) vsui::entered(this);
    }
};

class $modify(KoreanBitmapButton,CCSpriteBatchNode) {
    void visit() {
        if(auto state=vsui::Binding::find(this); state && (vsui::active || state->screen!=ko::Versus)) {
            auto font=static_cast<CCLabelBMFont*>(static_cast<CCSpriteBatchNode*>(this));
            if(!font->isVisible() || state->draw(font)) return;
        }
        CCSpriteBatchNode::visit();
    }
};

class $modify(KoreanVersusScene,CCDirector) {
    void setNextScene() {
        CCDirector::setNextScene();
        if(vsui::active) vsui::checkLobby(getRunningScene(),2);
    }
};

class $modify(KoreanVersusTTF,CCLabelTTF) {
    void setString(char const* raw) {
        if(vsui::active && raw) {
            if(auto state=vsui::Binding::find(this)) {
                if(!*raw || raw!=state->translated) {
                    if(raw!=state->original) {
                        state->original=raw;
                        state->translated=state->resolve(raw);
                    }
                    if(!state->translated.empty()) raw=state->translated.c_str();
                }
            }
        }
        CCLabelTTF::setString(raw);
    }
};
