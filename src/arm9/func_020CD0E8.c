#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212CEA0[];

void *func_arm9_020CD0E8(s32 idx)
{
    return g_arm9_0212CEA0 + idx * 8;
}
