#include "types.h"

void func_arm9_0203ED40(u8 *p)
{
    *(u16 **)(p + 0x18) = *(u16 **)(p + 0x18) + **(u16 **)(p + 0x18);
}
