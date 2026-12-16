#pragma once
#include "translations.hpp"
#include "qol-ui.hpp"
#include "release-radar.hpp"
#include <unordered_map>
#include <array>

namespace ko::modui {
using View=std::string_view;
enum Scope { None, GeodeUI, GlobedUI, FilterTags, QolUI, MegaUI, RadarUI, Both };
struct Entry { Scope scope; View key, text; };
inline constexpr Entry entries[]={
#include "mod-ui.inc"
#include "globed-help.inc"
#include "qol-strings.inc"
#include "megahack-strings.inc"
};
using Map=std::unordered_map<View,View>;
inline auto const& dictionaries() {
    static const auto tables=[] {
        std::array<Map,Both> maps;
        for(auto [scope,key,text]:entries) {
            if(scope==Both) {
                maps[GeodeUI].emplace(key,text);
                maps[GlobedUI].emplace(key,text);
            } else maps[scope].emplace(key,text);
        }
        return maps;
    }();
    return tables;
}

inline bool take(View& input,View prefix) {
    if(!input.starts_with(prefix)) return false;
    input.remove_prefix(prefix.size());
    return true;
}
inline std::string number(View& input) {
    auto count=input.find_first_not_of("0123456789");
    if(count==View::npos) count=input.size();
    if(!count || count>10) return {};
    auto digits=input.substr(0,count);
    input.remove_prefix(count);
    return std::string(digits);
}
// Only substitute digits. Never use arbitrary room, player or mod names.
inline std::string dynamic(Scope scope,View key) {
    auto rest=key;
    if(scope==GeodeUI) {
        if(take(rest,"page ")) {
            auto page=number(rest);
            if(page.empty() || !take(rest,"/")) return {};
            auto total=number(rest);
            if(total.empty() || !take(rest," (total ")) return {};
            auto mods=number(rest);
            if(!mods.empty() && rest==")") return page+"/"+total+" 페이지 (총 "+mods+"개)";
            return {};
        }
        if(take(rest,"there are ")) {
            auto n=number(rest);
            if(!n.empty() && rest==" updates available!") return "업데이트 "+n+"개가 있어요!";
            return {};
        }
        if(take(rest,"click to confirm ")) {
            auto n=number(rest);
            if(!n.empty() && (rest==" download" || rest==" downloads")) return "다운로드 "+n+"개 승인하기";
            return {};
        }
        auto n=number(rest);
        if(!n.empty() && (rest==" mod installed/updated" || rest==" mods installed/updated"))
            return "모드 "+n+"개 설치 또는 업데이트 완료";
    }
    if(scope==GlobedUI) {
        // Room info uses a single label with three fields, not three labels.
        if(take(rest,"room id: ")) {
            auto room=number(rest);
            if(!room.empty() && take(rest," owner id: ")) {
                auto owner=number(rest);
                if(owner.empty() || !take(rest," original owner id: ")) return {};
                auto original=number(rest);
                if(original.empty() || !rest.empty()) return {};
                return "방 ID: "+room+"\n방장 ID: "+owner+"\n최초 방장 ID: "+original;
            }
        }
        rest=key;
        if(take(rest,"safe mode is enabled due to the following setting")) {
            if(!take(rest,": ") && !take(rest,"s: ")) return {};
            std::string names;
            for(auto [en,kr]:{std::pair<View,View>{"2-player mode","2인 모드"},
                              {"collision","플레이어 충돌"},{"switcheroo","교대 모드"}}) {
                auto next=rest;
                if(!names.empty() && !take(next,", ")) break;
                if(!take(next,en)) continue;
                if(!names.empty()) names+=", ";
                names+=kr;
                rest=next;
            }
            if(names.empty() || rest!=". you won't be able to make progress on levels while these settings are enabled.") return {};
            return names+" 설정으로 안전 모드가 켜졌습니다.\n이 설정이 켜진 동안에는 레벨 진행도가 기록되지 않습니다.";
        }
        // Globed expands the :x: shortcode before creating its rich label.
        if(key.starts_with("when disabled (gray with ❌ icon), ")) {
            auto canonical=std::string(key);
            canonical.replace(key.find("❌"),View("❌").size(),":x:");
            auto const& dict=dictionaries()[GlobedUI];
            if(auto it=dict.find(canonical);it!=dict.end()) return std::string(it->second);
        }
        for(auto [prefix,suffix,left,right]:{
            std::array<View,4>{"public rooms ("," rooms)","공개 방 (","개)"},
            {"players (",")","플레이어 (","명)"},{"room id: ","","방 ID: ",""},
            {"owner id: ","","방장 ID: ",""},{"original owner id: ","","최초 방장 ID: ",""},
            {"team ","","팀 ",""},{""," players","","명"},{""," player","","명"},{""," online","","명 접속 중"}}) {
            rest=key;
            if(!take(rest,prefix)) continue;
            auto n=number(rest);
            if(!n.empty() && rest==suffix) return std::string(left)+n+std::string(right);
        }
    }
    return {};
}
inline std::string lookup(Scope scope,View key) {
    // Existing Geode strings cover Universal, Gameplay, Editor and load errors.
    if(scope==FilterTags && !dictionaries()[FilterTags].contains(key)) scope=GeodeUI;
    if(scope==None || scope==Both) return {};
    auto const& map=dictionaries()[scope];
    if(auto it=map.find(key);it!=map.end()) return std::string(it->second);
    return dynamic(scope,key);
}
// Mega Hack already provides most labels in Korean. Those labels still
// need the user's Korean Text API font when rendered through Cocos.
inline bool hasHangul(View raw) {
    for(size_t i=0;i+2<raw.size();++i) {
        auto a=static_cast<unsigned char>(raw[i]);
        if(a<0xea || a>0xed) continue;
        auto b=static_cast<unsigned char>(raw[i+1]),c=static_cast<unsigned char>(raw[i+2]);
        if((b&0xc0)!=0x80 || (c&0xc0)!=0x80) continue;
        auto cp=((a&15)<<12) | ((b&63)<<6) | (c&63);
        if(cp>=0xac00 && cp<=0xd7a3) return true;
    }
    return false;
}
inline std::string translate(Scope scope,View raw) {
    if(scope==RadarUI) return radar::translate(raw);
    if(raw.empty() || raw.size()>(scope==GlobedUI ? 2048u : 1200u)) return {};
    auto key=settingsKey(raw);
    auto text=lookup(scope,key);
    if(scope==MegaUI && text.empty() && hasHangul(raw)) return std::string(raw);
    if(scope==QolUI && text.empty() && qol::candidate(key)) return qol::formatted(raw,dictionaries()[QolUI]);
    return text;
}
inline bool connectionLabel(View id) {
    return id=="conn-state-label" || id=="dankmeme.globed2/conn-state-label";
}

// Globed writes the English state on every update, even when it hasn't
// changed. Keep an owning copy since Label::setText invalidates the view.
struct ConnectionText {
    std::string source, translated;
    bool refresh(View raw) {
        if(raw==translated || raw==source) return false;
        source=raw;
        translated=translate(GlobedUI,source);
        return true;
    }
};

// Only the loader's own title label can carry a mod name. Preserve its
// exact casing, punctuation and spacing, including mixed-language titles.
inline std::string title(View raw) {
    if(raw.size()>192 || raw.find_first_of("<>\r\n")!=raw.npos) return {};
    for(auto [prefix,suffix]:{std::array<View,2>{"Settings for "," 설정"},
        {"Uninstall "," 제거"},{"Developers for "," 개발자"}}) {
        if(raw.starts_with(prefix) && raw.size()>prefix.size())
            return std::string(raw.substr(prefix.size()))+std::string(suffix);
    }
    return {};
}
inline bool blocked(View kind,View id) {
    if(kind=="tabcore::Input" || kind=="tabcore::FilePicker" || kind=="NXEditLabel" ||
       kind=="NXTextBox" || kind=="NXShortcutBox" || kind=="NXDirectoryList") return true;
    if(kind.find("TextInput")!=kind.npos || kind.find("TextField")!=kind.npos ||
       kind.ends_with("NameLabel") || kind.ends_with("PlayerListCell") ||
       kind.ends_with("RoomListingCell") || kind.ends_with("LevelCell") ||
       kind.ends_with("ChatCell") || kind.ends_with("ChatMessage") ||
       kind.ends_with("NotificationPanel") || kind.ends_with("LogCell") ||
       kind.ends_with("VoiceOverlayCell") || kind.ends_with("ModDeveloperItem")) return true;
    return id=="mod-name-label" || id=="mod-developer-label" || id=="developers-button" ||
           id=="title-container" || id=="description-container" || id=="changelog-container" ||
           id=="version-label" || id=="recommended-name-label" || id=="room-name" ||
           id=="creator-name" || id=="username" || id=="room-name-label" || id=="player-name" ||
           id=="level-name" || id=="level-name-label" || id=="song-name" ||
           id=="chat-message" || id=="server-name" || id=="server-name-label";
}
inline Scope root(View kind,View id,bool includeQol=true) {
    if(kind.starts_with("tabcore::") || kind=="NXLayer" || kind=="NXTab" ||
       id.starts_with("absolllute.megahack/")) return MegaUI;
    // PopupManager::alert uses this BasePopup subclass for info buttons.
    if(kind=="globed::CustomFLAlert") return GlobedUI;
    if(kind.starts_with("globed::") && (kind.ends_with("Popup") || kind.ends_with("Layer") ||
       kind.ends_with("SettingCell")) && !kind.ends_with("PlayLayer") &&
       !kind.ends_with("HookedMenuLayer") && !kind.ends_with("ChatLayer")) return GlobedUI;
    if(id=="ModsLayer" || id=="ModsStatusNode" || id=="ModList" || id=="ModItem" ||
       id=="geode.loader/go-to-page" || kind=="ModsLayer" || kind=="ModPopup" ||
       kind=="ModSettingsPopup" || kind=="KeybindsPopup" || kind=="KeybindEditPopup" ||
       kind=="KeybindListPopup" || kind=="ConfirmUninstallPopup" || kind=="DevListPopup" ||
       kind=="SortPopup" || kind=="FiltersPopup") return GeodeUI;
    if(includeQol && qol::panel(kind,id)) return QolUI;
    return None;
}
}
