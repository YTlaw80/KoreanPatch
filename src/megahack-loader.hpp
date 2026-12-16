#pragma once
#include "megahack-dictionary.hpp"
#include "../third_party/fishhook/fishhook.h"
#include <mach-o/dyld.h>

namespace ko::mega::dictionary {
// Only Mega Hack's import. The game, Geode and other mods keep their own bindings.
inline bool connect() {
    for(uint32_t i=0,n=_dyld_image_count();i<n;++i) {
        auto path=_dyld_get_image_name(i);
        if(!path || fs::path(path).filename()!="absolllute.megahack.dylib") continue;
        auto image=_dyld_get_image_header(i);
        if(!image) return false;
        void* previous=nullptr;
        rebinding entry{"inflate",reinterpret_cast<void*>(&readDictionary),&previous};
        return rebind_symbols_image(const_cast<mach_header*>(image),_dyld_get_image_vmaddr_slide(i),&entry,1)==0
            && previous!=nullptr;
    }
    return false;
}
}
