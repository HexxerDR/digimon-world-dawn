#include "types.h"
#include "arm9_ha.h"

s32 sub_020dc860(u8 *);
void sub_020dc86c(s32, s32);
void sub_02096d20(u8 *);

void func_arm9_020DC9F8(u8 *p)
{
    if (sub_020dc860(p) == 0) {
        sub_020dc86c((s32)p, 0);
    }
    sub_02096d20(p);
}
