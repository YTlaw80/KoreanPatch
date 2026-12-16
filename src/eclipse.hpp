#pragma once

#include "eclipse-translations.hpp"
#include "language-file.hpp"

namespace ko::eclipse {
namespace fs = std::filesystem;
using languageFile::Bytes;
using languageFile::read;
using languageFile::object;
using languageFile::replace;

inline matjson::Value language(Bytes const& bytes) {
    auto dict = object(bytes);
    if (!dict.contains("language-name") || !dict.contains("language-native"))
        throw std::runtime_error("Missing Eclipse language metadata");
    for (auto const& item : dict)
        if (!item.isString()) throw std::runtime_error("Invalid Eclipse language entry");
    return dict;
}

// Reject changed formatting arguments in later releases of Eclipse.
inline std::string fields(std::string_view text) {
    std::string result;
    for (auto start = text.find('{'); start != text.npos; start = text.find('{')) {
        auto end = text.find('}', start);
        if (end == text.npos) return "invalid";
        result += text.substr(start, end - start + 1);
        text.remove_prefix(end + 1);
    }
    return result;
}

inline bool supplement(matjson::Value& korean, matjson::Value const& english) {
    bool changed = false;
    for (auto [key, translation] : entries) {
        if (!english.contains(key)) continue;
        auto source = english[key].asString().unwrapOrDefault();
        if (fields(source) != fields(translation)) continue;
        auto previous = korean.contains(key) ? korean[key].asString().unwrapOrDefault() : "";
        if (!previous.empty() && previous != source &&
            !(std::string_view(key) == "bypass.fastchests.desc" &&
              previous == "チェストの開くアニメーションをほぼ瞬時にします。")) continue;
        korean[key] = translation;
        changed = true;
    }
    return changed;
}

// Eclipse checks its save directory before its bundled languages. Keep the
// original bytes in our own save directory so the switch can undo our write.
// Never restore over a newer download or a hand-edited file.
inline bool sync(fs::path const& resources, fs::path const& save, fs::path const& patch, bool enable) {
    auto dir = save / "languages";
    auto file = dir / "ko.lang.json";
    auto record = patch / "eclipse-ko-state.json";
    auto state = read(record);
    if (!enable && !state) return false;
    if (!fs::exists(fs::symlink_status(dir)) && enable) fs::create_directory(dir);
    if (!fs::is_directory(fs::symlink_status(dir))) return false;
    auto current = read(file);
    Bytes original = current;
    bool managed = false;
    if (state && current) {
        auto saved = object(state);
        if (saved["written"].isString() && saved["written"].asString().unwrap() == *current &&
            saved.contains("original")) {
            if (saved["original"].isNull()) original.reset();
            else if (saved["original"].isString()) original = saved["original"].asString().unwrap();
            else throw std::runtime_error("Invalid language backup");
            managed = true;
        }
    }
    if (enable) {
        auto english = language(read(resources / "en_US.lang.json"));
        auto korean = language(original ? original : read(resources / "ko.lang.json"));
        if (supplement(korean, english)) {
            auto result = korean.dump(2) + "\n";
            if (current == result) return false;
            auto saved = matjson::makeObject({{"written", result}, {"original", nullptr}});
            if (original) saved["original"] = *original;
            replace(record, state, saved.dump());
            replace(file, current, result);
            return true;
        }
    }
    if (!managed) return false;
    replace(file, current, original);
    replace(record, state, {});
    return true;
}
}
