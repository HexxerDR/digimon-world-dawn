#include "types.h"

extern u8 g_arm9_02133E00[];

void func_arm9_020163F8(u16 v)
{
    *(u16 *)(g_arm9_02133E00 + 6) = v;
}
