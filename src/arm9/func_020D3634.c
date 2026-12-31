#include "types.h"
#include "arm9_ha.h"

void func_arm9_020D3634(u8 *p)
{
    u16 v;
    if (*(u32 *)(p + 0x1c) & 1) { v = 0; } else { v = 4; }
    *(u16 *)(p + 0x38) = v;
    if (*(u32 *)(p + 0x1c) & 2) { *(s32 *)(p + 0x2c) = 0; } else { *(s32 *)(p + 0x2c) = 10; }
}
