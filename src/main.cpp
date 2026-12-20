#include <Geode/Geode.hpp>
#include <Geode/modify/GJDropDownLayer.hpp>
#include <Geode/modify/FLAlertLayer.hpp>
#include <Geode/modify/GameSettingsLayer.hpp>
#include <Geode/modify/SetupTriggerPopup.hpp>
#include <Geode/modify/TabbedPopupLayer.hpp>
#include <Geode/modify/KeybindingsLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/CCSpriteFrameCache.hpp>
#include <Geode/modify/SecretLayer.hpp>
#include <Geode/modify/DialogLayer.hpp>
#include <Geode/binding/DialogObject.hpp>
#include <Geode/binding/SecretLayer2.hpp>
#include <Geode/binding/SecretLayer4.hpp>
#include <Geode/binding/SecretLayer5.hpp>
#include <Geode/modify/GJPathsLayer.hpp>
#include <Geode/modify/ShardsPage.hpp>
#include <Geode/modify/GJPathPage.hpp>
#include "titles.hpp"
#include "gdkp.hpp"
#include "editor-art.hpp"
#include <Geode/modify/CCTexture2D.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/CreatorLayer.hpp>
#include <Geode/modify/DailyLevelPage.hpp>
#include <Geode/modify/DailyLevelNode.hpp>
#include <Geode/modify/LevelBrowserLayer.hpp>
#include <Geode/modify/GauntletSelectLayer.hpp>
#include <Geode/modify/GauntletLayer.hpp>
#include <Geode/modify/GauntletNode.hpp>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/modify/MoreSearchLayer.hpp>
#include <Geode/modify/GJListLayer.hpp>
#include <Geode/binding/BoomListView.hpp>
#include <Geode/modify/LevelPage.hpp>
#include <Geode/modify/AchievementCell.hpp>
#include <Geode/modify/AchievementBar.hpp>
#include <Geode/binding/MultilineBitmapFont.hpp>
#include <Geode/binding/AccountRegisterLayer.hpp>
#include <Geode/binding/AccountLoginLayer.hpp>
#include <Geode/binding/TextArea.hpp>
#include "level-style.hpp"
#include <cmath>
#include <vector>
#include <KoreanText/API.hpp>
#include "translations.hpp"
#include "popup-text.hpp"
#include "glyph-ink.hpp"
#include "difficulty.hpp"
#include <Geode/modify/LevelCell.hpp>
#include <Geode/modify/MapPackCell.hpp>
#include <Geode/modify/LevelListCell.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/EndLevelLayer.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelStatsInfoPopup.hpp>

#include "creator-band.hpp"
#include <Geode/loader/GameEvent.hpp>
#include "eclipse.hpp"
#include "megahack.hpp"

using namespace geode::prelude;
namespace {
bool enabled(char const* key) {
    return Mod::get()->getSettingValue<bool>(key);
}

#include "gdkp-view.hpp"

// Frame rectangles and the untrimmed size are both in texture pixels.
// Retain GD's original bounds for alignment, actions and hit areas.
CCSpriteFrame* titleFrame(ko::titles::Title const& t,CCSize box={0,0}) {
    float s=CC_CONTENT_SCALE_FACTOR();
    if(s!=1 && s!=2 && s!=4) return nullptr;
    auto file=s==4 ? "titles4.png"_spr : s==2 ? "titles2.png"_spr : "titles1.png"_spr;
    auto tex=CCTextureCache::sharedTextureCache()->addImage(file,true);
    if(!tex || tex->getPixelsWide()!=ko::titles::width*s/4 || tex->getPixelsHigh()!=ko::titles::height*s/4)
        return nullptr;
    CCRect rect(t.x*s/4,t.y*s/4,t.w*s/4,t.h*s/4);
    CCSize source=box.width>0 ? CCSize{box.width*s,box.height*s} : rect.size;
    // GD shifts the English safe title 13 points to the right in the level list.
    float dx=(box.width>0 && t.key=="theSafeLabel_001.png") ? -13.f*s : 0.f;
    return CCSpriteFrame::createWithTexture(tex,rect,false,{dx,0},source);
}

// Use the renderer owned by Korean Text API. Attach before setting UTF-8 text.
geode::Label* koreanLabel(std::string const& text,bool rich=false,bool gold=false) {
    auto api=korean_text::get();
    if(!api || !api->addFonts) return nullptr;
    // Latin text, punctuation and digits use the game's own gradient.
    auto label=geode::Label::create(gold ? "goldFont.fnt" : "bigFont.fnt");
    if(!label || !api->addFonts(label)) return nullptr;
    label->setRichTextEnabled(rich);
    label->setText(text);
    label->setAnchorPoint({.5f,.5f});
    auto size=label->getContentSize();
    if(size.width<=0 || size.height<=0) return nullptr;
    return label;
}

// Geode tints native digits from markup, but its embedded Hangul nodes
// inherit a single label color. Preserve the marked runs in the fixed help text.
void colorPathHelp(geode::Label* ink,std::string_view text) {
    if(text.find("<c")==text.npos) return;
    ink->setUseColoredNodes(false);
    ink->validate();
    auto const& glyphs=ink->getEmbeddedNodes();
    size_t index=0;
    char tag=0;
    for(size_t i=0;i<text.size() && index<glyphs.size();++i) {
        if(text[i]=='<' && i+3<text.size() && text[i+3]=='>') {
            tag=text[i+1]=='c' ? text[i+2] : 0;
            i+=3;
            continue;
        }
        // The translated help consists solely of ASCII and Hangul.
        if(static_cast<unsigned char>(text[i])<0xc0) continue;
        auto glyph=typeinfo_cast<CCSprite*>(glyphs[index++].data());
        if(glyph && tag) glyph->setColor(tag=='o' ? ccc3(255,165,55) :
            tag=='f' ? ccc3(140,255,255) : tag=='c' ? ccc3(255,255,150) :
            ko::level::rowColor<ccColor3B>(tag));
    }
}

// Read the actual tint of the first or last glyph when GD has parsed
// the line already. Before its first layout use the stock tag palette.
ccColor3B rowTint(CCLabelBMFont* source,ko::level::RowStyle style) {
    auto glyphs=source->getChildren();
    auto count=glyphs ? glyphs->count() : 0u;
    for(unsigned i=0;i<count;++i) {
        auto glyph=typeinfo_cast<CCSprite*>(glyphs->objectAtIndex(style.value ? count-1-i : i));
        if(!glyph || !glyph->isVisible() || glyph->getContentSize().width<=0) continue;
        auto tint=glyph->getColor();
        if(tint.r!=tint.g || tint.g!=tint.b) return tint;
        break;
    }
    return ko::level::rowColor<ccColor3B>(style.tag);
}

bool bindTextButton(CCLabelBMFont* label,ko::Screen screen);

// Non-button captions include multi-color statistics and legacy descriptions.
class Caption final : public CCNode {
    Ref<CCLabelBMFont> m_source;
    geode::Label* m_ink=nullptr;
    geode::Label* m_shadow=nullptr;
    geode::Label* m_tail=nullptr;
    ko::level::RowStyle m_style{};
    ccColor3B m_tint{};
    ko::Screen m_screen{};
    std::string m_original;
    GLubyte m_alpha=255;
    bool m_masked=false;
    bool m_hasText=false;
    bool m_panel=false, m_gold=false;
    void restore() {
        if(m_masked && m_source && m_source->getOpacity()==0) m_source->setOpacity(m_alpha);
        m_masked=false;
    }
    bool refresh(char const* raw) {
        m_original=raw ? raw : "";
        auto value=ko::wrap(m_original,ko::translate(m_screen,m_original));
        if(value.empty()) return false;
        // Korean Text API supplies custom glyph nodes, which inherit the
        // label's color. Use two labels so the number keeps its own color.
        m_style={};
        auto colon=m_original.find(':');
        if((m_screen==ko::LevelRecord || m_screen==ko::LevelHelp) && colon!=m_original.npos) {
            auto field=ko::settingsKey(std::string_view(m_original).substr(0,colon));
            m_style=ko::level::rowStyle(field,m_original,m_screen==ko::LevelHelp);
        }
        auto split=m_style.split(value);
        if(split==value.npos) m_style={};
        else {
            m_tint=rowTint(m_source.data(),m_style);
            auto tail=value.substr(split);
            if(!m_tail) {
                m_tail=koreanLabel(tail,false,m_gold);
                if(!m_tail) return false;
                addChild(m_tail,1);
            } else m_tail->setText(tail);
        }
        if(m_tail) m_tail->setVisible(m_style.tag!=0);
        auto head=value.substr(0,split);
        if(!m_ink) {
            m_ink=koreanLabel(head,false,m_gold);
            if(!m_ink) return false;
            addChild(m_ink,1);
        } else m_ink->setText(head);
        bool outlined=m_panel && glyphInk::applyPanel(m_ink,m_gold);
        if(m_panel && m_style.tag) outlined |= glyphInk::applyPanel(m_tail,m_gold);
        // Keep the old shadow for plain captions and shader fallback only.
        if(!outlined && !m_shadow) {
            m_shadow=koreanLabel(value);
            if(m_shadow) {
                m_shadow->setColor(ccc3(0,0,0));
                addChild(m_shadow);
            }
        } else if(!outlined) m_shadow->setText(value);
        if(m_shadow) m_shadow->setVisible(!outlined);
        return true;
    }
public:
    static void attach(CCLabelBMFont* source,ko::Screen screen) {
        auto parent=source->getParent();
        if(!parent || source->getUserObject("caption"_spr) || typeinfo_cast<CCSpriteBatchNode*>(parent)) return;
        if(bindTextButton(source,screen)) return;
        auto o=new Caption();
        if(!o->init()) {delete o;return;}
        o->autorelease();
        o->m_screen=screen;
        o->m_panel=glyphInk::panel(screen,source);
        o->m_gold=o->m_panel && glyphInk::isGold(source);
        o->m_source=source;
        o->m_hasText=o->refresh(source->getString());
        if(!o->m_hasText) return;
        o->setID("translation"_spr);
        source->setUserObject("caption"_spr,CCBool::create(true));
        o->sync();
        // Mask the original line before it draws, even if TextArea has
        // reset its opacity during the popup's opening animation.
        bool row=(screen==ko::LevelRecord || screen==ko::LevelHelp) &&
                 geode::cocos::getObjectName(parent)=="MultilineBitmapFont";
        parent->addChild(o,source->getZOrder()+(row ? -1 : 1));
    }
    void sync() {
        auto s=m_source.data();
        auto box=s->getContentSize();
        auto ink=m_ink->getContentSize();
        auto tail=m_style.tag ? m_tail->getContentSize() : CCSize{0,0};
        auto headWidth=ink.width;
        ink.width+=tail.width;
        ink.height=std::max(ink.height,tail.height);
        if(box.width<=0 || box.height<=0 || ink.width<=0 || ink.height<=0) {
            restore();
            return;
        }
        if(!m_masked || s->getOpacity()!=0) {
            m_alpha=s->getOpacity();
            if(!m_alpha) return;
            s->setOpacity(0);
            m_masked=true;
        }
        setPosition(s->getPosition());
        setScaleX(s->getScaleX());
        setScaleY(s->getScaleY());
        setRotation(s->getRotation());
        auto anchor=s->getAnchorPoint();
        auto scale=std::min(box.width/ink.width,box.height*.97f/ink.height);
        // The quit prompt is left-anchored inside a centered TextArea.
        // Center the shorter Korean sentence in the original line box.
        auto x=(m_screen==ko::QuitDialog ? box.width : ink.width*scale)*(.5f-anchor.x);
        auto y=box.height*(.5f-anchor.y);
        m_ink->setPosition({x-tail.width*scale*.5f,y});
        m_ink->setScale(scale);
        m_ink->setOpacity(m_alpha);
        auto color=s->getColor();
        if(!m_panel && glyphInk::isGold(s))
            color=ccc3(255,218,82);
        if(m_style.tag) {
            m_tail->setScale(scale);
            m_tail->setOpacity(m_alpha);
            m_tail->setPosition({x+headWidth*scale*.5f,y});
            m_tail->setColor(m_style.value ? m_tint : color);
            if(!m_style.value) color=m_tint;
        }
        m_ink->setColor(color);
        if(m_shadow) {
            auto offset=ink.height*scale*.055f;
            m_shadow->setPosition({x+offset,y-offset});
            m_shadow->setScale(scale);
            m_shadow->setOpacity(static_cast<GLubyte>(m_alpha*.85f));
        }
    }
    void onEnter() override {
        CCNode::onEnter();
        if(m_source && m_source->getParent()==getParent() && m_hasText) sync();
    }
    void visit() override {
        auto s=m_source.data();
        if(!s || s->getParent()!=getParent()) {restore();return;}
        if(!s->isVisible() || !isVisible()) return;
        auto raw=s->getString();
        if(m_original!=(raw ? raw : "")) {
            restore();
            m_hasText=refresh(raw);
        }
        if(!m_hasText) return;
        sync();
        if(m_masked) CCNode::visit();
    }
    void onExit() override {
        restore();
        CCNode::onExit();
    }
};


// A TextArea may wrap a description into several CCLabelBMFont lines.
// Match the complete block before hiding any line, and keep its layout box.
class TranslatedBlock final : public CCNode {
    struct Line {
        Ref<CCLabelBMFont> label;
        std::string original;
    };
    std::vector<Line> m_lines;
    geode::Label* m_ink=nullptr;

    // Follow the original character animation, including tap-to-finish.
    // Only the active dialog looks at its own letter sprites during reveal.
    bool m_revealing=false;
    size_t m_shown=0;
    std::vector<ccColor4B> m_colors;
    void reveal() {
        auto font=static_cast<MultilineBitmapFont*>(getParent());
        auto area=typeinfo_cast<TextArea*>(font->getParent());
        auto chars=font->m_characters;
        auto total=chars ? chars->count() : 0u;
        auto const& glyphs=m_ink->getGlyphInfos();
        auto count=glyphs.size();
        if(total && area && !area->m_allShown) {
            unsigned shown=0;
            for(;shown<total;++shown) {
                auto letter=typeinfo_cast<CCSprite*>(chars->objectAtIndex(shown));
                if(!letter) { shown=total; break; }
                if(!letter->isVisible() || !letter->getOpacity()) break;
            }
            count=(shown*count+total-1)/total;
        }
        if(count==glyphs.size()) m_revealing=false;
        if(m_shown==count) return;
        m_shown=count;
        auto const& nodes=m_ink->getEmbeddedNodes();
        size_t node=0,letter=0;
        for(size_t i=0;i<glyphs.size();++i) {
            if(glyphs[i].kind==geode::Label::GlyphKind::Glyph) {
                if(letter<m_colors.size()) m_ink->setCharColor(letter,i<count ? m_colors[letter] : ccColor4B{0,0,0,0});
                ++letter;
            } else if(node<nodes.size()) nodes[node++]->setVisible(i<count);
        }
    }
    void showSource(bool show) {
        for(auto& line:m_lines) line.label->setVisible(show);
    }
public:
    static bool attach(MultilineBitmapFont* font, ko::Screen screen, std::string message={}) {
        bool popup=!message.empty();
        bool secret=screen==ko::SecretRoom;
        bool social=(screen&ko::socialScreens)!=0;
        auto lines=font->m_lines;
        if(!lines || lines->count()<((popup || social || secret || screen==ko::LevelRecord) ? 1u : 2u) || lines->count()>(screen==ko::TriggerHelp ? 64u : 24u)) return false;
        if(auto previous=font->getChildByID("condition"_spr)) {
            if(!secret && !social) return true;
            // Reused TextAreas can replace the text before the next visit.
            auto block=static_cast<TranslatedBlock*>(previous);
            bool same=block->isVisible() && lines->count()==block->m_lines.size();
            for(unsigned i=0;same && i<lines->count();++i) {
                auto const& source=block->m_lines[i];
                auto label=source.label.data();
                same=label==lines->objectAtIndex(i) && label->getString() && source.original==label->getString();
            }
            if(same) return true;
            previous->removeFromParent();
        }
        std::vector<Line> sources;
        std::string raw;
        CCRect bounds;
        for(unsigned i=0;i<lines->count();++i) {
            auto line=typeinfo_cast<CCLabelBMFont*>(lines->objectAtIndex(i));
            if(!line || !line->isVisible() || line->getParent()!=font || !line->getString()) return false;
            auto box=line->boundingBox();
            if(i==0) bounds=box;
            else {
                auto x=std::min(bounds.getMinX(),box.getMinX());
                auto y=std::min(bounds.getMinY(),box.getMinY());
                bounds=CCRect(x,y,std::max(bounds.getMaxX(),box.getMaxX())-x,
                                  std::max(bounds.getMaxY(),box.getMaxY())-y);
                raw+=' ';
            }
            raw+=line->getString();
            if(raw.size()>(screen==ko::TriggerHelp ? 4096u : popup ? 1024u : 640u)) return false;
            sources.push_back({Ref<CCLabelBMFont>(line),line->getString()});
        }
        auto result=popup ? std::move(message) :
            screen==ko::LevelRecord ? ko::level::verificationHint(ko::settingsKey(raw)) :
            screen==ko::Unlock ? ko::officialUnlock(raw,true) :
            screen==ko::Condition ? ko::achievementCondition(raw,true) : ko::translate(screen,raw);
        if(result.empty() || bounds.size.width<=0 || bounds.size.height<=0) return false;
        bool rich=screen==ko::ListRewards || screen==ko::PathPage;
        bool panel=glyphInk::panel(screen,font);
        bool gold=panel && glyphInk::isGold(sources.front().label.data());
        auto ink=koreanLabel(result,rich || popup || secret || screen==ko::SocialNotice || screen==ko::SocialInfo,gold);
        if(!ink) return false;
        auto size=ink->getContentSize();
        if(rich) {
            ink->setAlignment(geode::Label::Alignment::Center);
            if(screen==ko::PathPage) colorPathHelp(ink,result);
            size=ink->getContentSize();
        } else if(screen!=ko::Condition && screen!=ko::Unlock) {
            // Match the aspect ratio of the original paragraph, keeping Korean
            // words together. Final scale also respects the original height.
            auto aspect=bounds.size.width/bounds.size.height;
            auto width=std::sqrt(size.width*size.height*aspect);
            ink->setAlignment(geode::Label::Alignment::Center);
            ink->setBreakWords(false);
            ink->setMaxWidth(std::min(size.width,width*1.08f));
            size=ink->getContentSize();
        }
        if(size.width<=0 || size.height<=0) return false;
        if(popup || secret || screen==ko::SocialNotice || screen==ko::SocialInfo) colorPathHelp(ink,result);
        ink->setScale(std::min(bounds.size.width/size.width,bounds.size.height/size.height));
        auto x=screen==ko::SocialNotice ? bounds.getMinX()+size.width*ink->getScale()*.5f : bounds.getMidX();
        ink->setPosition({x,bounds.getMidY()});
        if(panel) glyphInk::applyPanel(ink,gold);
        auto block=new TranslatedBlock();
        if(!block->init()) {delete block; return false;}
        block->autorelease();
        block->m_ink=ink;
        block->m_lines=std::move(sources);
        if(secret && typeinfo_cast<TextArea*>(font->getParent())) {
            block->m_revealing=true;
            block->m_shown=ink->getGlyphCount();
            for(size_t i=0,n=ink->getCharCount();i<n;++i)
                block->m_colors.push_back(ink->getCharColor(i));
        }
        block->setID("condition"_spr);
        block->addChild(ink);
        font->addChild(block,1);
        return true;
    }
    void onEnter() override {
        CCNode::onEnter();
        showSource(false);
    }
    void onExit() override {
        showSource(true);
        CCNode::onExit();
    }
    void visit() override {
        for(auto const& line:m_lines) {
            auto label=line.label.data();
            if(label->getParent()!=getParent() || !label->getString() || line.original!=label->getString()) {
                showSource(true);
                setVisible(false);
                return;
            }
        }
        auto first=m_lines.front().label.data();
        m_ink->setOpacity(first->getOpacity());
        m_ink->setColor(first->getColor());
        if(m_revealing) reveal();
        CCNode::visit();
    }
};

// Use the button's own texture. A single horizontal scanline retains the
// left-to-right gradient and requires no framebuffer readback or asset copy.
void creatorBadge(CCSprite* sprite, CCSpriteFrame* frame, std::string_view key, bool socialTab=false) {
    if(sprite->getBatchNode()) return;
    // The lobby uses the same image as a standalone decorative sprite.
    bool notification=key=="daily" || key=="weekly" || key=="gauntlets" || key=="event" || key=="quests";
    auto item=notification ? typeinfo_cast<CCMenuItemSpriteExtra*>(sprite->getParent()) : nullptr;
    if(notification && (!item || item->getNormalImage()!=sprite)) return;
    auto parent=notification ? static_cast<CCNode*>(item) : static_cast<CCNode*>(sprite);
    if(parent->getChildByID("badge"_spr)) return;
    auto texture = sprite->getTexture();
    auto size = sprite->getTextureRect().size;
    if (!texture || size.width <= 0 || size.height <= 0) return;
    auto text = socialTab ? std::string(key) : ko::translate(ko::Creator, key);
    if (text.empty()) return;
    auto ink = koreanLabel(text);
    if (!ink) return;

    auto pixels=frame->getRectInPixels().size.height;
    auto band=ko::creatorBand(pixels,key);
    if(socialTab) {
        // Thread buttons have an inset border and a drop shadow outside it.
        // Sample the blue fill beside the icon, away from the rounded corners.
        if(pixels>=120) band={.092f,.823f,78.f/130.f,105.f/130.f,.57f};
        else if(pixels>=60) band={.098f,.824f,39.f/66.f,53.f/66.f,.57f};
        else band={.15f,.837f,21.5f/35.f,28.3f/35.f,.57f};
        glyphInk::applyPanel(ink,false);
    }
    float w = (band.right - band.left) * size.width;
    float h = (band.bottom - band.top) * size.height;
    auto bg = CCSprite::createWithTexture(texture, CCRect(0, 0, w, h));
    if (!bg) return;
    // The inactive map uses a grayscale shader in addition to its tint.
    // Use it on the sampled strip, leaving the lettering independent.
    if(key=="map" && sprite->getShaderProgram()) bg->setShaderProgram(sprite->getShaderProgram());
    auto quad = sprite->getQuad();
    auto sample = [&](float x) {
        return ko::sampleBand(quad.tl.texCoords, quad.tr.texCoords,
                              quad.bl.texCoords, quad.br.texCoords, socialTab ? .20f : x, band.sample);
    };
    auto& fill = bg->m_sQuad;
    fill.tl.texCoords = fill.bl.texCoords = sample(band.left);
    fill.tr.texCoords = fill.br.texCoords = sample(band.right);
    bg->setID("badge"_spr);
    bg->setAnchorPoint({0, 0});
    auto offset = sprite->getOffsetPosition();
    bg->setPosition({offset.x + band.left * size.width,
                     offset.y + (1.f - band.bottom) * size.height});
    // Avoid applying the parent tint twice when the sprite cascades color.
    auto tint = sprite->getDisplayedColor();
    auto opacity = sprite->getDisplayedOpacity();
    if (!sprite->isCascadeColorEnabled()) bg->setColor(tint);
    if (!sprite->isCascadeOpacityEnabled()) bg->setOpacity(opacity);
    ink->setColor(ko::creatorInk(key, tint));
    ink->setOpacity(opacity);

    auto bounds = ink->getContentSize();
    auto scale = std::min(w * .94f / bounds.width, h * .98f / bounds.height);
    float x = w * .5f, y = h * .52f;
    if (auto shadow = socialTab ? nullptr : koreanLabel(text)) {
        shadow->setColor(ccc3(0, 0, 0));
        shadow->setOpacity(opacity);
        shadow->setScale(scale);
        shadow->setPosition({x + h * .045f, y - h * .075f});
        bg->addChild(shadow);
    }
    ink->setScale(scale);
    ink->setPosition({x, y});
    bg->addChild(ink, 1);
    if(!notification) {
        sprite->addChild(bg,10);
        return;
    }
    // The game manages visibility of the notification sprites on the
    // normal image. Keep the caption on the button, outside that group.
    auto pos=bg->getPosition(), anchor=sprite->getAnchorPointInPoints();
    bg->setPosition({sprite->getPositionX()+(pos.x-anchor.x)*sprite->getScaleX(),
                     sprite->getPositionY()+(pos.y-anchor.y)*sprite->getScaleY()});
    bg->setScaleX(sprite->getScaleX());
    bg->setScaleY(sprite->getScaleY());
    item->addChild(bg,10);
}

bool displaysFrame(CCSprite* sprite,CCSpriteFrame* frame) {
    if(!frame || sprite->getTexture()!=frame->getTexture()) return false;
    auto a=sprite->getTextureRect(), b=frame->getRect();
    return a.origin.equals(b.origin) && a.size.equals(b.size) &&
           sprite->isTextureRectRotated()==frame->isRotated();
}

void creatorCaption(CCMenuItemSpriteExtra* item) {
    auto sprite=typeinfo_cast<CCSprite*>(item->getNormalImage());
    if(!sprite) return;
    static constexpr struct {char const* frame; char const* key;} buttons[] = {
        {"GJ_createBtn_001.png","create"}, {"GJ_savedBtn_001.png","saved"},
        {"GJ_highscoreBtn_001.png","scores"}, {"GJ_challengeBtn_001.png","quests"},
        {"GJ_versusBtn_001.png","versus"}, {"GJ_mapBtn_001.png","map"},
        {"GJ_dailyBtn_001.png","daily"}, {"GJ_weeklyBtn_001.png","weekly"},
        {"GJ_eventBtn_001.png","event"}, {"GJ_gauntletsBtn_001.png","gauntlets"},
        {"GJ_featuredBtn_001.png","featured"}, {"GJ_pathsBtn_001.png","paths"},
        {"GJ_listsBtn_001.png","lists"}, {"GJ_mapPacksBtn_001.png","map packs"},
        {"GJ_searchBtn_001.png","search"}
    };
    for(auto const& b:buttons) {
        auto frame=CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(b.frame);
        if(displaysFrame(sprite,frame)) {
            if(!hasGdkpArt(sprite,b.frame)) creatorBadge(sprite,frame,b.key);
            break;
        }
    }
}

// The English caption is part of the face sprite. Only shorten the rendered
// quad. The original frame, sprite size, hitbox and feature decorations stay
// in place. A negative-Z child visits before the parent draws its face.
class DifficultyCaption final : public CCNode {
    geode::Label* m_text=nullptr;
    geode::Label* m_shadow=nullptr;
    CCRect m_rect{};
    CCTexture2D* m_texture=nullptr;
    float m_cut=0;

    bool selectFrame(CCSprite* sprite) {
        m_cut=0;
        m_rect=sprite->getTextureRect();
        m_texture=sprite->getTexture();
        auto cache=CCSpriteFrameCache::sharedSpriteFrameCache();
        for(auto const& face:ko::level::faces) {
            auto frame=cache->spriteFrameByName(face.frame);
            if(!frame || !sprite->isFrameDisplayed(frame)) continue;
            if(hasGdkpArt(sprite,face.frame)) return false;
            auto pixels=frame->getRectInPixels().size;
            auto cut=ko::level::faceFraction(face,int(pixels.width),int(pixels.height));
            if(!cut) return false;
            if(!m_text) {
                m_text=koreanLabel(face.caption);
                if(!m_text) return false;
                addChild(m_text,1);
                m_shadow=koreanLabel(face.caption);
                if(m_shadow) {
                    m_shadow->setColor(ccc3(0,0,0));
                    addChild(m_shadow);
                }
            }
            auto offset=sprite->getOffsetPosition();
            float h=m_rect.size.height*(1-cut), w=m_rect.size.width;
            if(h<=0 || w<=0) return false;
            for(auto label:{m_text,m_shadow}) if(label) {
                label->setAlignment(geode::Label::Alignment::Center);
                label->setText(face.caption);
                auto box=label->getContentSize();
                if(box.width<=0 || box.height<=0) return false;
                float shift=label==m_text ? 0.f : .55f;
                label->setScale(std::min(w*.98f/box.width,h*.91f/box.height));
                label->setPosition({offset.x+w*.5f+shift,offset.y+h*.48f-shift});
            }
            m_cut=cut;
            return true;
        }
        return false;
    }
public:
    static void attach(CCSprite* s) {
        if(s->getBatchNode() || !s->getTexture() || s->getChildByID("difficulty"_spr)) return;
        auto size=s->getTextureRect().size;
        if(size.width<25 || size.width>54 || size.height<39 || size.height>62) return;
        auto caption=new DifficultyCaption;
        if(!caption->init() || !caption->selectFrame(s)) {delete caption;return;}
        caption->autorelease();
        caption->setID("difficulty"_spr);
        s->addChild(caption,-1);
    }
    void visit() override {
        if(!isVisible()) return;
        auto parent=static_cast<CCSprite*>(getParent());
        if(!parent || parent->getBatchNode()) return;
        if(m_texture!=parent->getTexture() || !m_rect.equals(parent->getTextureRect()))
            selectFrame(parent);
        if(!m_cut) return;
        auto& q=parent->m_sQuad;
        float height=q.tl.vertices.y-q.bl.vertices.y;
        if(std::abs(height-m_rect.size.height)<.01f) {
            // Interpolation also handles atlas frames stored rotated.
            auto crop=[this](auto& lower,auto const& upper) {
                auto mix=[this](float top,float bottom){return top+(bottom-top)*m_cut;};
                lower.vertices.y=mix(upper.vertices.y,lower.vertices.y);
                lower.texCoords.u=mix(upper.texCoords.u,lower.texCoords.u);
                lower.texCoords.v=mix(upper.texCoords.v,lower.texCoords.v);
            };
            crop(q.bl,q.tl);
            crop(q.br,q.tr);
        } else if(std::abs(height-m_rect.size.height*m_cut)>.01f) return;
        m_text->setColor(parent->getDisplayedColor());
        auto opacity=parent->getDisplayedOpacity();
        m_text->setOpacity(opacity);
        if(m_shadow) m_shadow->setOpacity(opacity);
        CCNode::visit();
    }
};

void walk(CCNode* node,ko::Screen screen,std::string_view levelName,
          std::string_view creatorName={},unsigned depth=0) {
    if(!node || depth>14 || typeinfo_cast<CCTextInputNode*>(node) ||
        typeinfo_cast<geode::TextInput*>(node) || typeinfo_cast<geode::Label*>(node)) return;
    // Namespaced controls use their own scoped translations.
    if(depth && node->getID().view().find('/')!=std::string_view::npos) return;
    auto id=node->getID().view();
    if((screen==ko::Account || screen==ko::Support || screen==ko::Settings || screen==ko::SkipDialog) &&
       geode::cocos::getObjectName(node)=="MultilineBitmapFont" && node->getChildByID("condition"_spr)) return;
    if(screen==ko::LevelRow || screen==ko::LevelData || screen==ko::LevelRecord || screen==ko::RatingDialog) {
        if(id=="level-name" || id=="level-name-label" || id=="creator-name" || id=="creator-button" ||
           id=="song-name" || id=="song-label" || id=="level-song" || id=="custom-songs-widget" ||
           id=="song-name-label" || id=="description-input" || id=="level-name-input") return;
        if(geode::cocos::getObjectName(node)=="CustomSongWidget") return;
    }
    if(screen==ko::LevelRow || screen==ko::LevelData || screen==ko::RatingDialog || screen==ko::Search || screen==ko::OfficialPage) {
        if(auto sprite=typeinfo_cast<CCSprite*>(node)) DifficultyCaption::attach(sprite);
    }
    // On LevelPage the second line of each achievement is a standalone
    // "Normal Mode" or "Practice Mode". Only the progress headers should
    // translate. The separate achievement list still uses Condition.
    if(screen==ko::OfficialPage && geode::cocos::getObjectName(node)=="MultilineBitmapFont") return;
    // Match wrapped account notices and verification prompts before their rows.
    // Keep independent stat lines and unknown text on the regular path.
    if((screen==ko::LevelRecord || screen==ko::Account || screen==ko::Form || screen==ko::LoginForm) &&
       geode::cocos::getObjectName(node)=="MultilineBitmapFont" &&
       TranslatedBlock::attach(static_cast<MultilineBitmapFont*>(node),screen)) return;
    if(screen==ko::Trigger && geode::cocos::getObjectName(node)=="IDNameInput") return;
    if((screen==ko::Trigger || screen==ko::TriggerHelp || screen==ko::LevelHelp ||
        screen==ko::QuitDialog || screen==ko::IconCondition || screen==ko::Condition || screen==ko::Unlock || screen==ko::HelpBody || screen==ko::Bindings || (screen & ko::options)) &&
       geode::cocos::getObjectName(node)=="MultilineBitmapFont") {
        auto font=static_cast<MultilineBitmapFont*>(node);
        if(font->m_lines && font->m_lines->count()>1) {
            if(TranslatedBlock::attach(font,screen) || screen!=ko::LevelHelp) return;
            // Stats alerts place independent counters on separate lines.
            auto list=font->m_lines;
            for(unsigned i=0;i<list->count();++i) {
                auto line=typeinfo_cast<CCLabelBMFont*>(list->objectAtIndex(i));
                if(!line || !line->getString()) continue;
                std::string_view raw=line->getString();
                if(raw.find(':')!=raw.npos && !ko::translate(ko::LevelHelp,raw).empty())
                    Caption::attach(line,ko::LevelHelp);
            }
            return;
        }
    }
    if(auto label=typeinfo_cast<CCLabelBMFont*>(node)) {
        auto raw=label->getString();
        if(!raw || !*raw) return;
        if((levelName==raw || creatorName==raw) && id!="length-label" && id!="level-length" &&
           id!="normal-mode-label" && id!="practice-mode-label" && id!="level-verified" &&
           id!="version-label" && id!="best-mode-label" && id!="best-time-label") return;
        if(screen==ko::Trigger) {
            // A title can share a word with a control (e.g. Follow).
            auto font=label->getFntFile();
            auto win=CCDirector::sharedDirector()->getWinSize();
            if(font && std::string_view(font).find("goldFont")!=std::string_view::npos &&
               label->getPositionY()>win.height*.5f &&
               std::abs(label->getPositionX()-win.width*.5f)<4.f) return;
        }
        if(!ko::translate(screen,raw).empty()) Caption::attach(label,screen);
        return;
    }
    if(screen==ko::Creator) {
        if(auto item=typeinfo_cast<CCMenuItemSpriteExtra*>(node)) creatorCaption(item);
    }
    // Appending a sibling may grow the array. Read the original count only.
    auto children=node->getChildren();
    if(!children) return;
    auto count=children->count();
    for(unsigned i=0;i<count;++i) {
        walk(static_cast<CCNode*>(children->objectAtIndex(i)),screen,levelName,creatorName,depth+1);
    }
}

// The official secret coin prompt uses a plain FLAlertLayer. Limit the
// lookup to the level selector, leaving unrelated game and mod alerts alone.
bool onLevelSelector() {
    auto scene=CCDirector::sharedDirector()->getRunningScene();
    if(!scene || !scene->getChildren()) return false;
    auto children=scene->getChildren();
    for(unsigned i=0;i<children->count();++i) {
        if(geode::cocos::getObjectName(children->objectAtIndex(i))=="LevelSelectLayer") return true;
    }
    return false;
}

// Stock info buttons display their descriptions in a separate FLAlertLayer.
// Use the nearest settings panel for titles and buttons. Outside those panels
// only a complete known description can match.
ko::Screen settingsParent(CCNode* popup) {
    auto scene=CCDirector::sharedDirector()->getRunningScene();
    auto nodes=scene ? scene->getChildren() : nullptr;
    if(!nodes) return ko::Screen{};
    for(unsigned i=nodes->count();i>0;--i) {
        auto node=static_cast<CCNode*>(nodes->objectAtIndex(i-1));
        if(node==popup || !node->isVisible()) continue;
        auto kind=geode::cocos::getObjectName(node);
        if(ko::secret::room(kind)) return ko::SecretRoom;
        if(kind=="AccountRegisterLayer") return ko::Form;
        if(kind=="AccountLoginLayer") return ko::LoginForm;
        if(kind=="GJPathPage" || kind=="GJPathsLayer") return ko::PathPage;
        if(ko::triggerScreen(kind)) return ko::TriggerHelp;
        if(kind=="LevelInfoLayer" || kind=="LevelBrowserLayer" || kind=="EditLevelLayer" ||
           kind=="LevelSearchLayer" || kind=="MoreSearchLayer" || kind=="RateStarsLayer" ||
           kind=="RateDemonLayer" || kind=="RateLevelLayer" || kind=="LevelListLayer" ||
           kind=="InfoLayer" || kind=="GJRateLevelLayer") return ko::LevelHelp;
        auto screen=ko::settingsScreen(kind);
        if(screen) return screen;
    }
    return ko::Screen{};
}

void localize(CCNode* root,ko::Screen screen,std::string_view levelName={},std::string_view creatorName={}) {
    auto group=(screen==ko::Trigger || screen==ko::TriggerHelp)?"triggers":
        (screen & ko::accounts)?"account":
        (screen & (ko::RatingDialog|ko::LevelData|ko::LevelRow|ko::LevelRecord|ko::LevelHelp|ko::Stats|ko::Pause|ko::Search|ko::Creator|ko::QuitDialog|ko::Game|ko::OfficialPage|ko::IconCondition|ko::Condition|ko::Unlock))?"menus":"settings";
    if(enabled(group) && korean_text::get()) walk(root,screen,levelName,creatorName);
}


namespace profileView {
    extern bool active;
    bool message(CCNode*,MultilineBitmapFont*,std::string_view);
}

// Plain FLAlertLayer dialogs may have a null delegate and outlive the
// dropdown that opened them. Identify the stock body once at show time.
// Limit the search to text containers, never player input or a mod's menu.
bool stockDialog(CCNode* root,ko::Screen parent,CCNode* node=nullptr,unsigned depth=0) {
    if(!depth) node=root;
    if(!node || depth>6 || (depth && node->getID().view().find('/')!=std::string_view::npos)) return false;
    auto kind=geode::cocos::getObjectName(node);
    if(kind=="MultilineBitmapFont") {
        auto font=static_cast<MultilineBitmapFont*>(node);
        auto lines=font->m_lines;
        if(!lines || !lines->count() || lines->count()>24) return false;
        std::string raw;
        for(auto line:CCArrayExt<CCNode*>(lines)) {
            auto label=typeinfo_cast<CCLabelBMFont*>(line);
            if(!label || !label->getString()) return false;
            if(!raw.empty()) raw+=' ';
            raw+=label->getString();
            if(raw.size()>1024) return false;
        }
        if(profileView::active && profileView::message(root,font,raw)) return true;
        auto msg=ko::popup::lookup(raw);
        if(!msg.group && !parent) {
            // A known settings explanation can also open from the main menu.
            msg.text=ko::translate(ko::HelpBody,raw);
            if(!msg.text.empty()) msg.group=ko::popup::Options;
        }
        if(!msg.group) return false;
        auto screen=msg.group==ko::popup::Accounts ? ko::Account :
            msg.group==ko::popup::TimedSkip ? ko::SkipDialog :
            msg.group==ko::popup::Options ? ko::Settings : ko::Support;
        auto group=screen==ko::Account ? "account" :
            (msg.group==ko::popup::Menus || screen==ko::SkipDialog) ? "menus" : "settings";
        if(!enabled(group) || !korean_text::get()) return true;
        if(TranslatedBlock::attach(font,screen,std::move(msg.text))) walk(root,screen,{});
        return true;
    }
    if(kind=="CCLabelBMFont" || kind=="CCMenu" || kind=="CCTextInputNode" ||
       kind=="ButtonSprite" || kind.find("TextInput")!=kind.npos || kind=="geode::Label") return false;
    if(auto children=node->getChildren())
        for(auto child:CCArrayExt<CCNode*>(children))
            if(stockDialog(root,parent,child,depth+1)) return true;
    return false;
}

// TextArea can populate or replace its lines without changing m_page.
// Run before the popup's main layer draws, including its very first frame.
// Only inspect the two small line lists, never the whole scene per frame.
class StatsSync final : public CCNode {
    LevelStatsInfoPopup* m_popup=nullptr; // non-owning, valid while parented
    static void rows(TextArea* area,GJGameLevel* level) {
        auto lines=area && area->m_label ? area->m_label->m_lines : nullptr;
        if(!lines) return;
        for(unsigned i=0;i<lines->count();++i) {
            auto line=typeinfo_cast<CCLabelBMFont*>(lines->objectAtIndex(i));
            if(!line || line->getUserObject("caption"_spr)) continue;
            auto raw=line->getString();
            if(!raw || !*raw || std::string_view(raw).find(':')==std::string_view::npos) continue;
            if(level && (level->m_levelName==raw || level->m_creatorName==raw)) continue;
            Caption::attach(line,ko::LevelRecord);
        }
    }
    static void updateLines(LevelStatsInfoPopup* popup,bool drawing) {
        auto title=popup->m_titleLabel;
        // Adding siblings to an array currently being visited is unsafe.
        if(title && (!drawing || title->getParent()!=popup)) Caption::attach(title,ko::LevelRecord);
        rows(popup->m_statsText,popup->m_level);
        rows(popup->m_infoText,popup->m_level);
    }
public:
    static void install(LevelStatsInfoPopup* popup) {
        if(!enabled("menus") || !korean_text::get()) return;
        if(auto level=popup->m_level)
            localize(popup,ko::LevelRecord,level->m_levelName.c_str(),level->m_creatorName.c_str());
        updateLines(popup,false);
        if(popup->getChildByID("stats-sync"_spr)) return;
        auto sync=new StatsSync();
        if(!sync->init()) {delete sync; return;}
        sync->autorelease();
        sync->m_popup=popup;
        sync->setID("stats-sync"_spr);
        popup->addChild(sync,popup->m_mainLayer ? popup->m_mainLayer->getZOrder()-1 : -1);
    }
    void visit() override {
        if(m_popup && getParent()==m_popup) updateLines(m_popup,true);
    }
};

}

#include "versus-render.hpp"
#ifdef GEODE_IS_ARM_MAC
#include "megahack-loader.hpp"
$execute {
    auto* mega=Loader::get()->getLoadedMod(ko::mega::modID);
    if(mega && enabled("megahack")) {
        auto version=mega->getVersion();
        if(version.getMajor()==9 && version.getMinor()==3 && version.getPatch()==0) {
            ko::mega::dictionary::connected=ko::mega::dictionary::connect();
            if(!ko::mega::dictionary::connected) log::warn("Mega Hack dictionary unavailable");
        }
    }
}
#endif

namespace {
bool bindTextButton(CCLabelBMFont* label,ko::Screen screen) {
    // Filters and form validation can change both text and opacity.
    // Render in their own draw pass so disabled/selected states stay intact.
    if((screen==ko::Search || screen==ko::Form || screen==ko::LoginForm) && !label->getIsBatched()) {
        vsui::Binding::bind(label,screen);
        return true;
    }
    return vsui::bindButton(label,screen);
}

bool versusRoot(CCNode* node) {
    return node && ko::versus::root(geode::cocos::getObjectName(node),node->getID().view());
}

// Find VERSUS nodes under generic scene wrappers and the in-game UI.
// Never localize the wrapper itself, a native level, or a sibling mod.
bool containsVersus(CCNode* node,unsigned remaining) {
    if(!node || !node->isVisible()) return false;
    if(versusRoot(node)) return true;
    if(!remaining || !node->getChildrenCount()) return false;
    auto kind=geode::cocos::getObjectName(node);
    if(remaining<3 && !ko::versus::container(kind,node->getID().view())) return false;
    auto children=node->getChildren();
    for(unsigned i=0;i<children->count();++i) {
        auto child=static_cast<CCNode*>(children->objectAtIndex(i));
        if(containsVersus(child,remaining-1)) return true;
    }
    return false;
}

bool inVersusScene() {
    return containsVersus(CCDirector::sharedDirector()->getRunningScene(),3);
}

// Only the main menu's own quit confirmation should translate short
// answers such as Yes / No. Leave other alerts and their callbacks alone.
bool quitAlert(FLAlertLayer* alert) {
    auto scene=CCDirector::sharedDirector()->getRunningScene();
    auto nodes=scene ? scene->getChildren() : nullptr;
    if(!nodes || !alert->m_alertProtocol) return false;
    for(unsigned i=0;i<nodes->count();++i) {
        auto menu=typeinfo_cast<MenuLayer*>(nodes->objectAtIndex(i));
        if(!menu || alert->m_alertProtocol!=static_cast<FLAlertLayerProtocol*>(menu)) continue;
        auto children=alert->m_mainLayer->getChildren();
        if(!children) return false;
        for(unsigned j=0;j<children->count();++j) {
            auto title=typeinfo_cast<CCLabelBMFont*>(children->objectAtIndex(j));
            if(!title || !title->getString()) continue;
            auto key=ko::settingsKey(title->getString());
            if(key=="quit game" || key=="exit game") return true;
        }
    }
    return false;
}

bool versusAlert(CCNode* main,std::string_view kind) {
    auto children=main ? main->getChildren() : nullptr;
    if(!children) return false;
    for(unsigned i=0;i<children->count();++i) {
        auto label=typeinfo_cast<CCLabelBMFont*>(children->objectAtIndex(i));
        if(!label || !label->getString()) continue;
        auto title=ko::settingsKey(label->getString());
        if(ko::versus::room::exitTitle(title)) return inVersusScene();
        // QuickPopup is shared by many mods. Only claim room exit prompts.
        if(kind!="FLAlertLayer") continue;
        if(title=="leave versus?" || title=="versus update" || title=="versus room") return true;
        if(title=="create room" || title=="group room" ||
           title=="private group room" || title=="map pool" ||
           title=="join group" || title=="map selection" || title=="leave ranked?" ||
           title=="leave the rematch?" || title=="forfeit ranked?" || title=="leave the map?" ||
           title=="group rules" || title=="game rules" || title=="map select" ||
           title=="ready blocked" || title=="ranked blocked" || title=="private room" ||
           title=="membership emote" || title=="membership code" || title=="join room" ||
           title=="withdraw report" || title=="ban player?" || title=="remove player" ||
           title=="hand over room" || title=="ban challenger" || title=="remove challenger" ||
           title=="duel request" || title=="duel blocks" || title=="unblock?" || title=="unblock all?" ||
           title=="report player" || title=="reporting blocked" ||
           title=="nickname gradients" || title=="map ratings" || title=="cosmetics" ||
           title=="versus mode!" || title=="match result" || title=="match found!" ||
           title=="ranked anti-cheat" || title=="gd account not loaded" ||
           title=="always download song" || title=="duel requests" || title=="dodge penalty" ||
           title=="map download failed" || title=="battle result" || title=="match found") return inVersusScene();
    }
    return false;
}

}

$on_game(Loaded) {
    modUI::load();
    profileView::load();
#ifdef GEODE_IS_ARM_MAC
    if(ko::mega::dictionary::connected) {
        if(ko::mega::dictionary::applied) log::info("Mega Hack Korean dictionary applied");
        else log::warn("Using built-in Mega Hack dictionary");
    }
#endif
    if(!Loader::get()->isModLoaded("tipp7.versus")) return;
    vsui::active=enabled("versus");
    log::info("VERSUS lobby translation {}",vsui::active ? "enabled" : "disabled");
    listenForSettingChanges<bool>("versus",[](bool value){ vsui::active=value; });
}

// Match only stock screens. Some game classes have no exported RTTI on Apple.
class $modify(KoreanDropDown,GJDropDownLayer) {
    void showLayer(bool instant) {
        GJDropDownLayer::showLayer(instant);
        auto kind=geode::cocos::getObjectName(this);
        if(kind=="OptionsLayer") localize(this,ko::Settings);
        else if(kind=="AccountLayer" || kind=="AccountHelpLayer") {
            localize(this,ko::Account);
            if(profileView::active && kind=="AccountHelpLayer")
                profileView::buttons(getChildByIDRecursive("ytlaw80.multi_profile/multi-profiles-button"));
        }
        else if(kind=="SupportLayer") localize(this,ko::Support);
        else if(kind=="StatsLayer") localize(this,ko::Stats);
    }
};

#include "collection-popup.hpp"
#include "icon-unlocks-view.hpp"
#include "search-view.hpp"

namespace {
void accountForm(FLAlertLayer* layer,bool registration) {
    if(!enabled("account") || !korean_text::get()) return;
    auto screen=registration ? ko::Form : ko::LoginForm;
    walk(layer,screen,{});
    // Validation and strength labels may start out empty. Bind the stock
    // labels once so their next value is translated on the first draw.
    auto status=[screen](CCLabelBMFont* label) {
        if(label && !label->getIsBatched()) vsui::Binding::bind(label,screen);
    };
    if(registration) {
        auto form=static_cast<AccountRegisterLayer*>(layer);
        for(auto input:{form->m_usernameField,form->m_passwordField,form->m_confirmPasswordField,
                        form->m_emailField,form->m_verifyEmailField})
            searchView::prompt(input,ko::FormPrompt);
        for(auto label:{form->m_usernameLabel,form->m_passwordLabel,form->m_passwordInfoLabel,
                        form->m_confirmPasswordLabel,form->m_emailLabel,form->m_verifyEmailLabel})
            status(label);
    } else {
        auto form=static_cast<AccountLoginLayer*>(layer);
        searchView::prompt(form->m_usernameInput,ko::FormPrompt);
        searchView::prompt(form->m_passwordInput,ko::FormPrompt);
        status(form->m_usernameLabel);
        status(form->m_passwordLabel);
    }
}
}

class $modify(KoreanPopup,FLAlertLayer) {
    void show() {
        auto kind=geode::cocos::getObjectName(this);
        if((modUI::radarUI && radarView::prepare(this,kind)) ||
           (profileView::active && profileView::prepare(this,kind))) {
            FLAlertLayer::show();
            return;
        }
        // Mark stock dialogs before show() enters the scene. VERSUS custom
        // layers are identified from their namespace and need no traversal.
        bool owned=vsui::active && ko::versus::room::alertKind(kind) && versusAlert(m_mainLayer,kind);
        if(owned) setUserObject("versus-alert"_spr,CCBool::create(true));
        if(!owned && modUI::anyEnabled()) modUI::markAlert(this,kind);
        FLAlertLayer::show();
        if(owned || (vsui::active && versusRoot(this))) return;
        if(kind=="FiltersPopup") modUI::centerFilterOptions(m_mainLayer);
        else if(kind=="ProfileInfoPopup" || kind.ends_with("::ProfileInfoPopup"))
            collectionPopup(this,ko::SocialInfo);
        else if(kind=="FoundListsPopup" || kind.ends_with("::FoundListsPopup"))
            collectionPopup(this,ko::ListRewards);
        else if(kind=="GJPathRewardPopup") collectionPopup(this,ko::PathPage);
        else if(kind=="AccountLoginLayer" || kind=="AccountRegisterLayer")
            accountForm(this,kind=="AccountRegisterLayer");
        else if(kind=="GJAccountSettingsLayer") {
            if(!socialView::Panel::index().contains(this)) localize(this,ko::Privacy);
        }
        else if(kind=="RateLevelLayer" || kind=="RateStarsLayer" || kind=="RateDemonLayer" ||
                kind=="RateStarsModLayer" || kind=="GJRateLevelLayer" || kind=="GJRateLevelListLayer")
            localize(this,ko::RatingDialog);
        else if(kind=="LevelStatsInfoPopup") StatsSync::install(static_cast<LevelStatsInfoPopup*>(static_cast<FLAlertLayer*>(this)));
        else if(kind=="DeathTrackerPopup" || kind=="DeathStatsPopup") localize(this,ko::LevelRecord);
        else if(kind=="ItemInfoPopup" && enabled("menus") && korean_text::get()) {
            iconUnlocks::refresh();
            walk(this,ko::IconCondition,{});
        }
        else if(ko::triggerScreen(kind)) localize(this,ko::Trigger);
        else if((kind=="SetIDPopup" || kind=="ConfigureValuePopup" || kind=="SetColorIDPopup" ||
                 kind=="SelectArtLayer") && settingsParent(this)==ko::TriggerHelp)
            localize(this,ko::Trigger);
        else if(kind=="FLAlertLayer" && m_mainLayer) {
            if(quitAlert(this)) {
                localize(m_mainLayer,ko::QuitDialog);
                return;
            }
            auto screen=settingsParent(this);
            if(socialView::alert(m_mainLayer) || stockDialog(m_mainLayer,screen)) return;
            if(screen) {
                if(screen==ko::PathPage || screen==ko::SecretRoom) collectionPopup(m_mainLayer,screen);
                else localize(m_mainLayer,screen);
            }
            else if(onLevelSelector()) {
                localize(m_mainLayer,ko::Unlock);
                localize(m_mainLayer,ko::LevelHelp);
            }
            else localize(m_mainLayer,ko::HelpBody);
        }
        else if(auto screen=ko::settingsScreen(kind)) localize(this,screen);
        else if(kind=="MoreSearchLayer") searchView::advanced(static_cast<MoreSearchLayer*>(static_cast<FLAlertLayer*>(this)));
        else if(kind=="DemonFilterSelectLayer") localize(this,ko::Search);
    }
};

// SetupTriggerPopup overrides show(). Some builds bypass FLAlertLayer::show.
class $modify(KoreanSetupPopup,SetupTriggerPopup) {
    struct Fields { int page=0; };

    // iOS has no onPage binding. Watch the page only while a multipage
    // popup is active. The initial pass includes its hidden controls too.
    void checkTriggerPage(float) {
        if(m_page==m_fields->page) return;
        m_fields->page=m_page;
        localize(this,ko::Trigger);
    }
    void show() {
        SetupTriggerPopup::show();
        auto kind=geode::cocos::getObjectName(this);
        if(ko::triggerScreen(kind) && enabled("triggers")) {
            localize(this,ko::Trigger);
            if(m_pageContainers && m_pageContainers->count()>1) {
                m_fields->page=m_page;
                schedule(schedule_selector(KoreanSetupPopup::checkTriggerPage),.05f);
            }
        } else if(kind=="GJRateLevelLayer" || kind=="GJRateLevelListLayer") localize(this,ko::RatingDialog);
        else if(kind=="DeathStatsPopup") localize(this,ko::LevelRecord);
        else if(auto screen=ko::settingsScreen(kind)) localize(this,screen);
    }
};

class $modify(KoreanSettingsTabs,GameSettingsLayer) {
    void showTab(int tab) {
        GameSettingsLayer::showTab(tab);
        if(isRunning()) localize(this,ko::Settings);
    }
};

class $modify(KoreanTabPages,TabbedPopupLayer) {
    void pageChanged() {
        TabbedPopupLayer::pageChanged();
        if(!isRunning()) return;
        if(auto screen=ko::settingsScreen(geode::cocos::getObjectName(this)))
            localize(this,screen);
    }
};

class $modify(KoreanKeybindings,KeybindingsLayer) {
    void rebuildContent() {
        KeybindingsLayer::rebuildContent();
        if(isRunning() && ko::settingsScreen(geode::cocos::getObjectName(this))==ko::Bindings)
            localize(this,ko::Bindings);
    }
};

// These hooks modify displayed labels only. Leave achievement dictionaries,
// original level titles and progress values untouched.
// Level names and creator names can be identical to short field values.
// Do not change what the game stores, compares, sorts, or sends to the server.
class $modify(KoreanLevelCell,LevelCell) {
    void loadFromLevel(GJGameLevel* level) {
        LevelCell::loadFromLevel(level);
        if(!level) return;
        if(level->m_levelType==GJLevelType::Editor) searchView::editorAction(this);
        else searchView::action(m_button);
        localize(this,ko::LevelRow,level->m_levelName.c_str(),level->m_creatorName.c_str());
    }
};

class $modify(KoreanListCell,LevelListCell) {
    void loadFromList(GJLevelList* list) {
        LevelListCell::loadFromList(list);
        if(!list) return;
        searchView::editorAction(this);
        localize(this,ko::LevelRow,list->m_listName.c_str(),list->m_creatorName.c_str());
    }
};

class $modify(KoreanLevelDetails,LevelInfoLayer) {
    void translateDetails() {
        if(!m_level || !enabled("menus")) return;
        if(m_lengthLabel && m_lengthLabel->getString() && !ko::translate(ko::LevelData,m_lengthLabel->getString()).empty())
            Caption::attach(m_lengthLabel,ko::LevelData);
        localize(this,ko::LevelData,m_level->m_levelName.c_str(),m_level->m_creatorName.c_str());
    }
    bool init(GJGameLevel* level, bool challenge) {
        if(!LevelInfoLayer::init(level,challenge)) return false;
        translateDetails();
        return true;
    }
    void updateLabelValues() {
        LevelInfoLayer::updateLabelValues();
        if(isRunning()) translateDetails();
    }
};

class $modify(KoreanEditLevel,EditLevelLayer) {
    bool init(GJGameLevel* level) {
        if(!EditLevelLayer::init(level)) return false;
        if(level) localize(this,ko::LevelData,level->m_levelName.c_str(),level->m_creatorName.c_str());
        return true;
    }
};

#include "editor-pause-view.hpp"

class $modify(KoreanEditorPause,EditorPauseLayer) {
    static void onModify(auto& self) {
        if(!self.setHookPriorityPost("EditorPauseLayer::init",Priority::VeryLate))
            log::warn("Could not set editor pause translation order");
    }
    bool init(LevelEditorLayer* editor) {
        if(!EditorPauseLayer::init(editor)) return false;
        if(enabled("menus") && korean_text::get()) editorPauseUI::bindMenu(this);
        return true;
    }
};

class $modify(KoreanSummary,EndLevelLayer) {
    void customSetup() {
        EndLevelLayer::customSetup();
        auto level=m_playLayer ? m_playLayer->m_level : nullptr;
        if(level) localize(this,ko::LevelRecord,level->m_levelName.c_str());
    }
};

class $modify(KoreanLevelStats,LevelStatsInfoPopup) {
    bool init(GJGameLevel* level) {
        if(!LevelStatsInfoPopup::init(level)) return false;
        StatsSync::install(this);
        return true;
    }
};

class $modify(KoreanLevelPage,LevelPage) {
    bool init(GJGameLevel* level) {
        if(!LevelPage::init(level)) return false;
        if(level) localize(this,ko::OfficialPage,level->m_levelName.c_str());
        return true;
    }
    void updateDynamicPage(GJGameLevel* level) {
        LevelPage::updateDynamicPage(level);
        if(level) localize(this,ko::OfficialPage,level->m_levelName.c_str());
    }
};

class $modify(KoreanAchievementCell,AchievementCell) {
    void loadFromDict(CCDictionary* dict) {
        AchievementCell::loadFromDict(dict);
        localize(this,ko::Condition);
    }
};

class $modify(KoreanAchievementBar,AchievementBar) {
    bool init(char const* title,char const* desc,char const* icon,bool quest) {
        if(!AchievementBar::init(title,desc,icon,quest)) return false;
        if(!quest) {
            if(m_titleLabel) localize(m_titleLabel,ko::Condition);
            if(m_achievementDescription) localize(m_achievementDescription,ko::Condition);
        }
        return true;
    }
};

class $modify(KoreanPause,PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto play=PlayLayer::get();
        if(play && play->m_level) localize(this,ko::Pause,play->m_level->m_levelName.c_str());
    }
};


#include "editor-upload.hpp"
#include "editor-tabs.hpp"

// Only stock frame names, never text supplied by players. No scene polling.
class $modify(KoreanTitleFrames,CCSpriteFrameCache) {
    CCSpriteFrame* spriteFrameByName(char const* name) {
        auto original=CCSpriteFrameCache::spriteFrameByName(name);
        if(!original || !name) return original;
        if(auto entry=gdkpEntry(name)) {
            if(auto art=gdkpFrame(*entry,original->getOriginalSize())) return art;
        }
        if(auto t=ko::titles::frame(name); t && t->key!="label_paths_001.png" && enabled("menus")) {
            if(auto frame=titleFrame(*t,original->getOriginalSize())) return frame;
        }
        return original;
    }
};

#include "collection-view.hpp"

class $modify(KoreanCreator,CreatorLayer) {
    bool init() {
        if(!CreatorLayer::init()) return false;
        localize(this,ko::Creator);
        // VERSUS replaces the stock image and adds a separate gold
        // caption after CreatorLayer::init. Only revisit this button.
        if(vsui::active && korean_text::get()) {
            Loader::get()->queueInMainThread([page=Ref<CreatorLayer>(this)] {
                if(enabled("menus")) {
                    auto item=typeinfo_cast<CCMenuItemSpriteExtra*>(page->getChildByIDRecursive("versus-button"));
                    if(item) creatorCaption(item);
                }
                auto label=typeinfo_cast<CCLabelBMFont*>(page->getChildByIDRecursive("tipp7.versus/versus-mode-label"));
                if(label) vsui::Binding::bind(label,ko::Versus);
            });
        }
        return true;
    }
};

class $modify(KoreanMenu,MenuLayer) {
    bool init() {
        if(!MenuLayer::init()) return false;
        if(enabled("menus") && korean_text::get()) {
            Loader::get()->queueInMainThread([menu=Ref<MenuLayer>(this)] {
                dailyChest(menu.data());
            });
        }
        return true;
    }
};


namespace {
void syncMegaLanguage() {
    auto* mega=Loader::get()->getLoadedMod(ko::mega::modID);
    if(!mega || mega->getVersion().getMajor()!=9) return;
    try {
        if(ko::mega::sync(
            std::filesystem::path(mega->getSaveDir().native()),
            std::filesystem::path(Mod::get()->getSaveDir().native()),enabled("megahack")
        )) log::info("Updated Mega Hack language for next launch");
    } catch(std::exception const& error) {
        log::warn("Mega Hack language update failed: {}",error.what());
    }
}

// Eclipse loads early and caches dropdown indices. Adding ko.lang.json
// while its menu is open can change which language an index selects.
void syncEclipseLanguage() {
    auto* eclipse = Loader::get()->getLoadedMod("eclipse.eclipse-menu");
    if (!eclipse) return;
    try {
        if (ko::eclipse::sync(
            std::filesystem::path(eclipse->getResourcesDir().native()),
            std::filesystem::path(eclipse->getSaveDir().native()),
            std::filesystem::path(Mod::get()->getSaveDir().native()), enabled("eclipse")
        )) log::info("Updated Eclipse Korean language for next launch");
    } catch (std::exception const& error) {
        log::warn("Eclipse Korean language update failed: {}", error.what());
    }
}
}

$on_game(Exiting) {
    syncEclipseLanguage();
    syncMegaLanguage();
}

#ifdef GEODE_IS_MOBILE
// Mobile systems may terminate a backgrounded game without an exit event.
$on_mod(DataSaved) {
    syncEclipseLanguage();
    syncMegaLanguage();
}
#endif
