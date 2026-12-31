#include "types.h"
#include "arm9_cb.h"

extern void sub_0207ed64(s16 *, s16 *, s32, s32);
extern void sub_0207edac(s16 *, s16 *, s32, s32);

void func_arm9_020D12CC(s32 mode, s16 *o1, s16 *o2, s32 a, s32 b)
{
    s16 t1[2];
    s16 t0[2];
    if (mode != 0) {
        sub_0207ed64(t1, t0, a, b);
    } else {
        sub_0207edac(t1, t0, a, b);
    }
    *o1 = t1[1];
    *o2 = t0[1];
}
