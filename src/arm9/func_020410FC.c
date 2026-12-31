#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
s32 func_arm9_0202EAFC(s16 a);
void sub_02065b88(s32 a);

void func_arm9_020410FC(void)
{
    s32 uVar1;
    s32 iVar2;

    uVar1 = func_arm9_02049800();
    iVar2 = func_arm9_0202EAFC(0xc1d);
    if (iVar2 != 0) {
        return;
    }
    sub_02065b88(uVar1);
}
