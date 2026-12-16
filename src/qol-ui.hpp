#pragma once
#include "translations.hpp"
#include <array>
#include <unordered_map>

namespace ko::qol {
using View=std::string_view;
using Map=std::unordered_map<View,View>;

// QOLMod beta.6 mixes global Cocos classes with namespaced popups.
// Keep HUD labels, input values, key names and contributor names untouched.
inline bool panel(View kind,View id) {
    if(id.starts_with("thesillydoggo.qolmod/") && (id.ends_with("/menu") || id.ends_with("/settings"))) return true;
    if(kind.starts_with("qolmod::")) return kind.ends_with("UI") || kind.ends_with("Popup") ||
        kind=="qolmod::ModuleInfoAlert" || kind=="qolmod::Button";
    static constexpr View kinds[]={
        "AndroidUI","OptionsUI","CategorySelectMenu","CategoryTabSprite","CategoryNode","SubCategoryNode",
        "ModuleNode","ColourModuleNode","FloatSliderModuleNode","ButtonModuleNode",
        "EnumModuleNode","InputModuleNode","RotationModuleNode","ModuleShortcutButton",
        "FavouritesNode","SpeedhackNode","LanguageNodeUI","LabelsNode","ThemeNode",
        "SetupColourConfigUI","SetupLabelConfigUI","SetupRotationUI","CustomRewardSetupUI",
        "EditKeyConfigUI","EditShortcutConfigUI","ExtraThemeSettingsUI","IconEffectsUI",
        "SearchFiltersUI","SelectFontUI","LanguageOptionsUI","LanguageContributorsUI",
        "BetterAlertLayer","LabelEventCell","LabelConfigCell","StartposSwitcherUI"
    };
    return std::find(std::begin(kinds),std::end(kinds),kind)!=std::end(kinds);
}

inline bool candidate(View key) {
    return key.ends_with(" enabled") || key.ends_with(" disabled") || key.ends_with(" activated") ||
        key.ends_with("%)") || key.ends_with(" activating cheats") || key.starts_with("speedhack set to ") ||
        key.starts_with("there's already a preset ") || key.starts_with("are you sure you want to uncomplete ") ||
        key.starts_with("unsupported level type ") || key.find('|')!=key.npos || key.starts_with("<bm>");
}

// Format the rendered notification, retaining the original case of level names,
// mod IDs and values. Never pass a user's text to a format-string parser.
inline std::string formatted(View raw,Map const& dict) {
    auto plain=plainSettingsText(raw,false);
    if(plain.starts_with("<bm>")) plain.erase(0,4);
    if(plain.find('|')!=plain.npos) {
        std::replace(plain.begin(),plain.end(),'|',' ');
        plain=normalize(plain,false);
    }
    auto key=normalize(plain);
    auto get=[&](View k)->std::string {
        auto it=dict.find(k);
        return it==dict.end() ? std::string{} : std::string(it->second);
    };
    if(auto s=get(key);!s.empty()) return s;
    for(View pattern:{"%s enabled","%s disabled","%s activated","{mod} enabled ({percent}%)",
            "{mod} disabled ({percent}%)","speedhack set to %s","{mod} has disabled activating cheats",
            "there's already a preset with the value %s","are you sure you want to uncomplete %s. this cannot be undone",
            "unsupported level type %s"}) {
        View field=pattern.starts_with("{mod}") ? "{mod}" : "%s";
        auto pos=pattern.find(field);
        auto prefix=pattern.substr(0,pos),suffix=pattern.substr(pos+field.size());
        View input=key, percent;
        if(!input.starts_with(prefix)) continue;
        if(suffix.ends_with("{percent}%)")) {
            if(!input.ends_with("%)")) continue;
            input.remove_suffix(2);
            auto start=input.rfind('(');
            if(start==input.npos) continue;
            percent=input.substr(start+1);
            if(percent.empty() || percent.size()>12 || percent.find_first_not_of("0123456789.")!=percent.npos) continue;
            input=input.substr(0,start);
            suffix=suffix.substr(0,suffix.find('('));
        }
        if(!input.ends_with(suffix) || input.size()<=prefix.size()+suffix.size()) continue;
        auto arg=plain.substr(pos,input.size()-pos-suffix.size());
        if(pos==0 && !suffix.starts_with(" has disabled")) {
            auto name=get(normalize(arg));
            if(!name.empty()) arg=std::move(name);
        }
        auto out=get(pattern);
        if(!percent.empty()) {
            auto i=out.find("{percent}");
            if(i==out.npos) return {};
            out.replace(i,9,percent);
        }
        auto i=out.find(field);
        if(i==out.npos) return {};
        out.replace(i,field.size(),arg);
        return out;
    }
    return {};
}
}
