#include "types.h"
typedef struct {
    u8 pad0[4];
    s16 h4;
    s16 h6;
} In020E6A4C;
typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x8c];
    In020E6A4C *w94;
} O020E6A4C;
extern O020E6A4C *sub_020d1180(s32, s32);
void func_arm9_020E6A4C(s32 a, s32 b, s16 *out)
{
    O020E6A4C *o = sub_020d1180(a, b);
    s16 x;
    s16 y;
    if (o == 0) {
        x = 0;
        y = 0;
    } else {
        s32 w = (o->w94->h4 << 17) >> 16;
        s32 h = o->w94->h6;
        if (h < 1) h = 0x40;
        x = o->h2 - w / 2;
        y = o->h6 - h;
    }
    if (out != 0) {
        out[0] = x;
        out[1] = y;
    }
}
