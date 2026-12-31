#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s16 x;
    s16 y;
} Pt020E69A0;

typedef struct {
    u8 pad0[4];
    s16 h4;
    s16 h6;
} Sub020E69A0;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x94 - 8];
    Sub020E69A0 *w94;
} O020E69A0;

extern O020E69A0 *sub_020d1180_r(s32, s32);

s32 func_arm9_020E69A0(s32 a, s32 b, Pt020E69A0 pt)
{
    O020E69A0 *o = sub_020d1180_r(a, b);
    s16 l;
    s16 t;
    s16 w;
    s32 h;

    if (o == 0) {
        l = 0x78;
        t = 0x58;
        w = 0x10;
        h = 0x10;
    } else {
        w = o->w94->h4 * 2;
        h = o->w94->h6;
        if (h < 1) {
            h = 0x40;
        }
        l = o->h2 - w / 2;
        t = o->h6 - h;
    }
    if (pt.x >= l && pt.y >= t && pt.x < l + w && pt.y < t + h) {
        return 1;
    }
    return 0;
}




