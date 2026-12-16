#pragma once
#include "editor-art.hpp"

// GDDP Integration 1.1.21. Its two menu variants have the same caption
// but different demon art. Only the lower caption band is replaced.
namespace ko::gddpArt {
using editorArt::Slot;
using editorArt::Byte;
inline constexpr Slot icons[][2]={
    {{123,162,99,99,false,0,99,2477680258u},{0,205,99,99,false,0,99,2358532617u}},
    {{238,321,199,199,false,0,199,1677346067u},{0,404,199,199,false,0,199,2546925222u}},
    {{462,638,396,396,false,0,396,1261065512u},{0,798,398,396,false,0,396,3507675441u}}
};
constexpr int quality(int w,int h) {
    if(w==222 && h==304) return 0;
    if(w==437 && h==603) return 1;
    if(w==969 && h==1194) return 2;
    return -1;
}
inline int apply(std::span<Byte> dst,int w,int h,std::span<Byte const> src,bool premultiplied) {
    int q=quality(w,h);
    if(q<0 || dst.size()!=size_t(w*h*4)) return 0;
    int scale=1<<q, stride=gdkp::width*scale/4;
    auto f=gdkp::progression;
    if(src.size()!=size_t(stride*gdkp::sheets[int(f.group)].height*scale)) return 0;
    int n=0;
    for(auto const& s:icons[q]) {
        if(!editorArt::matches(dst,w,s)) continue;
        // Match the width at each quality. Preserve the original border,
        // highlights, icon and hitbox, including the alternative icon.
        // The last 5% is the drop shadow, outside the visible face.
        int left=q==2 ? s.w-381 : 4*scale;
        int right=left+(q==1 ? 173 : 86*scale);
        int top=71*scale;
        for(int y=0;y<14*scale;y++) for(int x=left;x<right;x++) {
            int u=(f.x+f.w/2)*scale/4+x-(left+right)/2;
            int v=(f.y+7)*scale/4+y;
            auto label=src.data()+4*(v*stride+u);
            auto pixel=dst.data()+4*s.pixel(x,top+y,w);
            auto background=dst.data()+4*s.pixel(x,top-1,w);
            for(int c=0;c<3;c++) {
                int ink=label[c]*(premultiplied?255:label[3]);
                pixel[c]=Byte(std::min(255,(ink+background[c]*(255-label[3])+127)/255));
            }
        }
        ++n;
    }
    return n;
}
}
