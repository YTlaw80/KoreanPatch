#pragma once
#include "translations.hpp"

namespace ko::popup {
using View=std::string_view;
enum Group { Unknown, Accounts, SupportPage, Menus, Options, TimedSkip };
struct Entry { Group group; View key, text; };
// Match full stock descriptions, never an isolated button like "Delete".
inline constexpr Entry messages[]={
    {Menus, "create a copy of this level?", "이 <cg>레벨</c>의 <cl>사본</c>을 만들까요?"},
    {Menus, "create a copy of this level? (creator enabled)",
        "이 <cg>레벨</c>의 <cl>사본</c>을 만들까요?\n<cy>제작자가 복사를 허용했습니다.</c>"},
    {Menus, "create a copy of this list?", "이 <cl>리스트</c>의 사본을 만들까요?"},
    {Menus, "move this level to the top of the created levels list?", "이 레벨을 내 레벨 목록 맨 위로 옮길까요?"},
    {Menus, "move this level to the bottom of the created levels list?", "이 레벨을 내 레벨 목록 맨 아래로 옮길까요?"},
    {Menus, "move this level to the top of the levels list?", "이 레벨을 목록 맨 위로 옮길까요?"},
    {Menus, "move this level to the bottom of the levels list?", "이 레벨을 목록 맨 아래로 옮길까요?"},
    {Menus, "are you sure you want to delete this level?", "이 레벨을 <cr>삭제</c>할까요?"},
    {Menus, "are you sure you want to delete this level? this action cannot be undone.",
        "이 레벨을 <cr>삭제</c>할까요?\n<cy>이 작업은 되돌릴 수 없습니다.</c>"},
    {Menus, "are you sure you want to delete this list?", "이 리스트를 <cr>삭제</c>할까요?"},
    {Menus, "do you want to delete this level from the server? (your level will no longer be available online)",
        "<cl>서버</c>에서 이 <cg>레벨</c>을 <cr>삭제</c>할까요?\n<cy>삭제하면 온라인에서 이용할 수 없습니다.</c>"},
    {Menus, "do you want to delete this list from the server? (your list will no longer be available online)",
        "<cl>서버</c>에서 이 <cg>리스트</c>를 <cr>삭제</c>할까요?\n<cy>삭제하면 온라인에서 이용할 수 없습니다.</c>"},
    {Menus, "the level has been removed from the server.", "서버에서 레벨을 삭제했습니다."},
    {Menus, "the list has been removed from the server.", "서버에서 리스트를 삭제했습니다."},
    {Menus, "level delete failed, please try again later.", "레벨을 삭제하지 못했습니다. 잠시 후 다시 시도하세요."},
    {Menus, "list delete failed, please try again later.", "리스트를 삭제하지 못했습니다. 잠시 후 다시 시도하세요."},
    {Menus, "do you want to unrate this level?", "이 레벨의 평가를 취소할까요?"},
    {Menus, "do you want to unrate this list?", "이 리스트의 평가를 취소할까요?"},
    {Menus, "you cannot share a level until you have completed it. complete the level in normal mode to verify that it can be beaten! a level cannot be verified if it has a start pos. unlisted levels do not need to be verified.",
        "레벨을 공유하려면 <cl>일반 모드</c>로 <cg>클리어</c>해 인증하세요.\n<cy>시작 지점</c>이 있으면 인증할 수 없습니다.\n<cp>일부 공개</c> 레벨은 인증하지 않아도 됩니다."},
    {TimedSkip, "there is a new daily level available. skip the current level and load the next?",
        "<cy>새 데일리 레벨</c>이 나왔어요.\n현재 레벨을 건너뛰고 다음 레벨을 불러올까요?"},
    {TimedSkip, "there is a new weekly demon available. skip the current level and load the next?",
        "<cy>새 위클리 데몬</c>이 나왔어요.\n현재 레벨을 건너뛰고 다음 레벨을 불러올까요?"},
    {TimedSkip, "there is a new event level available. skip the current level and load the next?",
        "<cy>새 이벤트 레벨</c>이 나왔어요.\n현재 레벨을 건너뛰고 다음 레벨을 불러올까요?"},
    {Accounts, "open the account management page?",
        "계정 관리 페이지를 열까요?"},
    {Accounts, "open the account help page?",
        "계정 도움말 페이지를 열까요?"},
    {Accounts, "this will delete all save data. do you want to continue? (you cannot undo this action)",
        "<cl>저장 데이터</c>가 모두 <cr>삭제</c>됩니다.\n계속할까요?\n<cy>이 작업은 되돌릴 수 없습니다.</c>"},
    {Accounts, "do you want to save your account data on the cloud? this will overwrite previously saved data.",
        "계정 데이터를 <cl>클라우드</c>에 <cg>저장</c>할까요?\n<cy>기존에 저장한 데이터를 덮어씁니다.</c>"},
    {Accounts, "do you want to download your account data from the cloud? this will merge current data with the saved data.",
        "<cl>클라우드</c>에서 계정 데이터를 <cg>불러올까요?</c>\n<cy>현재 데이터와 저장된 데이터를 합칩니다.</c>"},
    {Accounts, "your save data has been backed up.",
        "<cg>저장 데이터</c>를 <cy>백업했습니다.</c>"},
    {Accounts, "saved data has been downloaded.",
        "<cg>저장 데이터</c>를 <cy>불러왔습니다.</c>"},
    {Accounts, "login failed. please login to verify your account.",
        "로그인 실패. 계정을 확인하려면 다시 로그인하세요."},
    {Accounts, "sync failed. please try again later.",
        "불러오기 실패. 잠시 후 다시 시도하세요."},
    {Accounts, "save size is within limits.",
        "저장 용량이 제한 범위 안에 있습니다."},
    {Accounts, "you need an account to follow this user.",
        "이 사용자를 팔로우하려면 <cg>계정</c>이 필요합니다."},
    {Accounts, "create an account to compare scores with other players!",
        "<cg>계정</c>을 만들어 <cl>다른 플레이어와</c> 점수를 비교하세요!"},
    {Accounts, "create an account to compare scores with friends!",
        "<cg>계정</c>을 만들어 <cl>친구와</c> 점수를 비교하세요!"},
    {Accounts, "create an account to compare scores online!",
        "<cg>계정</c>을 만들어 <cl>온라인에서</c> 점수를 비교하세요!"},
    {SupportPage, "for help with any issues, please contact support@robtopgames.com",
        "문의 사항은 아래 주소로 보내 주세요.\n<cy>support@robtopgames.com</c>"},
    {SupportPage, "low detail mode disables a lot of visual effects to increase performance.",
        "저사양 모드는 여러 시각 효과를 꺼서 게임 성능을 높입니다."},
    {Menus, "open the editor guide in your browser?",
        "브라우저에서 <cy>편집기 가이드</c>를 열까요?"},
    {Menus, "open this link in your browser?",
        "브라우저에서 이 링크를 열까요?"},
    {Menus, "watch this video on youtube?",
        "<cy>YouTube</c>에서 이 영상을 볼까요?"},
    {Menus, "quests are small daily challenges that give rewards. the type of quest is decided randomly. you can have maximum 3 active and 3 queued at a time. queued quests are indicated by dots to the right of a quest.",
        "<cg>퀘스트</c>는 <cy>보상</c>을 주는 일일 도전입니다. 종류는 무작위로 정해지며 진행 중인 퀘스트와 대기 중인 퀘스트를 각각 3개까지 보유할 수 있습니다. 오른쪽 <cl>점</c>은 대기 중인 퀘스트를 나타냅니다."},
    {Menus, "gauntlets are themed collections of 5 rated levels that give a special reward once beaten. they are made by robtop based on which levels fit the theme or through official creator contests. follow robtop on social media to be notified about future contests!",
        "<cg>건틀릿</c>은 한 가지 테마에 맞춰 선정한 레이팅 레벨 5개로 구성되며, 모두 클리어하면 특별한 <cy>보상</c>을 받습니다. RobTop이 테마에 맞게 직접 고르거나 공식 <cl>제작 대회</c>를 통해 선정합니다. 다음 대회 소식은 RobTop의 SNS에서 확인하세요."},
    {Menus, "map packs are collections of 3 rated levels of similar difficulty set by robtop. once completed, they reward stars and secret coins.",
        "<cg>맵 팩</c>은 RobTop이 고른 비슷한 난이도의 레이팅 레벨 3개로 구성됩니다. 모두 클리어하면 <cy>별</c>과 <cl>비밀 코인</c>을 받습니다."},
    {Menus, "these lists have been rated by robtop. the rewards for each one are also decided by him and are variable from list to list. note that rated lists can only be featured and do not reward creator points.",
        "RobTop이 평가한 <co>리스트</c>입니다. 보상은 RobTop이 정하며 리스트마다 다릅니다. 리스트는 <cy>추천</c> 등급까지만 받을 수 있고 제작자 포인트는 지급되지 않습니다."},
    {Menus, "every past daily, weekly, and event level. safe: unlock a past level with demon keys and play it as it originally appeared. dailies give stars only, with no diamonds or orbs. weekly and event levels still give their chest rewards. check: show only levels you have not beaten. clock: play levels as normal online levels.",
        "지난 <cl>데일리</c>, <cg>위클리</c>, <cp>이벤트</c> 레벨을 모아 볼 수 있습니다.\n<cy>금고</c>를 누르면 <cj>데몬 열쇠</c>로 당시 레벨을 열 수 있습니다. 데일리는 별만 주고 다이아몬드와 오브는 주지 않습니다. 위클리와 이벤트는 상자 보상도 받습니다.\n<cy>체크</c>를 누르면 미완료 레벨만 표시합니다.\n<cy>시계</c>를 누르면 일반 온라인 레벨로 플레이합니다."},
    {Menus, "recalled levels give stars and count as completed dailies. no diamonds, no orbs, no daily bonus. weekly and event levels still give their chest.",
        "다시 연 레벨은 <cy>별</c>을 주며 데일리 클리어 횟수에 포함됩니다. 다이아몬드, 오브, 데일리 보너스는 없습니다. <cl>위클리</c>와 <cp>이벤트</c>는 <cg>상자</c>도 지급합니다."},
    {Menus, "a request can carry a short message only if the other player allows it in their account settings. a request that is not answered expires after 120 days.",
        "상대가 <cg>계정 설정</c>에서 허용한 경우에만 친구 요청에 짧은 <cy>메시지</c>를 보낼 수 있습니다. 응답이 없는 요청은 <cy>120일</c> 후 만료됩니다."},
    {Menus, "accept adds the player as a friend. ignore moves a request to the ignored tab. they are not told, and you can still accept it there. requests you do not answer expire after 120 days. a request carries a message only if you allow it in account settings. sent lists your own requests; cancel takes one back.",
        "<cg>수락</c>하면 친구로 추가합니다. <cy>무시</c>하면 상대에게 알리지 않고 무시한 요청 탭으로 옮깁니다. 나중에 그곳에서 수락할 수도 있습니다. 응답이 없으면 <cy>120일</c> 후 만료됩니다. <cg>계정 설정</c>에서 허용해야 요청에 <cl>메시지</c>를 받을 수 있습니다. <cg>보낸 요청</c>에서 내 요청을 확인하거나 취소할 수 있습니다."},
    {Menus, "1. do not spam. 2. do not harass other players. 3. do not post inappropriate or controversial content. 4. do not try to bypass these rules. these rules and their enforcement are entirely at moderators' discretion.",
        "1. 도배하지 마세요.\n2. 다른 플레이어를 괴롭히지 마세요.\n3. 부적절하거나 논란이 될 내용을 올리지 마세요.\n4. 규칙을 우회하려 하지 마세요.\n<cy>규칙의 해석과 적용은 운영진의 판단에 따릅니다.</c>"},
    {Menus, "fetching the chest, tap it again in a moment.",
        "상자를 불러오는 중입니다. 잠시 후 다시 눌러 주세요."},
};

struct Message {
    Group group=Unknown;
    std::string text;
};
inline View field(View key,View before,View after) {
    if(key.size()<=before.size()+after.size() || !key.starts_with(before) || !key.ends_with(after)) return {};
    return key.substr(before.size(),key.size()-before.size()-after.size());
}
inline bool digits(View s) {
    return !s.empty() && s.size()<=10 && s.find_first_not_of("0123456789")==s.npos;
}
inline std::string sizeReport(View key) {
    if(key=="save size is within limits.") return "저장 용량이 제한 범위 안에 있습니다.";
    auto data=field(key,"size: ",")");
    auto extract=[&](View delimiter) {
        auto pos=data.find(delimiter);
        if(pos==data.npos) return View{};
        auto value=data.substr(0,pos);
        data.remove_prefix(pos+delimiter.size());
        return value;
    };
    auto size=extract("/32mb. (profile: ");
    auto profile=extract(", levels: ");
    auto valid=[](View s) {
        return s.size()>=4 && s[s.size()-3]=='.' && digits(s.substr(0,s.size()-3)) && digits(s.substr(s.size()-2));
    };
    if(!valid(size) || !valid(profile) || !valid(data)) return {};
    return "용량 "+std::string(size)+"/32MB (프로필 "+std::string(profile)+", 레벨 "+std::string(data)+")";
}

inline Message lookup(View raw) {
    if(raw.empty() || raw.size()>1024) return {};
    auto key=settingsKey(raw);
    for(auto entry:messages) if(key==entry.key) return {entry.group,std::string(entry.text)};
    auto value=[&](View before,View after,bool email=false)->std::string {
        auto part=field(key,before,after);
        if(part.empty() || part.size()>(email ? 254u : 32u)) return {};
        if(email) {
            if(part.find('@')==part.npos || part.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_.@+-")!=part.npos) return {};
        } else if(part.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-")!=part.npos) return {};
        // The normalized key is lowercase. Copy the displayed spelling instead.
        return plainSettingsText(raw,false).substr(before.size(),part.size());
    };
    if(auto name=value("are you sure you want to unlink from the account ",
        "? unlinking will delete all data from this device.");!name.empty())
        return {Accounts,"<cl>"+name+"</c> 계정과의 <cg>연결을 해제</c>할까요?\n<cy>연결을 해제하면 이 기기의 모든 데이터가 삭제됩니다.</c>"};
    if(auto name=value("thank you for logging in. you have now linked your account: ","");!name.empty())
        return {Accounts,"로그인했습니다.\n<cg>"+name+"</c> 계정에 연결되었습니다."};
    if(auto email=value("thank you for registering. a confirmation email has been sent to your inbox ",
        ". please activate your account.",true);!email.empty())
        return {Accounts,"가입해 주셔서 감사합니다.\n<cy>"+email+"</c> 주소로 보낸 인증 메일을 열어\n<cg>계정을 활성화</c>하세요."};
    if(auto n=field(key,"you need to collect atleast "," stars to enable saving.");digits(n))
        return {Accounts,"<cg>저장</c>하려면 <cy>별 "+std::string(n)+"개</c> 이상을 모아야 합니다."};
    if(auto n=field(key,"please wait "," seconds before attempting to back up your account again.");digits(n))
        return {Accounts,std::string(n)+"초 후에 다시 백업하세요."};
    if(auto n=field(key,"please wait "," seconds before attempting to sync your account again.");digits(n))
        return {Accounts,std::string(n)+"초 후에 다시 동기화하세요."};
    if(auto action=field(key,"you need an account to ",". you can create one for free in the main menu.");!action.empty()) {
        static constexpr std::pair<View,View> actions[]={
            {"share levels","레벨을 공유"},{"like comments","댓글에 좋아요를 표시"},{"share lists","리스트를 공유"},
            {"post comments","댓글을 작성"},{"send messages","메시지를 전송"},{"add friends","친구를 추가"},
            {"block users","사용자를 차단"},{"upload sound packs","사운드 팩을 업로드"}
        };
        for(auto [en,kr]:actions) if(action==en)
            return {Accounts,std::string(kr)+"하려면 <cl>계정</c>이 필요합니다.\n<cy>메인 메뉴</c>에서 무료로 만들 수 있습니다."};
    }
    if(key.starts_with("backup failed.") || key.starts_with("sync failed.")) {
        View rest=key;
        bool backup=rest.starts_with("backup");
        rest.remove_prefix(backup ? View("backup failed.").size() : View("sync failed.").size());
        std::string out=backup ? "백업 실패." : "불러오기 실패.";
        if(rest.starts_with(" error code: ")) {
            rest.remove_prefix(View(" error code: ").size());
            auto code=rest.substr(0,rest.find(' '));
            if(!digits(code.substr(code.starts_with('-') ? 1 : 0))) return {};
            out+=" 오류 코드 "+std::string(code);
            rest.remove_prefix(code.size());
        } else if(rest.starts_with(" please try again later.")) {
            rest.remove_prefix(View(" please try again later.").size());
            out+=" 잠시 후 다시 시도하세요.";
        } else return {};
        if(!rest.empty()) {
            if(!rest.starts_with(" ")) return {};
            auto report=sizeReport(rest.substr(1));
            if(!backup || report.empty()) return {};
            out+="\n"+report;
        }
        return {Accounts,std::move(out)};
    }
    if(key.starts_with("size: ")) {
        auto report=sizeReport(key);
        if(!report.empty()) return {Accounts,std::move(report)};
    }
    return {};
}
}
