// Shared Dynomite screen transfer contract. Only opaque, unkeyed RGB565
// surfaces use this path. Packed Vulkan sampling does the RGB expansion on
// the GPU. On older drivers without linear filtering, expand in-place into
// the mapped staging buffer without a per-frame temporary allocation.
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#ifndef DYNOMITE_PIXEL_TEST
ZvkTexture *dynomite_screen_texture(uint32_t width, uint32_t height, bool from565);
void dynomite_upload_565(ZvkTexture *texture, const uint8_t *data, size_t pitch);
#endif

// Exact XRGB8888 -> RGB565 conversion for CPU locks that genuinely need
// the GPU image. Constant masks allow Clang to vectorize this inner loop.
static inline void dynomite_store565(uint8_t *restrict dst, size_t pitch,
                                     const uint32_t *restrict src, size_t src_width,
                                     uint32_t width, uint32_t height) {
    for (uint32_t y=0;y<height;++y) {
        const uint32_t *from=src+(size_t)y*src_width;
        uint8_t *to=dst+(size_t)y*pitch;
        for (uint32_t x=0;x<width;++x) {
            uint32_t c=from[x];
            uint32_t r=(((c>>16)&255u)*31u+127u)/255u;
            uint32_t g=(((c>>8)&255u)*63u+127u)/255u;
            uint32_t b=((c&255u)*31u+127u)/255u;
            uint16_t out=(uint16_t)((r<<11)|(g<<5)|b);
            memcpy(to+2u*x,&out,2);
        }
    }
}

static inline void dynomite_stage565(void *restrict dst,
                                     const uint8_t *restrict src,
                                     uint32_t width,uint32_t height,
                                     size_t pitch,bool packed,bool bgra) {
    size_t rowbytes=(size_t)width*2;
    if (packed) {
        if (pitch==rowbytes) {
            memcpy(dst,src,rowbytes*height);
        } else {
            for (uint32_t y=0;y<height;++y)
                memcpy((uint8_t *)dst+(size_t)y*rowbytes,src+y*pitch,rowbytes);
        }
        return;
    }
    for (uint32_t y=0;y<height;++y) {
        const uint8_t *in=src+y*pitch;
        uint32_t *out=(uint32_t *)dst+(size_t)y*width;
        for (uint32_t x=0;x<width;++x) {
            uint16_t value;
            memcpy(&value,in+2u*x,sizeof(value)); // tolerate non-aligned rows
            uint32_t r=((uint32_t)value>>11)*255u/31u;
            uint32_t g=((value>>5)&63u)*255u/63u;
            uint32_t b=(value&31u)*255u/31u;
            out[x]=0xff000000u | (g<<8) | (bgra ? (r<<16)|b : (b<<16)|r);
        }
    }
}
