#pragma once
#include "level-data.hpp"
#include "versus-strings.hpp"
#include <iterator>
#include "versus-values.hpp"

namespace ko::versus {
using View=std::string_view;

// v1.1.1 opens VersusEntry before the separate public-room LobbyLayer.
constexpr bool entry(View kind) {
    return kind.starts_with("versus::") && kind.ends_with("::VersusEntry");
}
constexpr bool cosmetic(View kind) {
    return kind.starts_with("versus::") && kind.ends_with("::CosmeticLabel");
}

// v1.1.1 uses both Geode IDs and private layers/popups in namespace versus.
// Match a qualified class name, never a generic "LobbyLayer" or "SettingsPopup".
constexpr bool root(View kind,View id) {
    if(id=="tipp7.versus/season2-ranked-root" || id=="tipp7.versus/season2-result" ||
       id=="tipp7.versus/season2-ban-board" || id=="tipp7.versus/season2-lounge" ||
       id=="tipp7.versus/season2-match-intro" || id=="tipp7.versus/versus-launch-wait" ||
       id=="tipp7.versus/result-confirmation" || id=="tipp7.versus/title-unlocked-toast") return true;
    if(id=="tipp7.versus/versus-lobby" || id=="tipp7.versus/versus-room" ||
       id=="tipp7.versus/versus-group-room" || id=="tipp7.versus/ranked-scene" ||
       id=="tipp7.versus/ranked-season2-scene" || id=="tipp7.versus/versus-live-matches" ||
       id=="tipp7.versus/versus-sound-settings" || id=="tipp7.versus/versus-battle-display" ||
       id=="tipp7.versus/battle-result" || id=="tipp7.versus/group-result") return true;
    if(id.starts_with("tipp7.versus/")) {
        auto local=id.substr(View("tipp7.versus/").size());
        for(auto key:{"group-cards","group-result-timer","group-result-countdown","versus-group-spectate",
            "versus-group-spectate-menu","versus-spectator-pause","spectator-live-warning-holder",
            "versus-reroll-menu","group-freeplay-spectate","room-rules","rules-panel","map-pool-list",
            "battle-hud","group-spectate-hud","versus-replay-hud","versus-pause-hold",
            "versus-pause-clock","versus-reroll-hint","versus-group-spectate-hint","duel-requests-popup",
            "versus-argon-notice","versus-argon-info","versus-download-fail","versus-dodge-info",
            "versus-ranked-lives","versus-maintenance-popup","versus-season2-map-bans","emote-picker",
            "versus-my-dodge-log","versus-map-ratings","versus-titles","versus-finisher","versus-aura"})
            if(local==key) return true;
    }
    if(!kind.starts_with("versus::")) return false;
    auto name=kind.substr(kind.rfind("::")+2);
    return entry(kind) || name=="Season2Layer" || name=="Season2Intro" ||
           name=="Season2Return" || name=="Season2BanBoard" || name=="Season2ResultView" ||
           (kind.starts_with("versus::s2result::") && name=="ResultLayer") || name.ends_with("Popup") || name=="LobbyLayer" || name=="SceneLayer" ||
           name=="RoomLayer" || name=="GroupRoomLayer" || name=="RankedLayer" ||
           name=="RankedGuide" || name=="RankedClash" || name=="BattleHUD" ||
           name=="GroupHUD" || name=="QueueMinesweeper" || name=="RankedSearchBoard";
}

// Only walk through stock containers to locate nested VERSUS HUDs and dialogs.
constexpr bool container(View kind,View id) {
    if(id.find('/')!=View::npos || id.find("chat")!=View::npos) return false;
    return kind=="CCLayer" || kind=="cocos2d::CCLayer" || kind=="CCNode" ||
           kind=="cocos2d::CCNode" || kind=="UILayer" || kind=="PlayLayer" ||
           kind=="PauseLayer" || kind=="CreatorLayer" || kind=="MenuLayer";
}
constexpr bool skip(View kind,View id,bool allowCustom=false) {
    if(kind.ends_with("::CosmeticLabel") && !(allowCustom && cosmetic(kind))) return true;
    if(id=="tipp7.versus/versus-nickname" || id=="tipp7.versus/quick-chat-message") return true;
    if(id.find('/')!=View::npos && !id.starts_with("tipp7.versus/") &&
       id!="geode.loader/main-layer" && id!="geode.loader/button-menu" &&
       id!="geode.loader/title" && id!="geode.loader/content-layer") return true;
    for(auto part:{"-input","text-input","plaza-chat","chat-message","chat-log","chat-history","nickname-font-list",
        "user-name","username","player-name","creator-name","room-name","map-title","map-name",
        "host-name","guest-name","challenger-name","opponent-name","room-title","room-password",
        "chat-bubble","chat-line","message-text","user-content","song-artist","song-title",
        "level-name","song-name","group-row-title","-message-body","-broadcast-banner",
        "broadcast-body","staff-message-body","patch-notes-korean"})
        if(id.find(part)!=View::npos) return true;
    for(auto suffix:{"::CoreTextLabel","::PlazaCrowd","::MovingBackground",
                     "::RankedBackground","::StaffMessagesPopup","::StaffMessagePopup",
                     "::BroadcastInboxPopup","::BroadcastSendPopup"})
        if(kind.ends_with(suffix)) return true;
    return kind=="PlayLayer" || kind=="LevelCell" || kind=="LevelInfoLayer" ||
        kind=="LevelSearchLayer" || kind=="CustomSongWidget" || kind=="CCTextInputNode" ||
        kind=="TextInput" || kind=="geode::TextInput";
}

// One or two unsigned numbers only. Never interpolate arbitrary user text.
struct Pattern { View before,after,krBefore,krAfter; };
inline constexpr Pattern numbers[]={
    {""," online","접속 ","명"},{""," room","방 ","개"},{""," rooms","방 ","개"},
    {""," lives","목숨 ","개"},{""," attempts","시도 ","회"},{""," stars","별 ","개"},
    {""," live","실시간 ","건"},{"first to ","%","목표 ","%"},
    {"map ","%","맵 ","%"},{"download ","%","다운로드 ","%"},
    {"downloading map for play... ","%","맵 다운로드 중... ","%"},
    {"starting in ","","시작까지 ","초"},{"start in ","","시작까지 ","초"},
    {"battle starts in ","","대전 시작까지 ","초"},{"attempt ","","시도 ","회"},
    {"win ","","승리 ","회"},{"expires in ","s","만료까지 ","초"},
    {"top ","%","상위 ","%"},{"blocked (",")","차단 (",")"},
    {"fonts (",")","글꼴 (",")"},{"reports (",")","신고 (",")"},
    {"all "," titles unlocked","칭호 ","개 모두 해금"},
    {"ready "," / ","준비 "," / "},{"placement "," / ","배치전 "," / "},
    {"reroll ","/","다시 뽑기 ","/"},{"dodge recorded: ","/","이탈 기록 ","/"}
};
inline std::string single(View key) {
    auto it=std::lower_bound(std::begin(phrases),std::end(phrases),key,
        [](Phrase const& item,View k){return item.key<k;});
    if(it!=std::end(phrases) && it->key==key) return std::string(it->text);
    // The season card may use a single label for the tier and rating.
    auto rating=key.rfind(" r");
    if(rating!=View::npos && level::digits(key.substr(rating+2))) {
        auto tier=level::lookup(level::difficulties,key.substr(0,rating));
        if(!tier.empty()) return std::string(tier)+"\nR"+std::string(key.substr(rating+2));
    }
    if(auto text=level::lookup(level::lengths,key); !text.empty()) return std::string(text);
    if(auto text=level::lookup(level::difficulties,key); !text.empty()) return std::string(text);
    if(key.find_first_of("0123456789")==View::npos) return {};
    // Small numeric counters without words are common in room lists.
    if(key.find_first_of("abcdefghijklmnopqrstuvwxyz")==View::npos && !key.starts_with("#---- / ")) return {};
    for(auto p:numbers) {
        if(!key.starts_with(p.before)) continue;
        auto rest=key.substr(p.before.size());
        auto n=rest.find_first_not_of("0123456789");
        auto first=rest.substr(0,n);
        if(first.empty() || first.size()>10) continue;
        rest.remove_prefix(first.size());
        auto pair=p.after=="/" || p.after==" / ";
        if(!rest.starts_with(p.after)) continue;
        rest.remove_prefix(p.after.size());
        if(pair ? (!level::digits(rest) || rest.size()>10) : !rest.empty()) continue;
        return std::string(p.krBefore)+std::string(first)+std::string(p.krAfter)+std::string(rest);
    }
    return formatted(key);
}

// Rules on room cards use the same short labels in several combinations.
// Require every component to match so an unknown room name is never rewritten.
inline std::string translate(View key) {
    if(auto result=single(key); !result.empty()) return result;
    constexpr View prefix="unlock condition: ", progress=" progress: ", end=" past matches already count.";
    if(key.starts_with(prefix) && key.ends_with(end)) {
        key.remove_prefix(prefix.size());
        key.remove_suffix(end.size());
        auto cut=key.rfind(progress);
        if(cut==View::npos) return {};
        auto goal=single(key.substr(0,cut));
        auto count=formatted(key.substr(cut+1));
        if(!goal.empty() && !count.empty())
            return "해금 조건 · "+goal+"\n"+count+"\n이전 대전도 포함됩니다.";
        return {};
    }
    for(View sep:{" | "," / "}) {
        if(key.find(sep)==View::npos) continue;
        auto rest=key;
        std::string result;
        while(!rest.empty()) {
            auto split=rest.find(sep);
            auto piece=rest.substr(0,split);
            auto text=single(piece);
            if(text.empty() && piece.ends_with('x') && level::digits(piece.substr(0,piece.size()-1)))
                text=std::string(piece.substr(0,piece.size()-1))+"배";
            if(text.empty()) break;
            if(!result.empty()) result+=sep;
            result+=text;
            if(split==View::npos) return result;
            rest.remove_prefix(split+sep.size());
        }
    }
    return {};
}
}
