#pragma once
#include <string>
#include <string_view>

namespace ko {
// Only fixed markup and validated decimal counts may enter a rich label.
inline std::string listRewards(std::string_view key) {
    if(key=="rewards") return "보상";
    if(key=="go") return "이동";
    if(key=="claim") return "받기";
    if(key=="close") return "닫기";
    constexpr std::string_view prefix="you can claim rewards from ";
    if(!key.starts_with(prefix)) return {};
    key.remove_prefix(prefix.size());
    auto space=key.find(' ');
    if(space==key.npos || !space || space>10) return {};
    auto count=key.substr(0,space);
    auto suffix=key.substr(space);
    if(count.find_first_not_of("0123456789")!=count.npos ||
       (suffix!=" new lists!" && suffix!=" new list!")) return {};
    return "새 리스트 <cg>"+std::string(count)+"</c>개에서\n보상을 받을 수 있어요!";
}

inline std::string pathPage(std::string_view key) {
    static constexpr struct { std::string_view en,kr; } entries[]={
        {"active","활성화"}, {"inactive","비활성"}, {"activate","활성화"},
        {"deactivate","비활성화"}, {"unlock","잠금 해제"}, {"locked","잠김"},
        {"unlocked","잠금 해제됨"}, {"completed","완료"}, {"complete","완료"},
        {"reward!","보상!"}, {"rewards","보상"}, {"claim","받기"},
        {"paths of power","힘의 길"}, {"ok","확인"}, {"close","닫기"}, {"cancel","취소"},
        {"you cannot afford that path.","이 길을 해제할 재화가 부족해요."}
    };
    for(auto const& item:entries) if(key==item.en) return std::string(item.kr);
    constexpr std::string_view first="when you activate a path, stars and moons you collect will level up your path.";
    constexpr std::string_view second="you can unlock multiple paths, but only one can be active at a time.";
    constexpr std::string_view stars="길을 활성화하고 <cy>별</c>과 <cl>달</c>을 모으면\n<co>길의 레벨</c>이 올라가요.";
    constexpr std::string_view limit="길은 여러 개 열 수 있지만\n한 번에 <cr>하나만</c> 활성화할 수 있어요.";
    if(key==first) return std::string(stars);
    if(key==second) return std::string(limit);
    if(key.starts_with(first) && key.substr(first.size()).starts_with(" ") &&
       key.substr(first.size()+1)==second) return std::string(stars)+"\n"+std::string(limit);
    return {};
}

inline std::string timedTitle(std::string_view key) {
    if(key=="bonus:") return "보너스:";
    static constexpr struct {std::string_view prefix,kr;} timers[]={
        {"new daily level in: ","다음 데일리 레벨까지 "},
        {"new weekly demon in: ","다음 위클리 데몬까지 "}
    };
    for(auto const& t:timers) if(key.starts_with(t.prefix)) {
        auto time=key.substr(t.prefix.size());
        if(time.empty() || time.size()>30 || time.find_first_of("0123456789")==time.npos ||
           time.find_first_not_of("0123456789dhminsec :")!=time.npos) return {};
        std::string result(t.kr);
        while(!time.empty()) {
            if(time.starts_with("min")) {result+="분";time.remove_prefix(3);}
            else if(time.starts_with("sec")) {result+="초";time.remove_prefix(3);}
            else {
                char c=time.front();
                time.remove_prefix(1);
                if(c=='h') result+="시간";
                else if(c=='d') result+="일";
                else if(c=='s') result+="초";
                else if(c=='m') result+="분";
                else result+=c;
            }
        }
        return result;
    }
    static constexpr struct {std::string_view prefix,kr;} ids[]={
        {"daily #","데일리 #"}, {"weekly #","위클리 #"}, {"current: #","현재 #"}
    };
    for(auto const& entry:ids) if(key.starts_with(entry.prefix)) {
        auto num=key.substr(entry.prefix.size());
        auto split=num.find(" #");
        auto digits=[](std::string_view n) {return !n.empty() && n.find_first_not_of("0123456789")==n.npos;};
        if(!digits(num.substr(0,split))) return {};
        if(split==num.npos) return std::string(entry.kr)+std::string(num);
        if(digits(num.substr(split+2)))
            return std::string(entry.kr)+std::string(num.substr(0,split))+"\n"+std::string(num.substr(split+1));
    }
    if(key=="daily") return "데일리";
    if(key=="weekly") return "위클리";
    if(key=="daily level" || key=="daily levels") return "데일리 레벨";
    if(key=="weekly level" || key=="weekly levels") return "위클리 레벨";
    if(key=="weekly demon" || key=="weekly demons") return "위클리 데몬";
    return {};
}

// Only used for gauntlet headings. Short names such as "Time" must
// never match level names, profile names, or game stats.
inline constexpr struct {std::string_view en,kr;} gauntletNames[] = {
    {"fire","파이어"}, {"ice","아이스"}, {"poison","포이즌"}, {"shadow","섀도우"},
    {"lava","라바"}, {"bonus","보너스"}, {"chaos","카오스"}, {"demon","데몬"},
    {"time","타임"}, {"crystal","크리스털"}, {"magic","매직"}, {"spike","스파이크"},
    {"monster","몬스터"}, {"doom","둠"}, {"death","데스"}, {"forest","포레스트"},
    {"rune","룬"}, {"force","포스"}, {"spooky","스푸키"}, {"dragon","드래곤"},
    {"water","워터"}, {"haunted","헌티드"}, {"acid","애시드"}, {"witch","위치"},
    {"power","파워"}, {"potion","포션"}, {"snake","스네이크"}, {"toxic","톡식"},
    {"halloween","핼러윈"}, {"treasure","트레저"}, {"ghost","고스트"}, {"spider","스파이더"},
    {"gem","젬"}, {"inferno","인페르노"}, {"portal","포털"}, {"strange","스트레인지"},
    {"fantasy","판타지"}, {"christmas","크리스마스"}, {"surprise","서프라이즈"}, {"mystery","미스터리"},
    {"cursed","커스드"}, {"cyborg","사이보그"}, {"castle","캐슬"}, {"grave","그레이브"},
    {"temple","템플"}, {"world","월드"}, {"galaxy","갤럭시"}, {"universe","유니버스"},
    {"discord","디스코드"}, {"split","스플릿"}, {"ncs","엔씨에스"}, {"ncs2","엔씨에스 2"},
    {"space","스페이스"}, {"cosmos","코스모스"}, {"random","랜덤"}, {"chance","찬스"},
    {"future","퓨처"}, {"utopia","유토피아"}, {"cinema","시네마"}, {"love","러브"},
    {"duality","듀얼리티"}, {"paradox","패러독스"}
};
inline std::string gauntletTitle(std::string_view key) {
    if(key=="reward") return "보상";
    if(key=="gauntlet" || key=="gauntlets") return "건틀릿";
    if(key.starts_with("the ")) key.remove_prefix(4);
    if(key=="lost gauntlets") return "로스트 건틀릿";
    if(key=="better gauntlets") return "베터 건틀릿";
    constexpr std::string_view suffix=" gauntlet";
    bool full=key.ends_with(suffix);
    if(full) key.remove_suffix(suffix.size());
    if(key=="ncs 2") key="ncs2";
    for(auto const& title:gauntletNames)
        if(key==title.en) return std::string(title.kr)+(full?" 건틀릿":"");
    return {};
}
}
