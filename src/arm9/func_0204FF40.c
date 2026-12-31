#include "types.h"
#include "arm9_j.h"

u16 *sub_0204fbdc(u8);

void func_arm9_0204FF40(u8 i)
{
    u16 *p = sub_0204fbdc(i);
    if (*p != 0) {
        *p = *p | 0xC000;
    }
}
