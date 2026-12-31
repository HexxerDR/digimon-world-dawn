#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216C178[];

s32 func_arm9_02053E58(s32 a)
{
    return (s32)(g_arm9_0216C178 + a * 0x164);
}
