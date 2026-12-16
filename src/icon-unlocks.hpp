#pragma once
#include "official.hpp"
#include <vector>

namespace ko {
inline std::string settingsKey(std::string_view raw);

namespace icons {
using View=std::string_view;
inline constexpr char fileName[]="icon-unlocks.txt";

class Table {
    struct Rule { std::string key, value; };
    std::vector<Rule> rules;
    static bool number(View s) {
        if(s.empty() || s.size()>24) return false;
        auto comma=s.find(',');
        if(comma!=s.npos && (comma==0 || comma>3)) return false;
        for(size_t i=0;i<s.size();++i) {
            if(comma!=s.npos && (s.size()-i)%4==0) {
                if(s[i]!=',') return false;
            } else if(s[i]<'0' || s[i]>'9') return false;
        }
        return true;
    }
    static bool item(View s) {
        return !s.empty() && s.size()<=32 && s.find_first_not_of("abcdefghijklmnopqrstuvwxyz -")==s.npos;
    }

    // Match a whole sentence. Never feed the result of one translation
    // back into another rule, or translate fragments of an unknown hint.
    std::string match(View text,bool nested) const {
        for(auto it=rules.rbegin();it!=rules.rend();++it) {
            View key=it->key;
            if(key==text) return it->value;
            auto start=key.find('{');
            if(start==key.npos || !text.starts_with(key.substr(0,start))) continue;
            auto end=key.find('}',start);
            if(end==key.npos) continue;
            auto token=key.substr(start,end-start+1);
            auto tail=key.substr(end+1);
            auto arg=text.substr(start);
            std::string replacement;
            if(token=="{condition}") {
                if(nested || !tail.ends_with("{item}!") || !arg.ends_with('!')) continue;
                tail.remove_suffix(7);
                arg.remove_suffix(1);
                auto at=arg.rfind(tail);
                if(at==arg.npos || !item(arg.substr(at+tail.size()))) continue;
                replacement=match(arg.substr(0,at),true);
                if(replacement.empty()) continue;
            } else {
                if(!arg.ends_with(tail)) continue;
                arg.remove_suffix(tail.size());
                if(token=="{item}" && item(arg)) return it->value;
                if(token=="{n}" && number(arg)) replacement=arg;
                else if(token=="{level}") {
                    for(auto name:officialTitles) if(settingsKey(name)==arg) {
                        replacement=name;
                        break;
                    }
                }
                if(replacement.empty()) continue;
            }
            auto value=it->value;
            auto pos=value.find(token);
            if(pos!=value.npos) return value.replace(pos,token.size(),replacement);
        }
        return {};
    }
public:
    size_t append(View source) {
        if(source.starts_with("\xef\xbb\xbf")) source.remove_prefix(3);
        size_t count=0;
        while(!source.empty()) {
            auto eol=source.find('\n');
            auto line=source.substr(0,eol);
            source.remove_prefix(eol==source.npos ? source.size() : eol+1);
            auto eq=line.find('=');
            if(eq==line.npos || line.size()>1024) continue;
            auto key=settingsKey(line.substr(0,eq));
            auto value=conditionText(line.substr(eq+1));
            if(key.empty() || key.starts_with('#') || value.empty()) continue;
            bool valid=true;
            for(View token:{"{n}","{level}","{condition}"})
                if(key.contains(token)!=value.contains(token)) valid=false;
            if(!valid || value.contains("{item}")) continue;
            rules.push_back({std::move(key),std::move(value)});
            ++count;
        }
        return count;
    }
    std::string translate(View raw) const {
        if(raw.empty() || raw.size()>640) return {};
        return match(settingsKey(raw),false);
    }
};
inline Table active;
}
}
