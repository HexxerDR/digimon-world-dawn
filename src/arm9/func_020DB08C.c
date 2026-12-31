#include "types.h"
typedef struct {
    u8 pad[0x28];
    s32 w28;
    s32 w2c;
    s32 w30;
} S020DB08C;
extern S020DB08C g_arm9_021F81E0;
extern u8 g_arm9_020DB0F8[];
extern u8 g_arm9_021F96E0[];
extern u8 g_arm9_021F95E0[];
extern s32 sub_02011fcc(u8 *, u8 *, u16, u8 *, u16, s32);
extern void sub_020da2f8(s32);
s32 func_arm9_020DB08C(void)
{
    s32 r = sub_02011fcc(g_arm9_020DB0F8, g_arm9_021F96E0, g_arm9_021F81E0.w30, g_arm9_021F95E0, g_arm9_021F81E0.w28, 1);
    if (r == 2) return 1;
    sub_020da2f8(r);
    return 0;
}
