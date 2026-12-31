#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214C320[];

u32 func_arm9_02082478(u32);

void func_arm9_0204BFA4(u16 p0)
{
    u32 r = func_arm9_02082478(*(u32 *)(g_arm9_0214C320 + 0x14));
    *(u16 *)(r + 0x24) = p0;
}
