#include "types.h"
#include "ov07_i.h"
extern u8 g_022A4880[];
s32 func_ov07_022A2E4C(s32 a)
{
    s32 base = *(s32 *)(*(s32 *)(g_022A4880 + 0x14) + 0x1c);
    base = base + 0x2468;
    return base + a * 0x44;
}
