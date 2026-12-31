#include "types.h"
#include "arm9_lib9.h"

extern void sub_02007528(void *, u8, s32);
extern u8 data_0218EA20[];

void func_arm9_02080A80(void)
{
    sub_02007528(data_0218EA20 + 8, 0, 0x28);
}
