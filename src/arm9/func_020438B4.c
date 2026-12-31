#include "types.h"

extern u8 *sub_0203d720(s16);
extern u8 *sub_0203d748(s16);
extern u8 *sub_0203d75c(s16);
extern u8 g_arm9_02135A00[];

u8 *func_arm9_020438B4(s32 a)
{
    if (a < 0x3e8) {
        return sub_0203d720(a);
    }
    if (a < 0x5dc) {
        return sub_0203d748(a - 0x3e8);
    }
    if (a < 0x5dc + 10) {
        return g_arm9_02135A00;
    }
    if (a >= 0x5dc + 0x6e) {
        return (u8 *)a;
    }
    return sub_0203d75c(a - 0x5e6);
}
