#include "types.h"

extern s32 sub_0202a7c4(s32, s32, void (*)(void));
extern s32 func_arm9_0202EAFC(s16);
extern void sub_0202ba14(s16, s32, s32);
extern void sub_0207c034(s32, s32, s32);
extern void sub_0203be18(void *, s32, s32, s32, s32, s32);
extern void func_arm9_0203A5CC(void);

void func_arm9_0203A4E8(u8 *p)
{
    s32 i;
    s32 z;
    s32 e;
    s32 k;

    *(s32 *)(p + 0x2c) = sub_0202a7c4(6, *(s16 *)(*(u8 **)(p + 0x20) + 8), func_arm9_0203A5CC);
    i = 0;
    z = 0;
    e = 8;
    k = 0x53;
    do {
        if (func_arm9_0202EAFC(k) == 0 && i == 3) {
            sub_0202ba14(((s32 *)*(u8 **)(p + 0x1c))[0xc + i], e, *(s32 *)(p + 0x2c));
        } else {
            sub_0202ba14(((s32 *)*(u8 **)(p + 0x1c))[0xc + i], z, *(s32 *)(p + 0x2c));
        }
        i++;
    } while (i < 6);
    sub_0207c034(((s32 *)(*(u8 **)(p + 0x1c) + 0x30))[*(s16 *)(*(u8 **)(p + 0x20) + 8)], 1, -1);
    sub_0203be18(p, 6, 0x10, 2, 1, 4);
}
