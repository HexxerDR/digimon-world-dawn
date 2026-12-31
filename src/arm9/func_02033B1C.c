#include "types.h"
#include "arm9_ca.h"


extern u8 *sub_02032BA4(s32);
extern s32 sub_02033a94(s32, s32);

s32 func_arm9_02033B1C(void)
{
    s32 i;
    s32 sum;
    sum = 0;
    i = 0x41;
    do {
        u8 *p = sub_02032BA4(i);
        if (p[0x3b] != 0) {
            sum += sub_02033a94(i, 0);
        }
        i++;
    } while (i < 0x1f5);
    if (sum > 99999) {
        sum = 99999;
    } else if (sum < 0) {
        sum = 0;
    }
    return sum;
}
