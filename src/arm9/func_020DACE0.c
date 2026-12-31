#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021F81E0[];

s32 func_arm9_020DACE0(void)
{
    if (*(s32 *)(g_arm9_021F81E0 + 0x10) == 2) {
        *(u16 *)(g_arm9_021F81E0 + 0xc) = 0;
        sub_020da294(3);
        return 1;
    }
    return 0;
}
