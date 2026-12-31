#include "types.h"

typedef struct {
    u8 pad0[0x44];
    s16 h44;
    s16 h46;
} O020CEE50;

void func_arm9_020CEE50(O020CEE50 *o, s32 d, s32 max, s32 *pa, s32 *pb)
{
    s32 n;
    s32 old;

    if (o == 0) {
        return;
    }
    if (max < 0 || max >= 9999) {
        max = 9999;
    }
    if (d == 0) {
        o->h44 = o->h46;
        if (pa != 0) {
            *pa = o->h46;
        }
        if (pb != 0) {
            *pb = o->h46;
        }
        return;
    }
    if (d > 0 && o->h46 >= max) {
        o->h44 = o->h46;
        if (pa != 0) {
            *pa = o->h46;
        }
        if (pb != 0) {
            *pb = o->h46;
        }
        return;
    }
    old = o->h46;
    n = (s16)(old + d);
    if (d > 0) {
        if (n <= 1) {
            n = 1;
        } else if (n >= max) {
            n = (s16)max;
        }
    } else {
        if (n <= 1) {
            n = 1;
        }
    }
    o->h46 = n;
    o->h44 = o->h46;
    if (pa != 0) {
        *pa = old;
    }
    if (pb != 0) {
        *pb = n;
    }
}
