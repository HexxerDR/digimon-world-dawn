#include "types.h"

typedef struct {
    s16 f0;
    u8 pad2[2];
    s32 f4;
    u8 *f8;
    s8 fc;
} Cb0207BA74Q;

typedef struct {
    u8 pad0[0x20];
    s16 s20;
    u8 pad22[6];
    u8 b28;
    u8 b29;
    s16 s2a;
    u8 pad2c[0x54 - 0x2c];
    u32 w54;
} Cb0207BA74Obj;

extern u8 g_arm9_02126D24[];

s32 sub_0207b2e4(s16);
s32 sub_0207b2a8(void);
Cb0207BA74Q *sub_0207b19c(void);
s32 sub_0207b124(s32);
void sub_0208031c(s32 *, u8 *, s32);
void sub_020c7ad0(s32, s32 **);
u16 sub_0207e2e4(s32, u8 *);
void sub_0204cbb4(s32, s32, u8 *);

s32 func_arm9_0207BA74(Cb0207BA74Obj *o, u16 idx, u8 kind, u16 val)
{
    Cb0207BA74Q *q;

    if (sub_0207b2e4((s16)idx) == -1) {
        if (sub_0207b2a8() == -1) {
            return 0;
        }
    }
    q = sub_0207b19c();
    q->f0 = (s16)sub_0207b124(idx);
    o->s20 = q->f0;
    if (q->f8 == 0 && q->fc == 0) {
        sub_0208031c(&q->f4, g_arm9_02126D24, (s16)q->f0);
        sub_020c7ad0(q->f4, (s32 **)&q->f8);
    }
    if (val != 0xffff) {
        u32 v;
        u8 *p = q->f8;

        v = sub_0207e2e4(q->f4, p);
        sub_0204cbb4((kind << 4) + 0x900, v >> 1, *(u8 **)(p + 0xc));
    }
    q->fc = (s8)(q->fc + 1);
    o->s2a = 1;
    o->b28 = kind;
    if (val != 0xffff) {
        o->b29 = (u8)val;
    }
    o->w54 = (u32)q->f8;
    return 1;
}
