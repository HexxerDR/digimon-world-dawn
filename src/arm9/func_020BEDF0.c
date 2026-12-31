#include "types.h"

void func_arm9_020BEDF0(u8 *p, s32 v)
{
    *(s32 *)(p + 0x30) = v;
}
