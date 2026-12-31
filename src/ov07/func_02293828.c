#include "types.h"

extern u8 g_ov07_022A4828[];

u8 func_ov07_02293828(void)
{
    return *(s32 *)(g_ov07_022A4828 + 4) == 0;
}
