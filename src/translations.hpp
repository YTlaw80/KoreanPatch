#pragma once
#include <algorithm>
#include <cstdint>
#include "secret-rooms.hpp"
#include "multi-profile.hpp"
#include "social.hpp"
#include "official.hpp"
#include "icon-unlocks.hpp"
#include "collections.hpp"
#include "settings-help.hpp"
#include "key-actions.hpp"
#include "phrase-index.hpp"
#include "triggers.hpp"
#include "level-data.hpp"
#include "editor-pause.hpp"
#include "versus.hpp"
#include <string>
#include <string_view>

namespace ko {
enum Screen : std::uint64_t {
    Settings=1, Account=2, Support=4, Stats=8, Pause=16, Search=32, Creator=64,
    Video=128, Parental=256, Privacy=512, Form=1024, Game=2048,
    OfficialPage=4096, Condition=8192, Unlock=16384, HelpBody=32768, Bindings=65536,
    Trigger=131072, TriggerHelp=262144, LevelData=524288, LevelRecord=1048576, LevelRow=2097152, LevelHelp=4194304, Versus=8388608, GauntletTitle=16777216, TimedTitle=33554432, QuitDialog=67108864, ListRewards=134217728, PathPage=268435456,
    EditorPause=536870912, EditorSong=1073741824, IconCondition=1u<<31, SecretRoom=1ull<<32,
    BrowserTitle=1ull<<33, SearchPrompt=1ull<<34, AdvancedSearch=1ull<<35, SkipDialog=1ull<<36,
    Social=1ull<<37, SocialFriends=1ull<<38, SocialPrivacy=1ull<<39, SocialPrompt=1ull<<40,
    SocialRow=1ull<<41, SocialNotice=1ull<<42, SocialAlert=1ull<<43, SocialInfo=1ull<<44, SocialPost=1ull<<45,
    MultiProfile=1ull<<46, RadarDialog=1ull<<47, BrowserAction=1ull<<48, EditorListAction=1ull<<49,
    LoginForm=1ull<<50, FormPrompt=1ull<<51, RatingDialog=1ull<<52, ReportAction=1ull<<53
};
// The current options UI is tabbed. Older options screens and platform-
// specific popups still use the same labels and descriptions.
inline constexpr auto socialScreens=Social|SocialFriends|SocialPrivacy|SocialPrompt|SocialRow|SocialNotice|SocialAlert|SocialInfo|SocialPost;
inline Screen settingsScreen(std::string_view name) {
    if(name=="GameSettingsLayer" || name=="OptionsLayer" || name=="MoreOptionsLayer" ||
       name=="ClearPlatformerSavesPopup" || name=="ClearPlatformerSavesOptionsPopup" ||
       name=="PlatformerControlsPopup") return Settings;
    if(name=="KeybindingsLayer" || name=="KeybindingsSettingsPopup" ||
       name=="KeybindCapturePopup") return Bindings;
    if(name=="VideoOptionsLayer" || name=="MoreVideoOptionsLayer") return Video;
    if(name=="ParentalOptionsLayer" || name=="ParentalGateLayer" || name=="ParentalPrivacyPopup") return Parental;
    if(name=="GameOptionsLayer" || name=="GameLevelOptionsLayer") return Game;
    return Screen{};
}
inline constexpr unsigned options=Settings|Video|Parental|Game;
inline constexpr auto accounts=Account|Privacy|Form|LoginForm|FormPrompt;
inline constexpr auto panels=options|accounts|Support|Stats|Search;
struct Phrase { std::uint64_t screens; std::string_view en,kr; };
inline constexpr Phrase phrases[] = {
    {panels,"ok","확인"}, {panels,"cancel","취소"}, {panels,"back","뒤로"},
    {panels,"close","닫기"}, {panels,"done","완료"}, {panels,"retry","다시 시도"},
    {options|Privacy,"apply","적용"}, {options|Search,"reset","초기화"},
    {options|Privacy,"on","켜기"}, {options|Privacy,"off","끄기"},
    {options,"settings","설정"}, {options|Pause,"options","옵션"},
    {Settings,"account","계정"}, {Settings,"how to play","플레이 방법"},
    {Settings,"rate","평가"}, {Settings,"rate us","평가하기"},
    {Settings|Support,"help","도움말"}, {Settings|Support,"support","고객 지원"},
    {Settings,"soundtracks","사운드트랙"}, {Settings,"video","화면"},
    {Settings,"graphics","그래픽"}, {Settings,"menu music","메뉴 음악"},
    {Settings,"music offset (ms)","음악 보정 (ms)"}, {Settings,"music offset","음악 보정"},
    {Settings,"gameplay","게임 플레이"}, {Settings,"practice","연습"},
    {Settings,"editor","편집기"}, {Settings,"audio","오디오"},
    {Settings,"performance","성능"}, {Settings,"other","기타"},
    {Settings,"keys","키"}, {Settings,"keybinds","키 설정"},
    {Settings,"controls","조작"}, {Settings,"parental","보호자 설정"},
    {Settings|Parental,"parental controls","보호자 설정"},
    {Settings|Parental,"parent","보호자 설정"},
    {Parental,"disable","차단"}, {Parental,"levels","레벨"},
    {Parental,"wrong answer!","정답이 아니에요!"},
    {Parental,"enter","입력"},
    {Parental,"answer","답"}, {Parental,"submit","확인"},
    {Parental,"blocks all communication. only approved online levels.","모든 소통을 차단하고 승인된 온라인 레벨만 허용합니다."},
    {Parental,"no online levels or profiles. includes safe mode.","온라인 레벨과 프로필을 차단하고 안전 모드를 적용합니다."},
    {Settings|Pause|Game,"music","음악"}, {Settings|Pause|Game,"sfx","효과음"},
    {Settings|Pause|Game,"sound","소리"}, {Settings|Pause|Game,"effects","효과음"},
    {Settings|Pause|Game,"progress bar","진행 막대"}, {Settings|Pause|Game,"percentage","진행률"},
    {Settings|Pause|Game,"auto-retry","자동 재시도"},
    {Settings|Pause|Game,"auto-checkpoints","자동 체크포인트"},
    {Settings|Pause|Game,"show progress bar","진행 막대 표시"},
    {Settings|Pause|Game,"show percentage","진행률 표시"},
    {Settings|Pause|Game,"show time","시간 표시"},
    {Settings|Pause|Game,"practice music sync","연습 모드 음악 동기화"},
    {Settings|Pause|Game,"audio visualizer","오디오 시각화"},
    {Settings|Pause|Game,"show info label","정보 표시"},
    {Settings|Pause|Game,"disable checkpoints","체크포인트 끄기"},
    {Settings|Pause|Game,"show hitboxes","히트박스 표시"},
    {Settings|Pause|Game,"hitbox on death","사망 시 히트박스"},
    {Settings|Pause|Game,"platformer ui","플랫포머 UI"},
    {Settings|Pause|Game,"practice ui","연습 모드 UI"},
    {Settings|Pause|Game,"game options","게임 옵션"},
    {Settings|Pause|Game,"level options","레벨 옵션"},
    {Settings|Pause|Game,"low detail mode","저사양 모드"},
    {Settings|Pause|Game,"disable shake","화면 흔들림 끄기"},
    {Settings,"faster reset","빠른 재시작"},
    {Settings,"enable faster reset","빠른 재시작 켜기"},
    {Settings,"enable orb guide","점프링 가이드 켜기"},
    {Settings,"enable auto-checkpoints","자동 체크포인트 켜기"},
    {Settings,"enable quick checkpoints","빠른 체크포인트 켜기"},
    {Settings,"enable death effect","사망 효과 켜기"},
    {Settings,"enable normal music in editor","편집기 원곡 재생"},
    {Settings,"enable low detail","저사양 모드 켜기"},
    {Settings,"enable extra ldm","추가 저사양 모드 켜기"},
    {Settings,"click between steps","스텝 사이 입력"},
    {Settings,"click on steps","스텝에 맞춰 입력"},
    {Settings,"lock cursor in-game","게임 중 커서 고정"},
    {Settings,"flip 2-player controls","2인 조작 반전"},
    {Settings,"always limit controls","항상 조작 제한"},
    {Settings,"disable thumbstick","조이스틱 끄기"},
    {Settings,"disable auto creator controls","제작자 조작 자동 적용 끄기"},
    {Settings,"show cursor in-game","게임 중 커서 표시"},
    {Settings,"hide attempts","시도 횟수 숨기기"},
    {Settings,"flip pause button","일시 정지 위치 반전"},
    {Settings,"disable portal guide","포털 가이드 끄기"},
    {Settings,"orb guide","점프링 가이드"},
    {Settings,"disable orb scale","점프링 크기 변화 끄기"},
    {Settings,"disable trigger orb scale","트리거 링 크기 변화 끄기"},
    {Settings,"disable explosion shake","폭발 진동 끄기"},
    {Settings,"disable gravity effect","중력 효과 끄기"},
    {Settings,"default mini icon","기본 미니 아이콘"},
    {Settings,"switch spider teleport color","거미 순간이동 색상 전환"},
    {Settings,"switch dash fire color","대시 불꽃 색상 전환"},
    {Settings,"switch wave trail color","웨이브 잔상 색상 전환"},
    {Settings,"disable player trail","플레이어 잔상 끄기"},
    {Settings,"disable wave trail","웨이브 잔상 끄기"},
    {Settings,"hide playtest text","테스트 문구 숨기기"},
    {Settings,"hitbox trail on death","사망 시 히트박스 궤적"},
    {Settings,"hitbox trail highlight","히트박스 궤적 강조"},
    {Settings,"legacy pause progress","이전 일시 정지 진행률"},
    {Settings,"hide practice buttons","연습 버튼 숨기기"},
    {Settings,"no auto-checkpoints for start pos","시작 위치 자동 체크포인트 끄기"},
    {Settings,"quick-checkpoints","빠른 체크포인트"},
    {Settings,"skip death triggers","사망 트리거 건너뛰기"},
    {Settings,"normal music in editor","편집기 원곡 재생"},
    {Settings,"disable player hitbox","플레이어 히트박스 끄기"},
    {Settings,"show hitbox trail","히트박스 궤적 표시"},
    {Settings,"link controls","조작 연결"},
    {Settings,"disable paste state groups","상태 그룹 붙여넣기 끄기"},
    {Settings,"legacy move menu","이전 이동 메뉴"},
    {Settings,"swap move menu","이동 메뉴 교체"},
    {Settings,"disable zoom label","확대율 숨기기"},
    {Settings,"hitbox trail","히트박스 궤적"},
    {Settings,"disable anchor snap","기준점 맞춤 끄기"},
    {Settings,"disable pinch","두 손가락 확대 끄기"},
    {Settings,"hide center cross","중앙 십자선 숨기기"},
    {Settings,"change custom songs location","사용자 곡 위치 변경"},
    {Settings,"disable song alert","곡 알림 끄기"},
    {Settings,"no song limit","곡 수 제한 해제"},
    {Settings,"reduce quality (read info)","품질 낮추기 (설명 확인)"},
    {Settings,"audio fix 01","오디오 보정 01"},
    {Settings,"increase draw capacity","렌더링 한도 늘리기"},
    {Settings,"low detail","저사양 모드"}, {Settings,"extra ldm","추가 저사양 모드"},
    {Settings,"disable high object alert","오브젝트 수 경고 끄기"},
    {Settings,"increase maximum levels","최대 레벨 수 늘리기"},
    {Settings,"disable level saving","레벨 저장 끄기"},
    {Settings,"save gauntlets","건틀릿 저장"},
    {Settings,"disable shader anti-aliasing","셰이더 계단 현상 보정 끄기"},
    {Settings,"more comments","댓글 더 보기"}, {Settings,"load comments","댓글 불러오기"},
    {Settings,"new completed filter","새 완료 필터"},
    {Settings,"increase local levels per page","페이지당 로컬 레벨 늘리기"},
    {Settings,"manual level order","레벨 순서 직접 지정"},
    {Settings,"percentage decimals","진행률 소수점 표시"},
    {Settings,"show leaderboard percentage","순위표 진행률 표시"},
    {Settings,"confirm exit","나가기 확인"}, {Settings,"fast menu","빠른 메뉴"},
    {Settings,"disable auto-save platformer","플랫포머 자동 저장 끄기"},
    {Settings,"hide mod buttons","모드 버튼 숨기기"},
    {Settings,"scroll sensitivity","스크롤 감도"},
    {Settings,"buttons per row:","한 줄당 버튼 수:"}, {Settings,"button rows:","버튼 줄 수:"},
    {Video,"video options","화면 설정"}, {Video,"advanced video options","고급 화면 설정"},
    {Video,"fullscreen","전체 화면"}, {Video,"borderless","테두리 없음"},
    {Video,"quality","품질"}, {Video,"texture quality","텍스처 품질"},
    {Video,"windowed resolution","창 모드 해상도"}, {Video,"resolution","해상도"},
    {Video,"advanced","고급"}, {Video,"auto","자동"}, {Video,"low","낮음"},
    {Video,"medium","보통"}, {Video,"high","높음"}, {Video,"smooth fix","끊김 보정"},
    {Video,"show fps","FPS 표시"}, {Video,"v-sync","수직 동기화"},
    {Video,"vsync","수직 동기화"}, {Video,"unlock fps","FPS 제한 해제"},
    {Parental,"parental control","보호자 설정"}, {Parental,"safe mode","안전 모드"},
    {Parental,"offline mode","오프라인 모드"}, {Parental,"comments","댓글"},
    {Parental,"messaging","메시지"}, {Parental,"posts","게시물"},
    {Parental,"only curated","선별된 레벨만"},
    {Parental,"blocks all communication.","모든 소통을 차단합니다."},
    {Parental,"only approved online levels.","승인된 온라인 레벨만 허용합니다."},
    {Parental,"no online levels or profiles.","온라인 레벨과 프로필을 차단합니다."},
    {Parental,"includes safe mode.","안전 모드가 포함됩니다."},
    {options,"info","설명"}, {options,"confirm","확인"}, {options,"continue?","계속할까요?"},
    {options,"yes","예"}, {options,"no","아니요"}, {options,"warning","주의"},
    {options,"unavailable","사용 불가"}, {options,"more options","세부 설정"},
    {Settings,"soundtrack","사운드트랙"}, {Settings,"record","녹화"},
    {Settings,"menu","메뉴"}, {Settings,"game settings","게임 설정"},
    {Settings,"game","게임"}, {Settings,"general","일반"},
    {Settings,"visual","화면"}, {Settings,"visuals","화면 효과"},
    {Settings,"volume","음량"}, {Settings,"sound effects","효과음"},
    {Settings,"playtest","테스트"}, {Settings,"playtest music","테스트 음악"},
    {Settings,"auto retry","자동 재시도"}, {Settings,"auto checkpoints","자동 체크포인트"},
    {Settings,"enable link controls","조작 연결 켜기"}, {Settings,"enable normal music","원곡 재생"},
    {Settings,"normal music","원곡 재생"}, {Settings,"death effect","사망 효과"},
    {Settings,"hide practice attempts","연습 시도 횟수 숨기기"},
    {Settings,"do not...","누르지 마세요..."}, {Settings,"scroll","스크롤"},
    {Settings,"scroll speed","스크롤 속도"}, {Settings,"debug","디버그"},
    {Settings,"fmod debug","FMOD 디버그"}, {Settings,"clear plat. saves","플랫포머 기록 삭제"},
    {Settings,"clear platformer saves","플랫포머 저장 기록 삭제"},
    {Settings,"clear favorites","즐겨찾기도 삭제"}, {Settings,"clear","삭제"},
    {Settings,"backup saves","저장 기록 백업"}, {Settings,"no favorite saves in backup","즐겨찾기 백업 제외"},
    {Settings,"favorites:","즐겨찾기:"}, {Settings,"cleared","삭제 완료"},
    {Settings,"buttons per row","한 줄당 버튼 수"}, {Settings,"button rows","버튼 줄 수"},
    {Settings,"keybindings","키 설정"}, {Settings,"keybind settings","키 설정"},
    {Settings,"keyboard","키보드"}, {Settings,"controller","컨트롤러"},
    {Settings,"controller 1","컨트롤러 1"}, {Settings,"controller 2","컨트롤러 2"},
    {Settings,"edit keybind","키 변경"}, {Settings,"press keys...","키를 누르세요..."},
    {Settings,"press again to set","한 번 더 누르면 지정됩니다"},
    {Settings,"no match.","검색 결과 없음"}, {Settings,"search","검색"},
    {Settings,"export keybinds","키 설정 내보내기"}, {Settings,"import keybinds","키 설정 불러오기"},
    {Settings,"export","내보내기"}, {Settings,"import","불러오기"},
    {Settings,"reset keybinds","키 설정 초기화"}, {Settings,"bindings exported.","키 설정을 내보냈습니다."},
    {Settings,"global","전체"}, {Settings,"global controls","전체 조작 설정"},
    {Settings,"custom controls","사용자 조작 설정"}, {Settings,"creator controls","제작자 조작 설정"},
    {Settings,"custom level controls","레벨별 조작 설정"},
    {Settings,"player 1","플레이어 1"}, {Settings,"player 2","플레이어 2"},
    {Settings,"p1 move","1P 이동"}, {Settings,"p2 move","2P 이동"},
    {Settings,"p1 jump","1P 점프"}, {Settings,"p2 jump","2P 점프"},
    {Settings,"jump","점프"}, {Settings,"move left","왼쪽 이동"}, {Settings,"move right","오른쪽 이동"},
    {Settings,"restart","재시작"}, {Settings,"pause","일시 정지"},
    {Settings,"practice mode","연습 모드"}, {Settings,"normal mode","일반 모드"},
    {Settings,"place checkpoint","체크포인트 배치"}, {Settings,"delete checkpoint","체크포인트 삭제"},
    {Settings,"remove checkpoint","체크포인트 제거"}, {Settings,"exit","나가기"},
    {Settings,"width:","너비:"}, {Settings,"height:","높이:"}, {Settings,"scale:","크기:"},
    {Settings,"deadzone:","데드존:"}, {Settings,"radius:","반경:"},
    {Game,"enable cbs","스텝 사이 입력 켜기"}, {Game,"disable cbs","스텝 사이 입력 끄기"},
    {Game,"enable platformer saves","플랫포머 저장 켜기"},
    {Video,"windowed","창 모드"}, {Video,"borderless fullscreen","테두리 없는 전체 화면"},
    {Video,"vertical sync","수직 동기화"}, {Video,"fps bypass","FPS 제한 해제"},
    {Video,"fps limit","FPS 제한"}, {Video,"force smooth fix","끊김 보정 강제 적용"},
    {Parental,"disable comments","댓글 차단"}, {Parental,"disable posts","게시물 차단"},
    {Parental,"disable messaging","메시지 차단"}, {Parental,"only curated levels","선별된 레벨만 허용"},
    {Parental,"restoring privacy settings...","공개 범위 복원 중..."},
    {Parental,"updating privacy settings...","공개 범위 변경 중..."},
    {Parental,"privacy settings restored!","공개 범위를 복원했습니다!"},
    {Parental,"privacy settings updated!","공개 범위를 변경했습니다!"},
    {Parental,"update failed. the game will retry later.","변경 실패. 잠시 후 자동으로 다시 시도합니다."},
    {Account|Support,"yes","예"}, {Account|Support,"no","아니요"},
    {Account|Support,"open","열기"}, {Account|Support,"info","도움말"},
    {Account|Support,"warning","경고"}, {Account|Support,"confirm","확인"},
    {Account|Support,"delete","삭제"}, {Account,"account needed","계정 필요"},
    {Account,"too fast","잠시만요"}, {Account,"collect more","별이 더 필요해요"},
    {Account,"created","가입 완료"}, {Account,"login success","로그인 성공"},
    {Account,"login failed","로그인 실패"}, {Account,"backup failed","백업 실패"},
    {Account,"sync failed","불러오기 실패"}, {Account|Support|Form,"error","오류"},
    {Account,"account","계정"}, {Account|Form,"log in","로그인"},
    {Account|Form,"login","로그인"}, {Account|Form,"register","회원 가입"},
    {Account,"save","저장"}, {Account,"load","불러오기"},
    {Account,"help","도움말"}, {Account,"more","더 보기"},
    {Account,"account help","계정 도움말"}, {Account,"save data","데이터 저장"},
    {Account,"load data","데이터 불러오기"}, {Account,"refresh login","다시 로그인"},
    {Account,"manage account","계정 관리"}, {Account,"unlink account","계정 연결 해제"},
    {Account,"manage","관리"}, {Account,"unlink","연결 해제"},
    {Account,"login required","로그인 필요"}, {Account,"not logged in","로그인 안 됨"},
    {Account,"backup successful","저장 완료"}, {Account,"sync successful","불러오기 완료"},
    {Account,"linked to account:","연결된 계정:"},
    {Account,"create an account to back up and load your data from the cloud","계정을 만들면 클라우드에 저장하고 불러올 수 있어요."},
    {Account,"create an account to backup and sync your data","계정을 만들어 데이터를 저장하고 동기화하세요."},
    {Form,"submit","가입하기"},
    {Form,"minimum 8 characters","8자 이상 입력하세요."},
    {Form,"invalid characters","허용되지 않는 문자가 있습니다."},
    {Form,"too common","너무 흔한 비밀번호입니다."},
    {Form,"too short. minimum 3 characters","3자 이상 입력하세요."},
    {Form,"too short. minimum 6 characters","6자 이상 입력하세요."},
    {Form,"something went wrong.","오류가 발생했습니다."},
    {Form,"weak","약함"}, {Form,"good","보통"}, {Form,"strong","강함"}, {Form,"epic","매우 강함"},
    {Form,"username is already in use","이미 사용 중인 사용자명입니다."},
    {Form,"email is already in use","이미 사용 중인 이메일입니다."},
    {Form,"cannot use this email","사용할 수 없는 이메일입니다."},
    {Form,"username is invalid","올바른 사용자명을 입력하세요."},
    {Form,"password is invalid","올바른 비밀번호를 입력하세요."},
    {Form,"passwords do not match","비밀번호가 일치하지 않습니다."},
    {Form,"emails do not match","이메일이 일치하지 않습니다."},
    {Form,"password contains invalid characters","비밀번호에 허용되지 않는 문자가 있습니다."},
    {Form,"already linked to different account","이미 다른 계정에 연결되어 있습니다."},
    {Form,"already linked to different steam account","이미 다른 Steam 계정에 연결되어 있습니다."},
    {Form,"account has been disabled","계정이 비활성화되었습니다."},
    {Form,"contact robtop support for more info","자세한 내용은 RobTop 고객 지원에 문의하세요."},
    {Form,"register account","회원 가입"}, {Form,"username: (shown to other players)","사용자명 (다른 사람에게 표시)"},
    {Form,"username:","사용자명:"}, {Form,"username","사용자명"},
    {Form,"password:","비밀번호:"}, {Form,"password","비밀번호"},
    {Form,"confirm password:","비밀번호 확인:"}, {Form,"confirm password","비밀번호 확인"},
    {Form,"email:","이메일:"}, {Form,"email","이메일"},
    {Form,"verify email:","이메일 확인:"}, {Form,"verify email","이메일 확인"},
    {Form,"forgot username","사용자명 찾기"}, {Form,"forgot password","비밀번호 찾기"},
    {Form,"login failed","로그인 실패"}, {Form,"login success","로그인 성공"},
    {Privacy,"account settings","계정 설정"}, {Privacy,"direct messages:","개인 메시지:"},
    {Privacy,"direct messages","개인 메시지"}, {Privacy,"friend requests:","친구 요청:"},
    {Privacy,"friend requests","친구 요청"}, {Privacy,"group invites:","그룹 초대:"},
    {Privacy,"group chats","그룹 채팅"}, {Privacy,"show comment history to:","댓글 기록 공개 범위:"},
    {Privacy,"friends only","친구만"}, {Privacy,"friends","친구"}, {Privacy,"all","전체"},
    {Privacy,"everyone","모두"}, {Privacy,"none","비공개"},
    {Privacy,"social links","소셜 링크"}, {Privacy,"save","저장"},
    {Support,"faq","자주 묻는 질문"}, {Support,"quests","퀘스트"}, {Support,"gauntlets","건틀릿"}, {Support,"map packs","맵 팩"},
    {Support,"lists","리스트"}, {Support,"rated lists","평가된 리스트"},
    {Support,"friend requests","친구 요청"}, {Support,"friend request","친구 요청"},
    {Support,"comment rules","댓글 규칙"}, {Support,"recall","다시 열기"},
    {Support,"chest","상자"}, {Support,"the safe","금고"},
    {Support,"open link","링크 열기"}, {Support,"open youtube","YouTube 열기"},
    {Support,"support links","고객 지원 링크"}, {Support,"editor guide","편집기 가이드"},
    {Support,"rating system","평가 기준"}, {Support,"leaderboards","순위표"},
    {Support,"low detail mode","저사양 모드"}, {Support,"ldm","저사양 모드"},
    {Support,"links","링크"}, {Support,"contact","문의"},
    {Support,"clone level","레벨 복사"}, {Support,"clone list","리스트 복사"},
    {Support,"clone","복사"}, {Support,"copy","복사"}, {Support,"move","이동"},
    {Support,"move to top","맨 위로 이동"}, {Support,"move to bottom","맨 아래로 이동"},
    {Support,"delete level","레벨 삭제"}, {Support,"delete list","리스트 삭제"},
    {Support,"remove server level","서버에서 레벨 삭제"}, {Support,"remove server list","서버에서 리스트 삭제"},
    {Support,"remove","삭제"}, {Support,"delete failed","삭제 실패"},
    {Support,"level deleted","레벨 삭제 완료"}, {Support,"list deleted","리스트 삭제 완료"},
    {Support,"unrate","평가 취소"}, {Support,"unrate level","레벨 평가 취소"}, {Support,"unrate list","리스트 평가 취소"},
    {Support,"privacy","개인정보 처리방침"}, {Support,"tos","이용 약관"},
    {Support,"req","권한 요청"}, {Support,"send email","이메일 보내기"},
    {Stats,"stats","통계"}, {Stats,"total jumps:","총 점프:"}, {Stats,"total attempts:","총 시도:"},
    {Stats,"completed levels:","완료한 레벨:"}, {Stats,"completed online levels:","완료한 온라인 레벨:"},
    {Stats,"completed weekly demons:","완료한 위클리 데몬:"},
    {Stats,"completed daily levels:","완료한 데일리 레벨:"}, {Stats,"completed demon levels:","완료한 데몬:"},
    {Stats,"collected stars:","모은 별:"}, {Stats,"collected moons:","모은 달:"},
    {Stats,"collected secret coins:","모은 비밀 코인:"}, {Stats,"collected user coins:","모은 유저 코인:"},
    {Stats,"completed map packs:","완료한 맵 팩:"}, {Stats,"completed gauntlets:","완료한 건틀릿:"},
    {Stats,"players destroyed:","파괴한 플레이어:"}, {Stats,"liked/disliked levels:","좋아요 및 싫어요:"},
    {Stats,"rated levels:","평가한 레벨:"}, {Stats,"total orbs collected:","모은 오브:"},
    {Stats,"collected diamonds:","모은 다이아몬드:"}, {Stats,"collected list rewards:","받은 목록 보상:"},
    {Stats,"completed insane levels:","완료한 인세인:"},
    {Pause|OfficialPage,"normal mode","일반 모드"}, {Pause|OfficialPage,"practice mode","연습 모드"},
    {Pause,"resume","계속하기"}, {Pause,"restart","재시작"}, {Pause,"exit","나가기"},
    {Pause,"best","최고 기록"}, {Pause,"best time","최고 시간"},
    {Search,"2-player","2인 모드"}, {Search,"2-players","2인 모드"},
    {Search,"2-player mode","2인 모드"}, {Search,"2 players","2인 모드"},
    {Search,"2 player","2인 모드"}, {Search,"2p","2인 모드"},
    {Search,"search","검색"}, {Search,"quick search","빠른 검색"},
    {Search,"downloads","다운로드"}, {Search,"likes","좋아요"},
    {Search,"awarded","별 획득"}, {Search,"followed","팔로우"},
    {Search,"filters","필터"}, {Search,"clear filters","필터 초기화"},
    {Search,"advanced options","고급 옵션"}, {Search,"uncompleted","미완료"},
    {Search,"completed","완료"}, {Search,"coins","코인"}, {Search,"no star","별 없음"},
    {Search,"recent","최신"}, {Search,"trending","인기"}, {Search,"featured","추천"},
    {Search,"friends","친구"}, {Search,"lists","목록"}, {Search,"levels","레벨"},
    {Search,"original","기본 곡"}, {Search,"custom","사용자 곡"},
    {Search,"demon filter","데몬 필터"}, {Search,"legendary","전설"}, {Search,"mythic","신화"},
    {Creator,"create","만들기"}, {Creator,"saved","보관함"}, {Creator,"search","검색"},
    {Creator,"scores","순위표"}, {Creator,"quests","퀘스트"}, {Creator,"daily","데일리"},
    {Creator,"weekly","위클리"}, {Creator,"event","이벤트"}, {Creator,"featured","추천"},
    {Creator,"lists","목록"}, {Creator,"paths","힘의 길"}, {Creator,"versus","대전"},
    {SkipDialog,"skip level","레벨 건너뛰기"}, {SkipDialog,"skip","건너뛰기"},
    {SkipDialog,"cancel","취소"}, {SkipDialog,"no","아니요"}, {SkipDialog,"yes","예"},
    {QuitDialog,"quit game","게임 종료"}, {QuitDialog,"exit game","게임 종료"},
    {QuitDialog,"are you sure you want to quit?","게임을 종료할까요?"},
    {QuitDialog,"yes","예"}, {QuitDialog,"no","아니요"}, {QuitDialog,"cancel","취소"},
    {QuitDialog,"quit","종료"}, {QuitDialog,"exit","종료"},
    {Creator,"gauntlets","건틀릿"}, {Creator,"map packs","맵 팩"}, {Creator,"map","지도"}
};

inline std::string normalize(std::string_view s,bool lower=true) {
    std::string out;
    bool gap=false;
    for(unsigned char c:s) {
        if(c==' ' || c=='\t' || c=='\n' || c=='\r') { gap=!out.empty();continue; }
        if (gap) out+=' ';
        gap=false;
        out+=char(lower && c>='A' && c<='Z' ? c+32 : c);
    }
    return out;
}
// Keep two-line options readable. Count code points, not bytes.
inline std::string wrap(std::string_view raw,std::string text) {
    if(raw.find_first_of("\r\n")==raw.npos || text.find('\n')!=text.npos) return text;
    auto chars=[](unsigned char c){return (c&0xc0)!=0x80;};
    int total=std::count_if(text.begin(),text.end(),chars);
    if(total<7) return text;
    auto best=text.npos;
    int distance=total, pos=0;
    for(size_t i=0;i<text.size();++i) {
        if(text[i]==' ') {
            int left=pos, right=total-pos-1;
            int delta=left>right?left-right:right-left;
            if(left>=2 && right>=2 && delta<distance) { best=i; distance=delta; }
        }
        if(chars(text[i])) ++pos;
    }
    if(best!=text.npos) text[best]='\n';
    return text;
}

// Only remove the color codes used by the stock option descriptions.
// An unknown tag, different number or extra sentence must not match.
inline std::string plainSettingsText(std::string_view raw,bool lower) {
    if(raw.find('<')==raw.npos) return normalize(raw,lower);
    std::string plain;
    for(size_t i=0; i<raw.size();) {
        if(raw[i]=='<' && i+4<=raw.size()) {
            auto t=raw.substr(i,4);
            if(t=="</c>" || (t.starts_with("<c") && t[2]>='a' && t[2]<='z' && t[3]=='>')) {
                i+=4;
                continue;
            }
        }
        plain+=raw[i++];
    }
    return normalize(plain,lower);
}

inline std::string settingsKey(std::string_view raw) {
    return plainSettingsText(raw,true);
}

inline std::string_view profileAlert(std::string_view title,std::string_view raw) {
    auto body=plainSettingsText(raw,false);
    for(auto const& entry:profiles::alerts)
        if(entry.title==title && body==entry.source) return entry.text;
    return {};
}

inline std::string settingTranslation(std::string_view key) {
    return std::string(phraseIndex<settingHelp>.find(key));
}

inline std::string achievementCondition(std::string_view raw,bool multiline) {
    auto key=secret::plain(raw);
    if(key=="A secret is required" || key=="A hidden treasure is required")
        return icons::active.translate(key);
    for(auto const& line:secret::achievements)
        if(key==line.key) return std::string(line.text);
    return officialCondition(raw,multiline);
}

inline std::string translate(Screen screen,std::string_view raw) {
    // The game reuses Submit and Epic across unrelated dialogs.
    if(screen==LoginForm) {
        if(normalize(raw)=="submit") return "로그인";
        screen=Form;
    }
    if(screen==FormPrompt) {
        auto key=normalize(raw);
        if(key=="username" || key=="password" || key=="confirm password" ||
           key=="email" || key=="verify email") return translate(Form,key);
        return {};
    }
    if(screen==ReportAction) return normalize(raw)=="submit" ? "신고하기" : translate(Social,raw);
    if(screen==RatingDialog) {
        auto key=settingsKey(raw);
        if(key=="submit") return "제출";
        if(key=="suggest rating") return "평점 제안";
        if(key=="advisor: rate demon") return "평가자: 데몬 난이도 평가";
        if(key=="rate stars") return "별 평가";
        if(key=="rate moons") return "달 평가";
        if(key=="advisor: suggest stars") return "평가자: 별 제안";
        if(key=="advisor: suggest moons") return "평가자: 달 제안";
        return translate(LevelData,raw);
    }
    if(screen==MultiProfile) return profiles::control(raw);
    if(screen&socialScreens) {
        using S=social::Scope;
        return social::translate(screen==SocialFriends?S::Friends:screen==SocialPrivacy?S::Privacy:
            screen==SocialPrompt?S::Prompt:screen==SocialRow?S::Row:screen==SocialNotice?S::Notice:
            screen==SocialAlert?S::Alert:screen==SocialInfo?S::Info:screen==SocialPost?S::Post:S::Panel,raw);
    }
    if(screen==EditorListAction) return normalize(raw)=="view" ? "보기" : "";
    if(screen==BrowserAction) {
        auto key=normalize(raw);
        if(key=="get it" || key=="get it!") return "다운로드";
        if(key=="view") return "플레이";
        return {};
    }
    if(screen==BrowserTitle) {
        // The optional folder suffix is user data. Preserve spelling and case.
        auto suffix=raw.find(" (");
        if(suffix!=raw.npos && !raw.ends_with(')')) return {};
        auto key=normalize(raw.substr(0,suffix));
        if(key=="map packs" && suffix==raw.npos) return "맵 팩";
        if(key=="online levels" && suffix==raw.npos) return "온라인 레벨";
        if((key=="hyped" || key=="hyped levels") && suffix==raw.npos)
            return std::string(level::lookup(level::data,"hyped"));
        if(key!="my levels" && key!="my online levels") return {};
        std::string title=key=="my levels" ? "내 레벨" : "내 온라인 레벨";
        if(suffix!=raw.npos) title+=raw.substr(suffix);
        return title;
    }
    if(screen==SearchPrompt) {
        auto key=normalize(raw);
        if(key=="enter a level, user or id") return "레벨명, 유저명 또는 ID 입력";
        if(key=="enter a list or id") return "리스트명 또는 ID 입력";
        if(key=="enter song id") return "곡 ID 입력";
        return {};
    }
    if(screen==AdvancedSearch) {
        auto key=settingsKey(raw);
        // Normal here selects official songs, not the Normal difficulty.
        if(key=="normal") return "기본 곡";
        if(key=="original") return "원본";
        return translate(Search,key);
    }
    if(screen==SecretRoom) return secret::translate(raw);
    if(screen==IconCondition) return icons::active.translate(raw);
    if(screen==EditorPause || screen==EditorSong) {
        if(raw.empty() || raw.size()>320) return {};
        auto key=settingsKey(raw);
        return screen==EditorSong ? editorPause::song(key) : editorPause::translate(key,raw);
    }
    if(screen==ListRewards || screen==PathPage) {
        if(raw.empty() || raw.size()>512) return {};
        auto key=settingsKey(raw);
        return screen==ListRewards ? listRewards(key) : pathPage(key);
    }
    if(screen==GauntletTitle || screen==TimedTitle) {
        if(raw.size()>96) return {};
        auto key=settingsKey(raw);
        return screen==GauntletTitle ? gauntletTitle(key) : timedTitle(key);
    }
    if(screen==Versus) {
        if(raw.empty() || raw.size()>1024) return {};
        auto entire=versus::translate(settingsKey(raw));
        if(!entire.empty() || raw.find('\n')==raw.npos) return entire;
        // A dialog can put several independent messages into the same label.
        // Keep the original if even one line is unknown.
        std::string result;
        while(!raw.empty()) {
            auto pos=raw.find('\n');
            auto line=settingsKey(raw.substr(0,pos));
            if(!line.empty()) {
                auto text=versus::translate(line);
                if(text.empty()) return {};
                result+=text;
            }
            if(pos==raw.npos) break;
            if(!result.empty()) result+='\n';
            raw.remove_prefix(pos+1);
        }
        return result;
    }
    if(screen==LevelHelp) {
        if(raw.size()>2048) return {};
        auto key=settingsKey(raw);
        if(auto text=level::lookup(level::guides,key); !text.empty()) return std::string(text);
        if(key=="rating guide" || key=="rate difficulty" || key=="level stats" ||
           key=="level info" || key=="list info" || key=="high objects" || key=="unverified coins")
            return std::string(level::lookup(level::data,key));
        if(key.find(':')!=key.npos) return level::translate(key,raw,true);
        return {};
    }
    if(screen==LevelData || screen==LevelRecord || screen==LevelRow) {
        if(raw.size()>320) return {};
        auto key=settingsKey(raw);
        if(screen==LevelRow && level::lookup(level::lengths,key).empty() &&
           level::lookup(level::difficulties,key).empty() && !key.starts_with("rev. ") &&
           !key.starts_with("version:") && !key.starts_with("length:") &&
           key!="verified" && key!="unverified" && key!="uploaded") return {};
        return level::translate(key,raw,screen==LevelRecord);
    }
    if(screen==Trigger || screen==TriggerHelp) return triggerTranslation(raw,screen==TriggerHelp);
    if(screen==Bindings) {
        if(raw.size()>640) return {};
        auto key=normalize(raw);
        if(auto text=phraseIndex<keyActions>.find(key); !text.empty()) return std::string(text);
        screen=Settings;
    }
    bool settings=(screen & options) || screen==HelpBody;
    if(raw.empty() || raw.size()>(settings ? 640u : 160u)) return {};
    if(screen==Condition) return achievementCondition(raw,raw.find_first_of("\r\n")!=raw.npos);
    if(screen==Unlock) return officialUnlock(raw,raw.find_first_of("\r\n")!=raw.npos);
    constexpr std::string_view linked="Linked to account: ";
    if(screen==Account && raw.starts_with(linked)) {
        auto username=raw.substr(linked.size());
        if(username.empty() || username.size()>32 || username.find_first_of("<>\r\n")!=username.npos) return {};
        return "연결된 계정: "+std::string(username);
    }
    auto key=(settings || screen==QuitDialog) ? settingsKey(raw) : normalize(raw);
    if((screen==HelpBody || screen==Parental) && key=="this feature is disabled by parental controls.")
        return "보호자 설정으로 차단된 기능입니다.";
    if(screen==HelpBody) return settingTranslation(key);
    if(settings) {
        auto help=settingTranslation(key);
        if(!help.empty()) return help;
    }
    std::string extra;
    if(screen==Stats) {
        auto colon=key.find(':');
        if(colon!=key.npos && colon+1<key.size()) {
            auto count=key.substr(colon+1);
            if(count.find_first_not_of(" 0123456789,./")!=count.npos) return {};
            extra=" "+count.substr(count.front()==' ');
            key.resize(colon+1);
        }
    }
    if(auto text=phraseIndex<phrases>.find(key,screen); !text.empty()) {
        std::string result(text);
        result+=extra;
        return result;
    }
    if(screen==Search || screen==Pause || screen==OfficialPage)
        return level::translate(settingsKey(raw),raw,screen!=Search);
    // The same controls can appear in the main settings and pause menus.
    if(screen==Game) return std::string(phraseIndex<phrases>.find(key,Settings));
    return {};
}
}
