#include "types.h"

void func_arm9_02044854(u8 *p)
{
    *(u16 *)(p + 0x20) = 0xffff;
    *(u16 *)(p + 0x22) = 0xffff;
}
