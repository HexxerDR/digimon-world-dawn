#include "types.h"

typedef struct {
    u16 a, b, c, d;
} Q4;

typedef struct {
    u8 pad0[0x2c];
    s16 h2c;
    u8 pad2e[2];
    s16 h30;
    u8 pad32[8];
    s16 h3a;
    u8 pad3c[3];
    u8 b3f;
    u8 pad40[0x10];
    s8 b50;
    s8 b51;
} Obj0202CA54;

extern u32 g_arm9_02134A40[];
extern Obj0202CA54 *func_arm9_02082478(s32);
extern void sub_0204fbdc(u8);
extern s32 sub_0202b8a0(s32);
extern void sub_0204bfa4(s32);
extern void sub_0204ffe4(u8, s16, Q4, s32, s32);
extern void sub_0204ff40(u8);

void func_arm9_0202CA54(s32 unused, s16 v, u8 *s)
{
    Obj0202CA54 *o;
    s32 r;
    Q4 q;

    o = func_arm9_02082478(g_arm9_02134A40[4]);
    if (o == 0) {
        return;
    }
    sub_0204fbdc(o->b3f);
    r = sub_0202b8a0(*(s32 *)(s + 0x14));
    if (r >= 0) {
        o->h30 = r;
        sub_0204bfa4(1);
    }
    if (o->h2c == v) {
        return;
    }
    o->h2c = v;
    q.a = 1;
    q.b = o->h2c * 5 + 0xb;
    q.c = 0x1a;
    q.d = 5;
    sub_0204ffe4(o->b3f, o->h3a, q, o->b50, o->b51);
    sub_0204ff40(o->b3f);
}
