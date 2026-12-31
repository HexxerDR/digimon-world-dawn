#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; s32 f24; s32 f28; u8 pad2c[4]; s32 f30; s32 f34; } S0228FDE8;
extern S0228FDE8 *sub_0228fa88(void);
extern s32 sub_0208113c(void);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern s32 sub_020cfb40(s32, s32, s32, s32);
extern s32 sub_0208114c(void);
extern void sub_0204bfa4(u8);
extern void sub_020cf7c0(s32, s32);
extern void sub_0228fba8(S0228FDE8 *);
extern s32 sub_020ccbdc(s32, s32);
extern s32 sub_02080abc(void);

void func_ov06_0228FDE8(void)
{
    S0228FDE8 *o = sub_0228fa88();
    o->f34 = 0;
    if (o->f1c == 0) {
        return;
    }
    if (o->f20 != 0) {
        if (o->f20 == 999) {
            o->f20 = 0;
        }
        return;
    }
    if (sub_0208113c() != 0) {
        s32 cur = o->f24;
        s32 a = sub_0208118c();
        s32 r = sub_020cfb40(o->f30, -1, a, sub_0208119c());
        s32 h = sub_0208114c();
        switch (r) {
        case 0:
            if (h != 0) {
                sub_0204bfa4(3);
                o->f34 = 2;
                o->f20 = 999;
            }
            break;
        case 1:
            if (h != 0) {
                sub_0204bfa4(1);
                o->f34 = 1;
                o->f20 = 999;
            }
            break;
        case 2:
            if (h != 0 && o->f24 == 0) {
                sub_0204bfa4(1);
                o->f34 = 1;
                o->f20 = 999;
            } else {
                cur = 0;
            }
            break;
        case 3:
            if (h != 0 && o->f24 == 1) {
                sub_0204bfa4(1);
                o->f34 = 1;
                o->f20 = 999;
            } else {
                cur = 1;
            }
            break;
        }
        if (cur != o->f24) {
            sub_0204bfa4(0);
            o->f24 = cur;
            sub_020cf7c0(o->f30, cur);
            sub_0228fba8(o);
        }
    } else {
        s32 d = 0;
        if (sub_020ccbdc(0x40, o->f24 == 0) != 0) {
            d = -1;
        }
        if (sub_020ccbdc(0x80, o->f24 == 1) != 0) {
            d = 1;
        }
        if (d != 0) {
            s32 v;
            sub_0204bfa4(0);
            v = (o->f24 + 2 + d) % 2;
            o->f24 = v;
            sub_020cf7c0(o->f30, v);
            sub_0228fba8(o);
        }
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            o->f34 = 2;
            o->f20 = 999;
        } else if (sub_02080abc() & 1) {
            o->f34 = 1;
            sub_0204bfa4(1);
            o->f20 = 999;
        }
    }
    o->f28 = o->f24;
}
