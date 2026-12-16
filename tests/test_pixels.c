#define DYNOMITE_PIXEL_TEST
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include "../recomp/runtime/dynomite_pixels.inc"

// All possible inputs, with three padding bytes and odd-aligned row starts.
// Match DirectDraw's old opaque producer bit-for-bit for both staging orders.
int main(void) {
    enum { W=256,H=256,P=W*2+3,N=W*H };
    static uint8_t src[P*H+1];
    static uint16_t packed[N+1];
    static uint32_t out[N+1];
    static uint16_t plain[N];
    for (uint32_t i=0; i<N; ++i) {
        plain[i]=(uint16_t)i;
        memcpy(src+1+(i/W)*P+(i%W)*2,&plain[i],2);
    }
    packed[N]=0x5a57;
    dynomite_stage565(packed,src+1,W,H,P,true,false);
    assert(packed[N]==0x5a57&&!memcmp(packed,plain,sizeof(plain)));
    memset(packed,0,sizeof(plain));
    dynomite_stage565(packed,(const uint8_t *)plain,W,H,W*2,true,true);
    assert(packed[N]==0x5a57&&!memcmp(packed,plain,sizeof(plain)));
    for (int b=0;b<2;++b) {
        out[N]=0x12345678;
        dynomite_stage565(out,src+1,W,H,P,false,b!=0);
        for(uint32_t i=0;i<N;++i) {
            uint32_t r=(uint32_t)((i>>11)*255.0/31.0);
            uint32_t g=(uint32_t)(((i>>5)&63u)*255.0/63.0);
            uint32_t blue=(uint32_t)((i&31u)*255.0/31.0);
            uint32_t old=0xff000000u|g<<8|(b?r:blue)<<16|(b?blue:r);
            assert(out[i]==old);
            // UNORM conversion can round instead of truncating.
            assert(fabs((double)r-((i>>11)*255./31.))<1.);
            assert(fabs((double)g-(((i>>5)&63u)*255./63.))<1.);
            assert(fabs((double)blue-((i&31u)*255./31.))<1.);
        }
        assert(out[N]==0x12345678);
    }
    memset(src,0xa5,sizeof(src));
    for (uint32_t i=0;i<N;i++) out[i]=i*0x47f83a69u+127u;
    dynomite_store565(src+1,P,out,W,W,H);
    for (uint32_t i=0;i<N;i++) {
        uint16_t actual;
        memcpy(&actual,src+1+(i/W)*P+(i%W)*2,2);
        uint32_t r=(uint32_t)floor(((out[i]>>16)&255u)*31./255.+.5);
        uint32_t g=(uint32_t)floor(((out[i]>>8)&255u)*63./255.+.5);
        uint32_t b=(uint32_t)floor((out[i]&255u)*31./255.+.5);
        assert(actual==((r<<11)|(g<<5)|b));
    }
    for (uint32_t i=0;i<H;++i)
        for (uint32_t j=2*W;j<P;++j) assert(src[1+i*P+j]==0xa5);
    assert(src[0]==0xa5);
    puts("Dynomite RGB565: 65536 pixels, tight + odd pitch + BGRA/RGBA + readback passed");
    return 0;
}
