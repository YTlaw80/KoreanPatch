#pragma once
#include <string_view>

namespace ko {
// The Map is unavailable in GD 2.2091, even if its menu item can still
// respond to taps. Preserve the stock tint or dim a full-bright label.
template <typename Color>
constexpr Color creatorInk(std::string_view key, Color tint) {
    if (key == "map" && tint.r == 255 && tint.g == 255 && tint.b == 255)
        return {150, 150, 150};
    return tint;
}


// Coordinates within the trimmed button image, measured from the top left.
// Keep the icon above and the lower bevel below the English caption intact.
struct CreatorBand {
    float left, right, top, bottom, sample;
};

constexpr CreatorBand creatorBand(float pixelHeight, std::string_view key) {
    bool gauntlets = key == "gauntlets";
    bool tools = key == "create";
    // On SD the bevel starts just one pixel below the lettering. Use the
    // gap above the text unless the artwork extends into that gap.
    if (pixelHeight == 101.f) {
        float row = (gauntlets || tools) ? 86.5f : 69.5f;
        float top = gauntlets ? 71.5f : (tools ? 70.5f : 69.5f);
        return {.06f, .90f, top/101.f, 87.f/101.f, row/101.f};
    }
    // HD and UHD share the same proportions and have a clean lower strip.
    return {.053f, .90f, gauntlets ? .711f : .69f, 172.f/199.f, 171.f/199.f};
}

// Interpolate in sprite space so rotated texture atlas frames work too.
template <typename UV>
constexpr UV sampleBand(UV tl, UV tr, UV bl, UV br, float x, float y) {
    auto mix = [](float a, float b, float t) { return a + (b-a)*t; };
    return {mix(mix(tl.u,tr.u,x),mix(bl.u,br.u,x),y),
            mix(mix(tl.v,tr.v,x),mix(bl.v,br.v,x),y)};
}
}
