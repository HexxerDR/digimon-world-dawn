#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214B208[];

s16 func_arm9_0203E924(s32 param_1)
{
    return *(u16 *)(g_arm9_0214B208 + param_1 * 0x88) != 0;
}
