#pragma once

#include <matjson.hpp>
#include <filesystem>
#include <fstream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace ko::languageFile {
namespace fs = std::filesystem;
using Bytes = std::optional<std::string>;

inline Bytes read(fs::path const& path) {
    auto status = fs::symlink_status(path);
    if (!fs::exists(status)) return {};
    if (!fs::is_regular_file(status) || fs::file_size(path) > 4 * 1024 * 1024)
        throw std::runtime_error("Unexpected language file");
    std::ifstream file(path, std::ios::binary);
    file.exceptions(std::ios::badbit | std::ios::failbit);
    std::string text(fs::file_size(path), '\0');
    file.read(text.data(), text.size());
    return text;
}

inline matjson::Value object(Bytes const& bytes) {
    if (!bytes) throw std::runtime_error("Missing language file");
    auto parsed = matjson::parse(*bytes);
    if (!parsed || !parsed.unwrap().isObject()) throw std::runtime_error("Invalid language JSON");
    return std::move(parsed.unwrap());
}

inline void replace(fs::path const& path, Bytes const& expected, Bytes const& next) {
    if (read(path) != expected) throw std::runtime_error("Language file changed during sync");
    if (!next) {
        fs::remove(path);
        return;
    }
    auto tmp = path;
    tmp += ".ytlaw80.tmp";
    if (fs::exists(fs::symlink_status(tmp))) throw std::runtime_error("Pending language update");
    try {
        std::ofstream output(tmp, std::ios::binary);
        output.exceptions(std::ios::badbit | std::ios::failbit);
        output.write(next->data(), next->size());
        output.close();
        if (read(path) != expected) throw std::runtime_error("Language file changed during write");
        fs::rename(tmp, path);
    } catch (...) {
        std::error_code ignored;
        fs::remove(tmp, ignored);
        throw;
    }
}
}
