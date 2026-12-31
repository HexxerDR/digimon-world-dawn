#include "types.h"
#include "ov06_v.h"

typedef struct { u16 a, b, c, d; } Q02292818;
typedef struct { u8 pad0[4]; u8 b4, b5, b6, b7; u8 pad8[0x10]; u16 w[4]; Q02292818 q; } G02292818;
typedef struct { u8 pad0[0x38]; s8 f38; u8 f39; } S02292818;
extern G02292818 g_02297e80;
extern void sub_0204ffe4(u8, s8, Q02292818, s32, s32);
extern s32 sub_0203deb4(u16);
extern void sub_020517e8(u8, u8, u8, u8, u8, s32, u16, s32, s32, s32, u16);

s32 func_ov06_02292818(S02292818 *o, u32 flags)
{
    struct { u16 w[4]; u8 a, b, c, d; } t;
    u16 sum;
    s32 i;
    sum = 0;
    t.a = g_02297e80.b4;
    t.b = g_02297e80.b5;
    t.c = g_02297e80.b6;
    t.d = g_02297e80.b7;
    t.w[0] = g_02297e80.w[0];
    t.w[1] = g_02297e80.w[1];
    t.w[2] = g_02297e80.w[2];
    t.w[3] = g_02297e80.w[3];
    sub_0204ffe4(o->f39, o->f38, g_02297e80.q, 0, 0);
    for (i = 0; i < 4; i++) {
        s32 fl;
        if (flags & (1 << i)) {
            fl = 0x40;
        } else {
            fl = 0x80;
        }
        sub_020517e8(o->f39, t.a, t.b, t.c, t.d, sub_0203deb4(t.w[i]), sum, 0xb, 3, 2, fl);
        t.b += t.d;
        sum = t.c * t.d + sum;
    }
    {
        s32 r = 0;
        if (flags & 1) {
            r = 1;
            if (flags & 2) {
                r = 2;
                if (flags & 4) {
                    r = 3;
                    if (flags & 8) {
                        r = 0;
                    }
                }
            }
        }
        return r;
    }
}
