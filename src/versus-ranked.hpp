#pragma once
#include "translations.hpp"
#include "versus-room.hpp"

namespace ko::versus {
enum class Area { Other, Ranked, Ban, Battle, Result, Room, QuickChat };

constexpr Area area(View kind,View id) {
    constexpr View prefix="tipp7.versus/";
    if(id.starts_with(prefix)) {
        auto name=id.substr(prefix.size());
        if(name=="group-result" || name=="group-result-timer" || name=="group-result-countdown")
            return Area::Result;
        if(name=="group-cards" || name=="group-spectate-hud" || name=="versus-spectator-pause" ||
           name.starts_with("versus-group-spectate") || name.starts_with("spectator-live-warning") ||
           name.starts_with("versus-pause-") || name.starts_with("versus-reroll") ||
           name=="group-freeplay-spectate" || name=="versus-replay-hud") return Area::Battle;
        if(name=="versus-lobby" || name=="versus-room" || name=="versus-group-room" ||
           name=="versus-live-matches" || name=="room-rules" || name=="rules-panel" ||
           name=="map-pool-list" || name=="versus-map-ratings" || name=="versus-sound-settings" ||
           name=="versus-battle-display" || name=="emote-picker") return Area::Room;
        if(name.starts_with("season2-ban-") || name=="versus-season2-map-bans") return Area::Ban;
        if(name=="battle-result" || name=="result-confirmation" ||
           name.starts_with("season2-result")) return Area::Result;
        if(name=="battle-hud" || name=="player-cards" || name=="versus-launch-wait") return Area::Battle;
        if(name.starts_with("season2-") || name.starts_with("ranked-") ||
           name=="title-unlocked-toast" || name=="versus-my-ranked-panel" ||
           name=="versus-ranked-lives") return Area::Ranked;
    }
    if(!kind.starts_with("versus::")) return Area::Other;
    auto name=kind.substr(kind.rfind("::")+2);
    if(name=="GroupResultPopup") return Area::Result;
    if(name=="GroupHUD" || name=="SpectatorRunner") return Area::Battle;
    if(name=="QuickChatPopup") return Area::QuickChat;
    if(name=="LobbyLayer" || name=="RoomLayer" || name=="GroupRoomLayer" ||
       name=="JoinRoomPopup" || name=="JoinGroupPopup" || name=="CreateRoomPopup" ||
       name=="RoomPinPopup" || name=="GameRulesPopup" || name=="GroupRulesPopup" ||
       name=="MapSelectionPopup" || name=="MapRoulettePopup" || name=="LobbySongPopup" ||
       name=="GroupSpectatePopup" || name=="RemovePlayerPopup" || name=="MapRatingsPopup" ||
       name=="EmotePickerPopup" || name=="LiveMatchesPopup" || name=="MatchDetailPopup" ||
       name=="SettingsPopup" || name=="PlayerPopup" || name=="HistoryPopup") return Area::Room;
    if(name=="Season2BanBoard" || name=="Season2MapBansPopup") return Area::Ban;
    if(name=="Season2ResultView" || kind.starts_with("versus::s2result::")) return Area::Result;
    if(name=="BattleHUD") return Area::Battle;
    if(name.starts_with("Ranked") || name.starts_with("Season2") || name=="LoungeMap" ||
       name=="SeasonPicker" ||
       name=="QueueMinesweeper" || name=="QueueGamePopup" || name=="QueueGamePicker" ||
       name=="DuelConfirmPopup" || name=="DuelRequestsPopup" || name=="MyDodgeLogPopup" ||
       name=="DodgeLogPopup" || name=="DownloadFailPopup") return Area::Ranked;
    return Area::Other;
}

enum class Status { None, Pending, Final };
inline Status status(Area where,View key) {
    if(where!=Area::Battle && where!=Area::Result) return Status::None;
    if(key=="confirming match result..." || key=="checking result...") return Status::Pending;
    if((key.starts_with("battle over - ") && key.ends_with(" wins")) ||
       key=="group result" || key=="round result" || key=="you lost" || key=="you won!" || key=="match result" || key=="draw" ||
       key=="draw!" || key=="victory" || key=="defeat" || key=="wins!" || key.ends_with(" wins!"))
        return Status::Final;
    return Status::None;
}

inline View rankName(View key) {
    if(key=="g.o.a.t" || key=="g.o.a.t.") return "고트";
    return level::lookup(level::difficulties,key);
}

// Resolve a pair only at a change of status. The caller checks that both
// labels are attached to the same scene before hiding either of them.
enum class Hide { Neither, Incoming, Existing };
constexpr Hide overlap(Status incoming,Status existing,bool existingVisible) {
    if(incoming==Status::Final && existing==Status::Pending) return Hide::Existing;
    if(incoming==Status::Pending && existing==Status::Final && existingVisible) return Hide::Incoming;
    return Hide::Neither;
}

inline std::string nextRank(View key) {
    auto i=key.find(" more to ");
    if(i==View::npos || !level::digits(key.substr(0,i))) return {};
    auto rest=key.substr(i+9);
    auto cut=rest.find(" (r");
    auto tier=rankName(rest.substr(0,cut));
    if(tier.empty()) return {};
    std::string result=std::string(tier)+"까지 "+std::string(key.substr(0,i))+"점";
    if(cut!=View::npos) {
        auto rating=rest.substr(cut+3);
        if(!rating.ends_with("+)") || !level::digits(rating.substr(0,rating.size()-2))) return {};
        result+=" (R"+std::string(rating);
    }
    return result;
}

inline std::string downloads(View key) {
    // The cup selector joins up to four independently changing fields.
    std::string out;
    for(auto [prefix,label]:{level::Entry{"standard map: ","일반 맵"},{"demon map: ","데몬 맵"},
                              {"music: ","음악"},{"sfx: ","효과음"}}) {
        if(!key.starts_with(prefix)) continue;
        key.remove_prefix(prefix.size());
        auto end=key.find(' ');
        auto value=key.substr(0,end);
        if(!out.empty()) out+="  ";
        out+=label;
        out+=' ';
        if(value=="ok") out+="완료";
        else if(value=="checking...") out+="확인 중...";
        else if(value=="downloading...") out+="받는 중...";
        else if(value=="failed") out+="실패";
        else if(value=="skipped") out+="건너뜀";
        else if(!value.empty() && value.find_first_not_of("0123456789/%")==View::npos) out+=value;
        else return {};
        if(end==View::npos) return out;
        key.remove_prefix(end+1);
    }
    return {};
}

inline std::string localize(Area where,View raw) {
    if(where==Area::Other || raw.empty() || raw.size()>1024) return ko::translate(Versus,raw);
    auto normalized=settingsKey(raw);
    View key=normalized;
    // Give stock labels precedence over sentences with arbitrary names.
    if(key=="by rating" || key=="by reason" || key=="the host left the room." || key=="music: ok")
        return single(key);
    if(where==Area::QuickChat) {
        if(auto reply=level::lookup(room::replies,key); !reply.empty()) return std::string(reply);
    }
    if(where==Area::Room || where==Area::Result || where==Area::Battle) {
        if(auto result=room::message(raw,key); !result.empty()) return result;
    }
    if(where==Area::Ban) {
        if(key=="ban") return "제외";
        if(key=="banned") return "제외됨";
        if(key=="play") return "선택";
    }
    // Only translate the fixed suffix. Keep spelling and case of the variable field.
    auto suffix=[&](View ending,View korean)->std::string {
        if(raw.size()<=ending.size()) return {};
        auto tail=raw.substr(raw.size()-ending.size());
        if(tail.front()!=' ' || normalize(tail)!=ending.substr(1)) return {};
        return std::string(raw.substr(0,raw.size()-ending.size()))+std::string(korean);
    };
    if((where==Area::Ban || where==Area::Ranked || where==Area::Room) && key.ends_with(" is played!"))
        return suffix(" is played!"," 맵으로 대전합니다!");
    if((where==Area::Ban || where==Area::Ranked || where==Area::Room) && key.ends_with(" is banning a map..."))
        return suffix(" is banning a map..."," 님이 맵을 제외하는 중...");
    if(where==Area::Result || where==Area::Battle) {
        if(key.ends_with(" wins!")) return suffix(" wins!"," 승리!");
    }
    if(key.starts_with("by ") && raw.size()>3 && normalize(raw.substr(0,3))=="by" &&
       (where==Area::Ban || where==Area::Ranked || where==Area::Room)) return "제작 · "+std::string(raw.substr(3));
    if((key.starts_with("id ") || key.starts_with("id: ")) && key.ends_with(" ago")) {
        auto first=key.starts_with("id: ") ? 4u : 3u;
        auto pos=key.rfind(" | ");
        if(pos!=View::npos && level::digits(key.substr(first,key.find(' ',first)-first))) {
            auto age=formatted(key.substr(pos+3));
            auto prefix=raw.substr(0,raw.rfind('|'));
            if(!age.empty() && prefix.size()<raw.size()) return std::string(prefix)+"| "+age;
        }
    }
    if(key.find(" more to ")!=View::npos && !key.starts_with("you: ")) return nextRank(key);
    if(key.starts_with("you: ")) {
        auto rest=key.substr(5);
        auto split=rest.find(" | ");
        auto self=rest.substr(0,split);
        if(split!=View::npos) {
            auto title=self=="placement" ? View("배치전") : rankName(self);
            auto tail=rest.substr(split+3);
            if(!title.empty() && tail.find(" lives")!=View::npos) {
                auto lives=single(tail);
                if(!lives.empty()) return "나 · "+std::string(title)+" | "+lives;
            }
        }
        auto rating=self.rfind(" r");
        auto rank=rankName(self.substr(0,rating));
        if(!rank.empty() && rating!=View::npos && level::digits(self.substr(rating+2))) {
            std::string text="나 · "+std::string(rank)+" R"+std::string(self.substr(rating+2));
            if(split==View::npos) return text;
            auto tail=rest.substr(split+3);
            auto next=tail=="the top tier" ? std::string("최고 티어") : nextRank(tail);
            if(!next.empty()) return text+" | "+next;
        }
    }
    if(key.starts_with("standard map: ") || key.starts_with("demon map: ") ||
       key.starts_with("music: ") || key.starts_with("sfx: ")) {
        if(auto result=downloads(key); !result.empty()) return result;
    }
    if(raw.find('\n')!=View::npos) return ko::translate(Versus,raw);
    return versus::translate(key);
}
}
