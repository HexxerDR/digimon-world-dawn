#include "types.h"
#include "arm9_j.h"

extern s32 sub_020331d4(s32);

s16 func_arm9_02033124(void)
{
    s32 bound;
    s32 i;
    s32 sum;
    bound = 0x1f5;
    i = 0x41;
    sum = 0;
    do {
        sum += sub_020331d4(i);
        i++;
    } while (i < bound);
    return sum;
}
