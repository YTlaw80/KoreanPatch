#pragma once
#include "mod-ui.hpp"
#include <matjson.hpp>
#include <zlib.h>
#include <atomic>
#include <cstring>

namespace ko::mega::dictionary {
// Mega Hack 9.3.0 for macOS. Unknown dictionary revisions pass through.
constexpr size_t compressedSize=297791, plainSize=1266114;
inline std::atomic_bool applied=false;
inline bool connected=false;
inline std::string translate(std::string const& raw) {
    if(raw.size()!=plainSize || crc32(0,reinterpret_cast<Bytef const*>(raw.data()),plainSize)!=0x0b586020) return {};
    auto doc=matjson::parse(raw).unwrap();
    auto& english=doc["dict"]["en-GB"];
    auto& korean=doc["dict"]["ko-KR"];
    // This new key is missing from both dictionaries in the shipped build.
    english["LEVEL/SMART_STARTPOS/DROPDOWN/GRAVITY_PORTALS"]="Gravity Portals";
    auto const& translations=modui::dictionaries()[modui::MegaUI];
    for(auto const& item:english) {
        auto key=item.getKey().value();
        auto old=korean.contains(key) ? korean[key].asString().unwrap() : std::string{};
        auto it=translations.find(settingsKey(old.empty() ? item.asString().unwrap() : old));
        if(it!=translations.end()) korean[key]=std::string(it->second);
        else if(old.empty()) return {};
    }
    auto output=doc.dump(matjson::NO_INDENTATION);
    if(output.empty() || output.size()>plainSize) return {};
    output.resize(plainSize,' ');
    return output;
}

// Prepare the complete replacement before returning even the first byte.
// Leave zlib's input, counters, history and checksum handling untouched.
inline std::string prepare(Bytef* source) {
    std::string raw(plainSize,'\0');
    z_stream reader{};
    reader.next_in=source;
    reader.avail_in=compressedSize;
    reader.next_out=reinterpret_cast<Bytef*>(raw.data());
    reader.avail_out=plainSize;
    if(inflateInit2(&reader,31)!=Z_OK) return {};
    auto result=::inflate(&reader,Z_FINISH);
    inflateEnd(&reader);
    if(result!=Z_STREAM_END || reader.total_out!=plainSize) return {};
    return translate(raw);
}

inline int readDictionary(z_streamp stream,int flush) noexcept {
    if(!stream) return ::inflate(stream,flush);
    struct Pending { z_streamp stream=nullptr; Bytef const* source=nullptr; std::string text; };
    static thread_local Pending pending;
    if(stream->total_in==0 && stream->total_out==0) {
        if(pending.stream==stream) pending={};
        if(stream->next_in && stream->avail_in==compressedSize &&
           crc32(0,stream->next_in,compressedSize)==0xbada62be) {
            try {
                auto text=prepare(stream->next_in);
                if(!text.empty()) pending={stream,stream->next_in,std::move(text)};
            } catch(...) { return ::inflate(stream,flush); }
        }
    }
    auto offset=stream->total_out;
    auto out=stream->next_out;
    bool match=pending.stream==stream && stream->total_in<=compressedSize &&
               stream->next_in==pending.source+stream->total_in;
    auto status=::inflate(stream,flush);
    if(match) {
        if((status==Z_OK || status==Z_STREAM_END || status==Z_BUF_ERROR) &&
           stream->total_out>=offset && stream->total_out<=pending.text.size()) {
            if(out && stream->total_out>offset)
                std::memcpy(out,pending.text.data()+offset,stream->total_out-offset);
            if(status==Z_STREAM_END && stream->total_out==plainSize) applied=true;
        }
        if(status!=Z_OK && status!=Z_BUF_ERROR) pending={};
    }
    return status;
}
}
