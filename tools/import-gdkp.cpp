// Offline import for bpforest's GDKP v2.207.0. No game files needed.
#include "../src/gdkp.hpp"
#include <png.h>
#include <cstdint>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <set>
#include <string>

namespace fs=std::filesystem;
using namespace ko::gdkp;
struct Source {
    std::string_view file;
    int x,y,w,h,rotated,left,top,sw,sh;
};
constexpr Source sources[]={
#define GDKP_FRAME(key,group,x,y,w,h,...) {__VA_ARGS__},
#include "../src/gdkp-frames.inc"
#undef GDKP_FRAME
};
struct Pixel { std::uint8_t r,g,b,a; };
struct Image {
    int w,h;
    std::vector<Pixel> data;
    Image(int x,int y):w(x),h(y),data(w*h){}
    explicit Image(fs::path const& path) {
        png_image im{};
        im.version=PNG_IMAGE_VERSION;
        if(!png_image_begin_read_from_file(&im,path.string().c_str()))
            throw std::runtime_error("Cannot open "+path.string());
        if(im.width>8192 || im.height>8192) {
            png_image_free(&im);
            throw std::runtime_error("Oversized source sheet");
        }
        im.format=PNG_FORMAT_RGBA;
        w=im.width; h=im.height; data.resize(w*h);
        if(!png_image_finish_read(&im,nullptr,data.data(),0,nullptr))
            throw std::runtime_error("Bad PNG "+path.string());
    }
    void save(fs::path const& path) {
        png_image im{};
        im.version=PNG_IMAGE_VERSION; im.width=w; im.height=h; im.format=PNG_FORMAT_RGBA;
        if(!png_image_write_to_file(&im,path.string().c_str(),0,data.data(),0,nullptr))
            throw std::runtime_error("Cannot write "+path.string());
    }
};

// Box filter using premultiplied channels. Restore transparent margins and
// rotation before scaling, never sampling pixels from neighboring sprites.
void copyFrame(Image const& src,Source s,Image& dst,Frame f,int div) {
    if(s.x+(s.rotated?s.h:s.w)>src.w || s.y+(s.rotated?s.w:s.h)>src.h)
        throw std::runtime_error("Wrong GDKP version for "+std::string(f.key));
    int w=f.w/div,h=f.h/div;
    double scale=std::max({double(div),double(s.sw)/w,double(s.sh)/h});
    bool visible=false;
    for(int y=0;y<h;y++) for(int x=0;x<w;x++) {
        double x0=(x-w*.5)*scale+s.sw*.5-s.left, y0=(y-h*.5)*scale+s.sh*.5-s.top;
        double x1=x0+scale,y1=y0+scale;
        double a=0,r=0,g=0,b=0;
        for(int j=std::max(0,int(y0));j<s.h && j<y1;j++)
        for(int i=std::max(0,int(x0));i<s.w && i<x1;i++) {
            int u=s.x+(s.rotated?s.h-1-j:i),v=s.y+(s.rotated?i:j);
            auto p=src.data[v*src.w+u];
            double weight=(std::min(x1,i+1.)-std::max(x0,double(i)))*
                          (std::min(y1,j+1.)-std::max(y0,double(j)))*p.a;
            a+=weight; r+=weight*p.r; g+=weight*p.g; b+=weight*p.b;
        }
        if(a>0) {
            auto byte=[](double v){return std::uint8_t(std::clamp(std::lround(v),0L,255L));};
            dst.data[(f.y/div+y)*dst.w+f.x/div+x]={byte(r/a),byte(g/a),byte(b/a),byte(a/(scale*scale))};
            visible=true;
        }
    }
    if(!visible) throw std::runtime_error("Empty frame "+std::string(f.key));
}

// Typeset Korean Patch's shorter menu captions with the supplied Jua
// bitmap metrics at build time. Only the finished buttons go into the mod.
void menuVariants(fs::path const& input,std::vector<Image>& images) {
    struct Glyph {char32_t code; int x,y,w,h,dx,dy,advance;};
    static constexpr Glyph glyphs[]={
        {U'G',6090,3483,72,128,-2,-5,62},
        {U'D',6528,3483,72,128,-2,-5,62},
        {U'P',7028,3483,69,128,-2,-5,60},
        {U' ',8168,258,19,128,-6,-5,26},
        {U'건',5130,1806,94,128,-3,-5,82},
        {U'검',4085,1806,94,128,-4,-5,82},
        {U'격',6510,2709,92,128,-4,-5,82},
        {U'과',1692,0,104,128,-4,-5,88},
        {U'관',300,516,99,128,-3,-5,85},
        {U'기',1995,1806,94,128,-4,-5,85},
        {U'길',3255,2709,92,128,-4,-5,81},
        {U'김',3069,2709,92,128,-3,-5,83},
        {U'니',4606,3483,86,128,0,-5,81},
        {U'닥',1386,645,98,128,-1,-5,85},
        {U'대',4416,2967,91,128,-3,-5,80},
        {U'더',987,3483,88,128,-3,-5,76},
        {U'데',2576,2967,91,128,-1,-5,84},
        {U'도',3822,903,97,128,-4,-5,83},
        {U'들',5568,1290,95,128,-4,-5,81},
        {U'레',7636,3096,91,128,-2,-5,83},
        {U'록',2444,2322,93,128,-4,-5,79},
        {U'률',2548,1032,97,128,-4,-5,84},
        {U'리',2002,3354,90,128,-3,-5,79},
        {U'릿',1023,2709,92,128,-3,-5,82},
        {U'만',6476,387,100,128,-2,-5,87},
        {U'맵',5115,2838,92,128,-3,-5,80},
        {U'목',6580,2322,93,128,-4,-5,79},
        {U'무',188,2451,93,128,-4,-5,80},
        {U'미',7612,3354,89,128,-2,-5,78},
        {U'바',1000,516,99,128,0,-5,85},
        {U'박',495,645,98,128,-1,-5,85},
        {U'벤',6138,2709,92,128,0,-5,85},
        {U'보',2352,774,97,128,-4,-5,83},
        {U'삭',2100,516,99,128,-4,-5,85},
        {U'색',5640,2451,93,128,-4,-5,82},
        {U'선',6298,2451,93,128,-5,-5,79},
        {U'설',4508,2967,91,128,-5,-5,78},
        {U'셰',5184,1419,95,128,-3,-5,85},
        {U'순',5684,903,97,128,-4,-5,84},
        {U'숨',4214,903,97,128,-4,-5,84},
        {U'스',1034,2580,93,128,-4,-5,80},
        {U'시',630,3483,89,128,-5,-5,77},
        {U'악',204,387,101,128,-3,-5,86},
        {U'애',7835,2580,92,128,-2,-5,84},
        {U'위',4618,1935,93,128,-2,-5,85},
        {U'음',3800,1677,94,128,-4,-5,81},
        {U'의',4900,1935,93,128,-3,-5,85},
        {U'이',1788,3483,88,128,-1,-5,81},
        {U'일',3036,2967,91,128,-1,-5,85},
        {U'임',558,2838,92,128,-2,-5,83},
        {U'입',4459,3354,90,128,-1,-5,85},
        {U'자',7120,0,103,128,-5,-5,86},
        {U'전',5934,1935,93,128,-4,-5,81},
        {U'정',4743,2709,92,128,-4,-5,81},
        {U'제',6700,1161,96,128,-4,-5,85},
        {U'지',94,2064,93,128,-4,-5,81},
        {U'진',4275,1548,94,128,-4,-5,81},
        {U'집',1674,2709,92,128,-4,-5,81},
        {U'천',7284,1419,94,128,-2,-5,85},
        {U'추',3572,2064,93,128,-4,-5,80},
        {U'퀘',7680,1290,95,128,-3,-5,85},
        {U'클',7872,1290,95,128,-4,-5,81},
        {U'키',4464,2838,92,128,-4,-5,83},
        {U'택',4968,3096,91,128,-2,-5,81},
        {U'터',1274,3354,90,128,-1,-5,83},
        {U'트',3515,1677,94,128,-4,-5,81},
        {U'틀',3790,1161,96,128,-4,-5,82},
        {U'판',4904,258,101,128,-2,-5,88},
        {U'팩',658,2322,93,128,-3,-5,85},
        {U'편',7030,1677,94,128,-2,-5,85},
        {U'표',7980,1677,94,128,-4,-5,81},
        {U'프',6862,2322,93,128,-4,-5,80},
        {U'피',7426,2322,93,128,-4,-5,82},
        {U'필',3534,2838,92,128,-4,-5,80},
        {U'함',4936,0,103,128,-3,-5,89},
        {U'해',3069,2838,92,128,-3,-5,84},
        {U'행',3040,1806,94,128,-3,-5,85},
        {U'효',7183,645,97,128,-4,-5,83},
        {U'힘',1786,2580,93,128,-3,-5,85},
    };
    Image font(input/"bigFont-uhd.png");
    if(font.w!=8192 || font.h!=8192) throw std::runtime_error("Expected GDKP 2.207 bigFont");
    // One source, baseline and outline for all fifteen buttons and the
    // optional GDDP button. The icon and hit target stay with their owner.
    auto typeset=[&](std::u32string_view caption,bool mask) {
        Image line(512,128);
        int cursor=8;
        for(char32_t c:caption) {
            auto glyph=std::find_if(std::begin(glyphs),std::end(glyphs),[&](Glyph g){return g.code==c;});
            if(glyph==std::end(glyphs)) throw std::runtime_error("Unknown character");
            auto g=*glyph;
            for(int y=0;y<g.h;y++) for(int x=0;x<g.w;x++) {
                auto px=font.data[(g.y+y)*font.w+g.x+x];
                auto& dst=line.data.at(y*line.w+cursor+g.dx+x);
                if(px.a>dst.a) dst=px;
            }
            cursor+=g.advance;
        }
        Image label(256,64);
        copyFrame(line,{"",0,0,512,128,0,0,0,512,128},label,{"label",Group::Menu,0,0,512,128},2);
        Image result(256,64);
        for(int y=0;y<64;y++) for(int x=0;x<256;x++) {
            auto p=label.data[y*256+x];
            auto& out=result.data[y*256+x];
            if(mask) {
                out={255,255,255,std::uint8_t(p.a*p.r/255)};
                continue;
            }
            int outline=p.a;
            for(int j=-2;j<=2;j++) for(int i=-2;i<=2;i++)
                if(i*i+j*j<=4 && x+i>=0 && x+i<256 && y+j>=0 && y+j<64)
                    outline=std::max(outline,int(label.data[(y+j)*256+x+i].a));
            auto face=std::uint8_t(p.r*p.a/std::max(1,outline));
            out={face,face,face,std::uint8_t(outline)};
        }
        return std::pair{std::move(result),(cursor+8)/4};
    };
    auto drawButton=[&](Frame from,Frame to,std::u32string_view caption) {
        Image button(420,420);
        auto const& original=images[3*int(from.group)];
        for(int y=0;y<420;y++) for(int x=0;x<420;x++) {
            int row=(x>=60 && x<360 && y>=296 && y<=359) ? 361 : y;
            button.data[y*420+x]=original.data[(from.y+row)*original.w+from.x+x];
        }
        auto [label,center]=typeset(caption,false);
        for(int y=0;y<label.h;y++) for(int x=0;x<label.w;x++) {
            auto p=label.data[y*label.w+x];
            if(!p.a) continue;
            auto& dst=button.data[(301+y)*420+210-center+x];
            auto mix=[&](int a,int b){return std::uint8_t((a*p.a+b*(255-p.a)+127)/255);};
            dst={mix(p.r,dst.r),mix(p.g,dst.g),mix(p.b,dst.b),255};
        }
        for(int j=0;j<3;j++)
            copyFrame(button,{"",0,420-to.h,420,to.h,0,0,0,420,to.h},
                      images[3*int(Group::Menu)+j],to,1<<j);
    };
    for(auto& v:buttons) drawButton(*find(v.frame.key),v.frame,v.caption);
    static constexpr std::pair<std::string_view,std::u32string_view> rest[]={
        {"GJ_challengeBtn_001.png",U"퀘스트"},
        {"GJ_createBtn_001.png",U"만들기"},
        {"GJ_gauntletsBtn_001.png",U"건틀릿"},
        {"GJ_listsBtn_001.png",U"목록"},
        {"GJ_mapBtn_001.png",U"지도"},
        {"GJ_searchBtn_001.png",U"검색"},
        {"GJ_versusBtn_001.png",U"대전"},
    };
    for(auto [key,caption]:rest) drawButton(*find(key),*find(key),caption);
    // A transparent caption, so GDDP keeps its own gradient and shadow.
    auto [title,center]=typeset(U"GDDP",false);
    for(int j=0;j<3;j++)
        copyFrame(title,{"",0,0,256,64,0,210-center,9,420,128},
                  images[3*int(Group::Menu)+j],progression,1<<j);
    for(auto const& v:controls) {
        auto [label,center]=typeset(v.caption,true);
        int left=128-center;
        for(int j=0;j<3;j++)
            copyFrame(label,{"",0,0,256,64,0,left,0,256,64},
                      images[3*int(Group::Trigger)+j],v.frame,1<<j);
    }
}

// Use GDKP goldFont-uhd.fnt metrics for the Shards of Power heading.
void goldTitles(fs::path const& input,std::vector<Image>& images) {
    struct Glyph {char32_t code; int x,y,w,h,dx,dy,advance;};
    constexpr Glyph glyphs[]={
        {U' ',0,0,0,0,0,0,18},
        {U'힘',2372,227,66,73,-3,1,60},
        {U'의',604,2795,65,69,-2,5,60},
        {U'조',542,3281,67,64,-3,6,59},
        {U'각',816,2234,73,69,-4,4,62}
    };
    Image font(input/"goldFont-uhd.png");
    if(font.w!=3408 || font.h!=3408) throw std::runtime_error("Expected GDKP 2.207 goldFont");
    auto glyph=[&](char32_t c)->Glyph {
        for(auto g:glyphs) if(g.code==c) return g;
        throw std::runtime_error("Unknown gold title glyph");
    };
    auto const& title=shardsTitle;
    auto f=title.frame;
    Image line(f.w,f.h);
    int width=0;
    for(char32_t c:title.caption) width+=glyph(c).advance;
    int pen=(f.w-width)/2;
    for(char32_t c:title.caption) {
        auto g=glyph(c);
        int left=pen+g.dx,top=(f.h-82)/2+g.dy;
        if(left<0 || top<0 || left+g.w>f.w || top+g.h>f.h)
            throw std::runtime_error("Title outside atlas slot");
        for(int y=0;y<g.h;++y) for(int x=0;x<g.w;++x) {
            auto pixel=font.data[(g.y+y)*font.w+g.x+x];
            auto& dst=line.data[(top+y)*line.w+left+x];
            if(pixel.a>dst.a) dst=pixel;
        }
        pen+=g.advance;
    }
    for(int j=0;j<3;++j)
        copyFrame(line,{"",0,0,f.w,f.h,0,0,0,f.w,f.h},images[int(f.group)*3+j],f,1<<j);
}

int main(int argc,char** argv) try {
    if(argc!=3) throw std::runtime_error("Usage: import-gdkp <GDKP v2.207.0 folder> <new output folder>");
    fs::path input=argv[1],output=argv[2];
    if(fs::exists(output)) throw std::runtime_error("Choose a new output folder");
    std::set<std::string_view> files;
    for(auto& s:sources) files.insert(s.file);
    std::vector<Image> images;
    for(auto sheet:sheets) for(int div:{1,2,4}) images.emplace_back(width/div,sheet.height/div);
    for(auto file:files) {
        Image src(input/file);
        for(size_t i=0;i<std::size(frames);i++) if(sources[i].file==file) {
            auto f=frames[i];
            for(int j=0;j<3;j++) copyFrame(src,sources[i],images[int(f.group)*3+j],f,1<<j);
        }
    }
    menuVariants(input,images);
    goldTitles(input,images);
    fs::create_directories(output);
    for(size_t i=0;i<images.size();i++) {
        auto name="gdkp-"+std::string(sheets[i/3].name)+std::to_string(4>>(i%3))+".png";
        images[i].save(output/name);
    }
    std::cout<<std::size(frames)<<" frames from "<<files.size()<<" GDKP sheets\n";
} catch(std::exception const& e) {
    std::cerr<<e.what()<<'\n';
    return 1;
}
