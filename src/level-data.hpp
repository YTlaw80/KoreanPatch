#pragma once
#include <algorithm>
#include <string>
#include <string_view>

namespace ko::level {
using View = std::string_view;
struct Entry { View en, kr; };
template<size_t N>
constexpr View lookup(Entry const (&items)[N], View key) {
    for(auto item:items) if(item.en==key) return item.kr;
    return {};
}
inline constexpr Entry lengths[] = {
    {"tiny","매우 짧음"}, {"short","짧음"}, {"medium","보통"}, {"long","긺"},
    {"xl","매우 긺"}, {"extra long","매우 긺"}, {"plat.","플랫포머"},
    {"plat","플랫포머"}, {"platformer","플랫포머"}
};
inline constexpr Entry difficulties[] = {
    {"auto","오토"}, {"easy","이지"}, {"normal","노말"}, {"hard","하드"},
    {"harder","하더"}, {"insane","인세인"}, {"demon","데몬"},
    {"easy demon","이지 데몬"}, {"medium demon","미디엄 데몬"},
    {"hard demon","하드 데몬"}, {"insane demon","인세인 데몬"},
    {"extreme demon","익스트림 데몬"}, {"n/a","미정"}, {"unrated","미평가"}
};
inline constexpr Entry guides[] = {
    {"please rate the difficulty as fairly as possible. (demon and auto levels are manually verified before accepted)",
     "난이도를 공정하게 평가해 주세요. 데몬과 오토는 직접 검토한 뒤 확정됩니다."},
    {"auto: 1 star or moon easy: 2 stars or moons normal: 3 stars or moons hard: 4 to 5 stars or moons harder: 6 to 7 stars or moons insane: 8 to 9 stars or moons demon: 10 stars or moons (these values are not assigned before a rating is manually given by robtop.)",
     "난이도별 별 또는 달 보상\n오토 1개 / 이지 2개 / 노말 3개\n하드 4~5개 / 하더 6~7개\n인세인 8~9개 / 데몬 10개\nRobTop이 직접 평가한 뒤에 보상이 정해집니다."},
    {"this level contains unverified user coins (bronze). the coins will not count until they become verified (silver).",
     "이 레벨에는 아직 인증되지 않은 유저 코인(동색)이 있습니다. 인증을 받아 은색이 되기 전까지는 수집 기록에 포함되지 않습니다."},
    {"this level has a very high object count and can be unstable on some devices. this may affect performance, load time etc.",
     "오브젝트가 매우 많아 일부 기기에서 불안정할 수 있습니다. 성능이 낮아지거나 불러오는 시간이 길어질 수 있습니다."},
    {"this level has a high object count and can be unstable on some devices. this may affect performance, load time etc.",
     "오브젝트가 많아 일부 기기에서 불안정할 수 있습니다. 성능이 낮아지거나 불러오는 시간이 길어질 수 있습니다."},
    {"a list may have rewards if it is rated by robtop. the difficulty face is manually set by the creator of the list. usernames are gold for registered users and green for unregistered users. a song is blue if it is official and pink if it is custom.",
     "RobTop이 평가한 목록에는 보상이 있을 수 있습니다. 난이도 아이콘은 목록 제작자가 직접 정합니다. 가입한 유저의 이름은 금색, 미가입 유저는 초록색입니다. 공식 곡은 파란색, 사용자 곡은 분홍색입니다."},
    {"these lists have been rated by robtop. the rewards for each one are also decided by him and are variable from list to list. note that rated lists can only be featured and do not reward creator points.",
     "RobTop이 평가한 목록입니다. 보상은 목록마다 다릅니다. 목록은 추천 등급까지만 받을 수 있으며 제작자 포인트는 지급되지 않습니다."},
    {"a level rewards stars if it is rated by robtop. for unrated levels, the difficulty face is set by community votes on each level's page. this is also how demon difficulties are decided. usernames are gold for registered users and green for unregistered users. a song is blue if it is official and pink if it is custom.",
     "RobTop이 평가한 레벨은 별을 줍니다. 미평가 레벨의 난이도와 데몬의 세부 난이도는 유저 투표로 정합니다. 가입한 유저의 이름은 금색, 미가입 유저는 초록색입니다. 공식 곡은 파란색, 사용자 곡은 분홍색입니다."},
    {"new popular levels from the last few days. only creators with a rated level, or a level sent by a rating advisor, can trend.",
     "최근 며칠 동안 인기를 얻은 새 레벨입니다. 평가받은 레벨이나 평가 자문단이 추천한 레벨이 있는 제작자만 올라올 수 있습니다."},
    {"levels on this list have been rated and featured by robtop. the extra visual around the difficulty face indicates how much he likes a specific level. in order of increasing quality: featured, epic, legendary, and mythic.",
     "RobTop이 평가하고 추천한 레벨입니다. 난이도 아이콘 주변의 장식은 추천 등급을 나타냅니다. 추천, 에픽, 전설, 신화 순으로 높아집니다."},
    {"map packs are collections of 3 rated levels of similar difficulty set by robtop. once completed, they reward stars and secret coins.",
     "맵 팩은 RobTop이 고른 비슷한 난이도의 레벨 3개로 구성됩니다. 모두 클리어하면 별과 비밀 코인을 받습니다."},
    {"custom songs: to only show levels using custom songs. select song and custom but leave the textfield blank.",
     "사용자 곡을 쓴 레벨만 찾으려면 음악에서 사용자 곡을 선택하고 입력란을 비워 두세요."},
};
inline constexpr Entry data[] = {
    {"search info","검색 안내"}, {"hyped","인기 급상승"}, {"epic","에픽"},
    {"length","길이"}, {"difficulty","난이도"}, {"rating","평가"}, {"rate difficulty","난이도 평가"},
    {"rating guide","평가 안내"}, {"rate demon","데몬 난이도 평가"}, {"request stars","별 요청"},
    {"request moons","달 요청"}, {"stars","별"}, {"moons","달"}, {"orbs","오브"},
    {"diamonds","다이아몬드"}, {"coins","코인"}, {"user coins","유저 코인"},
    {"secret coins","비밀 코인"}, {"downloads","다운로드"}, {"likes","좋아요"}, {"dislikes","싫어요"},
    {"objects","오브젝트"}, {"high objects","오브젝트 많음"}, {"version","버전"},
    {"level version","레벨 버전"}, {"level length","레벨 길이"}, {"level difficulty","레벨 난이도"},
    {"game version","게임 버전"}, {"level info","레벨 정보"}, {"level stats","레벨 통계"},
    {"level id","레벨 ID"}, {"list id","목록 ID"}, {"list info","목록 정보"},
    {"original","원본"}, {"uploaded","업로드"}, {"updated","업데이트"},
    {"verified","인증 완료"}, {"unverified","미인증"}, {"unverified coins","미인증 코인"},
    {"req. coins","필요 코인"}, {"stars requested","요청한 별"}, {"moons requested","요청한 달"},
    {"normal mode","일반 모드"}, {"practice mode","연습 모드"}, {"practice","연습"},
    {"total attempts","총 시도 횟수"}, {"attempts","시도 횟수"}, {"attempt","시도"},
    {"total jumps","총 점프 횟수"}, {"jumps","점프 횟수"}, {"practice attempts","연습 시도 횟수"},
    {"clicks","클릭 수"}, {"clicks (best att.)","최고 기록 클릭 수"},
    {"time (best att.)","최고 기록 소요 시간"}, {"time","시간"}, {"best","최고 기록"},
    {"best time","최고 시간"}, {"best points","최고 점수"}, {"no best time","시간 기록 없음"},
    {"points","점수"}, {"best %","최고 진행률"}, {"leaderboard","순위표"}, {"rank","순위"},
    {"in editor","제작 시간"}, {"editor (c)","제작 시간 (C)"}, {"progress","진행도"},
    {"playtime","플레이 시간"}, {"play time","플레이 시간"}, {"total time","총 시간"},
    {"checkpoints","체크포인트"}, {"completed","클리어"}, {"completion","클리어율"},
    {"classic","클래식"}, {"weekly","위클리"}, {"daily","데일리"}, {"event","이벤트"},
    {"gauntlet","건틀릿"}, {"gauntlets","건틀릿"}, {"daily level","데일리 레벨"},
    {"daily levels","데일리 레벨"}, {"weekly level","위클리 레벨"}, {"weekly levels","위클리 레벨"},
    {"weekly demon","위클리 데몬"}, {"(daily)","(데일리)"}, {"(weekly)","(위클리)"},
    {"map","맵"}, {"total","합계"}, {"low detail mode","저사양 모드"},
    {"low detail","저사양"}, {"unavailable","이용 불가"}, {"latest","최신"},
    {"song","음악"}, {"songs","음악"}, {"sfx","효과음"}, {"no song","음악 없음"},
    {"death tracker","사망 기록"}, {"death stats","사망 통계"}, {"death markers","사망 표시"},
    {"summary (all-time)","전체 기록 요약"}, {"deaths","사망 횟수"}, {"sessions","세션"},
    {"progress (%)","진행률 (%)"}, {"reached %","도달률 (%)"}, {"rate %","사망률 (%)"},
    {"world survival","전 세계 생존율"}, {"global","전 세계"}, {"global: you beat","전 세계에서 추월한 비율"},
    {"of players","플레이어 기준"}, {"no data yet","아직 데이터가 없습니다"},
    {"no attempts yet.","아직 시도한 기록이 없습니다."}, {"no sessions yet.","아직 세션이 없습니다."},
    {"level verified!","레벨 인증 완료!"}, {"level and coins verified!","레벨 및 코인 인증 완료!"},
    {"you cannot verify a level after using ignore damage.","피해 무시를 사용하면 레벨을 인증할 수 없습니다."},
    {"you cannot verify a level after using speed changes.","속도를 바꾸면 레벨을 인증할 수 없습니다."},
    {"you cannot verify a level if it has a start pos.","시작점이 있으면 레벨을 인증할 수 없습니다."},
    {"well done... now try to complete it without any checkpoints!","잘했어요! 이제 체크포인트 없이 도전해 보세요!"}
};

inline bool digits(View s) {
    return !s.empty() && s.find_first_not_of("0123456789")==s.npos;
}
inline View trim(View s) {
    while(!s.empty() && s.front()==' ') s.remove_prefix(1);
    while(!s.empty() && s.back()==' ') s.remove_suffix(1);
    return s;
}
// Match complete duration tokens; retain the original precision and leading zeroes.
inline std::string duration(View value) {
    constexpr Entry units[]={{"s","초"},{"sec","초"},{"second","초"},{"seconds","초"},
        {"m","분"},{"min","분"},{"minute","분"},{"minutes","분"},
        {"h","시간"},{"hour","시간"},{"hours","시간"},{"day","일"},{"days","일"},
        {"week","주"},{"weeks","주"},{"month","개월"},{"months","개월"},{"year","년"},{"years","년"}};
    auto ago=value.ends_with(" ago");
    if(ago) value.remove_suffix(4);
    if(value=="<1min" || value=="<1 min") return ago?"1분 미만 전":"1분 미만";
    std::string result;
    while(!value.empty()) {
        auto end=value.find_first_not_of("0123456789.");
        if(end==0 || end==value.npos || !digits(value.substr(0,1))) return {};
        auto number=value.substr(0,end);
        value=trim(value.substr(end));
        end=value.find(' ');
        auto unit=lookup(units,value.substr(0,end));
        if(unit.empty()) return {};
        if(!result.empty()) result+=' ';
        result+=number;
        result+=unit;
        if(end==value.npos) break;
        value=trim(value.substr(end));
    }
    if(ago && !result.empty()) result+=" 전";
    return result;
}

inline std::string length(View value) {
    if(auto text=lookup(lengths,value); !text.empty()) return std::string(text);
    auto pos=value.find(" (");
    if(pos==value.npos) return duration(value);
    if(!value.ends_with(")")) return {};
    auto category=lookup(lengths,value.substr(pos+2,value.size()-pos-3));
    auto time=duration(value.substr(0,pos));
    if(category.empty() || time.empty()) return {};
    return time+" ("+std::string(category)+")";
}

inline std::string objects(View value) {
    std::string out;
    auto split=value.find(", songs: ");
    auto count=value.substr(0,split);
    bool high=count.ends_with(" (high)");
    if(high) count.remove_suffix(7);
    bool unlimited=count.ends_with(" (unlimited)");
    if(unlimited) count.remove_suffix(12);
    if(count.empty() || count.find_first_not_of("0123456789,/ ")!=count.npos) return {};
    out=count;
    if(unlimited) out+=" (무제한)";
    if(high) out+=" (많음)";
    if(split!=value.npos) {
        auto rest=value.substr(split+9);
        auto fx=rest.find(", sfx: ");
        if(fx==rest.npos || !digits(rest.substr(0,fx)) || !digits(rest.substr(fx+7))) return {};
        out+=", 음악 "+std::string(rest.substr(0,fx))+"곡, 효과음 "+std::string(rest.substr(fx+7))+"개";
    }
    return out;
}

// The result TextArea can wrap the hint across several bitmap labels.
inline std::string verificationHint(View key) {
    if(key.ends_with('!') || key.ends_with('.')) key.remove_suffix(1);
    if(key=="complete the level in normal mode to verify it" ||
       key=="complete the level in normal to verify it")
        return "일반 모드로 클리어하면 레벨이 인증됩니다!";
    return {};
}

// Raw is the original game label, key is the normalized, color-free text.
inline std::string translate(View key,View raw,bool record=false) {
    if(auto hint=verificationHint(key); !hint.empty()) return hint;
    if(auto text=lookup(lengths,key); !text.empty()) return std::string(text);
    if(key=="normal" && record) return "일반";
    if(auto text=lookup(difficulties,key); !text.empty()) return std::string(text);
    if(auto text=lookup(data,key); !text.empty()) return std::string(text);
    if(key.starts_with("length: ") && key.ends_with(" (read-only)")) {
        auto base=length(key.substr(8,key.size()-8-12));
        if(!base.empty()) return "길이: "+base+" (읽기 전용)";
    }
    if(key.starts_with("rev. ") && digits(key.substr(5))) return "수정본 "+std::string(key.substr(5));
    if(key.starts_with("session ") && key.substr(8).find_first_not_of("0123456789 /-")==key.npos)
        return "세션 "+std::string(key.substr(8));
    if(key.starts_with("attempt ") && digits(key.substr(8))) return "시도 "+std::string(key.substr(8));
    auto colon=key.find(':');
    if(colon==key.npos) return {};
    auto field=key.substr(0,colon);
    auto caption=field=="normal" ? View("일반") : lookup(data,field);
    if(caption.empty()) return {};
    auto value=trim(key.substr(colon+1));
    auto prefix=std::string(caption)+":";
    if(value.empty()) return prefix;
    std::string result;
    if(field=="length" || field=="level length") result=length(value);
    else if(field=="difficulty" || field=="level difficulty") result=lookup(difficulties,value);
    else if(field=="objects") result=objects(value);
    else if(value=="n/a" || value=="na") result="없음";
    else if(value=="unknown") result="알 수 없음";
    else if(value=="never") result="없음";
    else if(value=="none") result="없음";
    else if(value.find_first_not_of("0123456789:., +%/()-")==value.npos &&
            value.find_first_of("0123456789")!=value.npos) {
        // Keep the exact spelling of numeric readouts when there is no markup.
        auto split=raw.find(':');
        if(split!=raw.npos && raw.find_first_of("<>\r\n")==raw.npos)
            return prefix+std::string(raw.substr(split+1));
        result=value;
    } else result=duration(value);
    if(result.empty()) return {};
    return prefix+" "+result;
}
}
