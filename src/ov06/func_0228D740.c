#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x2c]; s16 f2c; s16 f2e; u8 pad30[1]; u8 f31; u8 pad32[2]; s16 f34; s16 f36; s16 f38; s16 f3a; s16 f3c; s16 f3e; } S0228D740;
extern s16 sub_020cc924(s32, s32);

void func_ov06_0228D740(S0228D740 *o)
{
    s32 moved = 0;
    s32 x = (s16)(o->f38 - 0x80);
    s32 y;
    s32 dx;
    s32 dy;
    if (x < 0) {
        x = 0;
    }
    if (x > o->f2c) {
        x = o->f2c;
    }
    y = (s16)(o->f3a - 0x60);
    if (y < 0) {
        y = 0;
    }
    if (y > o->f2e) {
        y = o->f2e;
    }
    dx = (s16)(x - o->f3c);
    dy = (s16)(y - o->f3e);
    if (o->f3c < x && dx > 0x20) {
        o->f3c = o->f3c + 8;
        moved = 1;
    } else if (o->f3c > x && dx < -0x20) {
        moved = 1;
        o->f3c -= 8;
    }
    if (o->f3e < y && dy > 0x18) {
        o->f3e = o->f3e + 8;
        moved = 1;
    } else if (o->f3e > y && dy < -0x18) {
        moved = 1;
        o->f3e -= 8;
    }
    o->f34 = sub_020cc924(o->f34, o->f38);
    o->f36 = sub_020cc924(o->f36, o->f3a);
    if (moved == 0 && o->f34 == o->f38 && o->f36 == o->f3a) {
        o->f31 = 0;
    }
}
