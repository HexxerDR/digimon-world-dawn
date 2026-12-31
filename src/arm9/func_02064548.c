#include "types.h"
#include "arm9_bb.h"

typedef union {
    s32 w;
    struct {
        s16 lo;
        s16 hi;
    } h;
} Fx02064548;

typedef struct {
    u8 *w0;
    u8 *w4;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s32 w10;
    s32 w14;
    s16 h18;
    s16 h1a;
    u8 pad1c[4];
    u8 b20;
    s8 b21;
} Obj02064548;

extern u8 g_021710DC[];
extern float sub_020287b0(float);

void func_arm9_02064548(Obj02064548 *o, u8 *a, u8 b20, s16 c, s16 d, s8 f)
{
    Fx02064548 A;
    Fx02064548 B;
    Fx02064548 C;

    A.w = 0;
    B.w = 0;
    C.w = 0;
    o->w0 = a;
    o->b20 = b20;
    o->h8 = *(s16 *)(a + 2);
    o->ha = *(s16 *)(a + 6);
    o->hc = c;
    o->he = d;
    o->b21 = f;
    if (o->b20 == 1) {
        s16 y0;
        s16 y1;
        s16 x0;
        s16 x1;
        x1 = o->hc;
        x0 = o->h8;
        y0 = o->ha;
        y1 = o->he;

        A.h.hi = x1 - x0;
        B.h.hi = y1 - y0;
        C.h.hi = (s16)sub_020287b0(((float)x1 - (float)x0) * ((float)x1 - (float)x0) +
                                 ((float)y1 - (float)y0) * ((float)y1 - (float)y0));
        if (C.h.hi == 0) {
            C.h.hi = 1;
        }
        o->w10 = A.w / C.h.hi;
        o->w14 = B.w / C.h.hi;
    }
    o->h18 = 0;
    o->h1a = 0;
    if (o->hc < o->h8) {
        o->h18 = -1;
    } else if (o->hc > o->h8) {
        o->h18 = 1;
    }
    if (o->he < o->ha) {
        o->h1a = -1;
    } else if (o->he > o->ha) {
        o->h1a = 1;
    }
    o->w4 = g_021710DC;
}
