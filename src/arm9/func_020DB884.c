#include "types.h"

extern void sub_020da294(s32);
extern void sub_020da2f8(s32);
extern s32 sub_02011c38(void *, void *, s32);
extern u8 g_arm9_021F9920[];
extern u8 g_arm9_020DB8C8[];

s32 func_arm9_020DB884(void)
{
    s32 r;
    sub_020da294(3);
    r = sub_02011c38(g_arm9_021F9920, g_arm9_020DB8C8, 2);
    if (r != 2) {
        sub_020da2f8(r);
        sub_020da294(10);
        return 0;
    }
    return 1;
}
