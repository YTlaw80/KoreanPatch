#pragma once
#include <algorithm>
#include <iterator>
#include <string>
#include <string_view>

namespace ko {
// Only titles used by official achievements, including the spin-offs shown
// in the base game. Copy the original spelling directly into the caption.
inline constexpr std::string_view officialTitles[] = {
    "Stereo Madness", "Back On Track", "Polargeist", "Dry Out", "Base After Base",
    "Cant Let Go", "Jumper", "Time Machine", "Cycles", "xStep", "Clutterfunk",
    "Theory of Everything", "Electroman Adventures", "Clubstep", "Electrodynamix",
    "Hexagon Force", "Blast Processing", "Theory of Everything 2", "Geometrical Dominator",
    "Deadlocked", "Fingerdash", "Dash", "The Seven Seas", "Viking Arena", "Airborne Robots",
    "Press Start", "Nock Em", "Power Trip", "Payload", "Beast Mode", "Machina", "Years",
    "Frontlines", "Space Pirates", "Striker", "Embers", "Round 1", "Monster Dance Off"
};

inline bool isOfficialTitle(std::string_view title) {
    return std::find(std::begin(officialTitles), std::end(officialTitles), title)
        != std::end(officialTitles);
}

// TextArea can split an English sentence between adjacent bitmap labels.
inline std::string conditionText(std::string_view raw) {
    std::string text;
    bool space=false;
    for(char c:raw) {
        if(c==' ' || c=='\t' || c=='\r' || c=='\n') {
            space=!text.empty();
        } else {
            if(space) text+=' ';
            text+=c;
            space=false;
        }
    }
    return text;
}

inline std::string officialCondition(std::string_view raw, bool multiline=false) {
    if(raw.empty() || raw.size()>160) return {};
    auto text=conditionText(raw);
    std::string_view s=text;
    auto take=[&](std::string_view prefix) {
        if(!s.starts_with(prefix)) return false;
        s.remove_prefix(prefix.size());
        return true;
    };
    bool coins=false, done=false;
    if(take("Completed ")) done=true;
    else if(take("Collected all 3 Secret Coins on ")) coins=done=true;
    else if(take("Collect all 3 Secret Coins on ")) coins=true;
    else if(!take("Complete ")) return {};

    std::string name;
    std::string mode;
    bool steam=false;
    if(take("Tower level ")) {
        if(s.size()!=1 || s[0]<'1' || s[0]>'4') return {};
        name="Tower "+std::string(s)+"단계";
    } else {
        if(!take("'")) return {};
        auto end=s.rfind('\'');
        if(end==s.npos || !isOfficialTitle(s.substr(0,end))) return {};
        name=std::string(s.substr(0,end));
        s.remove_prefix(end+1);
        if(!coins) {
            bool normal=take(" in Normal mode");
            if(normal) mode="일반 모드로 ";
            else if(take(" in Practice mode")) mode="연습 모드로 ";
            else return {};
            if(name=="Clubstep" && normal)
                steam=take(" (Steam Exclusive Bonus)");
        }
        if(!s.empty()) return {};
    }
    std::string result=name+(multiline?"\n":" ");
    if(coins) result+=done?"비밀 코인 3개 모두 수집 완료":"비밀 코인 3개 모두 모으기";
    else result+=mode+(done?"클리어":"클리어하기");
    if(steam) result+=" (Steam 전용 보너스)";
    return result;
}

inline std::string officialUnlock(std::string_view raw, bool multiline=false) {
    if(raw.size()>160) return {};
    auto text=conditionText(raw);
    std::string_view s=text;
    constexpr std::string_view prefix="Collect ";
    constexpr std::string_view plain=" more Secret Coins to unlock this level!";
    constexpr std::string_view tagged=" more <cy>Secret Coins</c> to unlock this <cl>level</c>!";
    if(!s.starts_with(prefix)) return {};
    s.remove_prefix(prefix.size());
    if(s.ends_with(plain)) s.remove_suffix(plain.size());
    else if(s.ends_with(tagged)) s.remove_suffix(tagged.size());
    else return {};
    if(s.empty() || s.size()>3 || s.front()=='0' || s.find_first_not_of("0123456789")!=s.npos) return {};
    return "비밀 코인 "+std::string(s)+"개를 더 모으면"+(multiline?"\n":" ")+"이 레벨이 열립니다!";
}
}
