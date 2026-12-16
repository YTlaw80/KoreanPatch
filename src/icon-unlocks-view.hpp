#pragma once
#include <filesystem>

// The shipped file is loaded once. A local file can override individual
// entries. Check its timestamp only when the item popup opens.
namespace iconUnlocks {
void refresh() {
    using namespace ko::icons;
    static const auto bundled=[] {
        Table base;
        auto data=geode::utils::file::readString(Mod::get()->getResourcesDir()/fileName);
        if(!data || !base.append(data.unwrap())) log::warn("Cannot load {}",fileName);
        return base;
    }();
    static auto path=Mod::get()->getConfigDir()/fileName;
    static bool loaded=false;
    static std::filesystem::file_time_type previous;
    std::error_code ec;
    auto modified=std::filesystem::last_write_time(std::filesystem::path(path.native()),ec);
    if(loaded && previous==modified) return;
    active=bundled;
    if(!ec) {
        auto data=geode::utils::file::readString(path);
        if(data && data.unwrap().size()<=256*1024) active.append(data.unwrap());
    }
    previous=modified;
    loaded=true;
}
}
