#include "types.h"

typedef struct {
    s16 h0;
    u8 pad2[2];
    s32 w4;
    s32 *w8;
    s8 bc;
} Q0207B7B4;

typedef struct {
    u8 pad0[0x20];
    s16 h20;
    u8 pad22[6];
    u8 b28;
    u8 b29;
    s16 h2a;
    u8 pad2c[0x54 - 0x2c];
    s32 *w54;
} O0207B7B4;

extern u8 g_arm9_02126CE8[];
extern s32 sub_0207b2e4(s16);
extern s32 sub_0207b2a8(void);
extern Q0207B7B4 *sub_0207b19c(void);
extern s32 sub_0207b124(s32);
extern void sub_0208031c(s32 *, u8 *, s32);
extern void sub_020c7ad0(s32, s32 **);
extern s32 sub_0207b75c(s32);
extern void sub_0204cba0(s32, s32, s32);

s32 func_arm9_0207B7B4(O0207B7B4 *o, s32 x, s32 y, s32 z)
{
    Q0207B7B4 *q;
    s32 t;

    if (sub_0207b2e4((s16)x) == -1) {
        if (sub_0207b2a8() == -1) {
            return 0;
        }
    }
    q = sub_0207b19c();
    q->h0 = sub_0207b124(x);
    o->h20 = q->h0;
    if (q->w8 == 0 && q->bc == 0) {
        sub_0208031c(&q->w4, g_arm9_02126CE8, q->h0);
        sub_020c7ad0(q->w4, &q->w8);
    }
    t = sub_0207b75c(q->w8[3]);
    sub_0204cba0((y << 8) + 0xa00 + (z << 4), t << 4, q->w8[3]);
    q->bc = q->bc + 1;
    o->h2a = t;
    o->b28 = y;
    o->b29 = z;
    o->w54 = q->w8;
    return 1;
}
