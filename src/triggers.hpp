#pragma once
#include "trigger-text.hpp"
#include <algorithm>
#include <iterator>
#include <string>
#include <unordered_map>

namespace ko {
inline bool triggerScreen(std::string_view kind) {
    return std::binary_search(std::begin(triggerScreens),std::end(triggerScreens),kind);
}

inline std::string triggerKey(std::string_view raw) {
    std::string key;
    key.reserve(raw.size());
    for(size_t i=0;i<raw.size();) {
        if(raw[i]=='<' && i+4<=raw.size()) {
            auto tag=raw.substr(i,4);
            if(tag=="</c>" || (tag.starts_with("<c") && tag[2]>='a' && tag[2]<='z' && tag[3]=='>')) {
                i+=4;
                continue;
            }
        }
        char c=raw[i++];
        if(c==' ' || c=='\t' || c=='\r' || c=='\n') continue;
        key+=c>='A' && c<='Z' ? char(c+32) : c;
    }
    return key;
}

inline std::string triggerDescription(std::string_view raw) {
    if(raw.size()<14 || raw.size()>4096) return {};
    // Bitmap font wrapping can split words and remove spaces around color tags.
    struct HelpIndex {
        std::unordered_map<std::string,std::string_view> exact;
        std::string animation;
        std::string_view animationText;
        HelpIndex() {
            exact.reserve(std::size(triggerHelp));
            for(auto const& entry:triggerHelp) {
                auto key=triggerKey(entry.en);
                if(key.ends_with("specifiestheanimation:")) {
                    animation=key;
                    animationText=entry.kr;
                }
                exact.try_emplace(std::move(key),entry.kr);
            }
        }
    };
    static HelpIndex const index;
    auto key=triggerKey(raw);
    auto it=index.exact.find(key);
    if(it!=index.exact.end()) return std::string(it->second);
    // Animate appends live animation IDs. Preserve them verbatim.
    if(index.animation.empty() || !key.starts_with(index.animation)) return {};
    auto split=raw.find(':');
    if(split==raw.npos) return {};
    auto suffix=raw.substr(split+1);
    if(suffix.find_first_of("0123456789")==suffix.npos) return {};
    std::string result(index.animationText);
    result+='\n';
    for(size_t n=0;n<suffix.size();) {
        auto tag=suffix.substr(n,4);
        if(tag=="</c>" || (tag.size()==4 && tag.starts_with("<c") && tag[3]=='>')) n+=4;
        else result+=suffix[n++];
    }
    return result;
}

inline std::string_view triggerField(std::string_view key) {
    auto it=std::lower_bound(std::begin(triggerFields),std::end(triggerFields),key,
        [](auto const& entry,std::string_view value){return entry.en<value;});
    if(it!=std::end(triggerFields) && it->en==key) return it->kr;
    return {};
}

inline std::string triggerTranslation(std::string_view raw,bool info) {
    if(raw.empty() || raw.size()>4096) return {};
    if(info || raw.size()>32) {
        auto help=triggerDescription(raw);
        if(!help.empty()) return help;
    }
    if(info) return raw=="OK" ? "확인" : "";
    if(raw.size()>100) return {};
    auto key=triggerKey(raw);
    // Single-line trigger names are titles. The stock activation toggles
    // have explicit line breaks, e.g. "Spawn\nTrigger".
    if((key=="spawntrigger" || key=="touchtrigger" || key=="multitrigger" || key=="toggletrigger") &&
       raw.find_first_of("\r\n")==raw.npos) return {};
    if(auto text=triggerField(key); !text.empty()) return std::string(text);
    // Translate only the caption before a stock numeric readout. The exact
    // spelling, precision, units and sign of the displayed value are retained.
    auto colon=raw.find(':');
    if(colon==raw.npos) return {};
    auto name=triggerField(triggerKey(raw.substr(0,colon)));
    if(name.empty()) return {};
    auto value=raw.substr(colon+1);
    auto valueKey=triggerKey(value);
    if(valueKey=="mixed") return std::string(name)+": 혼합";
    if(value.find_first_not_of(" \t+-0123456789.,%xX/")!=value.npos) return {};
    if(!valueKey.empty() && value.find_first_of("0123456789")==value.npos) return {};
    return std::string(name)+std::string(raw.substr(colon));
}
}
