#include "types.h"
#include "arm9_cb.h"

extern u8 g_arm9_020DA354[];
extern u8 g_arm9_021F8280[];

s32 func_arm9_020DA314(void)
{
    s32 r;

    sub_020da294(3);
    r = sub_02011aa8(g_arm9_020DA354, g_arm9_021F8280);
    if (r != 2) {
        sub_020da2f8(r);
        sub_020da294(9);
        return 0;
    }
    return 1;
}
