#include "types.h"
#include "arm9_lib9.h"

extern void sub_0201da2c(s32);
extern void sub_020198d4(s32);
extern s32 data_02134430[];

void func_arm9_020198B0(void)
{
    sub_0201da2c(1);
    data_02134430[3] = 1;
    sub_020198d4(1);
}
