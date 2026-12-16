#pragma once
#include <stdint.h>
#include <stdbool.h>

// Single-finger aim is deliberately button-free until release: the Windows
// game fires on mouse-down. A cancelled gesture or two-finger chord never fires.
typedef struct {
    int primary;
    bool aiming, chord, consumed, bar, corner;
    int64_t chord_time;
    float x,y, start_x,start_y;
} EggTouch;
enum { EGG_IGNORE, EGG_AIM, EGG_FIRE, EGG_RIGHT, EGG_IME };
enum { EGG_BEGIN, EGG_MOTION, EGG_ADD, EGG_REMOVE, EGG_END, EGG_CANCEL };
static inline int egg_input_zone(EggTouch *t, int what, int id, float x, float y,
                                 bool inside, bool corner, int64_t ns) {
    switch (what) {
        case EGG_BEGIN:
            *t=(EggTouch){.primary=id, .aiming=inside, .bar=!inside, .corner=corner,
                          .chord_time=ns, .x=x, .y=y, .start_x=x, .start_y=y};
            return inside ? EGG_AIM : EGG_IGNORE;
        case EGG_MOTION:
            if (t->corner && (!corner || (x-t->start_x)*(x-t->start_x)+(y-t->start_y)*(y-t->start_y)>1024.f))
                t->corner=false;
            if (t->bar && (inside || (x-t->x)*(x-t->x)+(y-t->y)*(y-t->y)>1024.f))
                t->bar=false;
            if (!t->aiming || id!=t->primary || t->consumed || t->chord) return EGG_IGNORE;
            t->x=x; t->y=y;
            return EGG_AIM;
        case EGG_ADD:
            t->bar=t->corner=false;
            if (t->aiming && !t->consumed && !t->chord) {
                t->chord=true;
                t->chord_time=ns;
            }
            return EGG_IGNORE;
        case EGG_REMOVE:
            if (t->chord && !t->consumed) {
                t->consumed=true;
                return ns-t->chord_time >= 600000000LL ? EGG_IME : EGG_RIGHT;
            }
            return EGG_IGNORE;
        case EGG_END: {
            // One-finger alternative for devices and players without chords.
            if (t->bar) {
                t->bar=false;
                return !inside && t->primary==id && ns-t->chord_time>=800000000LL &&
                    (x-t->x)*(x-t->x)+(y-t->y)*(y-t->y)<=1024.f ? EGG_IME : EGG_IGNORE;
            }
            bool fire=t->aiming && id==t->primary && !t->chord && !t->consumed && inside;
            t->aiming=false;
            // The upper-right hold replaces the old sidebar gesture. A short
            // tap here, or a hold that moves out of the corner, still fires.
            if (fire && t->corner && corner && ns-t->chord_time>=800000000LL &&
                (x-t->start_x)*(x-t->start_x)+(y-t->start_y)*(y-t->start_y)<=1024.f)
                return EGG_IME;
            return fire ? EGG_FIRE : EGG_IGNORE;
        }
        case EGG_CANCEL:
            *t=(EggTouch){0};
            break;
    }
    return EGG_IGNORE;
}

static inline int egg_input(EggTouch *t, int what, int id, float x, float y, bool inside, int64_t ns) {
    return egg_input_zone(t,what,id,x,y,inside,false,ns);
}
