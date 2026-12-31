#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216C178[];
void sub_0201a0e8(u8 *, s32);

void func_arm9_02053EAC(s32 p0, s32 p1)
{
    sub_0201a0e8(&g_arm9_0216C178[p0 * 0x164], p1);
}
