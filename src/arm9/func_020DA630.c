#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 pad[4];
    s32 w10;
    s32 pad2[5];
    s32 w28;
    s32 w2c;
    s32 w30;
} S020DA630;

extern S020DA630 g_arm9_021F81E0;
extern u8 g_arm9_020DA6C4[];
extern u8 g_arm9_021F96E0[];
extern u8 g_arm9_021F95E0[];
extern void sub_020da2f8_r(void);

s32 func_arm9_020DA630(void)
{
    if (!(g_arm9_021F81E0.w10 != 4 && g_arm9_021F81E0.w10 != 6 && g_arm9_021F81E0.w10 != 5)) {
        return 1;
    }
    sub_020da294(4);
    if (sub_02011fcc(g_arm9_020DA6C4, g_arm9_021F96E0, (u16)g_arm9_021F81E0.w30, g_arm9_021F95E0, (u16)g_arm9_021F81E0.w28, 1) == 2) {
        return 1;
    }
    sub_020da2f8_r();
    return 0;
}
