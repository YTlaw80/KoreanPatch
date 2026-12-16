#pragma once
#include <string_view>

namespace ko::titles {
// Rectangles on the 4x sheet, with a transparent gutter for linear filtering.
struct Title {
    std::string_view key;
    std::u32string_view text;
    int x,y,w,h;
    // Upper and lower face colors for the offline renderer.
    unsigned light=0xc8fe5a, dark=0x95fe3d;
};
inline constexpr int width=1408,height=1532;
inline constexpr Title sheet[]={
    {"GJ_logo_001.png",U"지오메트리 대시",8,8,1392,204},
    {"GJ_newBest_001.png",U"최고 기록!",8,220,832,196},
    {"label_paths_001.png",U"힘의 길",848,220,400,136},
    {"GJ_practiceComplete_001.png",U"연습 완료!",8,424,680,148},
    {"featuredLabel_001.png",U"추천",696,424,320,148},
    {"theSafeLabel_001.png",U"금고",1024,364,376,184},
    {"dailyLevelLabel_001.png",U"데일리 레벨",8,580,692,148},
    {"weeklyLevelLabel_001.png",U"위클리 데몬",708,580,692,140},
    {"eventLevelLabel_001.png",U"이벤트 레벨",8,736,692,136},
    {"weeklyLevelsLabel_001.png",U"위클리 레벨",708,736,692,152},
    {"topListsLabel_001.png",U"인기 리스트",8,896,692,148},
    // Map Packs normally has a small bitmap label. The browser supplies
    // its center, and this frame uses the same pixel height as Top Lists.
    {"map-packs-title",U"맵 팩",8,1376,332,148},
    // Only FoundListsPopup uses this title. Keep the daily chest screen unchanged.
    {"list-rewards",U"보상",1120,896,280,148,0xffef68,0xffa315},
    {"pathLabel_01_001.png",U"불의 길",712,920,400,96,0xffda30,0xff770a},
    {"pathLabel_02_001.png",U"얼음의 길",8,1052,456,96,0x71f5ff,0x149eff},
    {"pathLabel_03_001.png",U"독의 길",472,1052,456,96,0xc8ff24,0x78e600},
    {"pathLabel_04_001.png",U"그림자의 길",936,1052,456,96,0xff81f1,0xce36e5},
    {"pathLabel_05_001.png",U"용암의 길",8,1160,456,96,0xff8629,0xf4250e},
    {"pathLabel_06_001.png",U"대지의 길",472,1160,456,96,0xe5ae6a,0xb76b3d},
    {"pathLabel_07_001.png",U"피의 길",936,1160,456,96,0xff5353,0xc30f1f},
    {"pathLabel_08_001.png",U"금속의 길",8,1268,456,96,0xededf2,0x9097a6},
    {"pathLabel_09_001.png",U"빛의 길",472,1268,456,96,0xfff984,0xffc714},
    {"pathLabel_10_001.png",U"영혼의 길",936,1268,456,96,0xde79ff,0x8d37ed},
};
constexpr Title const* find(std::string_view key) {
    for(auto const& title:sheet) if(title.key==key) return &title;
    return nullptr;
}
constexpr Title const* frame(char const* name) {
    if(!name) return nullptr;
    switch(*name) {
        case 'G': case 'd': case 'e': case 'f': case 'l': case 'p': case 't': case 'w': break;
        default: return nullptr;
    }
    std::string_view key(name);
    return key.ends_with("_001.png") ? find(key) : nullptr;
}
}
