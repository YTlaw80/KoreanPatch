// Standalone integration test. Link with the Geode SDK version of mat-json.
// Pass an Eclipse 1.10.2 resource folder and a new, disposable directory.
#include "../src/eclipse.hpp"
#include <iostream>
#include <set>

using namespace ko::eclipse;
void check(bool value) {
    if (!value) throw std::runtime_error("Eclipse language check failed");
}

int main(int argc, char** argv) {
    if (argc != 3) return 1;
    fs::path resources = argv[1], root = argv[2];
    check(fs::create_directory(root));
    auto save = root / "save", patch = root / "patch";
    fs::create_directory(save);
    fs::create_directory(patch);
    auto file = save / "languages/ko.lang.json";
    auto update = [&](bool on) { return ko::eclipse::sync(resources, save, patch, on); };
    auto english = language(read(resources / "en_US.lang.json"));
    auto original = language(read(resources / "ko.lang.json"));
    check(update(true) && !update(true));
    auto result = language(read(file));
    std::set<std::string> keys;
    for (auto [key, text] : entries) {
        check(keys.insert(key).second && english.contains(key));
        check(result[key].asString().unwrap() == text);
    }
    size_t missing = 0, total = 0;
    for (auto const& item : english) {
        auto key = item.getKey().value();
        check(result.contains(key));
        auto text = result[key].asString().unwrap();
        if (!keys.contains(key)) check(result[key] == original[key]);
        if (key.starts_with("language-")) continue;
        if (!original.contains(key)) ++missing;
        check(fields(text) == fields(item.asString().unwrap()));
        check(text != item.asString().unwrap() && !text.empty());
        ++total;
    }
    check(total == 641 && missing == 97 && keys.size() == 106);
    check(update(false) && !read(file) && !update(false));
    original["third-party.example"] = "Other Mod";
    original["level.layoutmode"] = "사용자 지정";
    auto custom = original.dump(4);
    replace(file, {}, custom);
    check(update(true));
    result = language(read(file));
    check(result["third-party.example"].asString().unwrap() == "Other Mod");
    check(result["level.layoutmode"].asString().unwrap() == "사용자 지정");
    check(update(false) && read(file) == custom);
    check(update(true));
    replace(file, read(file), custom);
    check(!update(false) && read(file) == custom);
    replace(file, custom, "{");
    bool rejected = false;
    try { update(true); } catch (std::runtime_error const&) { rejected = true; }
    check(rejected && read(file) == "{");
    auto changed = "shortcuts.show-level-password.msg";
    english[changed] = "New {} {}";
    supplement(original, english);
    check(!original.contains(changed));
    std::cout << total << " Eclipse strings, " << missing << " missing, "
              << keys.size() << " supplied, restore and preservation OK\n";
}
