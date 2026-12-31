#include "types.h"

extern void sub_020074a4(s32, s32, s32);
extern void sub_020014f8(void);
extern s32 g_arm9_02126F94[];

void func_arm9_020819B8(void)
{
    s32 v;

    v = g_arm9_02126F94[1];
    if (v >= 0 && v <= 3) {
        sub_020074a4(0, 0x6000000, 0x80000);
    }
    v = g_arm9_02126F94[1];
    if (v >= 4 && v <= 7) {
        sub_020074a4(0, 0x6200000, 0x20000);
    }
    sub_020014f8();
}
