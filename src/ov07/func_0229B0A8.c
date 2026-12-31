#include "types.h"
#include "ov07_i.h"

extern u8 g_022A4830[];

u8 func_ov07_0229B0A8(void)
{
    return *(s32 *)(g_022A4830 + 4) == 0;
}
