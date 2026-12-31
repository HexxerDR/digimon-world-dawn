#include "types.h"
#include "arm9_cb.h"

extern s32 sub_0207c0bc_r(void);

s32 func_arm9_020CB5E0(s32 a, s32 b, s32 c)
{
    if (c != 0 || b != sub_0207c0bc_r()) {
        sub_0207c034((s16)a, (s16)b, -1);
        return 1;
    }
    return 0;
}
