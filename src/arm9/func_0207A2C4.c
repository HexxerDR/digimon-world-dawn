#include "types.h"
#include "arm9_bb.h"

typedef union {
    s32 w;
    struct {
        s16 lo;
        s16 hi;
    } h;
} Fx0207A2C4;

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1e[2];
    s32 w20;
    s16 h24;
    s16 h26;
    s16 h28;
    u8 pad2a[2];
    union {
        s32 w2c;
        struct {
            s16 h2c;
            s16 h2e;
        } hh;
    } u;
    s32 w30;
    u8 b34;
    u8 b35;
    s16 h36;
} O0207A2C4;

extern O0207A2C4 *sub_0208245c(void);
extern void sub_0203d14c(s32, s32, Fx0207A2C4);
extern u32 sub_02080abc(void);
extern s32 sub_020824b8(O0207A2C4 *);
extern void sub_0207a22c(void);

void func_arm9_0207A2C4(void)
{
    O0207A2C4 *o;
    Fx0207A2C4 T;
    Fx0207A2C4 W;
    Fx0207A2C4 U;
    s32 d;

    o = sub_0208245c();
    W.w = 0;
    switch (o->h1c) {
    case 0:
        T.w = 0;
        T.h.hi = o->w30 * o->w30;
        if (o->b34 != 0) {
            d = -(T.w / 16);
        } else {
            d = T.w / 16;
        }
        o->u.w2c = o->u.w2c + d;
        if (o->w30 == 0 && o->b34 != 0) {
            o->h1c = o->h1c + 1;
        } else if (o->w30 == 0 && o->b34 == 0) {
            o->h1c = o->h1c + 1;
        }
        W.h.hi = o->h24;
        sub_0203d14c(o->w20, o->u.w2c, W);
        o->w30 = o->w30 + 1;
        return;
    case 1:
        if (o->b35 != 0) {
            if ((sub_02080abc() & 1) == 0) {
                return;
            }
            o->h1c = o->h1c + 1;
            return;
        }
        if (o->h36++ >= 0x3c) {
            o->h36 = 0;
            o->h1c = o->h1c + 1;
        }
        return;
    case 2:
        U.w = 0;
        U.h.hi = o->w30 * o->w30;
        if (o->b34 != 0) {
            d = -(U.w / 16);
        } else {
            d = U.w / 16;
        }
        o->u.w2c = o->u.w2c + d;
        if (o->b34 != 0 && o->u.hh.h2e <= o->h28) {
            o->u.hh.h2e = o->h28;
            o->h1c = o->h1c + 1;
        } else if (o->b34 == 0 && o->u.hh.h2e >= o->h28) {
            o->u.hh.h2e = o->h28;
            o->h1c = o->h1c + 1;
        }
        W.h.hi = o->h24;
        sub_0203d14c(o->w20, o->u.w2c, W);
        o->w30 = o->w30 + 1;
        return;
    case 3:
        if (o->h36++ < 0x3c) {
            return;
        }
        sub_020824b8(o);
        sub_0207a22c();
        return;
    }
}
