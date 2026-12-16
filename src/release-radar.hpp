#pragma once
#include "translations.hpp"

namespace ko::radar {
using View=std::string_view;
inline constexpr char modID[]="ytlaw80.release_radar";
inline constexpr View panelID="ytlaw80.release_radar/release-list";
struct Phrase { View source, text; };
inline constexpr Phrase settings[]={
    {"Check on startup","시작할 때 확인"},
    {"Update notifications","업데이트 알림"},
    {"Read releases and package metadata from GitHub and GitLab. Results are cached for 12 hours.",
     "GitHub와 GitLab에서 릴리스와 패키지 정보를 확인해요. 결과는 12시간 동안 보관해요."},
    {"Show a notification when a compatible update is found. Installation always requires your approval.",
     "호환되는 업데이트가 있으면 알려 줘요. 설치할 때는 항상 승인을 받아요."}
};
inline constexpr Phrase labels[]={
    {"Web","웹"},{"Update","업데이트"},{"Updates","업데이트만"},{"Show All","전체 보기"},
    {"Check","확인"},{"Restart","재시작"},{"Cancel","취소"},{"Install","설치"},{"OK","확인"},
    {"External update","외부 업데이트"},{"Update stopped","업데이트 중단"},
    {"Checking compatibility...","호환성 확인 중..."},{"No compatible updates","호환되는 업데이트 없음"},
    {"No linked mods","연결된 모드 없음"},{"No GitHub or GitLab sources found","GitHub 또는 GitLab 저장소가 없어요"},
    {"Checking GD, Geode and platform...","GD 및 Geode 버전과 플랫폼 확인 중..."},
    {"Not checked","미확인"},{"Checking...","확인 중..."},{"Queued","대기 중"},
    {"Installing...","설치 중..."},{"Checking target","호환성 확인 중"},{"Target unchecked","호환성 미확인"},
    {"Unsupported version","지원하지 않는 버전"},{"Up to date","최신 버전"},{"Local is newer","설치 버전이 더 최신"},
    {"Cannot verify","검증 불가"},{"Update available","업데이트 가능"},{"No public release","공개 릴리스 없음"},
    {"Rate limited","API 요청 한도 초과"},{"Invalid response","응답 오류"},{"Network error","네트워크 오류"},
    {"Restart required","재시작 필요"},{"Not a stable release","정식 버전 아님"},{"Unsupported tag","지원하지 않는 태그"},
    {"Multiple packages","패키지가 여러 개임"},{"No direct .geode",".geode 파일 없음"},{"Missing SHA-256","SHA-256 없음"},
    {"Invalid digest","해시 형식 오류"},{"Too large","용량 초과"},{"Invalid manifest","모드 정보 오류"},
    {"Unreadable ZIP","ZIP 읽기 실패"},{"Invalid mod.json","mod.json 오류"},{"Wrong platform","플랫폼 불일치"},
    {"Invalid archive","압축 파일 오류"},{"Digest mismatch","해시 불일치"},{"Invalid range","요청 범위 오류"},
    {"No range support","부분 다운로드 불가"},{"Untrusted redirect","신뢰할 수 없는 경로"},
    {"ID or tag mismatch","ID 또는 태그 불일치"},{"GD mismatch","GD 버전 불일치"},
    {"Geode mismatch","Geode 버전 불일치"},{"Requires patching","패치 필요"},{"Source mismatch","출처 불일치"}
};
inline constexpr Phrase errors[]={
    {"File exceeds the 64 MB limit.","파일이 64MB를 넘어요."},
    {"Unsupported download host. Use the release page.","지원하지 않는 다운로드 경로예요. 릴리스 페이지를 이용하세요."},
    {"Download failed. Check the release page.","다운로드에 실패했어요. 릴리스 페이지를 확인하세요."},
    {"Pending change in Geode. Restart and check again.","Geode에 적용 대기 중인 변경 사항이 있어요. 재시작 후 다시 확인하세요."},
    {"Geode has a pending change. Restart and check again.","Geode에 적용 대기 중인 변경 사항이 있어요. 재시작 후 다시 확인하세요."},
    {"This device needs a patchless build.","이 기기에는 패치 없이 실행되는 빌드가 필요해요."},
    {"Download size mismatch.","다운로드한 파일의 크기가 달라요."},
    {"SHA-256 mismatch.","SHA-256 체크섬이 일치하지 않아요."},
    {"Invalid package or missing platform binary.","패키지가 잘못됐거나 이 플랫폼용 실행 파일이 없어요."},
    {"Could not read this package.","패키지를 읽을 수 없어요."},
    {"Expected a regular installed mod file.","설치된 모드가 일반 파일이 아니에요."},
    {"Installed package changed. Restart first.","설치된 패키지가 바뀌었어요. 먼저 재시작하세요."},
    {"The installed source changed.","설치된 모드의 출처가 바뀌었어요."},
    {"Cannot create the update file.","업데이트 파일을 만들 수 없어요."},
    {"Could not save the download.","다운로드한 파일을 저장할 수 없어요."},
    {"Saved file verification failed.","저장한 파일을 검증하지 못했어요."},
    {"Could not create the backup folder.","백업 폴더를 만들 수 없어요."},
    {"Cannot read the current package.","현재 패키지를 읽을 수 없어요."},
    {"Could not back up the current package.","현재 패키지를 백업하지 못했어요."},
    {"Backup verification failed.","백업 파일을 검증하지 못했어요."},
    {"Could not replace the installed package.","설치된 패키지를 교체할 수 없어요."}
};
inline View lookup(auto const& table,View raw) {
    for(auto [key,value]:table) if(raw==key) return value;
    return {};
}
inline bool digits(View s) {
    return !s.empty() && s.size()<=10 && s.find_first_not_of("0123456789")==View::npos;
}
inline View between(View s,View start,View end) {
    if(!s.starts_with(start) || !s.ends_with(end) || s.size()<=start.size()+end.size()) return {};
    return s.substr(start.size(),s.size()-start.size()-end.size());
}
inline std::string notification(View s) {
    if(s=="Update installed. Restart Geometry Dash.") return "설치 완료! Geometry Dash를 재시작하세요.";
    if(s=="Please wait 30 seconds before rescanning.") return "30초 후에 다시 확인하세요.";
    if(s=="API limit. Waiting to retry.") return "API 요청 한도 초과. 재시도 대기 중...";
    if(s.starts_with("Release Radar: ")) {
        for(auto end:{" update in Geode"," updates in Geode"}) {
            auto n=between(s,"Release Radar: ",end);
            if(digits(n)) return "Release Radar · Geode에서 업데이트 "+std::string(n)+"개 확인 가능";
        }
    }
    return {};
}
inline std::string translate(View s) {
    if(auto text=lookup(labels,s); !text.empty()) return std::string(text);
    if(auto text=lookup(settings,s); !text.empty()) return std::string(text);
    if(auto id=between(s,"Updating ","..."); !id.empty()) return std::string(id)+" 업데이트 중...";
    if(auto n=between(s,"Checking releases...   "," sources left"); digits(n))
        return "릴리스 확인 중...  저장소 "+std::string(n)+"개 남음";
    if(auto n=between(s,"HTTP ",""); digits(n)) return "HTTP 오류 "+std::string(n);
    constexpr View split=" updates  /  ";
    auto pos=s.find(split);
    if(pos==View::npos || !digits(s.substr(0,pos))) return {};
    auto rest=s.substr(pos+split.size());
    auto count=rest.find(" linked mods");
    if(count==View::npos || !digits(rest.substr(0,count))) return {};
    auto result="업데이트 "+std::string(s.substr(0,pos))+"개  /  연결된 모드 "+std::string(rest.substr(0,count))+"개";
    rest.remove_prefix(count+View(" linked mods").size());
    if(rest.empty()) return result;
    auto n=between(rest,"  /  "," waiting for API reset");
    return digits(n) ? result+"  /  API 한도 초기화 대기 "+std::string(n)+"개" : std::string{};
}
inline std::string failure(View reason) {
    if(auto text=lookup(errors,reason); !text.empty()) return std::string(text);
    if(auto id=between(reason,"Missing or incompatible dependency: ",""); !id.empty())
        return "필수 모드가 없거나 호환되지 않아요. "+std::string(id);
    if(auto id=between(reason,"Conflicts with ",""); !id.empty()) return "충돌하는 모드가 있어요. "+std::string(id);
    if(auto id=between(reason,"Required by "," at another version."); !id.empty())
        return std::string(id)+" 모드에 다른 버전이 필요해요.";
    return std::string(lookup(labels,reason));
}
inline std::string dialog(View title,View raw) {
    auto clean=plainSettingsText(raw,false);
    View body=clean;
    if(title=="Restart" && body=="Restart Geometry Dash to load your updates?")
        return "업데이트를 적용하려면 Geometry Dash를 재시작해야 해요. 지금 재시작할까요?";
    if(title=="Update stopped") {
        auto reason=between(body,""," The installed file was kept.");
        auto text=failure(reason);
        if(!text.empty()) return text+"\n기존 설치 파일은 그대로 유지했어요.";
    }
    constexpr View warning=" This release runs external code. Only install it if you trust this source. ";
    auto pos=body.find(warning);
    if(title!="External update" || pos==View::npos) return {};
    auto note=body.substr(pos+warning.size());
    if(note!="SHA-256 will be checked." && note!="No publisher checksum.") return {};
    auto details=body.substr(0,pos);
    auto url=details.find(" https://");
    auto id=details.find(' ');
    auto arrow=details.find(" -> ");
    if(url==View::npos || id>=arrow || arrow>=url || details.find('<')!=View::npos) return {};
    auto source=details.substr(url+1);
    if(!source.starts_with("https://github.com/") && !source.starts_with("https://gitlab.com/")) return {};
    return "<cy>"+std::string(details.substr(0,id))+"</c>"+std::string(details.substr(id,arrow+4-id))+
        "<cg>"+std::string(details.substr(arrow+4,url-arrow-4))+"</c>\n"+std::string(source)+
        "\n외부 코드가 실행돼요. 출처를 신뢰할 때만 설치하세요.\n"+
        (note=="No publisher checksum." ? "<cr>배포자가 체크섬을 제공하지 않았어요.</c>" : "SHA-256 체크섬을 검증해요.");
}
}
