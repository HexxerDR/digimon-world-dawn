#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x20]; s32 f20; s32 f24; s32 f28; s32 f2c; u8 pad30[4]; s32 f34; } S0228EE4C;
typedef struct { u8 a; u8 b; u8 c; u8 d; } Q0228EE4C;
extern s32 sub_0208113c(void);
extern s32 sub_0208114c(void);
extern s32 sub_020ccbdc(s32, s32);
extern void sub_0204bfa4(u8);
extern void sub_020cf88c(s32, s32, s32);
extern void sub_020cf7c0(s32, s32);
extern s32 func_ov06_0228EFBC(S0228EE4C *);

s32 func_ov06_0228EE4C(S0228EE4C *p)
{
    s32 r = 0;
    s32 t;
    s32 d;
    if (sub_0208113c()) {
        t = func_ov06_0228EFBC(p);
        if (sub_0208114c()) {
            if (t == p->f28) {
                p->f34 = 1;
            }
        } else if (t >= 0 && t < p->f2c && t != p->f28) {
            p->f28 = t;
            r = 1;
        }
    } else {
        d = 0;
        if (sub_020ccbdc(0x40, p->f28 == 0)) {
            d = -1;
        }
        if (sub_020ccbdc(0x80, p->f28 == p->f2c - 1)) {
            d = 1;
        }
        if (d != 0) {
            p->f28 = (d + (p->f28 + p->f2c)) % p->f2c;
            r = 1;
        }
    }
    if (r == 1) {
        sub_0204bfa4(0);
        sub_020cf88c(p->f20, 0, p->f24);
        sub_020cf88c(p->f20, 1, p->f28);
        sub_020cf7c0(p->f20, 0x14);
    }
    return r;
}
