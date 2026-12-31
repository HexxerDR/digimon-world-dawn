#include "types.h"

extern s32 func_arm9_02055810(u8 *, s16);
extern s32 sub_02055bd0(u8 *, s32 *);

void func_arm9_0202E85C(u8 *p, s32 n)
{
    s32 buf[9];
    s32 i;
    for (i = 0; i < 9; i++) {
        buf[i] = 0;
    }
    while (*(s16 *)(p + 0x76) < n) {
        buf[0] = func_arm9_02055810(p, *(s16 *)(p + 0x76));
        *(s16 *)(p + 0x76) += sub_02055bd0(p, buf);
    }
    *(s32 *)(p + 0x78) = 0;
}
