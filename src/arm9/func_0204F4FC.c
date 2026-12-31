#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02169CD8[];

s32 func_arm9_0204F4FC(s32 a)
{
    return (s32)(g_arm9_02169CD8 + a * 0x2c);
}
