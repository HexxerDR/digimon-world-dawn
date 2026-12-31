#include "types.h"
#include "ov07_i.h"

extern u8 g_022A4880[];

u8 func_ov07_0229DC28(void)
{
    return *(s32 *)(g_022A4880 + 0x14) == 0;
}
