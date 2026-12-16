#pragma once
#include "language-file.hpp"

namespace ko::mega {
namespace fs = std::filesystem;
inline constexpr char modID[]="absolllute.megahack";
inline constexpr char korean[]="ko-KR";

inline std::string language(matjson::Value const& config) {
    if(!config.contains("V_STRING") || !config["V_STRING"].isObject() ||
       !config["V_STRING"].contains("CONFIG/LANGUAGE") || !config["V_STRING"]["CONFIG/LANGUAGE"].isString())
        throw std::runtime_error("Missing Mega Hack v9 language");
    return config["V_STRING"]["CONFIG/LANGUAGE"].asString().unwrap();
}

// Keep the file's whitespace, key order, numeric precision and all profiles
// byte-for-byte intact. Reject ambiguous keys and check the parsed result too.
inline std::string change(std::string const& source,std::string const& from,std::string const& to) {
    constexpr std::string_view key="\"CONFIG/LANGUAGE\"";
    auto pos=source.find(key);
    if(pos==source.npos || source.find(key,pos+key.size())!=source.npos)
        throw std::runtime_error("Ambiguous Mega Hack language");
    pos=source.find_first_not_of(" \t\n\r",pos+key.size());
    if(pos==source.npos || source[pos]!=':') throw std::runtime_error("Invalid language key");
    pos=source.find_first_not_of(" \t\n\r",pos+1);
    if(pos==source.npos || source.compare(pos,from.size()+2,"\""+from+"\"")!=0)
        throw std::runtime_error("Unexpected language value");
    auto result=source;
    result.replace(pos+1,from.size(),to);
    if(language(languageFile::object(result))!=to) throw std::runtime_error("Invalid language update");
    return result;
}

// Mega Hack embeds its dictionary. Select the bundled Korean locale once.
// A record stores just the previous locale, never settings or profile data.
inline bool sync(fs::path const& save,fs::path const& patch,bool enable) {
    using namespace languageFile;
    auto dir=save/"v9";
    if(!fs::is_directory(fs::symlink_status(dir))) return false;
    auto config=dir/"hackpro.json",record=patch/"megahack-ko-state.json";
    auto state=read(record);
    if(enable==state.has_value()) return false;
    auto bytes=read(config);
    if(!bytes) return false;
    auto current=language(object(bytes));
    auto english=[](std::string const& s) { return s=="en-GB" || s=="en-US"; };
    if(enable) {
        if(!english(current)) return false;
        auto next=change(*bytes,current,korean);
        auto backup=matjson::makeObject({{"original",current},{"written",korean}}).dump();
        replace(record,{},backup);
        try { replace(config,bytes,next); }
        catch(...) { replace(record,backup,{}); throw; }
        return true;
    }
    auto saved=object(state);
    auto original=saved["original"].asString().unwrapOrDefault();
    if(!english(original) || saved["written"].asString().unwrapOrDefault()!=korean)
        throw std::runtime_error("Invalid Mega Hack language backup");
    // A manual language change takes precedence, even after a restart.
    if(current==korean) replace(config,bytes,change(*bytes,current,original));
    replace(record,state,{});
    return current==korean;
}
}
