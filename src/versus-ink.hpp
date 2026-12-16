#pragma once

namespace {
namespace vsui {
using namespace geode::prelude;

struct Palette {
    ccColor3B left, right;
    bool operator==(Palette const&) const = default;
};

// The label itself may be white even when the rank animator has already
// tinted its letters. Read the two outer visible glyphs, skipping old slots.
inline Palette palette(CCLabelBMFont* font,ccColor3B base) {
    auto list=font->getChildren();
    auto n=list ? list->count() : 0u;
    auto sample=[&](bool right) {
        for(unsigned i=0;i<n;++i) {
            auto s=typeinfo_cast<CCSprite*>(list->objectAtIndex(right?n-1-i:i));
            if(!s || !s->isVisible() || s->getContentSize().width<=0) continue;
            return s->getDisplayedColor();
        }
        return base;
    };
    Palette colors{sample(false),sample(true)};
    if(colors.left==ccc3(255,255,255) && colors.left==colors.right) return {base,base};
    return colors;
}

inline void tintGlyphs(geode::Label* label,Palette colors,bool gold,bool outlined) {
    label->validate();
    auto width=label->getContentSize().width;
    if(width<=0) return;
    for(auto const& item:label->getEmbeddedNodes()) {
        auto s=typeinfo_cast<CCSprite*>(item.data());
        if(!s) continue;
        auto tex=s->getTexture();
        if(!tex || tex->getPixelsWide()!=64 || tex->getPixelsHigh()!=80) continue;
        if(outlined) {
            if(auto shader=glyphInk::edgeProgram<glyphInk::Ink::Outline>()) s->setShaderProgram(shader);
        }
        // The original and the translation have different glyph counts.
        // Interpolate across the translated line, including each glyph's width.
        auto w=s->getScaledContentSize().width;
        float start=s->getPositionX()-w*s->getAnchorPoint().x;
        auto& quad=s->m_sQuad;
        auto paint=[&](ccColor4B& c,float x,bool top) {
            auto rgb=ko::versus::shade(colors.left,colors.right,x/width,gold,top);
            auto m=s->isOpacityModifyRGB() ? c.a : 255;
            c.r=rgb.r*m/255; c.g=rgb.g*m/255; c.b=rgb.b*m/255;
        };
        paint(quad.tl.colors,start,true);
        paint(quad.tr.colors,start+w,true);
        paint(quad.bl.colors,start,false);
        paint(quad.br.colors,start+w,false);
    }
}
}
}
