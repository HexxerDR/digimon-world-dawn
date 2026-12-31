#include "types.h"
#include "arm9_j.h"

void *sub_0204fbdc(u8);
void sub_02061d5c(s32);

void func_arm9_020391C4(u8 a, s16 *arr)
{
    s32 i;
    sub_0204fbdc(a);
    for (i = 0; i < 0x10; i++) {
        if (arr[i] != -1) {
            sub_02061d5c(arr[i]);
            arr[i] = -1;
        }
    }
}
