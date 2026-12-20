#pragma once

namespace {
namespace glyphInk {
using namespace geode::prelude;

// Korean Text API uses one white alpha mask per Hangul glyph. Draw a dark
// edge from the same mask in one pass, without adding nodes or render targets.
enum class Ink { Outline, Panel, Gold };
template<Ink Style>
inline CCGLProgram* edgeProgram() {
    // Keep a single program for the lifetime of the game, like the glyph cache.
    static auto shader=[]() -> CCGLProgram* {
        constexpr char vertex[]=R"GLSL(
attribute vec4 a_position;
attribute vec2 a_texCoord;
attribute vec4 a_color;
#ifdef GL_ES
precision mediump float;
#endif
varying vec4 tint;
varying vec2 uv;
void main() {
    gl_Position = CC_MVPMatrix * a_position;
    tint = a_color;
    uv = a_texCoord;
})GLSL";
        constexpr char fragment[]=R"GLSL(
#ifdef GL_ES
precision mediump float;
#endif
varying vec4 tint;
varying vec2 uv;
uniform sampler2D CC_Texture0;
void main() {
    vec2 dx = vec2(0.03125, 0.0);
    vec2 dy = vec2(0.0, 0.025);
    float fill = texture2D(CC_Texture0, uv).a;
    float edge = max(texture2D(CC_Texture0, uv+dx).a, texture2D(CC_Texture0, uv-dx).a);
    edge = max(edge, max(texture2D(CC_Texture0, uv+dy).a, texture2D(CC_Texture0, uv-dy).a));
    vec2 a = 0.71*(dx+dy), b = 0.71*(dx-dy);
    edge = max(edge, max(texture2D(CC_Texture0, uv+a).a, texture2D(CC_Texture0, uv-a).a));
    edge = max(edge, max(texture2D(CC_Texture0, uv+b).a, texture2D(CC_Texture0, uv-b).a));
    float alpha = max(fill,edge);
    vec3 face = tint.rgb;
#ifdef GOLD_INK
    // The stock goldFont ramps linearly from orange to yellow, then
    // holds the yellow for the last tenth of the visible glyph.
    float y = clamp((uv.y - 0.18) / 0.56, 0.0, 1.0);
    face *= mix(vec3(253.0,159.0,10.0), vec3(254.0,226.0,71.0), y) / 255.0;
#elif defined(PANEL_INK)
    // Each glyph has its own upright texture, with y = 0 at the top.
    // Keep the source tint and alpha, including disabled and fading controls.
    float y = smoothstep(0.20, 0.82, uv.y);
    float light = max(max(face.r, face.g), face.b);
    vec3 highlight = mix(face, vec3(light), 0.20);
    vec3 shade = face * vec3(0.77, 0.80, 0.86);
    face = mix(highlight, shade, y);
#endif
    gl_FragColor = vec4(face * (fill / max(alpha,0.001)), tint.a * alpha);
})GLSL";
        auto p=Ref<CCGLProgram>::adopt(new CCGLProgram());
        std::string source;
        if constexpr(Style==Ink::Panel) source="#define PANEL_INK 1\n";
        if constexpr(Style==Ink::Gold) source="#define GOLD_INK 1\n";
        source+=fragment;
        if(!p->initWithVertexShaderByteArray(vertex,source.c_str())) return nullptr;
        p->addAttribute(kCCAttributeNamePosition,kCCVertexAttrib_Position);
        p->addAttribute(kCCAttributeNameColor,kCCVertexAttrib_Color);
        p->addAttribute(kCCAttributeNameTexCoord,kCCVertexAttrib_TexCoords);
        if(!p->link()) return nullptr;
        p->updateUniforms();
        p->retain();
        return p.data();
    }();
    return shader;
}

// Some translations are shared by full screens and dialogs. Check their
// owner only when binding them, never while drawing a frame.
inline bool panel(ko::Screen screen,CCNode* owner) {
    if(screen & (ko::MultiProfile | ko::RadarDialog | ko::RatingDialog | ko::ReportAction | ko::socialScreens | ko::options | ko::accounts | ko::Support | ko::Stats | ko::Bindings |
                 ko::SkipDialog | ko::SecretRoom | ko::HelpBody | ko::Trigger | ko::TriggerHelp | ko::QuitDialog |
                 ko::LevelHelp | ko::Unlock | ko::IconCondition | ko::ListRewards |
                 ko::PathPage | ko::TimedTitle | ko::BrowserTitle | ko::BrowserAction | ko::EditorListAction | ko::AdvancedSearch)) return true;
    if(screen==ko::LevelData || screen==ko::LevelRecord || screen==ko::Search) {
        for(auto node=owner;node;node=node->getParent())
            if(typeinfo_cast<FLAlertLayer*>(node)) return true;
    }
    return false;
}

inline bool isGold(CCLabelBMFont* label) {
    auto file=label->getFntFile();
    return file && std::string_view(file).find("goldFont")!=std::string_view::npos;
}

// Geode reshapes embedded nodes when text changes. Apply after layout, once
// per string, so recoloring and fading need no repeated glyph traversal.
inline bool applyPanel(geode::Label* label,bool gold) {
    label->validate();
    bool applied=false;
    for(auto const& item:label->getEmbeddedNodes()) {
        auto sprite=typeinfo_cast<CCSprite*>(item.data());
        auto tex=sprite ? sprite->getTexture() : nullptr;
        if(!tex || tex->getPixelsWide()!=64 || tex->getPixelsHigh()!=80) continue;
        auto shader=gold ? edgeProgram<Ink::Gold>() : edgeProgram<Ink::Panel>();
        if(!shader) return false;
        sprite->setShaderProgram(shader);
        applied=true;
    }
    return applied;
}
}
}
