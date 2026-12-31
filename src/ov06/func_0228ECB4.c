#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x20]; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; } S0228ECB4;
extern s32 sub_0208113c(void);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern s32 sub_020cfb40(s32, s32, s32, s32);
extern void sub_0228e748(s32);
extern s32 sub_020ccbdc(s32, s32);
extern s32 sub_02080abc(void);
extern s32 sub_0228ef6c(s32);
extern void sub_0204bfa4(u8);
extern void sub_020cf88c(s32, s32, s32);
extern void sub_020cf7c0(s32, s32);

s32 func_ov06_0228ECB4(S0228ECB4 *o)
{
    s32 changed = 0;
    if (sub_0208113c() != 0) {
        s32 a = sub_0208118c();
        s32 v = sub_020cfb40(o->f20, -1, a, sub_0208119c());
        if (!(v != 0 && v != 1 && v != 2) && v != o->f24) {
            sub_0228e748(o->f24);
            o->f30 = -1;
            o->f24 = v;
            o->f28 = 0;
            changed = 1;
        }
    } else {
        s32 d = 0;
        if (sub_020ccbdc(0x20, o->f24 == 0) != 0) {
            d = -1;
        }
        if (sub_020ccbdc(0x10, o->f24 == 2) != 0) {
            d = 1;
        }
        if (d != 0) {
            sub_0228e748(o->f24);
            o->f30 = -1;
            o->f24 = (o->f24 + 3 + d) % 3;
            o->f28 = 0;
            changed = 1;
        } else if ((sub_02080abc() & 2) && o->f24 != 0) {
            sub_0228e748(o->f24);
            o->f30 = -1;
            o->f24 = 0;
            o->f28 = 0;
            o->f2c = sub_0228ef6c(o->f24);
            changed = 1;
        }
    }
    if (changed != 0) {
        sub_0204bfa4(0xd);
        o->f2c = sub_0228ef6c(o->f24);
        sub_020cf88c(o->f20, 0, o->f24);
        sub_020cf88c(o->f20, 1, o->f28);
        sub_020cf7c0(o->f20, o->f24);
    }
    return changed;
}
