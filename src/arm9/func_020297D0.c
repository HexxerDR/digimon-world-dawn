#include "types.h"

u32 sub_0201db5c(s32);
void sub_02007528(void *, u8, s32);
void sub_0201dc40(void *, s32, s32);
void sub_0201db78(void *, s32);

void func_arm9_020297D0(u8 *p, s32 v)
{
    u32 k;

    k = sub_0201db5c(v);
    sub_02007528(p + 0x10, 0, 8);
    if (k > 7) {
        sub_0201dc40(p + 0x10, v, 7);
    } else {
        sub_0201db78(p + 0x10, v);
    }
}
