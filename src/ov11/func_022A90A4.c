#include "types.h"
#include "ov11_y.h"

extern u8 *g_022A91C0;

s32 func_ov11_022A90A4(s32 idx)
{
    return *(s32 *)(g_022A91C0 + 0x28) + 0x2320 + idx * 0x44;
}
