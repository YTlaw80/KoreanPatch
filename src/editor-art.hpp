#pragma once
#include "gdkp.hpp"
#include <cstdint>
#include <span>

namespace ko::editorArt {
using Byte=std::uint8_t;
struct Slot {
    int x,y,w,h;
    bool rotated;
    int top,bottom;
    std::uint32_t alpha;
    constexpr int pixel(int i,int j,int stride) const {
        return rotated ? (y+i)*stride+x+h-1-j : (y+j)*stride+x+i;
    }
};
inline constexpr int counts=131;
inline constexpr Slot layouts[][counts]={
#include "trigger-layout.inc"
};
constexpr int quality(int w,int h) {
    if(w==512 && h==965) return 0;
    if(w==1022 && h==1691) return 1;
    if(w==3380 && h==1911) return 2;
    return -1;
}
constexpr auto sources=[]{
    std::array<gdkp::Frame,counts> a{};
    int n=0;
    for(auto const& f:gdkp::frames) if(f.group==gdkp::Group::Trigger) a[n++]=f;
    for(int i=0;i<17;i++) a[n++]=gdkp::controls[i].frame;
    return a;
}();
static_assert(sources[113].group==gdkp::Group::Trigger && sources[114].key=="edit_eProgressBtn_001.png");

// Verify every slot independently. Never write over unrelated or repacked
// sprites even if a texture pack happens to use the stock dimensions.
inline bool matches(std::span<Byte const> data,int stride,Slot const& s) {
    if(!stride || s.x+(s.rotated?s.h:s.w)>stride ||
        s.y+(s.rotated?s.w:s.h)>int(data.size()/4/stride)) return false;
    std::uint32_t hash=2166136261u;
    for(int j=0;j<s.h;j++) for(int i=0;i<s.w;i++)
        hash=(hash^data[s.pixel(i,j,stride)*4+3])*16777619u;
    return hash==s.alpha;
}

// Fit the visible ink to the stock trimmed rectangle. The new 2.2091
// controls keep the original symbol and replace only their text band.
inline bool paint(std::span<Byte> dst,int stride,Slot const& s,
                  std::span<Byte const> src,gdkp::Frame const& f,int scale) {
    int pitch=gdkp::width*scale/4;
    int x=f.x*scale/4,y=f.y*scale/4,w=f.w*scale/4,h=f.h*scale/4;
    int l=w,t=h,r=-1,b=-1;
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) {
        if(src[4*((y+j)*pitch+x+i)+3]<12) continue;
        l=std::min(l,i); t=std::min(t,j);
        r=std::max(r,i); b=std::max(b,j);
    }
    if(l>r || t>b) return false;
    int sw=r-l+1,sh=b-t+1,dh=s.bottom-s.top;
    float fit=std::min(float(s.w)/sw,float(dh)/sh);
    // Original GD text bands can be unusually narrow. Preserve the
    // aspect of the symbols and center the Korean text.
    if(s.top==0 && s.bottom==s.h) fit=std::min(fit,1.f);
    int dw=std::clamp(int(sw*fit+.5f),1,s.w);
    int height=std::clamp(int(sh*fit+.5f),1,dh);
    int ox=(s.w-dw)/2,oy=s.top+(dh-height)/2;
    for(int j=s.top;j<s.bottom;j++) for(int i=0;i<s.w;i++) {
        auto p=dst.data()+4*s.pixel(i,j,stride);
        if(i<ox || j<oy || i>=ox+dw || j>=oy+height) {
            std::fill_n(p,4,0);
            continue;
        }
        int u=x+l+((i-ox)*2+1)*sw/(dw*2);
        int v=y+t+((j-oy)*2+1)*sh/(height*2);
        std::copy_n(src.data()+4*(v*pitch+u),4,p);
    }
    return true;
}
inline int apply(std::span<Byte> dst,int w,int h,std::span<Byte const> src) {
    int q=quality(w,h);
    if(q<0 || dst.size()!=size_t(w*h*4)) return 0;
    int scale=1<<q;
    if(src.size()!=size_t(gdkp::width*gdkp::sheets[int(gdkp::Group::Trigger)].height*scale*scale/4)) return 0;
    int n=0;
    for(int i=0;i<counts;i++) {
        auto& slot=layouts[q][i];
        if(matches(dst,w,slot) && paint(dst,w,slot,src,sources[i],scale)) ++n;
    }
    return n;
}
}
