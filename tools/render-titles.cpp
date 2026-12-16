// Optional offline typesetting tool. Run from the project root with a local
// Galmuri11-Bold.ttf. No font or original game art is part of the output.
#include <ft2build.h>
#include FT_FREETYPE_H
#include <png.h>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "../src/titles.hpp"

using namespace ko::titles;
struct Pixel { unsigned char r,g,b,a; };
struct Grid {
    int width=0;
    std::vector<int> bits;
    bool at(int x,int y) const { return x>=0 && x<width && y>=0 && y<11 && (bits[x] & (1<<y)); }
};

Grid typeset(FT_Face face,std::u32string_view text) {
    Grid grid;
    int x=0;
    for(char32_t c:text) {
        if(c==' ') {x+=5;continue;}
        if(!FT_Get_Char_Index(face,c) || FT_Load_Char(face,c,FT_LOAD_RENDER|FT_LOAD_TARGET_MONO|FT_LOAD_NO_HINTING))
            throw std::runtime_error("Missing glyph");
        auto g=face->glyph;
        auto& b=g->bitmap;
        int left=x+g->bitmap_left,top=11-g->bitmap_top;
        if(left<0 || top<0 || top+b.rows>11 || b.pixel_mode!=FT_PIXEL_MODE_MONO)
            throw std::runtime_error("Expected the Galmuri11 Bold pixel grid");
        grid.width=left+int(b.width);
        grid.bits.resize(grid.width);
        for(unsigned row=0;row<b.rows;++row) for(unsigned col=0;col<b.width;++col)
            if(b.buffer[row*b.pitch+col/8] & (128>>(col%8))) grid.bits[left+col]|=1<<(top+row);
        x+=int(g->advance.x/64);
    }
    return grid;
}

// Distances use the font's 12-pixel em. The inside bevel follows each
// horizontal stroke, while the color break runs across the entire line.
Pixel sample(Grid const& g,Title const& t,double x,double y) {
    int i=int(std::floor(x)),j=int(std::floor(y));
    if(g.at(i,j)) {
        const unsigned face=y<5.5 ? t.light : t.dark;
        bool highlight=!g.at(i,j-1) && y-j<.6;
        bool shadow=!g.at(i,j+1) && y-j>=.4;
        auto channel=[&](unsigned shift) {
            unsigned value=(face>>shift)&255;
            if(highlight) value=(value+255)/2;
            else if(shadow) value=(value*4+2)/5;
            return static_cast<unsigned char>(value);
        };
        return {channel(16),channel(8),channel(0),255};
    }
    // Rounded outside corners, with a short shadow below the white rim.
    double distance=4, shadow=4;
    for(int u=i-2;u<=i+2;++u) {
        double dx=std::max(0.,std::abs(x-u-.5)-.5);
        if(dx>1.125) continue;
        for(int v=j-3;v<=j+2;++v) if(g.at(u,v)) {
            auto d=[&](double offset) {
                double dy=std::max(0.,std::abs(y-v-.5-offset)-.5);
                return dx*dx+dy*dy;
            };
            distance=std::min(distance,d(0));
            shadow=std::min(shadow,d(1.));
        }
    }
    if(distance<=.75*.75) return {0,0,0,255};
    if(distance<=1.125*1.125) return {255,255,255,255};
    return {0,0,0,static_cast<unsigned char>(shadow<1.125*1.125?76:0)};
}

void paint(std::vector<Pixel>& image,int scale,Title const& t,Grid const& g) {
    int div=4/scale,w=t.w/div,h=t.h/div;
    double unit=std::min(w/(g.width+2.4),h/14.4);
    const int aa=scale==4 ? 4 : 8;
    for(int row=0;row<h;++row) for(int col=0;col<w;++col) {
        int r=0,b=0,green=0,a=0;
        for(int yy=0;yy<aa;++yy) for(int xx=0;xx<aa;++xx) {
            auto c=sample(g,t,(col+(xx+.5)/aa-w*.5)/unit+g.width*.5,
                            (row+(yy+.5)/aa-h*.5)/unit+6.);
            r+=c.r*c.a;green+=c.g*c.a;b+=c.b*c.a;a+=c.a;
        }
        if(!a) continue;
        auto channel=[a](int v) {return static_cast<unsigned char>((v+a/2)/a);};
        image[(row+t.y/div)*(width/div)+col+t.x/div]={channel(r),channel(green),channel(b),
            static_cast<unsigned char>((a+aa*aa/2)/(aa*aa))};
    }
}

int main(int argc,char** argv) {
    if(argc!=2) {std::cerr<<"Usage: render-titles Galmuri11-Bold.ttf\n";return 1;}
    FT_Library lib{};
    FT_Face face{};
    if(FT_Init_FreeType(&lib) || FT_New_Face(lib,argv[1],0,&face) ||
       !face->family_name || std::string(face->family_name)!="Galmuri11" ||
       !(face->style_flags & FT_STYLE_FLAG_BOLD) || FT_Set_Pixel_Sizes(face,0,12))
        throw std::runtime_error("Expected Galmuri11 Bold");
    std::filesystem::create_directories("resources/ytlaw80.korean_patch");
    for(int scale:{1,2,4}) {
        png_image image{};
        image.version=PNG_IMAGE_VERSION;
        image.width=width*scale/4; image.height=height*scale/4;
        image.format=PNG_FORMAT_RGBA;
        std::vector<Pixel> pixels(image.width*image.height);
        for(auto const& title:sheet) paint(pixels,scale,title,typeset(face,title.text));
        auto file="resources/ytlaw80.korean_patch/titles"+std::to_string(scale)+".png";
        if(!png_image_write_to_file(&image,file.c_str(),0,pixels.data(),0,nullptr)) throw std::runtime_error(image.message);
    }
    FT_Done_Face(face);FT_Done_FreeType(lib);
}
