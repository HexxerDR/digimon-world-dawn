#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);

void func_arm9_0203EFC0(u8 *p) {
    s32 i = func_arm9_02049800();
    s16 *arr = (s16 *)(p + 0x5C);
    arr[i] = arr[i] + 1;
}
