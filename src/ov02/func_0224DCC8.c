#include "types.h"

extern u8 g_ov02_0225ED18[];

void func_ov02_0224DCC8(s32 unused, s32 v)
{
    *(s32 *)(g_ov02_0225ED18 + 4) = v;
}
