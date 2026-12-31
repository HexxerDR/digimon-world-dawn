#include "types.h"
#include "arm9_j.h"

s32 func_arm9_020743D4(u16 *arr)
{
    s32 i;
    i = 0;
    do {
        if ((u16)(arr[i] + 2) <= 1) {
            return (s8)i;
        }
        i++;
    } while (i < 0x20);
    return 0;
}
