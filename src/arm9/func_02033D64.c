#include "types.h"
#include "arm9_j.h"

extern s16 data_021397E0[];

s32 func_arm9_02033D64(void)
{
    s16 *p = (s16 *)&data_021397E0;
    return p[0x6e / 2];
}
