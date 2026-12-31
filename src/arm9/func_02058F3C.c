#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02058E64(void);

void func_arm9_02058F3C(s32 x, u16 a, u16 b)
{
    u8 *p;
    p = func_arm9_02058E64();
    if (p == 0) {
        return;
    }
    *(u16 *)(p + 0x16) = a;
    *(u16 *)(p + 0x14) = 0;
    *(u16 *)(p + 0x1a) = b;
    *(u16 *)(p + 0x18) = 0;
    *(u32 *)p = *(u32 *)p | 0x100000;
}
