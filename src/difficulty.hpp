#pragma once
#include <string_view>

namespace ko::level {
// The numeric suffix is a frame index, not a GJDifficulty enum value.
// In the short family every demon face has the single caption "Demon".
// Long frames contain both a tier and "Demon". Cut inside the transparent
// rows between the face and text in each SD, HD and UHD atlas.
struct Face {
    char const* frame;
    char const* caption;
    int width[3], height[3], cutTwice[3];
};
inline constexpr Face faces[] = {
    {"difficulty_00_btn_001.png","미정",{30,60,120},{43,87,171},{65,131,257}},
    {"difficulty_01_btn_001.png","이지",{30,60,120},{43,87,171},{65,131,257}},
    {"difficulty_02_btn_001.png","노말",{43,86,172},{43,87,171},{65,131,257}},
    {"difficulty_03_btn_001.png","하드",{30,60,120},{43,85,168},{66,130,255}},
    {"difficulty_04_btn_001.png","하더",{43,85,170},{43,85,168},{66,130,255}},
    {"difficulty_05_btn_001.png","인세인",{38,76,152},{43,87,171},{65,131,257}},
    {"difficulty_06_btn2_001.png","하드\n데몬",{36,72,144},{56,107,214},{71,134,267}},
    {"difficulty_06_btn_001.png","데몬",{36,72,144},{45,90,178},{67,134,268}},
    {"difficulty_07_btn2_001.png","이지\n데몬",{36,71,142},{54,106,208},{68,131,255}},
    {"difficulty_07_btn_001.png","데몬",{36,72,144},{43,86,170},{65,130,256}},
    {"difficulty_08_btn2_001.png","미디엄\n데몬",{41,81,162},{54,105,208},{67,130,255}},
    {"difficulty_08_btn_001.png","데몬",{36,72,144},{43,86,170},{65,130,256}},
    {"difficulty_09_btn2_001.png","인세인\n데몬",{38,76,152},{56,107,214},{71,134,267}},
    {"difficulty_09_btn_001.png","데몬",{37,74,148},{45,90,178},{67,134,268}},
    {"difficulty_10_btn2_001.png","익스트림\n데몬",{49,97,194},{56,111,220},{71,142,279}},
    {"difficulty_10_btn_001.png","데몬",{40,80,160},{48,93,182},{70,139,278}},
    {"difficulty_auto_btn_001.png","오토",{30,60,120},{43,87,171},{65,131,257}},
};
constexpr float faceFraction(Face const& face,int width,int height) {
    for(int i=0;i<3;++i)
        if(width==face.width[i] && height==face.height[i])
            return float(face.cutTwice[i])/(2.f*height);
    return 0.f;
}
}
