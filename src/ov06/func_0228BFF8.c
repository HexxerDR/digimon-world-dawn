#include "types.h"
#include "ov06_v.h"

typedef struct { u8 a, b, c, d; } Q0228BFF8;
typedef struct { u8 pad0[0x14]; Q0228BFF8 q; } G0228BFF8;
typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; s32 f24; u8 pad28[0x24]; s32 f4c; s32 f50; s32 f54; } S0228BFF8;
extern G0228BFF8 g_02297e3c;
extern S0228BFF8 *sub_0228bbbc(void);
extern s32 sub_0208113c(void);
extern s32 sub_020cc8e4(s32);
extern s32 sub_0208114c(void);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern s32 sub_020cfb40(s32, s32, s32, s32);
extern s32 sub_02080abc(void);
extern s32 sub_020ccd2c(Q0228BFF8, s32, s32, s32);
extern s32 sub_020ccbdc(s32, s32);
extern void sub_020cf7c0(s32, s32);
extern void sub_0204bfa4(u8);

void func_ov06_0228BFF8(void)
{
    S0228BFF8 *o = sub_0228bbbc();
    s32 s;
    s32 r;
    s32 d;
    o->f50 = 0;
    if (o->f20 == 0) {
        return;
    }
    if (o->f1c != 0) {
        return;
    }
    if (sub_0208113c() != 0) {
        if (sub_020cc8e4((o->f24 & 1) == 0) != 0 && sub_0208114c() != 0) {
            s32 a = sub_0208118c();
            switch (sub_020cfb40(o->f4c, -1, a, sub_0208119c())) {
            case 0:
                o->f50 = 3;
                break;
            case 1:
                o->f50 = 4;
                break;
            case 2:
                o->f50 = 1;
                break;
            case 3:
                o->f50 = 2;
                break;
            }
        }
    } else {
        if (sub_02080abc() & 0x20) {
            o->f50 = 1;
        }
        if (sub_02080abc() & 0x10) {
            o->f50 = 2;
        }
        if (sub_02080abc() & 1) {
            o->f50 = 4;
        }
        if (sub_02080abc() & 2) {
            o->f50 = 3;
        }
    }
    if ((o->f24 & 8) == 0 && (u32)(o->f50 - 1) <= 1) {
        o->f50 = 0;
    }
    if ((o->f24 & 4) == 0 && o->f50 == 4) {
        o->f50 = 0;
    }
    if ((o->f24 & 2) == 0 && o->f50 == 3) {
        o->f50 = 0;
    }
    if ((o->f24 & 0x10) == 0) {
        return;
    }
    s = o->f54;
    if (sub_0208113c() != 0) {
        s32 a = sub_0208118c();
        s32 b = sub_0208119c();
        r = sub_020ccd2c(g_02297e3c.q, 7, a, b);
        if (r != -1 && r != o->f54) {
            s = 0;
            s += r;
        }
    } else {
        d = 0;
        if (sub_020ccbdc(0x40, o->f54 == 0) != 0) {
            d = -1;
        }
        if (sub_020ccbdc(0x80, o->f54 == 6) != 0) {
            d = 1;
        }
        if (d != 0) {
            s = (o->f54 + 7 + d) % 7;
        }
    }
    if (s == o->f54) {
        return;
    }
    o->f54 = s;
    sub_020cf7c0(o->f4c, s + 10);
    sub_0204bfa4(0);
}
