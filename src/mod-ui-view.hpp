#pragma once
#include <Geode/ui/Toggler.hpp>
#include <Geode/ui/Notification.hpp>
#include <Geode/ui/Button.hpp>

namespace {
namespace modUI {
using namespace ko::modui;
using namespace geode::prelude;
inline bool loaderUI=false, onlineUI=false, qolUI=false, megaUI=false, radarUI=false;
inline bool anyEnabled() { return loaderUI || onlineUI || qolUI || megaUI || radarUI; }
inline bool accepts(Scope domain) {
    return ((domain==GeodeUI || domain==FilterTags) && loaderUI) || (domain==GlobedUI && onlineUI) ||
           (domain==QolUI && qolUI) || (domain==MegaUI && megaUI) || (domain==RadarUI && radarUI);
}
inline void load() {
    if(Loader::get()->isModLoaded(ko::radar::modID)) {
        radarUI=enabled("release-radar");
        listenForSettingChanges<bool>("release-radar",[](bool on){radarUI=on;});
    }
    if(Loader::get()->isModLoaded(ko::mega::modID)) {
        megaUI=enabled("megahack");
        listenForSettingChanges<bool>("megahack",[](bool on){megaUI=on;});
    }
    if(Loader::get()->isModLoaded("thesillydoggo.qolmod")) {
        qolUI=enabled("qol-ui");
        listenForSettingChanges<bool>("qol-ui",[](bool on){qolUI=on;});
    }
    loaderUI=enabled("geode-ui");
    onlineUI=enabled("globed-ui");
    listenForSettingChanges<bool>("geode-ui",[](bool on){loaderUI=on;});
    listenForSettingChanges<bool>("globed-ui",[](bool on){onlineUI=on;});
}

// Generic alerts have no mod namespace. Require a recognized loader/Globed
// screen or an exact, mod-specific help paragraph before claiming one.
Scope underlying(CCNode* alert) {
    auto scene=CCDirector::sharedDirector()->getRunningScene();
    auto children=scene ? scene->getChildren() : nullptr;
    for(auto i=children ? children->count() : 0u;i>0;--i) {
        auto node=static_cast<CCNode*>(children->objectAtIndex(i-1));
        if(node==alert || !node->isVisible()) continue;
        auto kind=geode::cocos::getObjectName(node);
        if(auto s=root(kind,node->getID().view(),qolUI)) return s;
        if(typeinfo_cast<FLAlertLayer*>(node)) break;
    }
    return None;
}

Scope scope(CCNode* node,View raw={}) {
    bool tags=false, advanced=false;
    for(int depth=0;node && depth<22;++depth,node=node->getParent()) {
        auto kind=geode::cocos::getObjectName(node);
        auto id=node->getID().view();
        if(blocked(kind,id)) return None;
        if(qolUI) {
            if(kind=="qolmod::InputNode" || kind=="TextLabelNode" || kind=="LabelNode" ||
               kind=="LanguageNode" || kind=="LabelContainerLayer") return None;
            if(kind=="AdvLabelBMFont") advanced=true;
            if(kind=="NotificationNode" && !raw.empty()) {
                auto key=ko::settingsKey(raw);
                if(key=="this is a test notification :3" || ko::qol::candidate(key)) return QolUI;
            }
        }
        if(id=="tags-menu") tags=true;
        if(tags && kind=="FiltersPopup") return FilterTags;
        if(kind.find("SettingNode")!=View::npos) {
            if(auto settingNode=typeinfo_cast<geode::SettingNodeV3*>(node)) {
                auto setting=settingNode->getSetting();
                if(!setting) return None;
                auto mod=setting->getModID();
                if(mod==ko::radar::modID) return RadarUI;
                return mod=="geode.loader" ? GeodeUI : mod=="dankmeme.globed2" ? GlobedUI :
                       mod=="thesillydoggo.qolmod" ? QolUI : mod==ko::mega::modID ? MegaUI : None;
            }
        }
        if(kind=="FLAlertLayer" || kind.ends_with("MDPopup") || kind.ends_with("QuickPopup")) {
            if(radarUI && node->getUserObject("radar-dialog"_spr)) return RadarUI;
            if(node->getUserObject("mega-dialog"_spr)) return MegaUI;
            if(node->getUserObject("qol-dialog"_spr)) return QolUI;
            if(node->getUserObject("globed-dialog"_spr)) return GlobedUI;
            if(node->getUserObject("loader-dialog"_spr)) return GeodeUI;
            return None;
        }
        if(auto s=root(kind,id,qolUI)) return s;
    }
    // AdvLabelBMFont may wrap the actual bitmap inside an ordinary node.
    return advanced ? QolUI : None;
}

// Geode 6.1 places the installed-mod options row at its parent center
// but leaves its anchor at (0,0). Move the actual row, including hit targets.
// The server search variant has a developer input instead of this row.
void centerFilterOptions(CCLayer* main) {
    if(!loaderUI || !main || !main->getChildByIDRecursive("tags-menu")) return;
    for(auto container:CCArrayExt<CCNode*>(main->getChildren())) {
        auto rows=container->getChildren();
        if(!rows) continue;
        for(auto row:CCArrayExt<CCNode*>(rows)) {
            auto items=row->getChildren();
            if(!items || items->count()!=4 || !row->getLayout()) continue;
            if(!typeinfo_cast<geode::Toggler*>(items->objectAtIndex(0)) ||
               !typeinfo_cast<geode::Label*>(items->objectAtIndex(1)) ||
               !typeinfo_cast<geode::Toggler*>(items->objectAtIndex(2)) ||
               !typeinfo_cast<geode::Label*>(items->objectAtIndex(3))) continue;
            row->updateAnchoredPosition(Anchor::Center,{0,0},{.5f,.5f});
            row->updateLayout();
            return;
        }
    }
}

// Descriptions in Geode use a Markdown area. Replace only a complete
// recognized paragraph. Mod descriptions and changelogs never come here.
void prepareDescription(CCNode* node,korean_text::APIv1 const* api) {
    if(auto ink=typeinfo_cast<geode::Label*>(node)) {
        if(api->addFonts(ink)) glyphInk::applyPanel(ink,false);
        return;
    }
    if(auto children=node->getChildren())
        for(unsigned i=0,n=children->count();i<n;++i)
            prepareDescription(static_cast<CCNode*>(children->objectAtIndex(i)),api);
}
void markAlert(FLAlertLayer* alert,View kind) {
    if(!alert->m_mainLayer || !(kind=="FLAlertLayer" || kind.ends_with("MDPopup") || kind.ends_with("QuickPopup"))) return;
    auto domain=underlying(alert);
    if(kind.ends_with("MDPopup")) {
        auto children=alert->m_mainLayer->getChildren();
        for(unsigned i=0;children && i<children->count();++i) {
            auto area=typeinfo_cast<geode::MDTextArea*>(children->objectAtIndex(i));
            if(!area) continue;
            auto raw=area->getText().view();
            if(raw.size()<32 || raw.size()>2048) break;
            for(auto d:{RadarUI,GeodeUI,GlobedUI,QolUI,MegaUI}) {
                if(!accepts(d)) continue;
                auto text=translate(d,raw);
                if(text.empty()) continue;
                auto api=korean_text::get();
                if(!api || !api->addFonts) return;
                domain=d;
                area->setText(std::move(text));
                prepareDescription(area,api);
                break;
            }
            break;
        }
    }
    if(accepts(domain)) {
        auto key=domain==RadarUI ? "radar-dialog"_spr : domain==MegaUI ? "mega-dialog"_spr : domain==QolUI ? "qol-dialog"_spr :
                 domain==GlobedUI ? "globed-dialog"_spr : "loader-dialog"_spr;
        alert->setUserObject(key,CCBool::create(true));
    }
}

bool nativeText(geode::Label* label,Scope domain,View raw,bool loaderTitle=false) {
    auto text=translate(domain,raw);
    if(text.empty() && loaderTitle) text=title(raw);
    if(text.empty()) return false;
    auto api=korean_text::get();
    if(!api || !api->addFonts) return false;
    auto box=label->getContentSize();
    if(!api->addFonts(label)) return false;
    // CustomFLAlert uses one rich chatFont label for the entire body.
    // Retain its width, paragraph spacing and the original button callbacks.
    bool rich=domain==GlobedUI && label->isRichTextEnabled() && text.find("<c")!=text.npos;
    if(rich) label->setRichText(text);
    else label->setText(std::move(text));
    auto menu=label->getParent();
    bool settingName=menu && label->getID().view()=="setting-name-label" && menu->getID().view()=="name-menu";
    // SettingNodeV3 already limits the width. Match its updateState layout
    // on first display, before the first edit can move the translated name.
    if(!settingName) vsui::fitNative(label,box);
    if(rich) colorPathHelp(label,text);
    auto font=label->getFont();
    glyphInk::applyPanel(label,font && font->getFontFile().view().find("goldFont")!=View::npos);
    if(settingName) menu->updateLayout(false);
    return true;
}

// BaseSettingCell positions the info item using the original English width.
// Keep the actual click target in a left column, leaving the right menu alone.
void alignGlobedSetting(CCNode* cell) {
    auto kind=geode::cocos::getObjectName(cell);
    if(!kind.starts_with("globed::") || !kind.ends_with("SettingCell") ||
       kind.ends_with("TitleSettingCell") || !cell->getChildren()) return;
    geode::Label* title=nullptr;
    CCNode* help=nullptr;
    for(auto child:CCArrayExt<CCNode*>(cell->getChildren())) {
        if(auto label=typeinfo_cast<geode::Label*>(child)) {
            if(title) return;
            title=label;
        } else if(typeinfo_cast<CCMenuItem*>(child) || typeinfo_cast<geode::Button*>(child)) {
            if(help) return;
            help=child;
        }
    }
    auto size=cell->getContentSize();
    if(!title || title->getAnchorPoint().x!=0.f || size.width<100.f || size.height<=0.f) return;
    float mid=size.height*.5f;
    if(help) help->setPosition({15.f,mid});
    title->setPosition({28.f,mid});
    title->setLimitLabelWidth(size.width*.65f-20.f,.5f,0.f);
    title->validate();
}

// Only a few native Label instances update after entering the scene.
// Observe those labels directly and restore their original scale on reuse.
class LiveLabel final : public CCNode {
    Scope domain=None;
    std::string last;
    ConnectionText connection;
    bool fontsReady=false;
    float x=1,y=1;
public:
    static void attach(geode::Label* label,Scope d) {
        if(label->getChildByID("live-translation"_spr)) return;
        auto item=new LiveLabel();
        if(!item->init()) {delete item; return;}
        item->autorelease();
        item->domain=d;
        item->x=label->getScaleX();
        item->y=label->getScaleY();
        item->setID("live-translation"_spr);
        label->addChild(item,-1);
        if(d==GlobedUI && connectionLabel(label->getID().view())) {
            // GlobedMenuLayer::update runs at priority zero. Apply the
            // final text in the same frame, before Cocos draws the label.
            item->scheduleUpdateWithPriority(1);
            return;
        }
        item->sync();
        item->schedule(schedule_selector(LiveLabel::tick),.15f);
    }
    void update(float) override {
        auto label=static_cast<geode::Label*>(getParent());
        if(!label || !onlineUI) return;
        auto raw=label->getText().view();
        if(raw.empty() || raw==connection.translated) return;
        bool changed=connection.refresh(raw);
        if(connection.translated.empty()) return;
        if(!fontsReady) {
            auto api=korean_text::get();
            if(!api || !api->addFonts || !api->addFonts(label)) return;
            fontsReady=true;
            changed=true;
        }
        label->setText(connection.translated);
        glyphInk::applyPanel(label,false);
        if(changed && label->getParent()) label->getParent()->updateLayout(false);
    }
    void sync() {
        auto label=static_cast<geode::Label*>(getParent());
        if(!label || !accepts(domain)) return;
        auto text=label->getText().view();
        if(text==last) return;
        label->setScaleX(x);
        label->setScaleY(y);
        nativeText(label,domain,text);
        last=label->getText().view();
    }
    void tick(float) { sync(); }
};

void bindBitmap(CCLabelBMFont* label,Scope domain) {
    if(label->getIsBatched() || vsui::Binding::find(label)) return;
    auto binding=vsui::Binding::bind(label,ko::Screen{});
    binding->domain=domain;
    binding->bitmap=true;
}

void block(MultilineBitmapFont* font) {
    auto lines=font->m_lines;
    if(!lines || lines->count()<2 || lines->count()>24) return;
    auto d=scope(font);
    if(!accepts(d)) return;
    std::string joined;
    for(unsigned i=0;i<lines->count();++i) {
        auto line=typeinfo_cast<CCLabelBMFont*>(lines->objectAtIndex(i));
        if(!line || !line->getString() || line->getIsBatched() || vsui::Binding::find(line)) return;
        if(i) joined+=' ';
        joined+=line->getString();
        if(joined.size()>1200) return;
    }
    auto slots=ko::versus::lineSlots(translate(d,joined),lines->count());
    for(unsigned i=0;i<slots.size();++i) {
        auto line=static_cast<CCLabelBMFont*>(lines->objectAtIndex(i));
        bindBitmap(line,d);
        bool blank=slots[i].empty();
        vsui::Binding::find(line)->setInk(line->getString(),std::move(slots[i]),blank);
    }
}

// Some QOL dialogs wrap the English description into separate siblings.
// Join only adjacent bitmap lines in the same dialog and require a complete
// dictionary match. Run once when it opens, leaving the title and buttons alone.
void qolHelp(CCNode* node,unsigned depth=0) {
    auto children=node->getChildren();
    if(!children || depth>5 || children->count()>80) return;
    std::vector<CCLabelBMFont*> lines;
    for(auto child:CCArrayExt<CCNode*>(children)) {
        auto label=typeinfo_cast<CCLabelBMFont*>(child);
        if(!label) {
            lines.clear();
            auto kind=geode::cocos::getObjectName(child);
            if(!blocked(kind,child->getID().view()) && kind!="qolmod::InputNode" &&
               kind!="CCMenu" && kind!="MultilineBitmapFont") qolHelp(child,depth+1);
            continue;
        }
        if(label->getIsBatched() || vsui::Binding::find(label) || !label->getString() || !*label->getString()) {
            lines.clear();
            continue;
        }
        lines.push_back(label);
        std::string joined=label->getString();
        for(size_t count=2;count<=lines.size() && count<=24;++count) {
            auto start=lines.size()-count;
            joined=std::string(lines[start]->getString())+" "+joined;
            if(joined.size()>1200) break;
            auto key=ko::settingsKey(joined);
            auto const& dict=dictionaries()[QolUI];
            if(!dict.contains(key) && !ko::qol::candidate(key)) continue;
            auto parts=ko::versus::lineSlots(translate(QolUI,joined),count);
            if(parts.size()!=count) continue;
            for(size_t i=0;i<count;++i) {
                auto line=lines[start+i];
                bindBitmap(line,QolUI);
                bool blank=parts[i].empty();
                vsui::Binding::find(line)->setInk(line->getString(),std::move(parts[i]),blank);
            }
            lines.clear();
            break;
        }
    }
}

void entered(CCNode* node) {
    auto name=View(typeid(*node).name());
    if(onlineUI && name.find("SettingCell")!=View::npos) {
        alignGlobedSetting(node);
        return;
    }
    if(qolUI && name.find("CCTextInputNode")!=View::npos) {
        auto input=typeinfo_cast<CCTextInputNode*>(node);
        auto hint=input ? input->m_textLabel : nullptr;
        if(hint && input->m_textField && !input->m_textField->getCharCount() && hint->getString() &&
           ko::settingsKey(hint->getString())=="search a mod..." && scope(input->getParent())==QolUI) {
            bindBitmap(hint,QolUI);
            if(auto state=vsui::Binding::find(hint);state && state->domain==QolUI) state->placeholder=true;
        }
        return;
    }
    if(name.find("TextInput")!=View::npos) {
        auto input=geode::cast::exact_cast<geode::TextInput*>(node);
        if(!input) return;
        auto d=scope(input->getParent());
        auto hint=input->getPlaceholderLabel();
        if(!accepts(d) || !hint) return;
        auto text=translate(d,hint->getText().view());
        if(text.empty()) return;
        auto api=korean_text::get();
        if(api && api->addFonts && api->addFonts(hint)) input->setPlaceholder(std::move(text));
        return;
    }
    if(name.find("MultilineBitmapFont")!=View::npos) {
        if(auto font=typeinfo_cast<MultilineBitmapFont*>(node)) block(font);
        return;
    }
    if(qolUI && (name.find("ModuleInfoAlert")!=View::npos || name.find("BetterAlertLayer")!=View::npos)) {
        auto kind=geode::cocos::getObjectName(node);
        if(kind=="qolmod::ModuleInfoAlert" || kind=="BetterAlertLayer") qolHelp(node);
        return;
    }
    if(name.find("Label")==View::npos) return;
    auto bitmap=geode::cast::exact_cast<CCLabelBMFont*>(node);
    if(!bitmap && qolUI && name.find("AdvLabelBMFont")!=View::npos)
        bitmap=typeinfo_cast<CCLabelBMFont*>(node);
    auto native=geode::cast::exact_cast<geode::Label*>(node);
    if(!bitmap && !native) return;
    auto raw=bitmap ? bitmap->getString() : native->getString();
    if(radarUI && native && raw && node->getParent()) {
        auto text=ko::radar::notification(raw);
        if(!text.empty()) {
            auto toast=typeinfo_cast<geode::Notification*>(node->getParent()->getParent());
            auto api=korean_text::get();
            if(toast && api && api->addFonts && api->addFonts(native)) {
                toast->setString(text);
                glyphInk::applyPanel(native,false);
                return;
            }
        }
    }
    auto id=node->getID().view();
    bool live=id=="page-label" || id=="status-label" || id=="status-title-label" ||
              id=="update-count-label" || connectionLabel(id) || id=="errors-label";
    // Most entering game labels have no translation here. Reject those
    // before walking ancestors, including static counters and timers.
    bool heading=native && id=="title-label";
    if(!live && !heading) {
        if(!raw || !*raw) return;
        View source=raw;
        if(source.size()>1200) return;
        bool korean=megaUI && hasHangul(source);
        if(!korean && (static_cast<unsigned char>(*raw)>=128 ||
           source.find_first_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ")==View::npos)) return;
        auto key=ko::settingsKey(source);
        auto const& dict=dictionaries();
        if(!dict[GeodeUI].contains(key) && !dict[GlobedUI].contains(key) && !dict[FilterTags].contains(key) &&
           !(radarUI && !ko::radar::lookup(ko::radar::settings,source).empty()) &&
           !(megaUI && (korean || dict[MegaUI].contains(key))) &&
           !(qolUI && (dict[QolUI].contains(key) || ko::qol::candidate(key))) &&
           dynamic(GeodeUI,key).empty() && dynamic(GlobedUI,key).empty()) return;
    }
    auto d=scope(node,raw ? View(raw) : View{});
    if(radarUI && heading && raw && View(raw)=="Settings for Release Radar" && d==GeodeUI) {
        nativeText(native,GeodeUI,raw,true);
        return;
    }
    if(d==GeodeUI && id=="title-label" && raw && View(raw)=="Settings for Globed") d=GlobedUI;
    if(!accepts(d)) return;
    if(bitmap) {
        if(live || !translate(d,raw).empty()) bindBitmap(bitmap,d);
    } else if(live) LiveLabel::attach(native,d);
    else if(raw && *raw) nativeText(native,d,raw,heading && d==GeodeUI);
}
}
}
