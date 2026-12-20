#pragma once
#include "secret-rooms.hpp"
#include <algorithm>
#include <cstdint>

namespace ko::social {
using View=std::string_view;
using Line=secret::Line;
enum class Scope { None, Panel, Friends, Privacy, Prompt, Row, Notice, Alert, Info, Post };
inline constexpr Line controls[]={
#include "social-controls.inc"
};
inline constexpr Line dialogs[]={
#include "social-dialogs.inc"
};

inline Scope scope(View kind) {
    if(kind=="FriendsProfilePage") return Scope::Friends;
    if(kind=="GJAccountSettingsLayer" || kind=="UpdateAccountSettingsPopup") return Scope::Privacy;
    if(kind=="GJNotificationCell") return Scope::Notice;
    if(kind=="GJCompactUserCell" || kind=="GJRequestCell" || kind=="GJMessageCell" ||
       kind=="GJThreadCell" || kind=="GJUserCell" || kind=="UserCell") return Scope::Row;
    static constexpr View pages[]={
        "ProfilePage","FRequestProfilePage","MessagesProfilePage","MessageThreadsPage",
        "NotificationsPage","NotificationFilterPopup","SocialLinksPopup","FriendRequestPopup",
        "GJMessagePopup","GJWriteMessagePopup","FriendPickerPopup","NewThreadPopup",
        "ThreadViewPopup","ThreadMessageOptionsPopup","ThreadOptionsPopup","InvitesPopup",
        "ThreadRequestPopup","RenameThreadPopup","ThreadDescPopup","ThreadSearchPopup",
        "MemberListPopup","ReportPopup"
    };
    return std::find(std::begin(pages),std::end(pages),kind)==std::end(pages)?Scope::None:Scope::Panel;
}
inline std::string lower(View text) {
    std::string k(text);
    for(char& c:k) if(c>='A' && c<='Z') c+=32;
    return k;
}
inline bool number(View s) {
    return !s.empty() && s.size()<=22 && s.front()!=',' && s.back()!=',' &&
           s.find_first_not_of("0123456789,")==View::npos && s.find(",,")==View::npos;
}
inline bool username(View s) {
    return s.size()<=32 && !s.empty() && s.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-")==View::npos;
}
inline std::string label(View key) {
    static const auto map=[] {
        std::unordered_map<View,View> m;
        for(auto [k,v]:controls) m.emplace(k,v);
        return m;
    }();
    auto it=map.find(key);
    return it==map.end()?std::string{}:std::string(it->second);
}
inline std::string age(View key) {
    if(key=="just now" || key=="now") return "방금";
    if(!key.ends_with(" ago")) return {};
    key.remove_suffix(4);
    auto n=key.find_first_not_of("0123456789");
    if(n==View::npos || !number(key.substr(0,n))) return {};
    auto unit=key.substr(n);
    if(unit.starts_with(" ")) unit.remove_prefix(1);
    constexpr Line units[]={{"s","초"},{"sec","초"},{"second","초"},{"m","분"},{"min","분"},{"minute","분"},
        {"h","시간"},{"hr","시간"},{"hour","시간"},{"d","일"},{"day","일"},{"w","주"},{"week","주"},
        {"mo","개월"},{"month","개월"},{"y","년"},{"year","년"}};
    for(auto [en,kr]:units) if(unit==en || (unit.ends_with("s") && unit.substr(0,unit.size()-1)==en))
        return std::string(key.substr(0,n))+std::string(kr)+" 전";
    return {};
}
inline std::string row(View key) {
    if(auto text=age(key);!text.empty()) return text;
    for(View suffix:{" member"," members"," members added"}) if(key.ends_with(suffix)) {
        auto count=key.substr(0,key.size()-suffix.size());
        if(number(count)) return "멤버 "+std::string(count)+(suffix.ends_with("added")?"명 추가됨":"명");
    }
    if(key.starts_with("message request - ")) {
        auto when=age(key.substr(18));
        if(!when.empty()) return "메시지 요청 · "+when;
    }
    if(key.starts_with("invited you ")) {
        auto when=age(key.substr(12));
        if(!when.empty()) return when+" 초대함";
    }
    return {};
}

// Notification prose is supplied by the server. Match complete phrases and
// preserve the spelling of sender names and level titles in the original.
inline std::string notification(View key,View display) {
    if(auto text=row(key);!text.empty()) return text;
    constexpr Line titles[]={
        {"first follower","첫 팔로워"},{"someone is now following you","새 <cy>팔로워</c>가 생겼습니다"},
        {"download milestone","다운로드 기록 달성"},{"follower milestone","팔로워 기록 달성"},
        {"first download","첫 다운로드"},{"new friend request","새 친구 요청"},
        {"friend upload","친구의 새 레벨"},{"new rated level","새 레이팅 레벨"},
        {"new level","새 레벨"},{"new list","새 리스트"},{"new upload","새 업로드"},
        {"new follower","새 팔로워"},{"new friend","새 친구"},{"friend request accepted","친구 요청 수락"},
        {"level rated","레벨 레이팅"},{"level featured","추천 레벨 선정"},{"level uploaded","레벨 업로드"},
        {"your level was rated!","내 레벨이 레이팅을 받았습니다!"},{"your level was featured!","내 레벨이 추천 레벨로 선정됐습니다!"},
        {"achievement unlocked!","업적 달성!"},{"milestone","기록 달성"},{"new record","새 기록"},
        {"reward","보상"},{"claim","받기"},{"claimed","받음"},{"view","보기"},{"open","열기"},
        {"public","공개"},{"personal","개인"},{"mute","알림 끄기"},{"unmute","알림 켜기"}
    };
    auto sentence=key;
    if(key.ends_with("!") || key.ends_with(".")) sentence.remove_suffix(1);
    for(auto [en,kr]:titles) {
        if(key==en) return std::string(kr);
        if(sentence==en) return std::string(kr)+key.back();
    }
    constexpr Line suffixes[]={
        {" accepted your friend request","님이 친구 요청을 수락했습니다"},
        {" is now your friend","님과 친구가 되었습니다"},
        {" followed you","님이 팔로우했습니다"},{" started following you","님이 팔로우하기 시작했습니다"},
        {" uploaded a new level","님이 새 레벨을 올렸습니다"},{" uploaded a new list","님이 새 리스트를 올렸습니다"},
        {" got a rated level","님의 레벨이 레이팅을 받았습니다"}
    };
    for(auto [en,kr]:suffixes) if(sentence.ends_with(en)) {
        auto n=sentence.size()-en.size();
        if(username(key.substr(0,n))) return std::string(display.substr(0,n))+std::string(kr);
    }
    for(View part:{" uploaded a new level: "," uploaded a new list: "," uploaded "," published "}) {
        auto n=key.find(part);
        if(n!=View::npos && username(key.substr(0,n)) && n+part.size()<key.size()) {
            auto title=display.substr(n+part.size());
            if(title.size()<=80) return std::string(display.substr(0,n))+"님의 새 "+
                (part.find("list")!=View::npos?"리스트 · ":"레벨 · ")+std::string(title);
        }
    }
    return {};
}
// A stats popup is one wrapped TextArea. Translate only a complete set of
// recognized fields, keeping digit grouping and the optional handle intact.
inline std::string stats(View key,View display) {
    constexpr View fields[]={"stars","moons","diamonds","secret coins","user coins","demons",
        "creator points","classic","platformer","gauntlet","weekly","daily","map","followers","following"};
    std::string out;
    while(!key.empty()) {
        if(key.starts_with("discord: @")) {
            auto handle=key.substr(10);
            if(handle.empty() || handle.size()>32 || handle.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_.")!=View::npos) return {};
            return out+(out.empty()?"":"\n")+"디스코드: @"+std::string(display.substr(10));
        }
        auto split=key.find(": ");
        if(split==key.npos) return {};
        auto field=key.substr(0,split);
        if(std::find(std::begin(fields),std::end(fields),field)==std::end(fields)) return {};
        auto end=key.find(' ',split+2);
        auto value=key.substr(split+2,end-split-2);
        if(!number(value)) return {};
        if(!out.empty()) out+='\n';
        out+=label(field)+": "+std::string(value);
        if(end==key.npos) break;
        display.remove_prefix(end+1);
        key.remove_prefix(end+1);
    }
    return out;
}

// Keep all consequences in bulk confirmations. An unknown warning leaves
// the entire original dialog visible.
inline std::string deletion(View key) {
    auto end=key.find("? ");
    if(end==key.npos) return {};
    auto heading=key.substr(0,end+1);
    std::string out;
    if(heading=="delete this conversation?") out="이 대화를 삭제할까요?";
    else out=secret::match({"delete {n} conversations?","대화 {n}개를 삭제할까요?"},heading,heading);
    if(out.empty()) return {};
    key.remove_prefix(end+2);
    constexpr Line warnings[]={
        {"{n} dm{s} will be cleared. your message history will be permanently deleted.","개인 대화 {n}개의 메시지 기록이 영구 삭제됩니다."},
        {"{n} pending request{s} will be cancelled.","대기 중인 요청 {n}개가 취소됩니다."},
        {"you will leave {n} group chat{s}. you can only rejoin if you are invited back.","그룹 채팅 {n}개에서 나갑니다. 다시 초대받아야 참여할 수 있습니다."},
        {"{n} group chat{s} you were removed from will disappear from your inbox. you will no longer be able to read or report them.","강퇴된 그룹 채팅 {n}개가 목록에서 사라집니다. 이후 읽거나 신고할 수 없습니다."}
    };
    while(!key.empty()) {
        auto before=key.size();
        for(auto line:warnings) {
            auto pos=line.key.find("{s}");
            for(auto plural:{"","s"}) {
                auto pattern=std::string(line.key).replace(pos,3,plural);
                auto suffix=View(pattern).substr(pattern.find("{n}")+3);
                auto finish=key.find(suffix);
                if(finish==key.npos) continue;
                auto input=key.substr(0,finish+suffix.size());
                auto translated=secret::match({pattern,line.text},input,input);
                if(translated.empty()) continue;
                out+="\n"+translated;
                key.remove_prefix(input.size());
                if(key.starts_with(' ')) key.remove_prefix(1);
                break;
            }
            if(before!=key.size()) break;
        }
        if(before==key.size()) return {};
    }
    return out;
}

inline std::string dialog(View key,View display) {
    if(key.starts_with("delete ") && key.find("? ")!=key.npos) return deletion(key);
    if(key.find(": ")!=key.npos) {
        if(auto text=stats(key,display);!text.empty()) return text;
    }
    for(auto entry:dialogs) {
        if(entry.key.find('{')==View::npos) {
            if(entry.key==key) return std::string(entry.text);
        } else if(key.starts_with(entry.key.substr(0,entry.key.find('{')))) {
            if(auto text=secret::match(entry,key,display);!text.empty()) return text;
        }
    }
    if(key.starts_with("followers: ")) {
        auto split=key.find(" following: "),tail=key.find(" follower counts update once per hour.");
        if(split!=key.npos && tail!=key.npos && tail>split+12 && key.substr(tail)==" follower counts update once per hour. a new follow can take up to an hour to show.") {
            auto a=key.substr(11,split-11),b=key.substr(split+12,tail-split-12);
            if(number(a) && number(b)) return "팔로워 "+std::string(a)+"명 · 팔로잉 "+std::string(b)+
                "명\n팔로워 수는 한 시간마다 갱신됩니다.\n새 팔로워가 표시되기까지 최대 한 시간이 걸릴 수 있습니다.";
        }
    }
    if(key.starts_with("leave this group chat?") && key.ends_with(" invites you back.")) {
        auto split=key.find(" you can only rejoin if ");
        if(split==key.npos) return {};
        auto start=split+View(" you can only rejoin if ").size();
        auto who=key.substr(start,key.size()-start-View(" invites you back.").size());
        auto person=who=="the owner"?"방장":who=="the new owner"?"새 방장":who=="a member"?"멤버":
            username(who)?std::string(display.substr(start,who.size()))+"님":"";
        if(!person.empty()) return std::string("그룹 채팅을 나갈까요?\n")+
            (key.find("ownership will pass")!=key.npos?"가장 오래 참여한 멤버에게 방장이 넘어갑니다.\n":"")+
            person+"의 초대가 있어야 다시 참여할 수 있습니다.";
    }
    return {};
}
inline std::string countText(View key) {
    auto split=key.find(": ");
    if(split!=key.npos) {
        auto name=key.substr(0,split),value=key.substr(split+2);
        if(name=="found") {
            if(value.ends_with(" users")) value.remove_suffix(6);
            auto slash=value.find(" / ");
            if(number(value) || (slash!=value.npos && number(value.substr(0,slash)) && number(value.substr(slash+3))))
                return "검색 결과 "+std::string(value)+"명";
        }
        if(number(value)) {
            auto title=label(name);
            if(!title.empty()) return title+": "+std::string(value);
            if(name=="userid" || name=="accountid") return std::string(name=="userid"?"유저 ID: ":"계정 ID: ")+std::string(value);
        }
    }
    auto a=key.find(" to "),b=key.find(" of ");
    if(a!=key.npos && b!=key.npos && b>a+4 &&
       number(key.substr(0,a)) && number(key.substr(a+4,b-a-4)) && number(key.substr(b+4)))
        return "전체 "+std::string(key.substr(b+4))+"개 중 "+std::string(key.substr(0,a))+"~"+std::string(key.substr(a+4,b-a-4));
    return {};
}
// BetterInfo shows one copyable value per row. Match the complete field,
// never the caption at the top of the popup (the player's name).
inline std::string info(View key,View display) {
    if(key=="click any value to copy it..." || key=="click any value to copy it.")
        return "값을 누르면 복사됩니다.";
    if(key=="ok") return "확인";
    static constexpr Line fields[]={
        {"stars","<cy>별:</c>"},{"moons","<cb>달:</c>"},{"diamonds","<cf>다이아몬드:</c>"},
        {"secret coins","<co>비밀 코인:</c>"},{"user coins","<cc>유저 코인:</c>"},
        {"demons","<cr>데몬:</c>"},{"creator points","<cg>크리에이터 포인트:</c>"},
        {"discord","<cl>디스코드:</c>"},{"user id","<cy>유저 ID:</c>"},{"account id","<cr>계정 ID:</c>"},
        {"friend req.","<cg>친구 요청:</c>"},{"messages","<cl>메시지:</c>"},
        {"group invites","<cl>그룹 초대:</c>"},{"comment history","<cp>댓글 기록:</c>"},
        {"bootups","<co>실행 횟수:</c>"}
    };
    auto pos=key.find(':');
    if(pos==key.npos) return {};
    for(auto [field,title]:fields) if(field==key.substr(0,pos)) {
        auto start=key.find_first_not_of(' ',pos+1);
        if(start==key.npos) return std::string(title);
        auto value=key.substr(start);
        for(auto [en,kr]:{Line{"enabled","켜짐"},Line{"disabled","꺼짐"},Line{"friends","친구"},
            Line{"friends only","친구만"},Line{"all","전체"},Line{"me","나만"},Line{"messages","메시지 허용"},
            Line{"none","없음"},Line{"on","켜짐"},Line{"off","꺼짐"}})
            if(value==en && field!="discord") return std::string(title)+" "+std::string(kr);
        if(number(value) || (field=="discord" && value.size()<=33 && value.find(' ')==View::npos))
            return std::string(title)+" "+std::string(display.substr(start));
    }
    return {};
}

inline std::string translate(Scope scope,View raw) {
    if(scope==Scope::None || raw.empty() || raw.size()>1400) return {};
    auto display=secret::plain(raw);
    if(display.empty()) return {};
    auto k=lower(display);
    View key=k;
    if(scope==Scope::Post && key=="submit") return "올리기";
    if(scope==Scope::Info) return info(key,display);
    if(scope==Scope::Row) return row(key);
    if(scope==Scope::Privacy && key=="me") return "나만";
    if(scope==Scope::Privacy && key=="update") return "적용";
    if(scope==Scope::Notice) return notification(key,display);
    if(scope==Scope::Alert) return dialog(key,display);
    if(scope==Scope::Prompt) return label(key);
    if(scope==Scope::Privacy && key=="none") return "비공개";
    if(scope==Scope::Friends && key=="a-z") return "이름순";
    if(scope==Scope::Friends && key=="z-a") return "이름 역순";
    if(scope==Scope::Friends && key=="new") return "최신순";
    if(scope==Scope::Friends && key=="old") return "오래된 순";
    if(scope==Scope::Privacy && key=="messages") return "메시지 허용";
    if(auto text=label(key);!text.empty()) return text;
    if(auto text=row(key);!text.empty()) return text;
    if(auto text=countText(key);!text.empty()) return text;
    if(key.ends_with(":")) {
        auto text=label(key.substr(0,key.size()-1));
        if(!text.empty()) return text+":";
    }
    for(auto [prefix,kr]:{Line{"send friend request to ","친구 요청 보내기 · "},Line{"to: ","받는 사람: "},Line{"from: ","보낸 사람: "}})
        if(key.starts_with(prefix) && username(key.substr(prefix.size())))
            return std::string(kr)+display.substr(prefix.size());
    return dialog(key,display);
}
}
