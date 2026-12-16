#pragma once
#include "level-data.hpp"

namespace ko::level {
// TextArea usually consumes the markup before exposing the bitmap lines.
// Level Info in the comments dialog highlights the value instead of the field.
struct RowStyle {
    char tag{};
    bool value{};
    constexpr size_t split(View translated) const {
        auto pos=translated.find(':');
        if(!tag || pos==View::npos || translated.find_first_of("\r\n")!=View::npos) return View::npos;
        return value ? translated.find_first_not_of(' ',pos+1) : pos;
    }
};

constexpr RowStyle rowStyle(View field,View raw,bool alert) {
    char tag=0;
    bool value=false;
    if(field=="game version" || field=="total attempts") tag='g';
    else if(field=="objects" || field=="total jumps") tag='l';
    else if(field=="uploaded" || field=="updated") { tag='y'; value=alert; }
    else if(field=="stars requested" || field=="moons requested" || field=="original") {
        tag='y'; value=true;
    }
    else if(field=="best time" || field=="clicks (best att.)") tag='b';
    else if(field=="time (best att.)") tag='r';
    else if(field=="leaderboard") tag='j';
    else if(field=="normal" || field=="best" || field=="in editor" || field=="editor (c)") tag='p';
    else if(field=="practice" || field=="practice attempts" || field=="best points" || field=="progress") tag='o';
    if(!tag) return {};
    auto marker=raw.find("<c");
    if(marker!=View::npos && marker+3<raw.size() && raw[marker+3]=='>' &&
       View("glbyojrp").find(raw[marker+2])!=View::npos)
        return {raw[marker+2],marker>raw.find(':')};
    return {tag,value};
}

template<class RGB>
constexpr RGB rowColor(char tag) {
    switch(tag) {
        case 'g': return {64,227,72};
        case 'l': return {96,171,239};
        case 'y': return {255,255,0};
        case 'b': return {74,82,225};
        case 'j': return {50,200,255};
        case 'o': return {255,90,75};
        case 'r': return {255,90,90};
        case 'p': return {255,0,255};
        default: return {255,255,255};
    }
}
}
