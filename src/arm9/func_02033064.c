#include "types.h"
#include "arm9_ca.h"

extern s32 sub_020330f0(s32);
extern u8 *sub_02032BA4(s32);

s32 func_arm9_02033064(void)
{
    s32 i;
    s32 sum;
    sum = 0;
    i = 0x41;
    do {
        u8 *p = sub_02032BA4(i);
        if (*(s8 *)(p + 2) != 0 && p[0x3b] != 0) {
            sum += sub_020330f0(i);
        }
        i++;
    } while (i < 0x1f5);
    return (s16)sum;
}
