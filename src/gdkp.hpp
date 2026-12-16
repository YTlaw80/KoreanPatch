#pragma once
#include <algorithm>
#include <array>
#include <string_view>

// bpforest's GDKP v2.207.0. Only exact UI frame names shared with GD 2.2091.
// The offline importer and the mod use the same pixel coordinates.
namespace ko::gdkp {
enum class Group { Base, Menu, Shop, Classic, Trigger };
struct Sheet { std::string_view name; int height; };
inline constexpr Sheet sheets[] = {
    {"ui",1848}, {"menu",1984}, {"shop",1132}, {"classic",1596}, {"trigger",1160}
};
inline constexpr int width=2048;
struct Frame {
    std::string_view key;
    Group group;
    int x,y,w,h;
};
inline constexpr Frame frames[] = {
#define GDKP_FRAME(key,group,x,y,w,h,...) {key,Group::group,x,y,w,h},
#include "gdkp-frames.inc"
#undef GDKP_FRAME
};
constexpr Frame const* find(std::string_view key) {
    if(!key.ends_with("_001.png")) return nullptr;
    auto end=std::end(frames);
    auto it=std::lower_bound(std::begin(frames),end,key,
        [](Frame const& f,std::string_view k){ return f.key<k; });
    return it!=end && it->key==key ? it : nullptr;
}
// Alternate typography uses the same artwork as the classic creator
// buttons. Keep the terms already used throughout Korean Patch.
struct Button { Frame frame; std::u32string_view caption; };
inline constexpr Button buttons[]={
    {{"GJ_dailyBtn_001.png",Group::Menu,4,1132,420,420},U"데일리"},
    {{"GJ_eventBtn_001.png",Group::Menu,432,1132,420,420},U"이벤트"},
    {{"GJ_featuredBtn_001.png",Group::Menu,860,1132,420,420},U"추천"},
    {{"GJ_highscoreBtn_001.png",Group::Menu,1288,1132,420,420},U"순위표"},
    {{"GJ_mapPacksBtn_001.png",Group::Menu,4,1560,420,420},U"맵 팩"},
    {{"GJ_pathsBtn_001.png",Group::Menu,432,1560,420,420},U"힘의 길"},
    {{"GJ_savedBtn_001.png",Group::Menu,860,1560,420,420},U"보관함"},
    {{"GJ_weeklyBtn_001.png",Group::Menu,1288,1560,420,420},U"위클리"}
};
// Text-only replacements for GD 2.2091. The final three names are
// editor mode tabs. They use their own frames instead of the trigger sheet.
inline constexpr Button controls[]={
    {{"edit_eProgressBtn_001.png",Group::Trigger,4,1028,196,60},U"진행률"},
    {{"edit_animsBtn_001.png",Group::Trigger,208,1028,196,60},U"애니"},
    {{"edit_bpmLinesBtn_001.png",Group::Trigger,412,1028,196,60},U"박자선"},
    {{"edit_durationLinesBtn_001.png",Group::Trigger,616,1028,196,60},U"길이선"},
    {{"edit_effectLinesBtn_001.png",Group::Trigger,820,1028,196,60},U"효과선"},
    {{"edit_gridBtn_001.png",Group::Trigger,1024,1028,196,60},U"격자"},
    {{"edit_groundBtn_001.png",Group::Trigger,1228,1028,196,60},U"바닥"},
    {{"edit_hitboxesBtn_001.png",Group::Trigger,1432,1028,196,60},U"판정"},
    {{"edit_ignoreDamageBtn_001.png",Group::Trigger,1636,1028,196,60},U"피해 무시"},
    {{"edit_keyframeLinesBtn_001.png",Group::Trigger,1840,1028,196,60},U"키프레임"},
    {{"edit_objInfoBtn_001.png",Group::Trigger,4,1096,196,60},U"정보"},
    {{"edit_particlesBtn_001.png",Group::Trigger,208,1096,196,60},U"입자"},
    {{"edit_previewModeBtn_001.png",Group::Trigger,412,1096,196,60},U"미리보기"},
    {{"edit_selectFilterBtn_001.png",Group::Trigger,616,1096,196,60},U"선택 필터"},
    {{"edit_shadersBtn_001.png",Group::Trigger,820,1096,196,60},U"셰이더"},
    {{"edit_showHiddenBtn_001.png",Group::Trigger,1024,1096,196,60},U"숨김 표시"},
    {{"edit_songLinesBtn_001.png",Group::Trigger,1228,1096,196,60},U"음악선"},
    {{"edit_buildBtn_001.png",Group::Trigger,1432,1096,196,60},U"건설"},
    {{"edit_deleteBtn_001.png",Group::Trigger,1636,1096,196,60},U"삭제"},
    {{"edit_editBtn_001.png",Group::Trigger,1840,1096,196,60},U"편집"},
};
// Local title only. Leave the shared OF and POWER sprites untouched.
inline constexpr Button shardsTitle{{"shards-title",Group::Classic,1700,1496,276,88},U"힘의 조각"};
inline constexpr Frame progression{"progression",Group::Menu,1512,860,420,128};
inline constexpr char dailyRewardKey[]="GJ_dailyRewardBtn_001.png";
constexpr Frame const* variant(Frame const* f,bool classic) {
    // The reward chest shares the classic atlas but is used in both styles.
    if(f && f->group==Group::Classic && !classic && f->key!=dailyRewardKey) {
        for(auto const& b:buttons) if(f->key==b.frame.key) return &b.frame;
        return nullptr;
    }
    return f;
}
constexpr bool valid() {
    std::string_view prev;
    for(auto const& f:frames) {
        if(f.key<=prev || !f.key.ends_with("_001.png") || (f.x|f.y|f.w|f.h)%4 ||
           f.x<4 || f.y<4 || f.w<4 || f.h<4 || f.x+f.w>width-4 ||
           f.y+f.h>sheets[int(f.group)].height-4) return false;
        prev=f.key;
    }
    return true;
}
static_assert(valid());
}
