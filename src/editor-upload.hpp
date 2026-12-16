#pragma once
#include "gddp-art.hpp"

// The level editor batches trigger sprites with GameSheet02. Replacing
// individual textures there breaks batching. Localize a private RGBA copy
// once during upload, including the object palette and placed triggers.
class $modify(KoreanEditorSheet,CCTexture2D) {
    bool initWithData(void const* pixels,CCTexture2DPixelFormat format,unsigned w,unsigned h,CCSize const& size) {
        int q=ko::editorArt::quality(w,h);
        bool gddp=q<0;
        if(gddp) q=ko::gddpArt::quality(w,h);
        auto group=gddp ? ko::gdkp::Group::Menu : ko::gdkp::Group::Trigger;
        if(q<0 || !pixels || format!=kCCTexture2DPixelFormat_RGBA8888 || !useGdkp(group))
            return CCTexture2D::initWithData(pixels,format,w,h,size);
        auto original=std::span(static_cast<std::uint8_t const*>(pixels),w*h*4);
        auto slots=gddp ? ko::gddpArt::icons[q] : ko::editorArt::layouts[q];
        if(!ko::editorArt::matches(original,w,slots[0]) &&
           !ko::editorArt::matches(original,w,slots[gddp?1:50]) &&
           (gddp || !ko::editorArt::matches(original,w,slots[114])))
            return CCTexture2D::initWithData(pixels,format,w,h,size);

        auto sheet=ko::gdkp::sheets[int(group)];
        auto resource=Mod::get()->getResourcesDir()/("gdkp-"+std::string(sheet.name)+std::to_string(1<<q)+".png");
        auto bytes=geode::utils::file::readBinary(resource);
        if(!bytes || bytes.unwrap().size()>8*1024*1024)
            return CCTexture2D::initWithData(pixels,format,w,h,size);
        CCImage image;
        auto& png=bytes.unwrap();
        if(!image.initWithImageData(png.data(),int(png.size()),CCImage::kFmtPng) ||
           !image.hasAlpha() || !image.getData() || image.getBitsPerComponent()!=8 ||
           image.getWidth()!=ko::gdkp::width*(1<<q)/4 || image.getHeight()!=sheet.height*(1<<q)/4)
            return CCTexture2D::initWithData(pixels,format,w,h,size);
        std::vector<std::uint8_t> copy(original.begin(),original.end());
        auto src=std::span(image.getData(),image.getDataLen()*4);
        int changed=gddp ? ko::gddpArt::apply(copy,w,h,src,image.isPremultipliedAlpha()) : ko::editorArt::apply(copy,w,h,src);
        log::info("Localized {} {} texture regions at {}x",changed,gddp?"GDDP":"editor",1<<q);
        return CCTexture2D::initWithData(copy.data(),format,w,h,size);
    }
};
