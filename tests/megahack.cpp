// Link with the SDK version of mat-json. Pass a new, disposable directory.
#include "../src/megahack.hpp"
#include <iostream>
namespace fs=std::filesystem;
using namespace ko::languageFile;
void check(bool condition) {
    if(!condition) throw std::runtime_error("Mega Hack language test failed");
}
int main(int argc,char** argv) {
    if(argc!=2) return 1;
    fs::path root=argv[1],save=root/"v9",patch=root/"patch";
    check(fs::create_directory(root) && fs::create_directory(save) && fs::create_directory(patch));
    auto file=save/"hackpro.json",state=patch/"megahack-ko-state.json";
    auto update=[&](bool on){return ko::mega::sync(root,patch,on);};
    auto set=[&](std::string const& s){replace(file,read(file),s);};
    auto config=[](std::string const& lang){
        return std::string("{\r\n \"V_STRING\": {\"CONFIG/LANGUAGE\" : \"")+lang+
            "\",\"NAME\":\"en-GB\"},\"PROFILES\":{\"main\":[\"test\"]},\"n\":1.2000}\r\n";
    };
    check(!update(true) && !read(state) && !read(file));
    for(auto const& lang:{"en-GB","en-US"}) {
        set(config(lang));
        check(update(true) && !update(true) && read(file)==config("ko-KR"));
        check(update(false) && !update(false) && read(file)==config(lang) && !read(state));
        check(update(true));
        auto edited=config("ko-KR");
        edited.replace(edited.find("main"),4,"custom");
        set(edited);
        check(update(false) && read(file)==edited.replace(edited.find("ko-KR"),5,lang));
    }
    set(config("en-GB"));
    check(update(true));
    set(config("ja-JP"));
    check(!update(true) && !update(false) && read(file)==config("ja-JP") && !read(state));
    for(auto lang:{"ja-JP","ko-KR"}) {
        set(config(lang));
        check(!update(true) && !update(false) && !read(state) && read(file)==config(lang));
    }
    for(auto bad:{"{","{}","{\"V_STRING\":{\"CONFIG/LANGUAGE\":true}}",
                  "{\"V_STRING\":{\"CONFIG/LANGUAGE\":\"en-GB\"},\"CONFIG/LANGUAGE\":\"en-US\"}"}) {
        set(bad);
        bool rejected=false;
        try { update(true); } catch(std::exception const&) { rejected=true; }
        check(rejected && !read(state) && read(file)==bad);
    }
    set(config("en-GB"));
    replace(file.string()+".ytlaw80.tmp",{},"pending");
    bool rejected=false;
    try { update(true); } catch(std::exception const&) { rejected=true; }
    check(rejected && read(file)==config("en-GB") && !read(state));
    std::cout<<"Mega Hack language apply, restore, profile preservation and conflict checks passed\n";
}
