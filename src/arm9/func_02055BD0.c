#include "types.h"

extern s32 func_arm9_02055860(u8 *, s32);
extern void func_arm9_02055734(u8 *, s32 *);
extern void sub_020558e8(u8 *, s16 *);

s32 func_arm9_02055BD0(u8 *p, s32 *add)
{
    s16 g[6];
    s32 sum = 0;
    s32 i;
    s32 n;

    for (i = 0; i < 8; i++) {
        sum += add[i];
    }
    n = func_arm9_02055860(p, sum);
    func_arm9_02055734(p, add);
    if (n > 0) {
        for (i = 0; i < n; i++) {
            sub_020558e8(p, g);
            *(s32 *)(p + 0x3c) = *(s32 *)(p + 0x40) = g[0];
            *(s16 *)(p + 0x44) = *(s16 *)(p + 0x46) = g[1];
            *(s16 *)(p + 0x48) = g[2];
            *(s16 *)(p + 0x4a) = g[3];
            *(s16 *)(p + 0x4c) = g[4];
            *(s16 *)(p + 0x4e) = g[5];
        }
    }
    return n;
}
