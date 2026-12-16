#pragma once
#include "translations.hpp"

namespace ko::versus::room {
// Geode's createQuickPopup constructs a subclass of FLAlertLayer.
// Use the same runtime kinds when marking the alert and entering its labels.
constexpr bool alertKind(View kind) {
    return kind=="FLAlertLayer" || kind=="QuickPopup" || kind=="geode::QuickPopup";
}
constexpr bool exitTitle(View title) {
    return title=="leave room" || title=="leave room?" || title=="leave this room?" ||
           title=="room closed";
}

// These are button options only. Sent messages and chat history are excluded.
inline constexpr level::Entry replies[]={
    {"hello!","안녕!"},{"bye!","잘 가!"},{"good luck","행운을 빌어"},{"good luck!","행운을 빌어!"},
    {"have fun!","재밌게 해!"},{"glhf!","즐겜해!"},{"well played","잘했어"},
    {"one more?","한 판 더?"},{"let's go!","가자!"},{"i have to go","이제 가야 해"},
    {"what?!","뭐?!"},{"yes!","좋아!"},{"gg","수고했어"},{"gg!","수고했어!"}
};

inline std::string placeholder(View raw) {
    auto key=settingsKey(raw);
    for(auto prompt:{"search room name","room name","room password","password","enter password",
        "enter pin","search map ..","search map","enter a level id","level id","search by song name or song id",
        "enter a gd name","search player","search name, uid or gd account id"})
        if(key==prompt) return single(key);
    return {};
}

// A group row uses one label for the original level name and the rules.
// Split only before a known rule and require the entire remaining list to match.
inline std::string mapRules(View raw) {
    for(auto cut=raw.find(" / ");cut!=View::npos;cut=raw.find(" / ",cut+3)) {
        if(!cut || cut>128) continue;
        auto tail=settingsKey(raw.substr(cut+3));
        View first=View(tail).substr(0,tail.find(" / "));
        if(!first.starts_with("time ") && !first.ends_with(" lives") && !first.ends_with(" attempts") &&
           !first.starts_with("first to ") && first!="practice" && first!="no attempt limit" &&
           !first.starts_with("target ")) continue;
        auto rest=View(tail).substr(first.size());
        bool valid=true;
        while(!rest.empty()) {
            rest.remove_prefix(3);
            auto option=rest.substr(0,rest.find(" / "));
            if(option!="practice" && option!="hacks ok" && option!="2-player" &&
               !option.starts_with("speed ") && !option.starts_with("first to ")) {
                valid=false;
                break;
            }
            rest.remove_prefix(option.size());
        }
        if(!valid) continue;
        auto rules=versus::translate(tail);
        if(rules.empty()) continue;
        auto head=level::trim(raw.substr(0,cut));
        // Classic cards start with a mode rather than a map.
        auto mode=settingsKey(head);
        if(mode.ends_with(" attempts") || mode.ends_with(" lives") || mode.starts_with("time ") ||
           mode.starts_with("first to ") || mode.starts_with("target ")) {
            auto classic=versus::translate(mode);
            if(!classic.empty()) return classic+" / "+rules;
        }
        if(mode=="time (beta)" || mode=="attempts" || mode=="lives" || mode=="group" ||
           mode=="map pool" || mode=="random map" || mode=="waiting for map" || mode=="choosing map...")
            return single(mode)+" / "+rules;
        return std::string(head)+" / "+rules;
    }
    return {};
}

// Match fixed system sentences only. Preserve case and spelling of names.
inline std::string message(View raw,View key) {
    if(key.empty() || key.find(' ')==View::npos) return {};
    if(key=="1 vs 1") return "1 대 1";
    if(raw.find_first_of("\r\n")!=View::npos) return {};
    std::string plain;
    if(raw.find('<')!=View::npos) {
        for(size_t i=0;i<raw.size();) {
            auto tag=raw.substr(i,4);
            if(tag=="</c>" || (tag.size()==4 && tag.starts_with("<c") && tag[2]>='a' &&
                              tag[2]<='z' && tag.back()=='>')) i+=4;
            else plain+=raw[i++];
        }
        raw=plain;
    }
    raw=level::trim(raw);
    if(raw.find(" / ")!=View::npos) {
        if(auto text=mapRules(raw); !text.empty()) return text;
    }
    if(key.starts_with("waiting for ") && key.ends_with("s)") && raw.size()>15) {
        auto cut=raw.rfind(" (");
        if(cut!=View::npos && cut>12 && cut+4<raw.size()) {
            auto time=raw.substr(cut+2,raw.size()-cut-4);
            auto who=level::trim(raw.substr(12,cut-12));
            if(level::digits(time) && !who.empty()) return std::string(who)+" 대기 중 ("+std::string(time)+"초)";
        }
    }
    if(auto cut=raw.find(" is done - watching ");cut!=View::npos && cut>0 && raw.ends_with(" now.")) {
        auto rest=raw.substr(cut+20);
        if(rest.size()>5) return std::string(raw.substr(0,cut))+" 님 플레이 종료 · "+
            std::string(rest.substr(0,rest.size()-5))+" 님 관전 중";
    }
    if(auto cut=raw.rfind(" - ");cut!=View::npos && cut>0) {
        auto part=settingsKey(raw.substr(cut+3));
        if(part.starts_with("alive ") || part.ends_with(" disliked")) {
            auto text=formatted(part);
            if(!text.empty()) return std::string(level::trim(raw.substr(0,cut)))+" · "+text;
        }
    }
    struct Sentence { View begin,end,front,back; };
    static constexpr Sentence sentences[]={
        {"make "," the host?",""," 님에게 방장을 넘길까요?"},
        {""," is now the host.",""," 님이 방장이 됐습니다."},
        {""," left the room.",""," 님이 방에서 나갔습니다."},
        {""," joined the room.",""," 님이 입장했습니다."},
        {""," is done - back to free play.",""," 님의 플레이 종료 · 자유 플레이로 복귀합니다."},
        {"waiting for ","'s attempt...",""," 님의 시도 대기 중..."},
        {"waiting for ","'s next attempt...",""," 님의 다음 시도 대기 중..."},
        {"","'s connection is slow - the live view keeps buffering.",""," 님의 연결이 느려 관전 화면이 끊깁니다."},
        {"","'s connection is slow or unstable - waiting for their live data.",""," 님의 연결이 불안정해 실시간 데이터를 기다리고 있습니다."},
        {"","'s live data is not arriving - their connection may be slow, or their game out of date.",""," 님의 실시간 데이터가 없습니다. 연결이 느리거나 게임이 구버전일 수 있습니다."},
        {"some of ","'s live data was lost (unstable connection) - going on with the next attempt.",""," 님의 연결이 불안정해 다음 시도로 넘어갑니다."},
        {"battle over - "," wins","대전 종료 · "," 승리"},
        {"the battle has ended - "," wins. play freely - nothing here counts.","대전 종료 · "," 승리. 이제 자유롭게 플레이하세요. 기록에는 반영되지 않습니다."},
        {"your opponent "," broke the rules, so the match was canceled.","상대 "," 님이 규칙을 위반해 대전이 취소됐습니다."},
        {"added to the map pool: ","","맵 목록에 추가 · ",""},
        {"lobby music: ","","대기실 음악 · ",""},
        {"added by ","","추가한 사람 · ",""},
    };
    for(auto [begin,end,front,back]:sentences) {
        if(!key.starts_with(begin) || !key.ends_with(end) || raw.size()<=begin.size()+end.size()) continue;
        if(normalize(raw.substr(0,begin.size()))!=level::trim(begin) ||
           normalize(raw.substr(raw.size()-end.size()))!=level::trim(end)) continue;
        auto field=level::trim(raw.substr(begin.size(),raw.size()-begin.size()-end.size()));
        if(field.empty() || field.size()>128 || field.find_first_of("<>|")!=View::npos) continue;
        return std::string(front)+std::string(field)+std::string(back);
    }
    if(key.starts_with("map: ")) {
        auto cut=raw.rfind(" (#");
        if(cut!=View::npos && cut>5 && raw.ends_with(')') && level::digits(raw.substr(cut+3,raw.size()-cut-4)))
            return "맵 · "+std::string(raw.substr(5));
    }
    return {};
}
}
