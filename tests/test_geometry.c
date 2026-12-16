#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>

typedef struct { float x,y,u,v; uint32_t argb; } ZvkVertex;
typedef enum { ZVK_TRIANGLES, ZVK_STRIP, ZVK_FAN, ZVK_LINES, ZVK_LINE_STRIP } ZvkTopology;
#include "../recomp/runtime/dyno_geometry.inc"

int main(void) {
    enum { N=257, CAP=3*N };
    ZvkVertex src[N], out[CAP+1];
    for (unsigned i=0;i<N;++i) src[i]=(ZvkVertex){(float)i, -(float)i, i*.5f, i*.25f, i};
    for (unsigned i=0;i<=N;++i) {
        assert(dyno_batchable(ZVK_TRIANGLES,i)==(i%3==0));
        assert(dyno_batchable(ZVK_LINES,i)==(i%2==0));
        assert(!dyno_batchable(ZVK_LINE_STRIP,i));
        assert(!dyno_batchable(ZVK_STRIP,i));
        assert(!dyno_batchable(ZVK_FAN,i));
        for (unsigned top=ZVK_STRIP;top<=ZVK_FAN;++top) {
            uint32_t cnt=dyno_vertex_count(top,i,CAP);
            if (i<3) {assert(cnt==i); continue;}
            assert(cnt==(i-2)*3);
            assert(dyno_vertex_count(top,i,cnt-1)==i);
            memset(out,0xcc,sizeof out);
            dyno_triangles(out,src,top,i);
            for(unsigned t=0;t<i-2;++t) {
                unsigned first=top==ZVK_FAN ? 0 : ((t%2==0)?t:t+1);
                unsigned second=top==ZVK_FAN ? t+1 : ((t%2==0)?t+1:t);
                assert(!memcmp(&out[t*3],&src[first],sizeof(*out)));
                assert(!memcmp(&out[t*3+1],&src[second],sizeof(*out)));
                assert(!memcmp(&out[t*3+2],&src[t+2],sizeof(*out)));
            }
            assert(out[cnt].argb==0xccccccccu);
        }
    }
    assert(dyno_vertex_count(ZVK_FAN,UINT32_MAX,CAP)==UINT32_MAX);
    puts("Dynomite ordered sprite batches: winding, UVs, color, capacity and line boundaries passed");
}
