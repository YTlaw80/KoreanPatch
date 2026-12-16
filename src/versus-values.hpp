#pragma once
#include <array>
#include "level-data.hpp"
#include <string>
#include <string_view>

namespace ko::versus {
using View=std::string_view;
// @ consumes a number, @0 etc. insert the original digits, sign and precision.
// Require the complete English message. Never capture a name or free text.
struct Format { View source, target; };
inline constexpr Format formats[]={
    {"time @% of map (beta)","맵 길이의 @0% (베타)"},{"@ life","목숨 @0개"},
    {"@ attempt","시도 @0회"},{"@:@ (beta)","@0:@1 (베타)"},
    {"waiting for players... @ / @","참가자 대기 중... @0 / @1명"},
    {"@ players connected","@0명 접속 중"},{"@ player connected","@0명 접속 중"},
    {"@ playing - ready up for the next round","@0명 플레이 중 · 다음 라운드를 준비하세요"},
    {"@ of @ still playing","@1명 중 @0명 플레이 중"},{"alive @ / @","생존 @0 / @1명"},
    {"@ to start","시작까지 @0초"},{"starting in @...","@0초 후 시작..."},
    {"playing - now @%","플레이 중 · 현재 @0%"},{"first to reach @%","@0% 먼저 달성"},
    {"@ fails","실패 @0회"},{"clear @","클리어 @0"},{"@% | @ failed runs","@0% | 실패 @1회"},
    {"@% | @ failed run","@0% | 실패 @1회"},{"@+@ coins","코인 @0+@1개"},{"@+@ coin","코인 @0+@1개"},
    {"remaining @:@","남은 시간 @0:@1"},{"@ / @ ready","준비 @0 / @1명"},
    {"@ / @ players","참가자 @0 / @1명"},{"@ players","참가자 @0명"},{"@ player","참가자 @0명"},
    {"@ maps","맵 @0개"},{"@ map","맵 @0개"},{"@ liked, @ disliked","좋아요 @0 · 싫어요 @1"},
    {"you can add @ maps at most.","맵을 최대 @0개까지 추가할 수 있습니다."},
    {"you can add @ map at most.","맵을 최대 @0개까지 추가할 수 있습니다."},
    {"song @ has no downloadable audio url.","@0번 곡의 다운로드 주소가 없습니다."},
    {"level id @","레벨 ID @0"},{"you @ vs @","나 @0 대 @1"},{"@ mb","@0 MB"},
    {"@ lives (long @, xl @)","목숨 @0개 (긺 @1개, 매우 긺 @2개)"},
    {"@ lives (long @, xl -)","목숨 @0개 (긺 @1개, 매우 긺 없음)"},
    {"@ lives (long @)","목숨 @0개 (긺 @1개)"},{"@ lives (xl @)","목숨 @0개 (매우 긺 @1개)"},
    {"@ lives (long -, xl @)","목숨 @0개 (긺 없음, 매우 긺 @1개)"},
    {"@ / @ lives","목숨 @0 / @1"},{"@ in a row @","@0연승 @1"},{"@+ in a row @","@0연승 이상 @1"},
    {"@ streak bonus","연승 보너스 @0"},{"#---- / @","@0명 중 순위 미정"},
    {"@ / @ banned","@0 / @1개 제외"},
    {"@ banned","@0개 제외"},{"waiting for @ players:","@0명 대기 중"},
    {"this match is lost in @ s if the connection does not return.","@0초 안에 다시 연결되지 않으면 패배합니다."},
    {"@ years ago","@0년 전"},{"@ year ago","@0년 전"},{"@ months ago","@0개월 전"},
    {"@ month ago","@0개월 전"},{"@ days ago","@0일 전"},{"@ day ago","@0일 전"},
    {"@% | best in @","@0% | 최고 기록 @1"},
    {"@ seconds remaining","@0초 남음"},{"@ second remaining","@0초 남음"},
    {"@ / @ | revealing...","@0 / @1 | 티어 공개 중..."},
    {"@m @s","@0분 @1초"},{"@h @m","@0시간 @1분"},{"@s","@0초"},{"@m","@0분"},
    {"music @/@","음악 @0/@1"},{"sfx @/@","효과음 @0/@1"},
    {"sfx @/@ (@ skipped)","효과음 @0/@1 (@2개 건너뜀)"},
    {"@% ready","@0% 준비 완료"},{"new best @%!","최고 기록 @0%!"},
    {"season @ ends in @ days @:@:@","시즌 @0 종료까지 @1일 @2:@3:@4"},
    {"season @ ends in @ day @:@:@","시즌 @0 종료까지 @1일 @2:@3:@4"},
    {"season @ ends in @:@:@","시즌 @0 종료까지 @1:@2:@3"},
    {"season @ has ended","시즌 @0 종료"},
    {"season @","시즌 @0"},{"s@","시즌 @0"},
    {"placement @/@","배치전 @0/@1"},{"@w @l","@0승 @1패"},{"@ matches","대전 @0회"},
    {"@ / @ playing","@0 / @1명 플레이 중"},{"avg #@","평균 @0위"},
    {"series @-@","시리즈 @0-@1"},{"time @:@","시간 @0:@1"},
    {"progress: @ / @","진행도 @0 / @1"},{"version check failed - retrying (@/3)","버전 확인 실패 · 재시도 중 (@0/3)"},
    {"@% of map","맵 길이의 @0%"},{"@ more to go","@0회 남음"},
    {"target @%","목표 @0%"},{"att @","시도 @0"},{"att @/@","시도 @0/@1"},
    {"best @%","최고 @0%"},{"died at @%","@0%에서 실패"},
    {"review result | auto-return in @s","결과 확인 · @0초 후 자동 복귀"},
    {"played before: best @%","이전 최고 @0%"},{"before @%","이전 @0%"},
    {"more coins: @ vs @","코인 우세 @0 대 @1"},{"fewer coins: @ vs @","코인 열세 @0 대 @1"},
    {"decided by coins: @ vs @","코인으로 결정 @0 대 @1"},
    {"time's up - your best @% vs @%","시간 종료 · 내 최고 @0% 대 @1%"},
    {"time's up - best @% vs @%","시간 종료 · 최고 @0% 대 @1%"},
    {"best within the time: @% vs @%","제한 시간 내 최고 @0% 대 @1%"},
    {"pause in @","@0초 후 일시 정지"},
    {"your runs are not reaching the server. this match is lost in @ s if the connection does not return.","서버에 기록이 전송되지 않습니다. @0초 안에 다시 연결되지 않으면 패배합니다."},
    {"this old replay has no positions and drifted: it died at @%.","위치 정보가 없는 구버전 리플레이라 오차가 생겨 @0%에서 실패했습니다."},
    {"coins @/@","코인 @0/@1"},{"coins @","코인 @0개"},{"replay @%","리플레이 @0%"},
    {"recorded at @ tps, shown at your @ tps (smoothed).","@0 TPS 녹화 · 현재 @1 TPS로 보정해 재생합니다."},
    {"recorded at @ tps, shown at your @ tps in real time.","@0 TPS 녹화 · 현재 @1 TPS로 실시간 재생합니다."},
    {"runner @ / best @","러너 @0 / 최고 @1"},{"time @:@ (beta)","시간 @0:@1 (베타)"},
    {"time @% of map","맵 길이의 @0%"},{"cancel (@)","취소 (@0)"},{"level @","레벨 @0"},
    {"enter @-@ players.","인원을 @0~@1명으로 설정하세요."},{"max players (@-@)","최대 인원 (@0~@1명)"},
    {"direction: @ deg","방향 @0도"},{"run @","시도 @0"},{"now @% | run @","현재 @0% · 시도 @1"},
    {"win : @","승리 @0회"},{"enter a number from 1 to @.","1~@0 사이의 숫자를 입력하세요."},
    {"pick an emote for slot @","@0번 칸의 이모티콘 선택"},{"yours @/@","내 맵 @0/@1"},
    {"song @","음악 @0"},{"song @ could not be downloaded.","@0번 곡을 받지 못했습니다."},
    {"song @ (tap to download)","@0번 곡 (눌러서 받기)"},{"downloading song @...","@0번 곡 다운로드 중..."},
    {"speed: @x","속도 @0배"},{"speed @x","속도 @0배"},{"@ / @ tier ----","@0 / @1 티어 ----"},
    {"@ / @ rating ---- tier ----","@0 / @1 레이팅 ---- 티어 ----"},
    {"searching @ / playing @","매칭 중 @0명 / 플레이 중 @1명"},
    {"#@ / @ | top @%","@1명 중 @0위 · 상위 @2%"},{"#@ / @ top @%","@1명 중 @0위 · 상위 @2%"},
    {"tried @ times. waiting for your opponent's download...","@0회 시도 · 상대 다운로드 대기 중..."},
    {"map download failed - trying again (@/@)...","맵 다운로드 실패 · 재시도 중 (@0/@1)..."},
    {"wait @:@","대기 @0:@1"},{"top @-@%","상위 @0~@1%"},{"r@ or less","R@0 이하"},
    {"the count starts over at @.","@0부터 다시 집계합니다."},
    {"download fail @ in 2 hours: counted as @ dodges (dodge stack @).","2시간 내 다운로드 실패 @0회 · 이탈 @1회로 집계 (누적 @2회)."},
    {"download fails in 2 hours: @ / @ (warning only). from the next one, each fail counts as @ dodges.","2시간 내 다운로드 실패 @0/@1회 (경고). 다음 실패부터 이탈 @2회씩 추가됩니다."},
    {"download fails in 2 hours: @ / @ (warning only). after @ more, each fail counts as @ dodges.","2시간 내 다운로드 실패 @0/@1회 (경고). 앞으로 @2회 더 실패하면 이후 매번 이탈 @3회로 집계됩니다."},
    {"your dodge stack @ / @","누적 이탈 @0 / @1"},
    {"leaving after the map bans have chosen the map = @ dodges.","맵 제외가 끝나고 맵이 정해진 뒤 나가면 이탈 @0회입니다."},
    {"leaving after the roulette has chosen the map = @ dodges.","추첨으로 맵이 정해진 뒤 나가면 이탈 @0회입니다."},
    {"@ dodges: your rating in that match's cup drops as if you lost @ games to a player of your rating, and matchmaking in both cups is closed for @ minutes. the stack then stays at @.","이탈 @0회 시 해당 컵에서 같은 레이팅의 상대에게 @1패한 만큼 점수가 내려갑니다. 두 컵의 매칭이 @2분간 제한되고 누적 횟수는 @3회가 됩니다."},
    {"@ dodges: your rating drops as if you lost @ games to a player of your rating, and matchmaking is closed for @ minutes. the stack then stays at @.","이탈 @0회 시 같은 레이팅의 상대에게 @1패한 만큼 점수가 내려갑니다. 매칭이 @2분간 제한되고 누적 횟수는 @3회가 됩니다."},
    {"@ season 2 maps played normally clear the stack (wins, losses and draws; not duels).","시즌 2 맵 @0개를 정상적으로 플레이하면 누적 횟수가 초기화됩니다. 승패와 무승부는 포함하며 결투는 제외합니다."},
    {"@ ranked maps played normally clear the stack (wins, losses and draws).","랭크전 맵 @0개를 정상적으로 플레이하면 누적 횟수가 초기화됩니다. 승패와 무승부 모두 포함합니다."},
    {"if your game cannot download a map your opponent has, the match is canceled. the first @ in 2 hours only warn; each later one = @ dodges.","상대가 받은 맵을 받지 못하면 대전이 취소됩니다. 2시간 내 처음 @0회는 경고만 주고 이후부터 이탈 @1회씩 추가합니다."},
    {"win streak x@","@0연승"},{"win streak x@ @ bonus","@0연승 · 보너스 @1"},
    {"@w @l | win rate @%","@0승 @1패 · 승률 @2%"},{"map experience -@% loss","맵 경험 · 감점 @0% 감소"},
    {"penalty now: rating as @ losses + @ min without matchmaking.","현재 페널티 · @0패만큼 감점, @1분간 매칭 제한."},
    {"at @: rating as @ losses + @ min without matchmaking.","@0회 시 @1패만큼 감점, @2분간 매칭 제한."},
    {"no free cancels left (@ per 5 minutes).","무료 취소 횟수를 모두 썼습니다 (5분당 @0회)."},
    {"leaving now is @ dodge (stack @/@ -> @).","지금 나가면 이탈 @0회입니다 (누적 @1/@2 → @3)."},
    {"leaving now is @ dodges (stack @/@ -> @).","지금 나가면 이탈 @0회입니다 (누적 @1/@2 → @3)."},
    {"players rated @ or more below you can't send you duel requests.","나보다 레이팅이 @0 이상 낮은 플레이어는 결투를 요청할 수 없습니다."},
    {"r@ and up","R@0 이상"},{"allow duel requests from all @ blocked players again?","차단한 @0명 모두의 결투 요청을 다시 받을까요?"},
    {"gddl tier @","GDDL 티어 @0"},{"gddl tiers @-@","GDDL 티어 @0~@1"},{"@-@ stars","별 @0~@1개"},
    {"you: placement @ / @","내 배치전 @0 / @1"},{"you: placement @ / @ (k @)","내 배치전 @0 / @1 (K @2)"},
    {"you: r@. vs an equal opponent: a win @, a loss @","내 레이팅 R@0 · 같은 레이팅 상대에게 승리 @1, 패배 @2"},
    {"placement (@ games): k @. the next @ matches: at least k @. a draw: no change.","배치전 @0경기는 K @1, 다음 @2경기는 최소 K @3입니다. 무승부는 변동이 없습니다."},
    {"below @","@0 미만"},{"first @ ranked matches: never less than the @ row. draw: no change, new map.","첫 랭크전 @0경기는 @1행 이상을 적용합니다. 무승부면 점수 변동 없이 새 맵에서 겨룹니다."},
    {"@ mines | @ safe left","지뢰 @0개 · 안전한 칸 @1개 남음"},
    {"you can appeal again (@ left).","다시 이의 신청할 수 있습니다 (@0회 남음)."},
    {"think this ban is wrong? send an appeal (@ per ban).","잘못된 제재라고 생각하면 이의를 신청하세요. 제재당 @0회 가능합니다."},
    {"bans (@)","이용 제한 (@0)"},{"r.bans (@)","신고 제한 (@0)"},{"@ active","적용 중 @0건"},
    {"@ of @ found","@1건 중 @0건 찾음"},{"@ kb/s eta @s","@0 KB/s · 약 @1초 남음"}
};

inline std::string formatted(View key) {
    if(key.find_first_of("0123456789")==View::npos) return {};
    for(auto [source,target]:formats) {
        View rest=key;
        std::array<View,5> values{};
        size_t count=0;
        while(count<values.size()) {
            auto marker=source.find('@');
            if(marker==View::npos || !rest.starts_with(source.substr(0,marker))) break;
            rest.remove_prefix(marker);
            source.remove_prefix(marker+1);
            auto digit=[](char c){return c>='0' && c<='9';};
            size_t end=rest.starts_with('+') || rest.starts_with('-') ? 1 : 0;
            if(end>=rest.size() || !digit(rest[end])) break;
            while(end<rest.size() && digit(rest[end])) ++end;
            if(end+1<rest.size() && rest[end]=='.' && digit(rest[end+1])) {
                ++end;
                while(end<rest.size() && digit(rest[end])) ++end;
            }
            if(end>14) break;
            auto n=rest.substr(0,end);
            rest.remove_prefix(n.size());
            values[count++]=n;
        }
        if(rest!=source || source.find('@')!=View::npos || !count) continue;
        std::string out;
        for(size_t i=0;i<target.size();++i) {
            if(target[i]!='@') {out+=target[i];continue;}
            if(++i==target.size() || static_cast<size_t>(target[i]-'0')>=count) return {};
            out+=values[target[i]-'0'];
        }
        return out;
    }
    return {};
}
}
