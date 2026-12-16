#pragma once
#include <algorithm>
#include <cmath>
#include <string>
#include <string_view>
#include <vector>

namespace ko::versus {
// Horizontal per-letter tint and the gold font's baked vertical highlight.
template<class RGB>
constexpr RGB shade(RGB a,RGB b,float x,bool gold,bool top) {
    auto channel=[&](int l,int r,int accent) {
        auto mixed=int(l+(r-l)*std::clamp(x,0.f,1.f)+.5f);
        return static_cast<unsigned char>(gold ? (mixed*accent+127)/255 : mixed);
    };
    return {channel(a.r,b.r,255),channel(a.g,b.g,top ? 248 : 159),
            channel(a.b,b.b,top ? 86 : 0)};
}

// Preserve the number of line slots in a native TextArea. Cut at UTF-8
// boundaries, preferring spaces and never deleting a non-space character.
inline std::vector<std::string> lineSlots(std::string text,size_t count) {
    std::vector<std::string> lines;
    if(!count || count>24 || text.empty()) return lines;
    std::replace(text.begin(),text.end(),'\n',' ');
    std::string_view rest=text;
    while(lines.size()+1<count && !rest.empty()) {
        auto remaining=count-lines.size();
        size_t chars=0;
        for(unsigned char c:rest) if((c&0xc0)!=0x80) ++chars;
        auto target=(chars+remaining-1)/remaining;
        size_t index=0,cut=0,word=0,best=chars;
        for(size_t i=0;i<rest.size();++i) {
            if((rest[i]&0xc0)==0x80) continue;
            if(index==target) cut=i;
            if(rest[i]==' ' && i>0) {
                auto delta=index>target ? index-target : target-index;
                if(delta<best) {best=delta;word=i;}
            }
            ++index;
        }
        if(word && best<=target/2) cut=word;
        if(!cut) break;
        lines.emplace_back(rest.substr(0,cut));
        rest.remove_prefix(cut);
        while(rest.starts_with(' ')) rest.remove_prefix(1);
    }
    if(!rest.empty()) lines.emplace_back(rest);
    lines.resize(count);
    return lines;
}
inline float fit(float w,float h,float tw,float th) {
    if(!(w>0 && h>0 && tw>0 && th>0)) return 0;
    return std::min(w/tw,h*.97f/th);
}
}
