#pragma once
#include "level-data.hpp"

namespace ko::editorPause {
using level::View;
inline constexpr level::Entry controls[]={
    {"resume","계속하기"}, {"save and play","저장 후 플레이"}, {"save and exit","저장 후 나가기"},
    {"save","저장"}, {"exit","나가기"}, {"settings","설정"}, {"export","내보내기"},
    {"editor sfx","편집기 효과음"}, {"auto-save","자동 저장"}, {"auto save","자동 저장"},
    {"get audio","오디오 받기"}, {"help","도움말"}, {"controls","조작법"},
    {"tinker","팅커"}, {"music","음악"}, {"sfx","효과음"}, {"time","시간"},
    {"death stats","사망 통계"}, {"usage stats","사용 통계"}, {"current song:","현재 곡"},
    {"click for song info!","눌러서 곡 정보 보기!"}
};

// The current track may itself be named "Save", "Music", etc.
inline std::string song(View key) {
    if(key=="no songs loaded!") return "불러온 곡이 없어요!";
    if(key=="loading songs...") return "곡 불러오는 중...";
    if(key=="no songs left!") return "남은 곡이 없어요!";
    return {};
}

inline std::string translate(View key,View raw) {
    if(auto text=level::lookup(controls,key); !text.empty()) return std::string(text);
    if(auto text=song(key); !text.empty()) return text;
    // BetterEdit and Tinker append a low-detail count to GD's own counter.
    constexpr View delimiter=" | ldm: ";
    auto pos=key.find(delimiter);
    if(key.starts_with("objects: ") && pos!=key.npos) {
        auto count=level::objects(key.substr(9,pos-9));
        auto ldm=key.substr(pos+delimiter.size());
        auto split=ldm.find(" (");
        if(count.empty() || split==ldm.npos || !level::digits(ldm.substr(0,split)) ||
           !ldm.ends_with("%)")) return {};
        auto percent=ldm.substr(split+2,ldm.size()-split-4);
        auto point=percent.find('.');
        if(!level::digits(percent.substr(0,point)) ||
           (point!=percent.npos && !level::digits(percent.substr(point+1)))) return {};
        return "오브젝트: "+count+" | 저사양: "+std::string(ldm);
    }
    if(key.starts_with("objects:") || key.starts_with("length:"))
        return level::translate(key,raw);
    return {};
}
}
