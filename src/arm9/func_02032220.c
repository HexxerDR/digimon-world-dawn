#include "types.h"
#include "arm9_bb.h"

typedef struct {
    s16 h[7];
} R02032220;

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x14];
    u8 b1c;
    u8 pad1d[0x1f];
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
    s16 h48;
    s16 h4a;
    s16 h4c;
    s16 h4e;
    u8 pad50[2];
    s16 h52;
    u8 pad54[2];
    u16 h56;
    u16 h58;
    u16 h5a;
    u8 pad5c[0x1a];
    s16 h76;
    u8 pad78[0x24];
    s32 w9c;
} O02032220;

extern R02032220 g_arm9_020EF2B8[];
extern void sub_02030d44(s32, u8 *);
extern s32 sub_02033b88(s32, s32);
extern s32 func_arm9_02055810(u8 *, s16);
extern void func_arm9_02030B7C(u32, s32);
extern void sub_02034194(u8 *);

#define SCALE(dst, mul, coef, hi) \
    v = k * (coef) + 100000; \
    v = (s16)((mul) * v / 100000); \
    if (v < 1) { \
        v = 1; \
    } else if (v > (hi)) { \
        v = (hi); \
    } \
    dst = v;

void func_arm9_02032220(O02032220 *o, s32 lvl)
{
    R02032220 *r;
    s32 k;
    s32 v;

    if (lvl < 0x41) {
        return;
    }
    if (lvl >= 0x1f5) {
        return;
    }
    sub_02030d44(lvl, (u8 *)o);
    r = &g_arm9_020EF2B8[(s16)o->b1c];
    k = sub_02033b88(o->w4, 0);
    SCALE(o->h48, o->h48, r->h[0], 0x3e7)
    SCALE(o->h4a, o->h4a, r->h[1], 0x3e7)
    SCALE(o->h4c, o->h4c, r->h[2], 0x3e7)
    SCALE(o->h4e, o->h4e, r->h[3], 0x3e7)
    v = k * r->h[4] + 100000;
    v = (s16)(o->w40 * v / 100000);
    if (v < 1) {
        v = 1;
    } else if (v > 0x270f) {
        v = 0x270f;
    }
    o->w40 = (s16)v;
    o->w3c = (s16)v;
    SCALE(o->h46, o->h46, r->h[5], 0x270f)
    o->h44 = o->h46;
    SCALE(o->h52, o->h52, r->h[6], 99)
    o->w9c = func_arm9_02055810((u8 *)o, o->h76);
    func_arm9_02030B7C((u32)o, 0x40);
    sub_02034194((u8 *)o);
    o->h56 = 0xffff;
    o->h58 = 0xffff;
    o->h5a = 0xffff;
}
