#include "../src/versus-layout.hpp"
#include "../src/difficulty.hpp"
#include "../src/level-style.hpp"
#include "../src/translations.hpp"
#include "../src/mod-ui.hpp"
#include "../src/popup-text.hpp"
#include "../src/versus-ranked.hpp"
#include "../src/creator-band.hpp"
#include "../src/titles.hpp"
#include "../src/gdkp.hpp"
#include "../src/gddp-art.hpp"
#include <KoreanText/Text.hpp>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <set>

int main() {
    using namespace ko;
    {
        using modui::RadarUI;
        std::set<std::string_view> keys;
        for(auto entry:radar::labels) {
            if(!keys.insert(entry.source).second || entry.text.empty() ||
               modui::translate(RadarUI,entry.source)!=entry.text) return 181;
        }
        for(auto entry:radar::settings)
            if(modui::translate(RadarUI,entry.source)!=entry.text) return 182;
        for(auto entry:radar::errors)
            if(radar::dialog("Update stopped",std::string(entry.source)+"\nThe installed file was kept.")!=
               std::string(entry.text)+"\n기존 설치 파일은 그대로 유지했어요.") return 183;
        if(radar::translate("2 updates  /  63 linked mods  /  3 waiting for API reset")!="업데이트 2개  /  연결된 모드 63개  /  API 한도 초기화 대기 3개" ||
           radar::translate("0 updates  /  1 linked mods")!="업데이트 0개  /  연결된 모드 1개" ||
           radar::translate("Checking releases...   16 sources left")!="릴리스 확인 중...  저장소 16개 남음" ||
           radar::translate("Updating Ab.Test...")!="Ab.Test 업데이트 중..." ||
           radar::translate("HTTP 404")!="HTTP 오류 404" ||
           !radar::translate("2 updates  /  XY linked mods").empty() ||
           !radar::translate("GH  A/B").empty() || !radar::translate("v1.0.0 -> v1.1.0").empty()) return 184;
        if(radar::notification("Release Radar: 1 update in Geode").empty() ||
           radar::notification("Release Radar: 20 updates in Geode").empty() ||
           !radar::notification("Other: 1 update in Geode").empty()) return 185;
        for(auto host:{"github.com","gitlab.com"}) {
            std::string url=std::string("https://")+host+"/Team/Repo";
            auto body="<cy>My.Mod</c>  v1.0.0 -> <cg>v2.0.0</c>\n"+url+"\nThis release runs external code. Only install it if you\ntrust this source.\n";
            auto text=radar::dialog("External update",body+"SHA-256 will be checked.");
            if(!text.contains(url) || !text.contains("<cy>My.Mod</c> v1.0.0 -> <cg>v2.0.0</c>") ||
               !text.contains("SHA-256") || !text.contains("신뢰") ||
               !radar::dialog("External update",body+"<cr>No publisher checksum.</c>").contains("<cr>배포자") ||
               !radar::dialog("Another update",body+"No publisher checksum.").empty() ||
               !radar::dialog("External update",body+"Unknown warning.").empty()) return 186;
        }
        if(!radar::dialog("Restart","Restart now?").empty() ||
           radar::dialog("Restart","Restart Geometry Dash to load your updates?").empty() ||
           !radar::failure("Required by Some.Mod at another version.").contains("Some.Mod") ||
           !radar::failure("Missing or incompatible dependency: Ab.C").contains("Ab.C") ||
           !radar::failure("Conflicts with Ab.C").contains("Ab.C")) return 187;
        std::cout<<"Verified Release Radar controls, statuses, alerts, settings and source preservation.\n";
    }
    {
        std::set<std::string_view> controls, alerts;
        for(auto [source,text]:profiles::controls) {
            if(!controls.insert(source).second || text.empty() || translate(MultiProfile,source)!=text) return 171;
        }
        for(auto [title,body,text]:profiles::alerts) {
            if(!alerts.insert(body).second || text.empty() || profileAlert(title,body)!=text ||
               !profileAlert("Other mod",body).empty() || !profileAlert(title,std::string(body)+" extra").empty()) return 172;
        }
        if(profileAlert("Multi Profiles","Choose <cg>Select</c> and then <cy>Restart</c> to switch\nprofiles. Use the trash can to restore deleted profiles.").empty() ||
           !profileAlert("Trash","Restart to switch, or select Playing to cancel.").empty() ||
           translate(MultiProfile,"Main   Playing")!="메인   사용 중" ||
           translate(MultiProfile,"#12   Next launch")!="12번   다음 실행" ||
           translate(MultiProfile,"#3   Check!")!="3번   확인 필요!" ||
           translate(MultiProfile,"#8")!="8번" ||
           !translate(MultiProfile,"#3Player   Playing").empty() ||
           !translate(MultiProfile,"Main   Player").empty() ||
           !translate(Account,"Multi Profiles").empty()) return 173;
        for(auto name:{"Delete","Guest","Main","Locked","Select","Trash","Added","내 프로필"}) {
            if(profiles::rowLabel(name,false,true)) return 174;
        }
        if(!profiles::rowLabel(" ",true,true) || !profiles::rowLabel("Locked",true,false) ||
           !profiles::rowLabel("Guest",false,false) || profiles::rowLabel("Select",false,false)) return 175;
        std::cout<<"Verified "<<controls.size()<<" Multi Profile controls, "<<alerts.size()<<" alerts, slot states and name isolation.\n";
    }
    {
        auto expand=[](std::string_view pattern) {
            std::string text(pattern);
            for(auto [key,value]:{std::pair{"{name}","User_80"},{"{n}","12"}}) {
                for(auto pos=text.find(key);pos!=text.npos;pos=text.find(key))
                    text.replace(pos,std::string_view(key).size(),value);
            }
            return text;
        };
        auto check=[&](Screen screen,auto const& entries) {
            std::set<std::string_view> seen;
            bool ok=true;
            for(auto [key,text]:entries) {
                if(!seen.insert(key).second || text.empty() || translate(screen,expand(key))!=expand(text)) {
                    std::cerr<<"Social translation mismatch: "<<key<<"\n";
                    ok=false;
                }
            }
            return ok;
        };
        if(!check(Social,social::controls) || !check(SocialAlert,social::dialogs)) return 150;
        for(auto [screen,raw,want]:std::initializer_list<std::tuple<Screen,std::string_view,std::string_view>>{
            {SocialPost,"Submit","올리기"},{SocialPost,"SUBMIT","올리기"},
            {SocialPost,"Cancel","취소"},{SocialPrompt,"Submit",""},{Social,"Submit",""},
            {SocialInfo,"<cy>Stars:</c> 1,008","<cy>별:</c> 1,008"},
            {SocialInfo,"Friend Req.: Messages","<cg>친구 요청:</c> 메시지 허용"},
            {SocialInfo,"Messages",""},{SocialPrivacy,"Me","나만"},
            {SocialPrivacy,"Update","적용"},{SocialInfo,"Account ID: 123","<cr>계정 ID:</c> 123"},
            {SocialFriends,"Total Friends: 31","전체 친구: 31"},
            {SocialFriends,"A-Z","이름순"},{SocialPrivacy,"None","비공개"},
            {SocialPrompt,"Search","검색"},{Social,"1 to 5 of 8","전체 8개 중 1~5"},
            {Social,"To: MyUser_01","받는 사람: MyUser_01"},
            {SocialRow,"2 months ago","2개월 전"},{SocialNotice,"First Follower!","첫 팔로워!"},
            {SocialNotice,"Someone is now <cy>following</c> you!","새 <cy>팔로워</c>가 생겼습니다!"},
            {SocialNotice,"Name_1 uploaded a new level: My Level!","Name_1님의 새 레벨 · My Level!"},
            {SocialAlert,"<cy>Stars:</c> 1,000\nMoons: 22 Discord: @Me.80","별: 1,000\n달: 22\n디스코드: @Me.80"},
            {SocialAlert,"Delete this conversation? 1 DM will be cleared. Your message history will be permanently deleted. 2 pending requests will be cancelled.",
                "이 대화를 삭제할까요?\n개인 대화 1개의 메시지 기록이 영구 삭제됩니다.\n대기 중인 요청 2개가 취소됩니다."},
            {SocialAlert,"Delete this conversation? Unknown warning.",""},
            {SocialRow,"Friends",""},{SocialRow,"Accept",""},{SocialNotice,"Send",""},
            {SocialAlert,"Friends",""},{Social,"From: My private message",""},{SocialNotice,"Unknown server text",""}
        }) if(translate(screen,raw)!=want) {
            std::cerr<<"Social context mismatch: "<<raw<<"\n"; return 151;
        }
        std::cout<<"Verified "<<std::size(social::controls)<<" social controls and "
            <<std::size(social::dialogs)<<" dialogs.\n";
    }
    {
        std::set<std::string_view> lines;
        auto substitute=[](std::string_view raw) {
            std::string result(raw);
            for(auto [tag,value]:{std::pair{"{name}","MixedUser_80"}, {"{n}","0012"}, {"{n}","50"}}) {
                auto pos=result.find(tag);
                if(pos!=result.npos) result.replace(pos,std::string_view(tag).size(),value);
            }
            return result;
        };
        for(auto [en,kr]:secret::lines) {
            if(!lines.insert(en).second || kr.empty() || translate(SecretRoom,substitute(en))!=substitute(kr)) {
                std::cerr<<"Secret room translation mismatch: "<<en<<"\n";
                return 133;
            }
        }
        std::set<std::string_view> rewards;
        for(auto [en,kr]:secret::achievements) {
            if(!rewards.insert(en).second || kr.empty() || translate(Condition,en)!=kr ||
               !translate(SecretRoom,en).empty()) return 135;
        }
        if(achievementCondition("Stole the Vault\nKeepers icon",true)!="금고지기의 아이콘을 훔쳤습니다" ||
           !translate(Condition,"Enter Code").empty()) return 136;
        std::cout<<"Verified "<<rewards.size()<<" scoped secret achievements.\n";
        if(!secret::room("SecretLayer5") || !secret::room("SecretRewardsLayer") ||
           secret::room("CustomSecretLayer") || secret::room("SecretNumberLayer") ||
           translate(SecretRoom,"<cl>Go home</c> <d030>SomeUser.").find("SomeUser")==std::string::npos ||
           translate(SecretRoom,"Scan complete.\nDiamonds: <cc>67</c>, Required: <cy>500</c>").find("500개")==std::string::npos ||
           translate(SecretRoom,"You<d020> have<d040> no<d030> power<d010> here")!="여기선 네 힘도 소용없다" ||
           translate(SecretRoom,"<cr>Now.<d030>.<d030>.<d030> </c><i050><s260><cr>BEGONE!</c></s></i>").empty() ||
           translate(SecretRoom,"I call it \"The Challenge\"").find("The Challenge")==std::string::npos ||
           !translate(SecretRoom,"Go home <unknown>SomeUser.").empty() ||
           !translate(SecretRoom,"123 456 789").empty() || !translate(SecretRoom,"Unrelated text").empty() ||
           !translate(Account,"What am I?").empty() || !translate(Settings,"Chamber of Time").empty()) return 134;
        std::cout<<"Verified "<<lines.size()<<" secret room strings, timing tags, names and key counts.\n";
    }
    {
        using namespace ko::modui;
        if(!connectionLabel("conn-state-label") || !connectionLabel("dankmeme.globed2/conn-state-label") ||
           connectionLabel("other/conn-state-label")) return 122;
        ConnectionText connection;
        for(auto [state,expected]:{std::pair<View,View>{"DNS Resolving...","서버 주소 확인 중..."},
            {"Pinging server...","응답 시간 확인 중..."},{"Connecting...","접속 중..."},
            {"Authenticating...","인증 중..."},{"Disconnecting...","연결 해제 중..."},
            {"Reconnecting...","재접속 중..."}}) {
            for(int frame=0;frame<60;++frame) {
                std::string label(state);
                if(connection.refresh(label)!=(frame==0)) return 123;
                label=connection.translated;
                if(label!=expected || connection.refresh(label)) return 124;
            }
        }
        if(!connection.refresh("Unknown state") || !connection.translated.empty()) return 125;
        for(auto row:ko::modui::entries) {
            if(settingsKey(row.key)!=row.key || row.text.empty()) {
                std::cerr<<"Bad mod UI entry: "<<row.key<<"\n";
                return 115;
            }
            for(auto d:{GeodeUI,GlobedUI,FilterTags,QolUI,MegaUI}) if(((row.scope==Both && (d==GeodeUI || d==GlobedUI || d==FilterTags)) || row.scope==d) && modui::translate(d,row.key)!=row.text) {
                std::cerr<<"Mod UI mismatch: "<<row.key<<"\n";
                return 116;
            }
        }
        if(root("NXLayer","")!=MegaUI || root("tabcore::Menu","")!=MegaUI ||
           root("CCLayer","absolllute.megahack/menu")!=MegaUI || root("other::NXLayer","")!=None ||
           !blocked("tabcore::Input","") || !blocked("NXEditLabel","") ||
           modui::translate(MegaUI,"Launch Mega Hack")!="Mega Hack 열기" ||
           modui::translate(MegaUI,"Gravity Portals")!="중력 포털" ||
           modui::translate(MegaUI,"Click Between Steps")!="스텝 사이 클릭" ||
           modui::translate(MegaUI,"기존 한글 유지")!="기존 한글 유지" ||
           modui::translate(MegaUI,"스탭에서 클릭")!="스텝에 맞춰 클릭" ||
           !modui::translate(GlobedUI,"기존 한글 유지").empty() ||
           !hasHangul("A가B") || !hasHangul("힣") || hasHangul("日本語") || hasHangul("Русский") ||
           modui::translate(MegaUI,"Mirror Speed")!="화면 반전 속도" ||
           modui::translate(MegaUI,"<cy>Reset Volume</c>")!="음량 초기화" ||
           !modui::translate(QolUI,"Launch Mega Hack").empty() ||
           !modui::translate(MegaUI,"Unknown Profile").empty()) return 142;
        if(root("qolmod::ModuleInfoAlert","")!=QolUI || root("AndroidUI","")!=QolUI ||
           root("CategoryTabSprite","")!=QolUI || root("Other::ModuleNode","")!=None ||
           root("ModuleNode","",false)!=None || root("TextLabelNode","")!=None ||
           !blocked("CCTextInputNode","") || !blocked("CCLabelBMFont","level-name") ||
           !modui::translate(GlobedUI,"Hitbox Trail").empty() ||
           !modui::translate(QolUI,"Autoconnect").empty()) return 140;
        if(modui::translate(QolUI,"<cg>Safe Mode</c>")!="안전 모드" ||
           modui::translate(QolUI,"Show Hitboxes On Death")!="사망 시 히트박스 표시" ||
           modui::translate(QolUI,"Disables all level\nprogress and stats")!="레벨 진행도와 통계가 기록되지 않습니다." ||
           modui::translate(QolUI,"Are you sure you want to|<cr>restart this level</c>?")!="이 레벨을 다시 시작할까요?" ||
           modui::translate(QolUI,"<cc>Noclip</c> enabled (42.50%)")!="노클립 켜짐 (42.50%)" ||
           modui::translate(QolUI,"Speedhack set to 1.75x")!="속도를 1.75x로 설정" ||
           modui::translate(QolUI,"Are you sure you want to uncomplete <cc>MiXeD 7</c>.\nThis <cr>cannot be undone</c>")!="MiXeD 7의 클리어 기록을 지울까요?\n되돌릴 수 없습니다." ||
           !modui::translate(QolUI,"Noclip enabled (bad%)").empty() ||
           !modui::translate(QolUI,"Noclip level by User").empty()) return 141;
        auto dialog=root("globed::CustomFLAlert","");
        if(dialog!=GlobedUI || root("OtherMod::CustomFLAlert","")!=None ||
           root("CustomFLAlert","")!=None || root("FLAlertLayer","")!=None ||
           modui::translate(dialog,"Autoconnect").empty() ||
           modui::translate(dialog,"Automatically connect to <cj>Globed</c> when launching the game, if you were connected the last time.").empty() ||
           modui::translate(dialog,"Ok")!="확인" || !modui::translate(dialog,"Other mod help").empty()) return 130;
        auto visibility=modui::translate(dialog,"When disabled (gray with ❌ icon), other players won't be able to see you in levels.");
        if(visibility.empty() || visibility!=modui::translate(dialog,"When disabled (gray with :x: icon), other players won't be able to see you in levels.") ||
           modui::translate(dialog,"Room ID: 008\nOwner ID: 17\nOriginal owner ID: 4321")!="방 ID: 008\n방장 ID: 17\n최초 방장 ID: 4321" ||
           !modui::translate(dialog,"Room ID: 8\nOwner ID: Name\nOriginal owner ID: 4321").empty()) return 131;
        auto safety=modui::translate(dialog,"<cy>Safe mode</c> is <cr>enabled</c> due to the following settings: <cy>2-Player Mode, Collision, Switcheroo</c>.\n\n"
            "You won't be able to make progress on levels while these settings are enabled.");
        auto collision=modui::translate(dialog,"While enabled, players can collide with each other.\n\n"
            "<cy>Note: this enables safe mode, making it impossible to make progress on levels.</c>");
        if(!safety.starts_with("2인 모드, 플레이어 충돌, 교대 모드") || collision.find("\n\n<cy>안전 모드")==std::string::npos ||
           !modui::translate(dialog,"Safe mode is enabled due to the following setting: Unknown. You won't be able to make progress on levels while these settings are enabled.").empty() ||
           !modui::translate(GeodeUI,"While enabled, players can collide with each other.").empty()) return 132;
        for(auto tag:{"Universal","Gameplay","Editor","Offline","Online","Enhancement","Music","Interface",
                      "Bugfix","Utility","Performance","Customization","Content","Developer","Cheat","Paid",
                      "Joke","Modtober 2024 Winner","API","Modtober 2025 Winner","Modtober 2024","Modtober 2025","GDPS"}) {
            if(modui::translate(FilterTags,tag).empty()) return 120;
        }
        if(modui::translate(FilterTags,"MODTOBER 2025 WINNER")!="모드토버 2025 수상작" ||
           modui::translate(FilterTags,"Enabled Only")!="활성화된 모드만" ||
           !modui::translate(FilterTags,"Unknown tag").empty() || !modui::translate(GeodeUI,"Cheat").empty() ||
           !modui::translate(GlobedUI,"Modtober 2024").empty()) return 121;
        if(modui::title("Settings for MyMod 2.0")!="MyMod 2.0 설정" ||
           modui::title("Uninstall MyMod")!="MyMod 제거" || !modui::title("Uninstall ").empty() ||
           !modui::title("Settings for <cr>name</c>").empty()) return 119;
        if(modui::translate(GeodeUI,"Page 4/12 (Total 235)")!="4/12 페이지 (총 235개)" ||
           modui::translate(GlobedUI,"Public Rooms (12 Rooms)")!="공개 방 (12개)" ||
           modui::translate(GlobedUI,"Players (009)")!="플레이어 (009명)" ||
           modui::translate(GeodeUI,"There are <cg>5</c> updates available!")!="업데이트 5개가 있어요!" ||
           !modui::translate(GeodeUI,"Join Room").empty() || !modui::translate(GlobedUI,"Page 1/3 (Total 42)").empty() ||
           !modui::translate(GlobedUI,"Players (someone)").empty() || !modui::translate(None,"OK").empty() ||
           !blocked("globed::NameLabel","") || !blocked("CCNode","mod-name-label") ||
           !blocked("globed::RoomListingCell","") || !blocked("geode::TextInput","") ||
           root("ModsLayer","")!=GeodeUI || root("globed::GlobedMenuLayer","")!=GlobedUI ||
           root("OtherMod::SettingsLayer","")!=None || root("PlayLayer","")!=None) return 117;
        std::cout<<"Verified "<<std::size(ko::modui::entries)<<" mod UI strings and scope rules.\n";
    }
    {
        using namespace gdkp;
        std::array<int,5> counts{};
        static_assert(editorArt::sources[114].key=="edit_eProgressBtn_001.png");
        static_assert(controls[0].caption==U"진행률");
        static_assert(editorArt::quality(3380,1911)==2 && editorArt::quality(3380,1912)<0);
        static_assert(gddpArt::quality(969,1194)==2 && gddpArt::quality(968,1194)<0);
        for(int q=0;q<3;q++) {
            int w=std::array{512,1022,3380}[q], h=std::array{965,1691,1911}[q];
            std::set<std::pair<int,int>> positions;
            for(auto slot:editorArt::layouts[q]) {
                if(slot.top<0 || slot.bottom>slot.h || slot.bottom<=slot.top ||
                   slot.x+(slot.rotated?slot.h:slot.w)>w || slot.y+(slot.rotated?slot.w:slot.h)>h)
                    return 1;
                positions.emplace(slot.x,slot.y);
            }
            // Player Control and Release Jump are aliases on all qualities.
            if(positions.size()!=130) return 1;
        }
        for(auto const& b:controls) {
            auto f=b.frame;
            if(f.x+f.w+4>gdkp::width || f.y+f.h+4>sheets[int(f.group)].height ||
               f.y<1028 || b.caption.empty()) return 1;
        }
        {
            auto const& title=shardsTitle;
            auto f=title.frame;
            if(f.x+f.w+4>width || f.y+f.h+4>sheets[int(f.group)].height ||
               (f.x|f.y|f.w|f.h)%4 || title.caption.empty() || find(f.key)) return 138;
            for(auto const& other:frames)
                if(other.group==f.group && f.x<other.x+other.w+4 && other.x<f.x+f.w+4 &&
                   f.y<other.y+other.h+4 && other.y<f.y+f.h+4) return 138;
        }
        static_assert(!find("label_power_001.png") && !find("label_of_001.png"));
        constexpr auto reward=find("GJ_dailyRewardBtn_001.png");
        static_assert(reward && variant(reward,false)==reward && variant(reward,true)==reward);
        static_assert(variant(find("GJ_dailyBtn_001.png"),false)->group==Group::Menu);
        static_assert(!variant(find("dailyLevelLabel_001.png"),false));
        for(auto const& b:buttons) {
            auto stock=find(b.frame.key);
            if(!stock || variant(stock,false)!=&b.frame || variant(stock,true)!=stock ||
               b.frame.y+b.frame.h>sheets[int(Group::Menu)].height-4 ||
               b.frame.x+b.frame.w>gdkp::width-4) return 1;
            for(auto const& other:frames) if(other.group==Group::Menu && other.y+other.h+4>b.frame.y) return 1;
            for(auto const& other:buttons) if(&other!=&b &&
                std::abs(other.frame.x-b.frame.x)<424 && std::abs(other.frame.y-b.frame.y)<424) return 1;
        }
        for(auto const& f:frames) {
            if(find(f.key)!=&f) return 1;
            ++counts[int(f.group)];
            for(auto const& other:frames) {
                if(&other==&f || other.group!=f.group) continue;
                if(f.x<other.x+other.w+4 && other.x<f.x+f.w+4 &&
                   f.y<other.y+other.h+4 && other.y<f.y+f.h+4) return 1;
            }
        }
        if(counts!=std::array<int,5>{111,11,22,29,114} || find("robtoplogo_small.png") ||
           find("modBadge_01_001.png") || find("other/GJ_logo_001.png") ||
           find("GJ_dailyBtn_001.png")->group!=Group::Classic ||
           find("edit_eMoveComBtn_001.png")->group!=Group::Trigger) return 1;
        std::cout<<"Verified 287 GDKP frame mappings, groups, margins and bounds.\n";
    }
    constexpr auto mapHeader=titles::find("map-packs-title");
    constexpr auto logo=titles::frame("GJ_logo_001.png");
    static_assert(mapHeader && mapHeader->text==U"맵 팩");
    static_assert(mapHeader->h==titles::frame("topListsLabel_001.png")->h);
    static_assert(mapHeader->light==logo->light && mapHeader->dark==logo->dark);
    static_assert(!titles::frame("GJ_mapPacksBtn_001.png"));
    static_assert(titles::find("list-rewards")->text==U"보상");
    static_assert(!titles::frame("rewardsLabel_001.png"));
    if(translate(ListRewards,"You can claim rewards\nfrom <cg>2</c> new lists!")!="새 리스트 <cg>2</c>개에서\n보상을 받을 수 있어요!" ||
       translate(ListRewards,"You can claim rewards from 123 new lists!").find("<cg>123</c>")==std::string::npos ||
       translate(ListRewards,"You can claim rewards from 1 new list!").empty() ||
       !translate(ListRewards,"You can claim rewards from Bob new lists!").empty() ||
       !translate(ListRewards,"You can claim rewards from 2 new lists! extra").empty() ||
       translate(ListRewards,"Go")!="이동" || translate(PathPage,"Active")!="활성화" ||
       translate(PathPage,"Unlock")!="잠금 해제" || !translate(PathPage,"Go").empty() ||
       !translate(ListRewards,"Active").empty() || !translate(Creator,"Active").empty() ||
       translate(PathPage,"When you activate a path, <cy>Stars</c> and <cl>Moons</c> you collect will level up your Path. You can unlock multiple paths, but only one can be active at a time.").find("<cr>하나만</c>")==std::string::npos)
        return 106;
    static_assert(titles::frame("GJ_logo_001.png")->text==U"지오메트리 대시");
    static_assert(titles::frame("GJ_newBest_001.png")->text==U"최고 기록!");
    static_assert(titles::frame("GJ_practiceComplete_001.png")->text==U"연습 완료!");
    static_assert(titles::frame("eventLevelLabel_001.png")->text==U"이벤트 레벨");
    static_assert(titles::frame("theSafeLabel_001.png")->text==U"금고");
    static_assert(titles::frame("label_paths_001.png")->text==U"힘의 길");
    static_assert(!titles::frame("GJ_levelComplete_001.png") && !titles::frame("GJ_pathsBtn_001.png"));
    static_assert(!titles::frame(nullptr) && !titles::frame("daily"));
    static_assert(titles::frame("featuredLabel_001.png")->text==U"추천");
    static_assert(titles::frame("dailyLevelLabel_001.png")->text==U"데일리 레벨");
    static_assert(titles::frame("weeklyLevelLabel_001.png")->text==U"위클리 데몬");
    static_assert(titles::frame("topListsLabel_001.png")->text==U"인기 리스트");
    static_assert(!titles::frame("GJ_listsBtn_001.png") && !titles::frame("pathLabel_11_001.png"));
    static_assert(titles::frame("pathLabel_01_001.png")->text==U"불의 길");
    static_assert(titles::frame("pathLabel_10_001.png")->text==U"영혼의 길");
    std::set<unsigned> pathColors;
    for(int i=1;i<=10;++i) {
        auto key=std::string("pathLabel_")+(i<10 ? "0" : "")+std::to_string(i)+"_001.png";
        auto title=titles::frame(key.c_str());
        if(!title || !title->text.ends_with(U"의 길") || !pathColors.insert(title->light).second) return 105;
    }
    for(auto button:{"GJ_dailyBtn_001.png","GJ_weeklyBtn_001.png","GJ_eventBtn_001.png",
                     "GJ_featuredBtn_001.png","GJ_pathsBtn_001.png","GJ_dailyRewardBtn_001.png"})
        if(titles::frame(button)) return 104;
    for(auto const& a:titles::sheet) {
        if(a.x%4 || a.y%4 || a.w%4 || a.h%4 || a.x<4 || a.y<4 ||
           a.x+a.w>titles::width-4 || a.y+a.h>titles::height-4 || a.text.empty()) return 101;
        if(a.key.ends_with(".png") && titles::frame(a.key.data())!=&a) return 102;
        for(auto const& b:titles::sheet) if(&a!=&b &&
           (a.key==b.key || (a.x+a.w+4>b.x && b.x+b.w+4>a.x && a.y+a.h+4>b.y && b.y+b.h+4>a.y))) return 103;
    }
    struct RGB { unsigned char r, g, b; };
    constexpr RGB white{255,255,255}, dim{105,105,105};
    static_assert(creatorInk("map", white).r == 150);
    static_assert(creatorInk("map", dim).g == 105);
    static_assert(creatorInk("map packs", white).b == 255);
    static_assert(creatorInk("create", white).r == 255);
    constexpr RGB purple{180,90,255};
    static_assert(versus::shade(purple,white,0,false,true).r==180);
    static_assert(versus::shade(purple,white,.5f,false,true).g==173);
    static_assert(versus::shade(purple,white,1,false,true).r==255);
    static_assert(versus::shade(dim,dim,.5f,false,false).r==105);
    static_assert(versus::shade(white,white,.5f,true,true).g>versus::shade(white,white,.5f,true,false).g);
    constexpr RGB insaneStart{188,99,255},insaneEnd{246,236,255};
    constexpr RGB placementStart{170,181,198},placementEnd{248,249,250};
    static_assert(versus::shade(insaneStart,insaneEnd,.5f,false,false).r==217);
    static_assert(versus::shade(placementStart,placementEnd,.5f,false,true).b==224);
    static_assert(versus::shade(dim,dim,.5f,true,true).g<=105);
    struct UV { float u, v; };
    constexpr auto normal=sampleBand<UV>({0,0},{1,0},{0,1},{1,1},.25f,.75f);
    constexpr auto rotated=sampleBand<UV>({1,0},{1,1},{0,0},{0,1},.25f,.75f);
    static_assert(normal.u==.25f && normal.v==.75f);
    static_assert(rotated.u==.25f && rotated.v==.25f);
    for(auto const& phrase:phrases) if(phrase.screens & Creator) {
        for(int pixels:{101,199,398}) {
            auto b=creatorBand(float(pixels),phrase.en);
            if(!(0 < b.left && b.left < .07f && b.right >= .90f && b.right < 1 &&
                 b.top >= .68f && b.top < .72f && b.bottom > .85f && b.bottom < .865f)) return 6;
            int row=int(b.sample*pixels);
            if(pixels==101 && row!=69 && row!=86) return 7;
            if(pixels!=101 && (row<170*pixels/199 || row>=172*pixels/199)) return 8;
        }
    }
    std::set<std::pair<unsigned,std::string>> seen;
    std::string printable;
    for(int c=32;c<127;++c) printable+=char(c);
    for(auto const& p:phrases) {
        if(korean_text::normalize(p.kr,160,printable)!=p.kr) {
            std::cerr<<"Unsupported text: "<<p.kr<<"\n"; return 4;
        }
        if(!p.screens || p.en.empty() || normalize(p.en)!=p.en || p.kr.empty()) return 1;
        for(unsigned i=1;i<=Unlock;i*=2) if (p.screens&i) {
            if(!seen.emplace(i,p.en).second || translate(Screen(i),p.en)!=p.kr) {
                std::cerr<<"Invalid entry "<<p.en<<" in screen "<<i<<"\n"; return 2;
            }
        }
    }
    struct FormCase { Screen screen; std::string_view original, expected; };
    for(auto [screen,original,expected]:{
        FormCase{Form,"SUBMIT","가입하기"}, FormCase{LoginForm,"Submit","로그인"},
        FormCase{ReportAction,"Submit","신고하기"}, FormCase{SocialPost,"Submit","올리기"},
        FormCase{RatingDialog,"Submit","제출"}, FormCase{RatingDialog,"Rate Stars","별 평가"},
        FormCase{RatingDialog,"Rate Demon","데몬 난이도 평가"}, FormCase{LevelData,"Submit",""},
        FormCase{FormPrompt,"Username","사용자명"}, FormCase{FormPrompt,"Confirm Password","비밀번호 확인"},
        FormCase{FormPrompt,"Verify Email","이메일 확인"}, FormCase{FormPrompt,"Submit",""},
        FormCase{FormPrompt,"Weak",""}, FormCase{LoginForm,"Forgot Password","비밀번호 찾기"},
        FormCase{Form,"Too short. Minimum 3 characters","3자 이상 입력하세요."},
        FormCase{LoginForm,"Too short. Minimum 6 characters","6자 이상 입력하세요."},
        FormCase{Form,"Minimum 8 characters","8자 이상 입력하세요."},
        FormCase{Form,"Weak","약함"}, FormCase{Form,"Good","보통"}, FormCase{Form,"Strong","강함"},
        FormCase{Form,"Epic","매우 강함"}, FormCase{LevelData,"Epic","에픽"},
        FormCase{Form,"Too common","너무 흔한 비밀번호입니다."}, FormCase{Form,"SomePlayer_2",""},
        FormCase{Account,"Submit",""}, FormCase{Search,"Submit",""}, FormCase{Social,"Submit",""}
    }) if(translate(screen,original)!=expected) {
        std::cerr<<"Form mismatch: "<<original<<" in "<<screen<<"\n"; return 191;
    }
    if(social::scope("ReportPopup")!=social::Scope::Panel) return 192;
    if(wrap("Enable Quick\nCheckpoints","빠른 체크포인트 켜기")!="빠른\n체크포인트 켜기" ||
       wrap("Single line","빠른 체크포인트 켜기")!="빠른 체크포인트 켜기" ||
       wrap("A\nB","한글")!="한글") return 5;
    auto expect=[](Screen screen,std::string_view input,std::string_view result) {
        if(translate(screen,input)!=result) {
            std::cerr<<"Mismatch: "<<input<<"\n"; return false;
        }
        return true;
    };
    for(auto [name,title]:{std::pair<std::string_view,std::string_view>{"daily level","데일리 레벨"},
                           {"weekly demon","위클리 데몬"},{"event level","이벤트 레벨"}}) {
        auto raw="There is a <cy>new</c> "+std::string(name)+" available.\nSkip the current level and load the next?";
        auto body=popup::lookup(raw);
        if(body.group!=popup::TimedSkip || body.text.find(title)==std::string::npos ||
           body.text.find("건너뛰고")==std::string::npos || popup::lookup(raw+" extra").group) return 139;
    }
    if(!expect(SkipDialog,"Skip level","레벨 건너뛰기") || !expect(SkipDialog,"SKIP","건너뛰기") ||
       !expect(SkipDialog,"Cancel","취소") || !expect(SkipDialog,"No","아니요") ||
       !expect(Support,"Skip","") || !expect(BrowserTitle,"Map Packs","맵 팩") ||
       !expect(LevelRow,"Map Packs","") || popup::lookup("Skip level").group ||
       popup::lookup("There is a new user level available. Skip the current level and load the next?").group)
        return 140;
    std::cout<<"Verified three skip dialogs and isolated GDKP titles.\n";
    if(!expect(BrowserTitle,"My Levels","내 레벨") ||
       !expect(BrowserTitle,"Online Levels","온라인 레벨") ||
       !expect(Search,"Hyped","인기 급상승") ||
       !expect(BrowserTitle,"Hyped","인기 급상승") ||
       !expect(BrowserTitle,"Hyped Levels","인기 급상승") ||
       !expect(BrowserAction,"Get It","다운로드") ||
       !expect(BrowserAction,"GET IT!","다운로드") ||
       !expect(BrowserAction,"View","플레이") ||
       !expect(BrowserAction,"View Profile","") ||
       !expect(EditorListAction,"View","보기") || !expect(EditorListAction,"VIEW","보기") ||
       !expect(EditorListAction,"View Profile","") || !expect(EditorListAction,"Get It","") ||
       !expect(LevelRow,"View","") || !expect(LevelRow,"Get It","") ||
       !expect(LevelRow,"Online Levels","") || !expect(LevelRow,"Hyped","") ||
       !expect(BrowserTitle,"My Online Levels","내 온라인 레벨") ||
       !expect(BrowserTitle,"My Levels (3: MyFolder)","내 레벨 (3: MyFolder)") ||
       !expect(BrowserTitle,"My Levels (4)","내 레벨 (4)") ||
       !expect(BrowserTitle,"My Levels Remix","") ||
       !expect(LevelRow,"My Levels","") ||
       !expect(SearchPrompt,"Enter a level, user or ID","레벨명, 유저명 또는 ID 입력") ||
       !expect(SearchPrompt,"Enter a list or id","리스트명 또는 ID 입력") ||
       !expect(SearchPrompt,"Enter song ID","곡 ID 입력") ||
       !expect(SearchPrompt,"Normal","") || !expect(SearchPrompt,"12345","") ||
       !expect(Search,"Normal","노말") || !expect(AdvancedSearch,"Normal","기본 곡") ||
       !expect(AdvancedSearch,"Custom","사용자 곡") || !expect(AdvancedSearch,"Original","원본") ||
       !expect(AdvancedSearch,"2-Player","2인 모드") || !expect(AdvancedSearch,"2-Players","2인 모드") ||
       !expect(AdvancedSearch,"<cy>2-Player</c>","2인 모드") ||
       !expect(AdvancedSearch,"2-Player Mode","2인 모드") ||
       !expect(AdvancedSearch,"Completed","완료") || !expect(AdvancedSearch,"Uncompleted","미완료") ||
       !expect(AdvancedSearch,"2-Player Remix","")) return 137;
    std::cout<<"Verified level browser headings, search prompts and advanced filter labels.\n";
    for(auto const& entry:editorPause::controls)
        if(!expect(EditorPause,entry.en,entry.kr)) return 81;
    if(!expect(EditorPause,"Save and Play","저장 후 플레이") ||
       !expect(EditorPause,"Save and Exit","저장 후 나가기") ||
       !expect(EditorPause,"Editor SFX","편집기 효과음") ||
       !expect(EditorPause,"Objects: 1130/40000 | LDM: 0 (0%)","오브젝트: 1130/40000 | 저사양: 0 (0%)") ||
       !expect(EditorPause,"Objects: 100 (Unlimited) | LDM: 12 (12.0%)","오브젝트: 100 (무제한) | 저사양: 12 (12.0%)") ||
       !expect(EditorPause,"Objects: 51/40000","오브젝트: 51/40000") ||
       !expect(EditorPause,"Length: 50 seconds (Medium)","길이: 50초 (보통)") ||
       !expect(EditorPause,"Length: 1min 09s (Long)","길이: 1분 09초 (긺)") ||
       !expect(EditorPause,"Length: Platformer","길이: 플랫포머") ||
       !expect(EditorPause,"Objects: 42 | LDM: mod (0%)","") ||
       !expect(EditorPause,"Objects: 42 | LDM: 0 (1.2.3%)","") ||
       !expect(EditorPause,"1.0x","") || !expect(EditorPause,"Save my level","") ||
       !expect(EditorSong,"No songs loaded!","불러온 곡이 없어요!") ||
       !expect(EditorSong,"Music","") || !expect(EditorSong,"Save","") ||
       !expect(EditorSong,"What Is Love?","") || !expect(LevelData,"Save and Play","")) return 82;
    {
        auto path=std::filesystem::path(__FILE__).parent_path().parent_path()/
            "resources/ytlaw80.korean_patch"/icons::fileName;
        std::ifstream input(path,std::ios::binary);
        std::string data((std::istreambuf_iterator<char>(input)),{});
        auto rules=icons::active.append(data);
        if(!rules || !expect(IconCondition,"Collect 1,000 Stars to <cl>unlock</c> this <cg>Cube</c>!","별 1,000개 모으기") ||
           !expect(IconCondition,"Collect 07 Moons","달 07개 모으기") ||
           !expect(IconCondition,"Complete 'Back On Track' in Normal\nmode to unlock this Ship!","Back On Track 일반 모드로 클리어하기") ||
           !expect(IconCondition,"Complete 10 Demon difficulty levels in Normal mode","데몬 레벨 10개 일반 모드로 클리어하기") ||
           !expect(IconCondition,"You can <cl>buy</c> this <cg>Death Effect</c> in the <cy>shop</c>!","상점에서 구매하기") ||
           !expect(IconCondition,"Collect 5 of each Tier 1 Shard","1티어 조각을 종류별로 5개씩 모으기") ||
           !expect(IconCondition,"Reach Path of Fire Rank 8","불의 길 8랭크 달성하기") ||
           !expect(IconCondition,"Complete 'My Level' in Normal mode","") ||
           !expect(IconCondition,"A secret is required to unlock this Cube!","비밀을 밝혀내기") ||
           !expect(IconCondition,"Claim 150 List rewards to <cl>unlock</c> this <cg>Death Effect</c>!","리스트 보상 150개 받기") ||
           !expect(IconCondition,"Claim a List reward","리스트 보상 1개 받기") ||
           !expect(IconCondition,"The lock wont budge.","자물쇠가 꿈쩍도 안 해.") ||
           !expect(IconCondition,"This <cg>Ship</c> can be <cl>unlocked</c> in update <cy>2.21</c>.","2.21 업데이트에서 잠금 해제 가능") ||
           !expect(IconCondition,"This Ship can be unlocked in update 2.22.","") ||
           !expect(IconCondition,"An unknown clue to unlock this Cube!","") ||
           !expect(Condition,"A secret is required","비밀을 밝혀내기") ||
           !expect(Condition,"A hidden treasure is required","숨겨진 보물 찾기") ||
           !expect(Condition,"A secret is required to unlock this Cube!","") ||
           !expect(IconCondition,"Collect 1,00 Stars","") || !expect(IconCondition,"Collect 7 Stars extra","") ||
           !expect(Condition,"Collect 100 Stars","") || !expect(OfficialPage,"Collect 100 Stars","")) return 112;
        icons::Table custom;
        if(custom.append("\xef\xbb\xbf# comment\r\nX {n}=A {n}\r\nbad\nY {n}=B\nX {n}=B {n}")!=2 ||
           custom.translate("X 01")!="B 01" || !custom.translate("Y 02").empty()) return 113;
        std::cout<<"Verified "<<rules<<" icon condition rules and override handling.\n";
    }
    // Inline VERSUS labels: preserve word breaks, multibyte glyphs and slots.
    if(versus::fit(100,30,200,20)!=.5f || versus::fit(0,30,20,20)!=0 ||
       versus::fit(30,30,0,20)!=0) return 55;
    for(auto const& entry:versus::phrases) {
        auto compact=[](std::string_view input){
            std::string result;
            for(auto c:input) if(c!=' ' && c!='\n') result+=c;
            return result;
        };
        for(size_t n:{1,2,3,5}) {
            auto lines=versus::lineSlots(std::string(entry.text),n);
            std::string rebuilt;
            if(lines.size()!=n) return 56;
            for(auto& part:lines) {
                if(!part.empty() && (part.front()&0xc0)==0x80) return 57;
                rebuilt+=part;
            }
            if(compact(rebuilt)!=compact(entry.text)) return 58;
        }
    }
    std::cout<<"Verified VERSUS inline label sizing and UTF-8 line slots.\n";
    static_assert(versus::root("versus::(anonymous namespace)::LobbyLayer",""));
    constexpr auto entryClass="versus::(anonymous namespace)::VersusEntry";
    constexpr auto custom="versus::(anonymous namespace)::CosmeticLabel";
    static_assert(versus::root(entryClass,"") && versus::entry(entryClass));
    static_assert(!versus::root("other::VersusEntry",""));
    static_assert(versus::skip(custom,"") && !versus::skip(custom,"",true));
    static_assert(versus::skip(custom,"tipp7.versus/versus-nickname",true));
    static_assert(versus::skip(custom,"tipp7.versus/season2-plaza-chat",true));
    static_assert(versus::skip("other::CosmeticLabel","",true));
    static_assert(versus::root("versus::GameRulesPopup",""));
    static_assert(versus::root("CCLayer","tipp7.versus/ranked-season2-scene"));
    static_assert(!versus::root("another::LobbyLayer",""));
    static_assert(!versus::root("SettingsPopup","other.mod/versus-lobby"));
    static_assert(versus::skip("CCTextInputNode",""));
    static_assert(versus::skip("CCLabelBMFont","tipp7.versus/ranked-map-title"));
    static_assert(versus::skip("CCLabelTTF","tipp7.versus/room-song-name"));
    static_assert(versus::skip("CCNode","tipp7.versus/season2-plaza-chat"));
    static_assert(versus::skip("CCNode","other.mod/settings"));
    static_assert(!versus::skip("CCMenuItemSpriteExtra","tipp7.versus/ready-button"));
    std::string_view lastVersus;
    for(auto entry:versus::phrases) {
        if(entry.key<=lastVersus || entry.text.empty() || !expect(Versus,entry.key,entry.text)) return 51;
        lastVersus=entry.key;
    }
    if(!expect(Versus,"FIND MATCH","매칭 시작") ||
       !expect(Versus,"<cy>READY</c>  2 / 30","준비 2 / 30") ||
       !expect(Versus,"12 ONLINE","접속 12명") ||
       !expect(Versus,"Placement 1 / 5","배치전 1 / 5") ||
       !expect(Versus,"Download 92%","다운로드 92%") ||
       !expect(Versus,"Create a room.\nChallenge a friend.","방을 만들고\n친구에게 도전하세요.") ||
       !expect(Versus,"Enter <cy>1-32 digits</c>.","숫자 1~32자리를 입력하세요.") ||
       !expect(Versus,"Ready Player One","") || !expect(Versus,"Ready 1 / Player","") ||
       !expect(Versus,"한국어 안내","") || !expect(Versus,"Level Name","") ||
       !expect(Versus,"Extreme Demon","익스트림 데몬") || !expect(LevelData,"FIND MATCH","")) return 52;
    static_assert(versus::skip("CCLabelTTF","tipp7.versus/versus-nickname"));
    static_assert(versus::root("versus::BattleHUD",""));
    static_assert(versus::root("CCNode","tipp7.versus/versus-replay-hud"));
    static_assert(versus::container("UILayer","ui-layer"));
    static_assert(!versus::container("CCLayer","other.mod/lobby"));
    static_assert(!versus::skip("geode::Label","geode.loader/title"));
    static_assert(versus::skip("CCLabelBMFont","tipp7.versus/season2-plaza-chat"));
    // Visible VERSUS v1.1.1 lobby strings, including separated line nodes.
    constexpr std::pair<std::string_view,std::string_view> lobby[]={
        {"81 ONLINE","접속 81명"},{"STANDARD MEMBER","일반 회원"},{"ARGON VERIFIED","아르곤 인증 완료"},
        {"LIVE","실시간"},{"PUBLIC ROOM","공개 방"},{"RANKED MATCH","랭크전"},
        {"Create a room.","방을 만들고"},{"Challenge a friend.","친구에게 도전하세요."},
        {"Find your rival. Climb the ranks.","라이벌과 겨뤄 순위를 올리세요."},
        {"SEASON 2 ENDS IN 18 DAYS 11:36:13","시즌 2 종료까지 18일 11:36:13"},
        {"SEASON 2 ENDS IN 1 DAY 01:05:08","시즌 2 종료까지 1일 01:05:08"},
        {"SEASON 3 ENDS IN 00:09:03","시즌 3 종료까지 00:09:03"},
        {"CHALLENGER","챌린저"},{"INSANE","인세인"},{"INSANE\nR1500","인세인\nR1500"},
        {"S1","시즌 1"},{"ALL","전체"},{"MY REPORTS","내 신고"},{"MEMBERSHIP CODE","멤버십 코드"},
        {"AURA","오라"},{"FINISHER","처형 모션"},{"NICKNAME","닉네임"},{"TITLES","칭호"},
        {"EMOTES","이모티콘"},{"CHOOSE YOUR MATCH","대전을 선택하세요"},
        {"PLACEMENT","배치전"},{"4 / 5",""},{"S2","시즌 2"},{"STANDARD","일반"},
        {"R1500",""},{"YTlaw80",""},{"VERSUS","대전"},{"Versus Mode!","대전 모드!"}
    };
    for(auto [raw,text]:lobby) if(!expect(Versus,raw,text)) return 59;
    for(auto tier:level::difficulties) if(!expect(Versus,tier.en,tier.kr)) return 60;
    static_assert(!versus::skip("CCLabelBMFont","tipp7.versus/player-title"));
    std::cout<<"Verified "<<std::size(lobby)<<" VERSUS lobby cases and tier names.\n";
    using versus::Area;
    using versus::Status;
    using versus::Hide;
    static_assert(versus::overlap(Status::Final,Status::Pending,true)==Hide::Existing);
    static_assert(versus::overlap(Status::Pending,Status::Final,true)==Hide::Incoming);
    static_assert(versus::overlap(Status::Pending,Status::Final,false)==Hide::Neither);
    static_assert(versus::overlap(Status::Final,Status::Final,true)==Hide::Neither);
    static_assert(versus::overlap(Status::None,Status::Pending,true)==Hide::Neither);
    static_assert(versus::root("versus::(anonymous namespace)::Season2Layer",""));
    static_assert(versus::area("versus::(anonymous namespace)::Season2BanBoard","")==Area::Ban);
    static_assert(versus::area("CCNode","tipp7.versus/result-confirmation")==Area::Result);
    static_assert(versus::area("other::BattleHUD","other.mod/season2-result")==Area::Other);
    static_assert(versus::area("versus::s2result::(anonymous namespace)::ResultLayer","")==Area::Result);
    struct RankedCase { Area area; std::string_view raw, expected; };
    constexpr RankedCase ranked[]={
        {Area::Ranked,"STANDARD CUP TIERS","일반 컵 티어"},{Area::Ranked,"DEMON CUP LIVES","데몬 컵 목숨"},
        {Area::Ranked,"Standard Cup R+ Points","일반 컵 승점"},{Area::Ranked,"Even","동점"},
        {Area::Ranked,"XL 3 min+","매우 긺 · 3분 이상"},
        {Area::Ranked,"YOU: HARD | 4 LIVES (LONG 3, XL 2)","나 · 하드 | 목숨 4개 (긺 3개, 매우 긺 2개)"},
        {Area::Ranked,"2 in a row +13","2연승 +13"},{Area::Ranked,"#---- / 12202","12202명 중 순위 미정"},
        {Area::Ban,"Bisk007 is banning a map...","Bisk007 님이 맵을 제외하는 중..."},
        {Area::Ban,"ID: 381 | GD 2.1 | 5 years ago","ID: 381 | GD 2.1 | 5년 전"},
        {Area::Ban,"ID 381 | GD 2.1 | 5 years ago","ID 381 | GD 2.1 | 5년 전"},
        {Area::Ranked,"Ranked Season 2","랭크전 시즌 2"},
        {Area::Ranked,"PLACEMENT  4 / 5","배치전 4 / 5"},
        {Area::Ranked,"Standard Cup","일반 컵"},{Area::Ranked,"Demon Cup","데몬 컵"},
        {Area::Ranked,"Standard map: OK   Demon map: OK   Music: OK   SFX: 8/8","일반 맵 완료  데몬 맵 완료  음악 완료  효과음 8/8"},
        {Area::Ranked,"SELECTING MAP...","맵 선택 중..."},{Area::Ranked,"LDM","저사양"},
        {Area::Ranked,"First-match pool","첫 대전 맵 목록"},{Area::Ranked,"Jukebox","주크박스"},
        {Area::Ban,"BAN","제외"},{Area::Ban,"BANNED","제외됨"},{Area::Other,"Ban","차단"},
        {Area::Ban,"Binary Digit is played!","Binary Digit 맵으로 대전합니다!"},
        {Area::Ban,"HARDER","하더"},{Area::Ban,"MEDIUM","보통"},{Area::Ban,"1m 9s","1분 9초"},
        {Area::Battle,"Waiting for the other player...\n59 seconds remaining","상대를 기다리는 중...\n59초 남음"},
        {Area::Battle,"LOCKED | BEST 19%","확정 | 최고 19%"},{Area::Battle,"DIED AT 9%","9%에서 실패"},
        {Area::Battle,"Confirming match result...","대전 결과 확인 중..."},
        {Area::Result,"Bisk007 WINS!","Bisk007 승리!"},{Area::Result,"You lost","패배"},
        {Area::Result,"You won!","승리!"},{Area::Result,"First time on this map","처음 플레이하는 맵"},
        {Area::Result,"Review result  |  Auto-return in 19s","결과 확인 · 19초 후 자동 복귀"},
        {Area::Result,"5 / 5  |  REVEALING...","5 / 5 | 티어 공개 중..."},
        {Area::Result,"258 more to Harder","하더까지 258점"},
        {Area::Ranked,"YOU: Hard  R9742   |   258 more to Harder (R10000+)","나 · 하드 R9742 | 하더까지 258점 (R10000+)"},
        {Area::Result,"Title Unlocked","칭호 해금"},{Area::Ranked,"S2 Normal","S2 노말"},
        {Area::Result,"Bisk007",""},{Area::Ban,"Binary Digit",""},{Area::Result,"5 more to Custom",""},
        {Area::Other,"Bisk007 WINS!",""},{Area::Battle,"Bisk007 wins! extra",""}
    };
    for(auto [where,raw,want]:ranked) {
        auto got=versus::localize(where,raw);
        if(got!=want) {std::cerr<<"Ranked mismatch "<<raw<<" -> "<<got<<"\n"; return 61;}
    }
    if(versus::status(Area::Battle,"confirming match result...")!=Status::Pending ||
       versus::status(Area::Result,"you lost")!=Status::Final ||
       versus::status(Area::Result,"you won!")!=Status::Final ||
       versus::status(Area::Result,"bisk007 wins!")!=Status::Final ||
       versus::status(Area::Other,"draw")!=Status::None) return 62;
    std::cout<<"Verified "<<std::size(ranked)<<" ranked cases and result states.\n";
    static_assert(versus::area("versus::(anonymous namespace)::LobbyLayer","")==Area::Room);
    static_assert(versus::area("versus::(anonymous namespace)::RoomLayer","")==Area::Room);
    static_assert(versus::area("versus::(anonymous namespace)::GroupRoomLayer","")==Area::Room);
    static_assert(versus::area("versus::GameRulesPopup","")==Area::Room);
    static_assert(versus::area("versus::GroupRulesPopup","")==Area::Room);
    static_assert(versus::area("versus::GroupHUD","")==Area::Battle);
    static_assert(versus::area("versus::GroupResultPopup","")==Area::Result);
    static_assert(versus::area("CCNode","tipp7.versus/versus-group-room")==Area::Room);
    static_assert(versus::area("other::RoomLayer","other.mod/versus-room")==Area::Other);
    static_assert(versus::skip(custom,"tipp7.versus/quick-chat-message",true));
    static_assert(versus::skip(custom,"tipp7.versus/room-name",true));
    static_assert(versus::skip(custom,"tipp7.versus/host-name",true));
    static_assert(versus::skip(custom,"tipp7.versus/group-row-title",true));
    static_assert(versus::skip("CCNode","tipp7.versus/group-max-players-input"));
    if(versus::status(Area::Result,"battle over - alpha99 wins")!=Status::Final ||
       versus::status(Area::Room,"battle over - alpha99 wins")!=Status::None) return 66;
    if(versus::room::placeholder("Search room name")!="방 이름 검색" ||
       versus::room::placeholder("Room password")!="방 비밀번호" ||
       !versus::room::placeholder("Ready").empty() || !versus::room::placeholder("123456").empty()) return 64;
    for(auto phrase:versus::phrases) {
        if(versus::localize(Area::Room,phrase.key)!=phrase.text) {
            std::cerr<<"Room label shadowed "<<phrase.key<<"\n";
            return 67;
        }
    }
    static_assert(versus::room::alertKind("FLAlertLayer") && versus::room::alertKind("QuickPopup") &&
                  versus::room::alertKind("geode::QuickPopup") && !versus::room::alertKind("other::QuickPopup"));
    static_assert(versus::room::exitTitle("leave room") && versus::room::exitTitle("leave this room?") &&
                  versus::room::exitTitle("room closed") && !versus::room::exitTitle("leave ranked?") &&
                  !versus::room::exitTitle("leave") && !versus::room::exitTitle("room name"));
    constexpr RankedCase rooms[]={
        {Area::Room,"Leave Room","방 나가기"},
        {Area::Room,"Leave this room?","방에서 나갈까요?"},
        {Area::Room,"Leave this room?\nYou are the host: the next player\nbecomes the host.",
                    "방에서 나갈까요? 다음 참가자가 방장이 됩니다."},
        {Area::Room,"Leave this room?\nYou are the host: the room closes\nfor everyone.",
                    "방에서 나갈까요? 방장이 나가면 방이 닫히고 모두 퇴장합니다."},
        {Area::Room,"Cancel","취소"},{Area::Room,"Stay","남기"},{Area::Room,"Leave","나가기"},
        {Area::Room,"Leaving room...","방 나가는 중..."},
        {Area::Room,"The host left. This room has closed.","방장이 나가서 방이 닫혔습니다."},
        {Area::Room,"Leave this room? My custom message",""},
        {Area::Room,"The host left the room.","방장이 나갔습니다."},
        {Area::Room,"Waiting for Moon   (9s)","Moon 대기 중 (9초)"},
        {Area::Room,"15 Attempts / Practice","시도 15회 / 연습"},
        {Area::Room,"1 Attempt / Hacks OK","시도 1회 / 핵 허용"},
        {Area::Room,"Room List","방 목록"},{Area::Room,"Create Room","방 만들기"},
        {Area::Room,"Classic","클래식"},{Area::Room,"GROUP","그룹"},
        {Area::Room,"1 VS 1","1 대 1"},{Area::Room,"MAX PLAYERS (2-75)","최대 인원 (2~75명)"},
        {Area::Room,"14 rooms","방 14개"},{Area::Room,"1 room","방 1개"},
        {Area::Room,"8 Attempts / Hacks OK","시도 8회 / 핵 허용"},
        {Area::Room,"Change of Scene / 10 Lives","Change of Scene / 목숨 10개"},
        {Area::Room,"My Heart / Time 300% of map (Beta)","My Heart / 맵 길이의 300% (베타)"},
        {Area::Room,"mischievousmechanism / Time 5:00 (Beta)","mischievousmechanism / 시간 5:00 (베타)"},
        {Area::Room,"Hard / 5 Lives / Practice","Hard / 목숨 5개 / 연습"},
        {Area::Room,"A / B / 3 Lives","A / B / 목숨 3개"},
        {Area::Room,"Choose a Map","맵을 선택하세요"},{Area::Room,"Map Pool","맵 목록"},
        {Area::Room,"Added to the Map Pool: My Map","맵 목록에 추가 · My Map"},
        {Area::Room,"Map: Binary Digit (#123)","맵 · Binary Digit (#123)"},
        {Area::Room,"Lobby music: Stereo Madness","대기실 음악 · Stereo Madness"},
        {Area::Room,"Waiting for players... 3 / 75","참가자 대기 중... 3 / 75명"},
        {Area::Room,"READY 3 / 75","준비 3 / 75"},{Area::Room,"UNREADY","준비 취소"},
        {Area::Room,"Make <cy>Alpha99</c> the host?","Alpha99 님에게 방장을 넘길까요?"},
        {Area::Room,"Alpha99 is now the host.","Alpha99 님이 방장이 됐습니다."},
        {Area::Room,"6 playing - ready up for the next round","6명 플레이 중 · 다음 라운드를 준비하세요"},
        {Area::Room,"Starting in 3...","3초 후 시작..."},
        {Area::Battle,"PLAYING - now 56.3%","플레이 중 · 현재 56.3%"},
        {Area::Battle,"Waiting for Sun's next attempt...","Sun 님의 다음 시도 대기 중..."},
        {Area::Battle,"Sun is done - watching Moon now.","Sun 님 플레이 종료 · Moon 님 관전 중"},
        {Area::Battle,"4 of 8 still playing","8명 중 4명 플레이 중"},
        {Area::Result,"BATTLE OVER - Alpha99 WINS","대전 종료 · Alpha99 승리"},
        {Area::Result,"95% | 3 failed runs","95% | 실패 3회"},
        {Area::Result,"NEXT ROUND","다음 라운드"},{Area::QuickChat,"Hello!","안녕!"},
        {Area::Room,"Hello!",""},{Area::Other,"BATTLE OVER - Alpha99 WINS",""},
        {Area::Room,"Someone's Room",""},{Area::Room,"9 / ReadyPlayer",""},
        {Area::Room,"Test / 3 Lives / Unknown",""},{Area::Room,"Alpha99 is now the host. Extra",""},
        {Area::Room,"YTLaw80",""},{Area::Room,"Stereo Madness",""}
    };
    for(auto [where,raw,want]:rooms) {
        auto got=versus::localize(where,raw);
        if(got!=want) {std::cerr<<"Room mismatch "<<raw<<" -> "<<got<<"\n";return 65;}
    }
    std::cout<<"Verified "<<std::size(rooms)<<" public room messages, placeholder and ownership filters.\n";
    for(auto [pattern,output]:versus::formats) {
        std::string input,expected;
        int n=0;
        for(auto c:pattern) {
            if(c=='@') input+=std::to_string(10+n++);
            else input+=c;
        }
        for(size_t i=0;i<output.size();++i) {
            if(output[i]=='@') expected+=std::to_string(10+output[++i]-'0');
            else expected+=output[i];
        }
        if(!expect(Versus,input,expected)) return 53;
    }
    if(!expect(Versus,"TAP DOWNLOAD TO RETRY.","다운로드를 눌러 다시 시도하세요.") ||
       !expect(Versus,"Unlock condition: <cy>Win 7 matches in a row</c>\nProgress: <cg>3 / 7</c>\nPast matches already count.",
            "해금 조건 · 대전 7연승\n진행도 3 / 7\n이전 대전도 포함됩니다.") ||
       !expect(Versus,"Reach Insane Demon in the Demon Cup (Season 2)","시즌 2 데몬 컵에서 인세인 데몬 달성") ||
       !expect(Versus,"Loading live matches...","실시간 대전 불러오는 중...") ||
       !expect(Versus,"Replay 42.25%","리플레이 42.25%") ||
       !expect(Versus,"TOP 1-5%","상위 1~5%") ||
       !expect(Versus,"MAX PLAYERS (2-30)","최대 인원 (2~30명)") ||
       !expect(Versus,"Win streak x4   +10 BONUS","4연승 · 보너스 +10") ||
       !expect(Versus,"YOU: R1550. Vs an equal opponent: a win +21, a loss -22","내 레이팅 R1550 · 같은 레이팅 상대에게 승리 +21, 패배 -22") ||
       !expect(Versus,"ATT 2/3  |  BEST 95%","시도 2/3 | 최고 95%") ||
       !expect(Versus,"Hold 5 s to pause","5초간 눌러 일시 정지") ||
       !expect(Versus,"Replay\nLoading replay...","리플레이\n리플레이 불러오는 중...") ||
       !expect(Versus,"<cg>First Blood</c>","첫 승") ||
       !expect(Versus,"ATT 2/3 | UnknownUser","") ||
       !expect(Versus,"Play 5 matches with Player123","") ||
       !expect(Versus,"REPLAY 12abc%","") || !expect(Versus,"Replay 1.2.3%","") ||
       !expect(Versus,"User123\nREADY","") || !expect(LevelData,"Dodge stack","")) return 54;
    std::cout<<"Verified "<<std::size(versus::formats)<<" VERSUS numeric templates and composed messages.\n";
    std::cout<<"Verified "<<std::size(versus::phrases)<<" Versus entries, dynamic fields and node filters.\n";
    constexpr auto verification="일반 모드로 클리어하면 레벨이 인증됩니다!";
    for(auto text:{"Complete the level in normal mode to verify it!",
                   "complete the level in normal to verify it",
                   "Complete the level in <cl>Normal</c>\nmode to verify it!",
                   "Complete the level\nin normal mode\nto verify it."}) {
        if(!expect(LevelRecord,text,verification) || !expect(LevelData,text,verification) ||
           !expect(LevelRow,text,"")) return 141;
    }
    if(!expect(LevelRecord,"Complete the level in normal mode to verify it! Extra","") ||
       !expect(LevelRecord,"Complete the level in practice mode to verify it!","") ||
       !level::verificationHint("attempts: 42").empty()) return 142;
    std::cout<<"Verified wrapped and single-line level verification prompts.\n";
    for(auto const& entry:level::lengths) {
        if(!expect(LevelRow,entry.en,entry.kr) || !expect(Search,entry.en,entry.kr) ||
           !expect(LevelData,entry.en,entry.kr)) return 40;
    }
    for(auto const& entry:level::difficulties) {
        if(!expect(Search,entry.en,entry.kr) || !expect(LevelData,entry.en,entry.kr)) return 41;
    }
    for(auto const& entry:level::guides) {
        auto text=std::string(entry.en);
        std::replace(text.begin(),text.end(),' ','\n');
        if(!expect(LevelHelp,text,entry.kr) || !expect(LevelRow,text,"")) return 42;
    }
    for(auto const& face:level::faces) {
        if(level::faceFraction(face,14,14)!=0.f) return 43;
        for(int n=0;n<3;++n) {
            auto ratio=level::faceFraction(face,face.width[n],face.height[n]);
            if(ratio<.55f || ratio>.81f) return 44;
        }
    }
    if(!expect(LevelData,"Length: 1min 09s (Long)","길이: 1분 09초 (긺)") ||
       !expect(LevelData,"Length: 8 seconds (Tiny)","길이: 8초 (매우 짧음)") ||
       !expect(LevelData,"Length: Platformer","길이: 플랫포머") ||
       !expect(LevelData,"Length: Platformer (Read-Only)","길이: 플랫포머 (읽기 전용)") ||
       !expect(LevelData,"Objects: 1,345/80,000 (high), Songs: 3, SFX: 15","오브젝트: 1,345/80,000 (많음), 음악 3곡, 효과음 15개") ||
       !expect(LevelData,"Objects: 100 (Unlimited)","오브젝트: 100 (무제한)") ||
       !expect(LevelData,"Difficulty: Normal","난이도: 노말") ||
       !expect(LevelData,"Normal Mode","일반 모드") || !expect(Search,"Auto","오토") ||
       !expect(Video,"Auto","자동") || !expect(Video,"Medium","보통") ||
       !expect(Search,"Long","긺") || !expect(LevelRow,"XL","매우 긺") ||
       !expect(LevelRow,"Medium Demon","미디엄 데몬") || !expect(LevelRow,"Extra Long","매우 긺") ||
       !expect(LevelRecord,"<cg>Total Attempts</c>: 21,304","총 시도 횟수: 21,304") ||
       !expect(LevelRecord,"<cp>Normal</c>: 56%","일반: 56%") ||
       !expect(LevelHelp,"<co>Practice</c>: 99%","연습: 99%") ||
       !expect(LevelRecord,"Best Time: 01:07.090","최고 시간: 01:07.090") ||
       !expect(LevelRecord,"In Editor: 1h 10m 03s","제작 시간: 1시간 10분 03초") ||
       !expect(LevelRecord,"Version: 2.2091","버전: 2.2091") ||
       !expect(LevelRecord,"Uploaded: 2 years ago","업로드: 2년 전") ||
       !expect(Pause,"Best: 9%","최고 기록: 9%") ||
       !expect(LevelData,"Length: My Custom Level","") || !expect(LevelData,"Time: Player23","") ||
       !expect(LevelRow,"Original","") || !expect(LevelRow,"Hardcore","") ||
       !expect(LevelRow,"By Easy","") || !expect(LevelRow,"Created by Long","") ||
       !expect(LevelData,"Normal Mode Remix","") || !expect(Settings,"Easy Demon","")) return 45;
    // TextArea exposes either raw tags or plain glyphs, depending on when
    // it is inspected. Both forms must highlight the same part of each row.
    struct Row { Screen screen; std::string_view raw,head,tail; char tag; bool value; };
    constexpr Row rows[]={
        {LevelRecord,"<cg>Game Version</c>: 2.2","게임 버전",": 2.2",'g',false},
        {LevelRecord,"Objects: 1,234","오브젝트",": 1,234",'l',false},
        {LevelRecord,"<cy>Uploaded</c>: 2 years ago","업로드",": 2년 전",'y',false},
        {LevelRecord,"Updated: 1 month ago","업데이트",": 1개월 전",'y',false},
        {LevelHelp,"Uploaded: <cy>2 years ago</c>","업로드: ","2년 전",'y',true},
        {LevelHelp,"Updated: 1 month ago","업데이트: ","1개월 전",'y',true},
        {LevelHelp,"Stars Requested: 5","요청한 별: ","5",'y',true},
        {LevelHelp,"Original: <cy>777</c>","원본: ","777",'y',true},
        {LevelRecord,"Best Time: 01:07.090","최고 시간",": 01:07.090",'b',false},
        {LevelRecord,"<cr>Time</c> (best att.): 10s","최고 기록 소요 시간",": 10초",'r',false},
        {LevelRecord,"Practice Attempts: 12","연습 시도 횟수",": 12",'o',false},
        {LevelRecord,"Leaderboard: 81%","순위표",": 81%",'j',false},
        {LevelRecord,"Normal: 100%","일반",": 100%",'p',false},
        {LevelRecord,"Progress: ","진행도",":",'o',false}
    };
    for(auto r:rows) {
        auto field=settingsKey(r.raw.substr(0,r.raw.find(':')));
        auto style=level::rowStyle(field,r.raw,r.screen==LevelHelp);
        auto result=translate(r.screen,r.raw);
        auto cut=style.split(result);
        if(style.tag!=r.tag || style.value!=r.value || cut==result.npos ||
           result.substr(0,cut)!=r.head || result.substr(cut)!=r.tail) {
            std::cerr<<"Bad level row: "<<r.raw<<" -> "<<result<<"\n";
            return 46;
        }
    }
    static_assert(!level::rowStyle("level name","Level Name: Easy",false).tag);
    static_assert(level::rowStyle("uploaded","Uploaded: <cy>2 days ago</c>",false).value);
    static_assert(level::rowColor<RGB>('g').g==227 && level::rowColor<RGB>('y').b==0);
    std::cout<<"Verified "<<std::size(rows)<<" colored level rows.\n";
    std::cout<<"Verified level data, mode and difficulty context, length, stats and "
             <<std::size(level::faces)*3<<" difficulty frame sizes.\n";
    if(!triggerScreen("SetupMoveCommandPopup") || !triggerScreen("SetupAreaRotateTriggerPopup") ||
       !triggerScreen("SetupItemCompareTriggerPopup") || !triggerScreen("SelectEventLayer") ||
       triggerScreen("AccountBanPopup") || triggerScreen("SetupTriggerPopup") ||
       triggerScreen("SetupUnknownPopup") || triggerScreen("SomeModSetupMoveCommandPopup")) return 30;
    std::string_view previous;
    for(auto name:triggerScreens) {
        if(name<=previous) return 31;
        previous=name;
    }
    previous={};
    for(auto [en,kr]:triggerFields) {
        if(en<=previous || triggerField(en)!=kr || kr.empty() ||
           korean_text::normalize(kr,200,printable)!=kr) {
            std::cerr<<"Bad trigger field "<<en<<"\n"; return 32;
        }
        previous=en;
    }
    std::set<std::string> descriptions;
    for(auto [en,kr]:triggerHelp) {
        auto key=triggerKey(en);
        std::string wrapped(en);
        std::replace(wrapped.begin(),wrapped.end(),' ','\n');
        if(!descriptions.insert(key).second || korean_text::normalize(kr,1024,printable)!=kr ||
           !expect(TriggerHelp,wrapped,kr) || !expect(TriggerHelp,"<cy>"+std::string(en)+"</c>",kr) ||
           !expect(TriggerHelp,wrapped+" extra","") || !expect(Settings,en,"")) return 33;
    }
    if(!expect(Trigger,"Spawn Trigger","") || !expect(Trigger,"Toggle Trigger","") ||
       !expect(Trigger,"Setup Move Command","") || !expect(Trigger,"Setup Keyframe 5","") ||
       !expect(Trigger,"Item Edit Trigger","") || !expect(Trigger,"Setup Shader Trigger","") ||
       !expect(Trigger,"Touch\nTrigger","접촉 시 실행") ||
       !expect(Trigger,"Target Group ID:","대상 그룹 ID:") ||
       !expect(Trigger,"Move Time: -1.00","이동 시간: -1.00") ||
       !expect(Trigger,"Opacity: 0.50","불투명도: 0.50") ||
       !expect(Trigger,"Hue: Mixed","색조: 혼합") ||
       !expect(Trigger,"Portal: Ship","비행선 포털") ||
       !expect(Trigger,"Elastic In Out","탄성 가속 후 감속") ||
       !expect(Trigger,"T = (A + B) x M","") || !expect(Trigger,"-12.45","") ||
       !expect(Trigger,"Target ID: user1","") || !expect(Trigger,"User's Level","") ||
       !expect(TriggerHelp,"Rotate","") || !expect(TriggerHelp,"Move Time:","") ||
       !expect(TriggerHelp,"<xx>Changes the gravity for the player.</c>","") ||
       !expect(Settings,"Target Group ID","")) return 34;
    std::cout<<"Verified "<<std::size(triggerScreens)<<" trigger-related screens, "
             <<std::size(triggerFields)<<" controls and aliases, "<<descriptions.size()<<" descriptions.\n";
    if(!expect(Settings,"Parent","보호자 설정") || !expect(Parental,"Disable\nMessaging","메시지 차단") ||
       !expect(Parental,"Only Curated\nLevels","선별된 레벨만 허용") ||
       !expect(Parental,"Wrong answer!","정답이 아니에요!") || !expect(Parental,"5 x 7 = ","") ||
       !expect(HelpBody,"This feature is disabled by <cy>Parental Controls</c>.","보호자 설정으로 차단된 기능입니다.") ||
       settingsScreen("ParentalGateLayer")!=Parental || settingsScreen("ParentalPrivacyPopup")!=Parental) return 118;
    if(settingsScreen("GameSettingsLayer")!=Settings || settingsScreen("MoreOptionsLayer")!=Settings ||
       settingsScreen("KeybindingsLayer")!=Bindings || settingsScreen("GameLevelOptionsLayer")!=Game ||
       settingsScreen("VideoOptionsLayer")!=Video || settingsScreen("ParentalOptionsLayer")!=Parental ||
       settingsScreen("CreatorSettingsPopup") || settingsScreen("UnknownSettingsLayer")) return 17;

    {
        std::set<std::string_view> bodies;
        auto deletion=popup::lookup("Are you sure you want to <cr>delete</c> this level?\n<cy>This action cannot be undone.</c>");
        auto server=popup::lookup("Do you want to <cr>delete</c> this <cg>list</c> from the <cl>server</c>? <cy>(Your list will no longer be available online)</c>");
        if(deletion.group!=popup::Menus || deletion.text.find("되돌릴 수 없습니다")==std::string::npos ||
           server.group!=popup::Menus || server.text.find("온라인")==std::string::npos ||
           !expect(Support,"Remove Server List","서버에서 리스트 삭제") || !expect(Support,"DELETE","삭제") ||
           !expect(Support,"Move to Top","맨 위로 이동") || !expect(Support,"Copy","복사") ||
           !expect(Form,"Copy","") || popup::lookup("Do you want to delete this level from the server?").group) return 193;
        for(auto [group,key,text]:popup::messages) {
            std::string wrapped(key);
            std::replace(wrapped.begin(),wrapped.end(),' ','\n');
            auto msg=popup::lookup(wrapped);
            if(!bodies.emplace(key).second || group!=msg.group || text.empty() || msg.text!=text ||
               popup::lookup(std::string(key)+" extra").group) return 126;
        }
        auto unlink=popup::lookup("Are you sure you want to <cg>unlink</c> from the\naccount <cl>SomePlayer_2</c>?\n"
            "<cy>Unlinking will delete all data from this device.</c>");
        auto warning=popup::lookup("This will <cr>delete</c> ALL <cl>save data</c>.\nDo you want to continue?\n"
            "<cy>(You cannot undo this action)</c>");
        if(unlink.group!=popup::Accounts || unlink.text.find("SomePlayer_2")==std::string::npos ||
           unlink.text.find("이 기기의 모든 데이터가 삭제")==std::string::npos ||
           warning.group!=popup::Accounts || warning.text.find("되돌릴 수 없습니다")==std::string::npos ||
           popup::lookup("Open the account management page?").text!="계정 관리 페이지를 열까요?" ||
           popup::lookup("Open the account help page?").text!="계정 도움말 페이지를 열까요?" ||
           !expect(Account,"Manage","관리") || !expect(Account,"Unlink","연결 해제") ||
           !expect(Account,"Warning","경고") || !expect(Account,"DELETE","삭제") ||
           !expect(Account,"Cancel","취소") || !expect(Support,"Comment Rules","댓글 규칙")) return 127;
        for(auto input:{"Are you sure you want to unlink from the account X?",
                "Are you sure you want to unlink from the account <tag>X? Unlinking will delete all data from this device.",
                "This will delete ALL save data. Do you want to continue?", "Open the mod management page?",
                "Backup failed. Error code: X", "Please wait XX seconds before attempting to sync your account again.",
                "Delete","Cancel","Multi Profiles","Unknown mod"}) if(popup::lookup(input).group) return 128;
        for(auto [raw,expected]:{std::pair<std::string_view,std::string_view>{
                "You need an <cl>account</c> to send <cg>messages</c>.\nYou can create one for free in the <cy>main menu</c>.","메시지를 전송하려면"},
                {"Sync failed. Error code: -11","-11"},
                {"Please wait 23 seconds before attempting to back up your account again.","23초"},
                {"Backup failed. Error code: -5\nSize: 32.15/32MB. (Profile: 1.21, Levels: 30.94)","프로필 1.21, 레벨 30.94"},
                {"Thank you for logging in.\nYou have now linked your account:\n<cg>MixedCase</c>","MixedCase"},
                {"Thank you for registering.\nA confirmation email has been sent to your inbox <cy>AB@example.org</c>.\nPlease <cg>activate</c> your account.","AB@example.org"},
                {"You need to <cl>collect</c> atleast <cy>10 stars</c> to enable <cg>saving</c>.","별 10개"}}) {
            auto msg=popup::lookup(raw);
            if(msg.group!=popup::Accounts || msg.text.find(expected)==std::string::npos) return 129;
        }
        std::cout<<"Verified "<<bodies.size()<<" stock popup bodies, both unlink warnings, variable fields and unknown dialogs.\n";
    }
    std::set<std::string_view> helpKeys, actionKeys;
    for(auto const& h:settingHelp) {
        std::string wrapped(h.en);
        std::replace(wrapped.begin(),wrapped.end(),' ','\n');
        if(!helpKeys.insert(h.en).second || h.en!=settingsKey(h.en) || h.kr.empty() ||
           korean_text::normalize(h.kr,640,printable)!=h.kr ||
           !expect(HelpBody,wrapped,h.kr) || !expect(Settings,h.en,h.kr) ||
           !expect(Search,h.en,"") || !expect(Account,h.en,"")) return 18;
    }
    for(auto const& a:keyActions) {
        if(!actionKeys.insert(a.en).second || a.en!=normalize(a.en) || a.kr.empty() ||
           korean_text::normalize(a.kr,160,printable)!=a.kr ||
           !expect(Bindings,a.en,a.kr) || !expect(OfficialPage,a.en,"")) return 19;
    }
    if(!expect(Parental,"Disable\nMessaging","메시지 차단") ||
       !expect(Parental,"Only Curated\nLevels","선별된 레벨만 허용") ||
       !expect(Video,"Shows frames per second while playing.","플레이 중 초당 프레임 수를 표시합니다.") ||
       !expect(Settings,"Buttons\nPer Row:","한 줄당 버튼 수:") ||
       !expect(Game,"Enable Platformer\nSaves","플랫포머 저장 켜기") ||
       !expect(HelpBody,"Changing <cy>LDM</c> will <cr>delete</c> your <cg>saved</c>\n<cy>checkpoint</c> for this level.",
               "저사양 모드를 변경하면 이 레벨에 저장한 체크포인트가 삭제됩니다.") ||
       !expect(HelpBody,"Restarts in 0.6s instead of 1.0s upon death.","") ||
       !expect(HelpBody,"Confirm","") || !expect(HelpBody,"<unknown>Shows frames per second while playing.","") ||
       !expect(HelpBody,"This will clear <cr>all</c> platformer saves, <cy>including favorites</c>.\nContinue?",
               "즐겨찾기를 포함한 모든 플랫포머 저장 기록을 지웁니다. 계속할까요?") ||
       !expect(HelpBody,"This will clear platformer saves on all <cy>non-favorite</c> levels.\nContinue?",
               "즐겨찾기를 제외한 모든 플랫포머 저장 기록을 지웁니다. 계속할까요?") ||
       !expect(Bindings,"Restart Level","레벨 재시작") || !expect(Bindings,"Ctrl+R","") ||
       !expect(Bindings,"Spacebar","") || !expect(Settings,"Restart Level","")) return 20;
    std::cout<<"Verified "<<helpKeys.size()<<" setting descriptions and "<<actionKeys.size()
             <<" keybinding actions.\n";

    if(!expect(Settings,"  Disable  Auto\nCreator Controls  ","제작자 조작 자동 적용 끄기") ||
       !expect(Settings,"Enable Quick\r\nCheckpoints","빠른 체크포인트 켜기") ||
       !expect(Account,"Log In","로그인") || !expect(Account," SAVE ","저장") ||
       !expect(Account,"Load","불러오기") || !expect(Account,"Retry","다시 시도") ||
       !expect(Account,"Linked to account: SomePLAYER1","연결된 계정: SomePLAYER1") ||
       !expect(Account,"Linked to account: <tag>","") ||
       !expect(Account,"UnknownMod","") || !expect(Account,"Multi Profiles","") ||
       !expect(Pause,"Account","") || !expect(Stats,"Total Jumps: 1,234","총 점프: 1,234") ||
       !expect(Stats,"Total Jumps: abc","") || !expect(Search,"My level name","") ||
       !expect(Settings,"Account settings","") || !expect(Form,"Save","") ||
       !expect(Account,"저장","") || !expect(Account,"Save the game","") ||
       !expect(Account,std::string(2048,'a'),"") || !expect(Creator,"Gauntlets","건틀릿") ||
       !expect(Creator,"map","지도") || !expect(Creator,"map packs","맵 팩")) return 3;
    if(!expect(Creator,"Paths","힘의 길") || !expect(Creator,"VERSUS","대전") ||
       !expect(QuitDialog,"Quit Game","게임 종료") ||
       !expect(QuitDialog,"Are you sure you want to <cr>quit</c>?","게임을 종료할까요?") ||
       !expect(QuitDialog,"Are you sure you want\nto quit?","게임을 종료할까요?") ||
       !expect(QuitDialog,"Cancel","취소") || !expect(QuitDialog,"Quit","종료") ||
       !expect(QuitDialog,"Yes","예") || !expect(QuitDialog,"No","아니요") ||
       !expect(QuitDialog,"Leave room?","") || !expect(Creator,"Quit Game","")) return 82;
    if(!expect(Creator,"Daily","데일리") || !expect(Creator,"WEEKLY","위클리") ||
       !expect(LevelData,"Gauntlet","건틀릿") || !expect(LevelData,"Gauntlets","건틀릿") ||
       !expect(Stats,"Completed Daily Levels: 7","완료한 데일리 레벨: 7") ||
       !expect(Stats,"Completed Gauntlets: 4","완료한 건틀릿: 4") ||
       !expect(Settings,"Save Gauntlets","건틀릿 저장") ||
       !expect(TimedTitle,"Daily Level","데일리 레벨") ||
       !expect(TimedTitle,"Weekly Demon","위클리 데몬") ||
       !expect(TimedTitle,"Daily #3666","데일리 #3666") ||
       !expect(TimedTitle,"Weekly #467","위클리 #467") ||
       !expect(TimedTitle,"New Daily Level in: 17h 55min","다음 데일리 레벨까지 17시간 55분") ||
       !expect(TimedTitle,"New Weekly Demon in: 6d 3h","다음 위클리 데몬까지 6일 3시간") ||
       !expect(TimedTitle,"Daily #playlist","") || !expect(TimedTitle,"Fire","") ||
       !expect(GauntletTitle,"The Lost Gauntlets","로스트 건틀릿") ||
       !expect(GauntletTitle,"Fire Gauntlet","파이어 건틀릿") ||
       !expect(GauntletTitle,"Ice","아이스") || !expect(GauntletTitle,"Poison","포이즌") ||
       !expect(GauntletTitle,"Unknown Gauntlet","") || !expect(LevelRow,"Fire","") ||
       !expect(OfficialPage,"Complete This Level In\nPractice Mode","") ||
       !expect(OfficialPage,"Complete This Level In\nNormal Mode","")) return 80;
    for(auto const& name:gauntletNames)
        if(!expect(GauntletTitle,name.en,name.kr) ||
           !expect(GauntletTitle,std::string(name.en)+" Gauntlet",std::string(name.kr)+" 건틀릿")) return 81;
    if(!expect(OfficialPage,"Normal Mode","일반 모드") ||
       !expect(OfficialPage,"Practice Mode","연습 모드") ||
       !expect(OfficialPage,"54%","") ||
       !expect(Condition,"Complete 'Stereo Madness' in Normal mode","Stereo Madness 일반 모드로 클리어하기") ||
       !expect(Condition,"Completed 'xStep' in Practice mode","xStep 연습 모드로 클리어") ||
       !expect(Condition,"Complete 'Theory of\nEverything 2' in Practice mode","Theory of Everything 2\n연습 모드로 클리어하기") ||
       !expect(Condition,"Collect all 3 Secret Coins on 'Deadlocked'","Deadlocked 비밀 코인 3개 모두 모으기") ||
       !expect(Condition,"Completed Tower level 4","Tower 4단계 클리어") ||
       !expect(Condition,"Complete Tower level 5","") ||
       !expect(Condition,"Complete 'Custom Level' in Normal mode","") ||
       !expect(Condition,"Complete 'Dash' in Normal mode extra","") ||
       !expect(Condition,"Complete a user created level in Normal mode","") ||
       !expect(Condition,"Complete 5 Demon difficulty levels in Normal mode","") ||
       !expect(Unlock,"Collect 7 more <cy>Secret Coins</c> to unlock this <cl>level</c>!",
                      "비밀 코인 7개를 더 모으면 이 레벨이 열립니다!") ||
       !expect(Unlock,"Collect 10 more Secret Coins\nto unlock this level!",
                      "비밀 코인 10개를 더 모으면\n이 레벨이 열립니다!") ||
       !expect(Unlock,"Collect -3 more Secret Coins to unlock this level!","") ||
       !expect(Account,"Complete 'Dash' in Normal mode","")) return 9;

    // Exercise the achievement variants present in 2.2091, both before and
    // after completion. Wrapped captions must keep the full name on one line.
    std::set<std::string> checked;
    auto check=[&](std::string const& input, std::string const& name) {
        auto output=translate(Condition,input);
        auto wrapped=officialCondition(input,true);
        if(!output.starts_with(name+" ") || !wrapped.starts_with(name+"\n") ||
           korean_text::normalize(output,160,printable)!=output ||
           !checked.insert(input).second) {
            std::cerr<<"Failed official condition "<<input<<"\n";
            return false;
        }
        return true;
    };
    for(auto title:officialTitles) {
        if(!expect(OfficialPage,title,"") || !expect(Condition,title,"")) return 10;
    }
    for(bool done:{false,true}) {
        std::string clear=done?"Completed ":"Complete ";
        std::string coins=done?"Collected all 3 Secret Coins on ":"Collect all 3 Secret Coins on ";
        for(size_t i=0;i<std::size(officialTitles);++i) {
            std::string name(officialTitles[i]);
            if(!check(clear+"'"+name+"' in Normal mode",name)) return 11;
            if(i<22 && !check(clear+"'"+name+"' in Practice mode",name)) return 12;
        }
        for(std::string name:{"Press Start","Nock Em","Power Trip","The Seven Seas","Viking Arena",
                              "Airborne Robots","Clubstep","Theory of Everything 2","Deadlocked"}) {
            if(!check(coins+"'"+name+"'",name)) return 13;
        }
        for(int i=1;i<=4;++i) {
            auto n=std::to_string(i);
            auto name="Tower "+n+"단계";
            if(!check(clear+"Tower level "+n,name) || !check(coins+"Tower level "+n,name)) return 14;
        }
        if(!check(clear+"'Clubstep' in Normal mode (Steam Exclusive Bonus)","Clubstep")) return 15;
    }
    if(checked.size()!=156) return 16;
    std::cout<<"Verified "<<checked.size()<<" official conditions and unchanged English titles.\n";
    std::cout<<"Passed "<<std::size(phrases)<<" phrases, "<<seen.size()<<" screen mappings, context, names, counts and fallback tests.\n";
}
