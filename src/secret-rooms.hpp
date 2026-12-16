#pragma once
#include <array>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace ko::secret {
using View=std::string_view;
struct Line { View key, text; };
#include "secret-rooms.inc"

inline bool room(View kind) {
    return kind=="SecretLayer" || kind=="SecretLayer2" || kind=="SecretLayer3" ||
           kind=="SecretLayer4" || kind=="SecretLayer5" || kind=="SecretLayer6" ||
           kind=="SecretRewardsLayer";
}

// DialogObject keeps timing/colour instructions, while TextArea exposes
// already stripped, line-wrapped strings. Keep case for player names.
inline std::string plain(View raw) {
    std::string text;
    bool space=false;
    while(!raw.empty()) {
        char c=raw.front();
        raw.remove_prefix(1);
        if(c=='<') {
            auto end=raw.find('>');
            if(end==raw.npos || end>4) return {};
            auto tag=raw.substr(0,end);
            bool color=tag.size()==2 && tag[0]=='c' && tag[1]>='a' && tag[1]<='z';
            bool effect=tag.size()>=3 && View("dis").find(tag[0])!=View::npos &&
                        tag.substr(1).find_first_not_of("0123456789")==View::npos;
            if(!color && !effect && tag!="/c" && tag!="/i" && tag!="/s") return {};
            raw.remove_prefix(end+1);
        } else if(c==' ' || c=='\r' || c=='\n' || c=='\t') space=!text.empty();
        else {
            if(space) text+=' ';
            text+=c;
            space=false;
        }
    }
    return text;
}

inline std::string match(Line line,View key,View display) {
    auto pattern=line.key;
    std::string result(line.text);
    size_t offset=0;
    while(true) {
        auto mark=pattern.find('{');
        if(mark==View::npos) return pattern==key ? result : std::string{};
        if(!key.starts_with(pattern.substr(0,mark))) return {};
        pattern.remove_prefix(mark);
        key.remove_prefix(mark);
        display.remove_prefix(mark);
        bool name=pattern.starts_with("{name}");
        auto field=name ? View("{name}") : View("{n}");
        auto count=key.find_first_not_of(name ? "abcdefghijklmnopqrstuvwxyz0123456789_-" : "0123456789");
        if(count==View::npos) count=key.size();
        if(!count || count>(name ? 32u : 10u)) return {};
        auto dest=result.find(field,offset);
        if(dest==std::string::npos) return {};
        result.replace(dest,field.size(),display.substr(0,count));
        offset=dest+count;
        pattern.remove_prefix(field.size());
        key.remove_prefix(count);
        display.remove_prefix(count);
    }
}

inline std::string translate(View raw) {
    if(raw.empty() || raw.size()>768) return {};
    auto display=plain(raw);
    if(display.empty()) return {};
    auto key=display;
    for(char& c:key) if(c>='A' && c<='Z') c+=32;
    struct Dictionary {
        std::unordered_map<View,View> fixed;
        std::vector<Line> patterns;
        Dictionary() {
            for(auto line:lines)
                if(line.key.find('{')!=View::npos) patterns.push_back(line);
                else fixed.emplace(line.key,line.text);
        }
    };
    static const Dictionary dict;
    if(auto it=dict.fixed.find(key);it!=dict.fixed.end()) return std::string(it->second);
    for(auto line:dict.patterns) {
        if(!key.starts_with(line.key.substr(0,line.key.find('{')))) continue;
        if(auto text=match(line,key,display);!text.empty()) return text;
    }
    return {};
}
}
