#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x4c]; s32 f4c; s32 f50; } Obj022923D0;
extern s32 sub_0204a05c(s32);
extern void sub_020194ec(s32, s32, s32, void *, s32);
extern s32 func_ov06_02292BF0(void *, void *);
extern s32 func_ov06_02292CB8(void *, void *);
extern s32 func_ov06_02292D4C(void *, void *);

static inline s32 ilog2(s32 x)
{
    s32 r;
    asm { clz x, x }
    r = 31 - x;
    return r;
}

void func_ov06_022923D0(Obj022923D0 *o, s32 mode)
{
    s32 d, p, q;
    s32 n;
    if (o->f50 == 0) {
        return;
    }
    n = 50;
    if (ilog2(n) <= 0) {
        d = 4;
    } else {
        d = (ilog2(n) + 1) * 4 * 2;
    }
    d = sub_0204a05c(d);
    p = o->f4c;
    q = o->f50;
    switch (mode) {
    case 0:
        sub_020194ec(p, q, 0x18, func_ov06_02292BF0, d);
        break;
    case 1:
        sub_020194ec(p, q, 0x18, func_ov06_02292CB8, d);
        break;
    case 2:
        sub_020194ec(p, q, 0x18, func_ov06_02292D4C, d);
        break;
    }
}
