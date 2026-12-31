#include "types.h"

extern s32 sub_0202cbc4(void);
extern u32 sub_02080abc(void);
extern void sub_0204bfa4(s32);

s32 func_arm9_020D3AE4(s32 a)
{
    s32 r = sub_0202cbc4();
    if (a == 1 && (sub_02080abc() & 2) != 0) {
        sub_0204bfa4(3);
        r = 1;
    }
    if (r == -1) {
        r = -1;
    }
    return r;
}
