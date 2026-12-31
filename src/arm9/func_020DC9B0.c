#include "types.h"
#include "arm9_cb.h"

extern s32 sub_02096e44(void);
extern s32 sub_020dc860(u8 *);
extern void sub_020dc86c(u8 *, s32);
extern void sub_02096e20(u8 *);

s32 func_arm9_020DC9B0(u8 *p)
{
    if (sub_02096e44() == 0 && sub_020dc860(p) == 0) {
        sub_020dc86c(p, 0);
    }
    sub_02096e20(p);
    p[0x200] = 0;
    return 1;
}
