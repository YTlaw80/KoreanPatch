#pragma once
#include <string>
#include <string_view>

namespace ko::profiles {
using View=std::string_view;
inline constexpr char modID[]="ytlaw80.multi_profile";
inline constexpr char setting[]="multi-profile";
struct Entry { View source, text; };

inline constexpr Entry controls[]={
    {"Multi Profiles","멀티 프로필"}, {"Multi Profile","멀티 프로필"},
    {"Add Profile","프로필 추가"}, {"Manage Profiles","프로필 관리"},
    {"Rename Profile","프로필 이름 변경"}, {"Rename","이름 변경"},
    {"Profile name","프로필 이름"}, {"1-20 characters","1~20자"},
    {"For Korean, enable Korean Text API","한글 입력은 Korean Text API를 켜세요"},
    {"Create","만들기"}, {"Save","저장"}, {"IME","한글 입력"},
    {"Select","선택"}, {"Done","완료"}, {"Restart","재시작"},
    {"Restarting...","재시작 중..."}, {"Up","위로"}, {"Down","아래로"},
    {"Locked","보호됨"}, {"Guest","게스트"}, {"Signed in","로그인됨"},
    {"No preview yet","미리보기 없음"}, {"Delete","삭제"},
    {"Trash","휴지통"}, {"Trash is empty","휴지통이 비어 있어요"},
    {"Back to Profiles","목록으로"}, {"Restore","복구"}, {"Erase","영구 삭제"},
    {"Deleting files...","파일 삭제 중..."}, {"Delete Profile?","프로필 삭제"},
    {"Delete Forever?","프로필 영구 삭제"}, {"Cancel","취소"}, {"OK","확인"},
    {"Move local saves, levels and mod data","저장 데이터와 제작 레벨, 모드 데이터를"},
    {"to Trash?","휴지통으로 옮길까요?"},
    {"Erase local saves, levels and mod data?","저장 데이터, 제작 레벨, 모드 데이터를 영구 삭제할까요?"},
    {"This cannot be undone.","삭제하면 복구할 수 없어요."},
    {"Invalid name","잘못된 이름"}, {"Could not save","저장 실패"},
    {"Profile restored","프로필 복구 완료"}, {"Cannot restore","복구 실패"},
    {"Delete incomplete","삭제 미완료"}, {"Cannot delete","삭제 실패"},
    {"Profile changed","프로필 변경됨"}, {"Cannot move","순서 변경 실패"},
    {"Profile folders","프로필 폴더"}, {"Could not switch","전환 실패"},
    {"Check save paths","저장 경로 확인"}
};

// Profile and account names may match a button verb or another UI label.
inline bool rowLabel(View raw,bool right,bool upper) {
    if(right) return raw==" " || raw=="Locked" || raw.starts_with("#") || raw.starts_with("Main");
    return !upper && (raw=="Guest" || raw=="Signed in" || raw=="No preview yet");
}

// The slot number belongs to the status label. Display names are separate
// nodes and must never go through this lookup, even for names like "Main".
inline std::string status(View raw) {
    auto split=raw.find(' ');
    auto id=raw.substr(0,split);
    if(id!="Main" && (id.size()<2 || id.front()!='#' ||
        id.find_first_not_of("0123456789",1)!=View::npos)) return {};
    std::string text=id=="Main" ? "메인" : std::string(id.substr(1))+"번";
    if(split==View::npos) return text;
    raw.remove_prefix(split);
    auto first=raw.find_first_not_of(' ');
    if(first==View::npos) return {};
    raw.remove_prefix(first);
    if(raw=="Playing") return text+"   사용 중";
    if(raw=="Check!") return text+"   확인 필요!";
    if(raw=="Next launch") return text+"   다음 실행";
    return {};
}
inline std::string control(View raw) {
    for(auto item:controls) if(item.source==raw) return std::string(item.text);
    return status(raw);
}

// Match the complete alert, including its title, before translating common
// buttons. The game strips color markup and wraps the body into bitmap lines.
struct Alert { View title, source, text; };
inline constexpr Alert alerts[]={
    {"Multi Profiles","Choose Select and then Restart to switch profiles. Use the trash can to restore deleted profiles.",
        "<cg>선택</c>을 누르고 <cy>재시작</c>하면 프로필이 바뀌어요.\n삭제한 프로필은 휴지통에서 복구할 수 있어요."},
    {"Multi Profiles","Choose Restart to switch. The first launch copies Main's mod settings and resources once.",
        "<cy>재시작</c>하면 프로필이 바뀌어요. 처음 실행할 때 메인의 모드 설정과 리소스를 한 번만 복사해요."},
    {"Multi Profiles","Restart to switch, or select Playing to cancel.",
        "<cy>재시작</c>하면 프로필이 바뀌어요. 취소하려면 <cg>사용 중</c>인 프로필을 다시 선택하세요."},
    {"Multi Profiles","Profile unavailable. Main is active.","프로필을 사용할 수 없어 메인으로 실행했어요."},
    {"Multi Profiles","Save paths differ. Restart in Main.","저장 경로가 달라요. 메인으로 재시작하세요."},
    {"Multi Profiles","If still here, close the game and reopen it manually.","재시작되지 않으면 게임을 종료한 뒤 다시 실행하세요."},
    {"Multi Profiles","Saving the current profile and restarting the game.","현재 프로필을 저장하고 게임을 재시작하고 있어요."},
    {"Manage Profiles","Use the arrows to reorder profiles. The red Delete button moves a profile to Trash. Main, Playing and Next launch are protected.",
        "화살표로 순서를 바꾸고 <cr>삭제</c>로 휴지통에 옮겨요. 메인, 사용 중인 프로필, 다음 실행에 선택한 프로필은 보호돼요."},
    {"Trash","Use Restore to return a profile to the list. Erase permanently deletes the local files after confirmation.",
        "<cg>복구</c>를 누르면 목록으로 돌아와요. <cr>영구 삭제</c>를 누르고 확인하면 이 기기의 파일이 완전히 삭제돼요."},
    {"Trash","Keep the game open until deletion finishes.","삭제가 끝날 때까지 게임을 종료하지 마세요."},
    {"Invalid name","Use 1-20 supported characters.","지원하는 문자로 1~20자까지 입력하세요."},
    {"IME","Could not open the system editor. You can paste a name into the field.","시스템 입력 창을 열 수 없어요. 입력란에 이름을 붙여넣으세요."},
    {"IME","Finish composing with Enter, then save the name.","Enter로 글자 입력을 마친 뒤 이름을 저장하세요."},
    {"Korean Text API","Enable Korean Text API to use this name.","이 이름을 사용하려면 Korean Text API를 켜세요."},
    {"Korean Text API","Enable Korean Text API to edit this name. Your saved name is unchanged.","이름을 바꾸려면 Korean Text API를 켜세요. 저장된 이름은 유지돼요."},
    {"Could not save","Use 1-20 characters. Korean, kana, supported Han characters, A-Z, digits, spaces and - _ . are allowed.",
        "1~20자로 입력하세요. 한글, 가나, 지원되는 한자, 영문, 숫자, 공백과 기호(- _ .)를 쓸 수 있어요."},
    {"Could not save","This name is already in use or reserved. Choose another name.","이미 사용 중이거나 예약된 이름이에요. 다른 이름을 입력하세요."},
    {"Could not save","Check profile folders, permissions and free space.","프로필 폴더와 접근 권한, 남은 저장 공간을 확인하세요."},
    {"Profile restored","That name was taken. A number was added to the restored profile name.","같은 이름이 있어 복구한 프로필 이름 뒤에 숫자를 붙였어요."},
    {"Cannot restore","A folder with this profile number exists. Nothing was overwritten.","같은 번호의 프로필 폴더가 있어요. 기존 파일은 그대로예요."},
    {"Cannot restore","Check the profile and folder permissions, then try again.","프로필과 폴더 접근 권한을 확인한 뒤 다시 시도하세요."},
    {"Delete incomplete","Some files may remain. Check Trash and folder permissions before trying again.","일부 파일이 남아 있을 수 있어요. 휴지통과 폴더 접근 권한을 확인한 뒤 다시 시도하세요."},
    {"Cannot delete","Could not start deletion. Please try again.","삭제를 시작할 수 없어요. 다시 시도하세요."},
    {"Cannot delete","Check the profile, selection and Trash folder. No data was removed.","선택한 프로필과 휴지통 폴더를 확인하세요. 삭제된 데이터는 없어요."},
    {"Profile changed","Check the selection and try again.","선택한 프로필을 확인한 뒤 다시 시도하세요."},
    {"Restart","Return to the main menu before restarting.","메인 메뉴로 돌아간 뒤 재시작하세요."},
    {"Cannot move","Check folder permissions and try again.","폴더 접근 권한을 확인한 뒤 다시 시도하세요."},
    {"Profile folders","Could not read all profiles. Check folder permissions.","일부 프로필을 읽을 수 없어요. 폴더 접근 권한을 확인하세요."},
    {"Could not switch","Check folder permissions and free space.","폴더 접근 권한과 남은 저장 공간을 확인하세요."},
    {"Multi Profile","Not all mod settings loaded. Check Geode logs and restart.","일부 모드 설정을 불러오지 못했어요. Geode 로그를 확인하고 재시작하세요."},
    {"Multi Profile","Could not load the mod profile. Main is active. Check free space and Geode logs before trying again.",
        "모드 프로필을 불러올 수 없어 메인을 사용 중이에요. 남은 저장 공간과 Geode 로그를 확인한 뒤 다시 시도하세요."},
    {"Check save paths","Could not confirm both save paths. Avoid login and cloud sync. Choose Main and restart.",
        "두 저장 경로를 확인할 수 없어요. <cr>로그인과 클라우드 동기화를 피하세요.</c> 메인을 선택하고 재시작하세요."}
};
}
