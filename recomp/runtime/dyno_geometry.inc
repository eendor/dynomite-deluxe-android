// Turn a strip/fan into an equivalent list before joining adjacent batches.
// Never connect unrelated input primitives; preserve strip winding and UVs.
#pragma once
static inline uint32_t dyno_vertex_count(ZvkTopology topology, uint32_t count,
                                         uint32_t capacity) {
    if ((topology == ZVK_STRIP || topology == ZVK_FAN) && count >= 3 &&
        count - 2 <= capacity / 3) return (count-2)*3;
    return count;
}

static inline void dyno_triangles(ZvkVertex *dst, const ZvkVertex *src,
                                  ZvkTopology topology, uint32_t count) {
    for (uint32_t i=2; i<count; ++i) {
        uint32_t a=(topology==ZVK_FAN ? 0 : i-2+(i&1));
        uint32_t b=(topology==ZVK_FAN ? i-1 : i-1-(i&1));
        *dst++=src[a]; *dst++=src[b]; *dst++=src[i];
    }
}

static inline bool dyno_batchable(ZvkTopology topology, uint32_t count) {
    return (topology==ZVK_TRIANGLES && count%3==0) ||
           (topology==ZVK_LINES && count%2==0);
}
