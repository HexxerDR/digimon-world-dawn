#include "types.h"

extern u8 g_arm9_021FA8AC[];

s32 func_arm9_020E24F4(void)
{
    if (*(s32 *)(g_arm9_021FA8AC + 4) == 0) {
        return 1;
    }
    return 0;
}
