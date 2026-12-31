#include "types.h"
#include "ov07_i.h"

extern s8 g_022A4784[];

u8 func_ov07_022905E0(void)
{
    return *(s32 *)(g_022A4784 + 8) == 0;
}
