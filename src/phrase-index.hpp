#pragma once
#include <array>
#include <cstdint>
#include <string_view>

namespace ko {
// Bucket static dictionaries at compile time. Rows with the same word can
// belong to different screens, so always resolve collisions in source order.
template<auto& table>
class PhraseIndex {
    static constexpr auto count=std::size(table);
    static_assert(count<65535);
    std::array<std::uint16_t,count*2+1> first{};
    std::array<std::uint16_t,count> next{};
    static constexpr size_t bucket(std::string_view key) {
        size_t h=key.size();
        for(unsigned char c:key.substr(0,12)) h=h*31+c;
        return h%(count*2+1);
    }
public:
    consteval PhraseIndex() {
        for(size_t i=count;i>0;--i) {
            auto& head=first[bucket(table[i-1].en)];
            next[i-1]=head;
            head=static_cast<std::uint16_t>(i);
        }
    }
    std::string_view find(std::string_view key,std::uint64_t screen=0) const {
        for(auto i=first[bucket(key)];i;i=next[i-1]) {
            auto const& row=table[i-1];
            if constexpr(requires { row.screens; }) {
                if(!(row.screens&screen)) continue;
            }
            if(key==row.en) return row.kr;
        }
        return {};
    }
};
template<auto& table>
inline constexpr PhraseIndex<table> phraseIndex{};
}
