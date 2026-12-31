#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0221AC18[];
extern u8 DAT_0221AA24[];

void func_ov01_021FD8F4(u32 param_1, u32 param_2, s32 param_3)
{
    u8 *iVar2;
    u32 uVar1;

    if (param_1 >= 5) {
        return;
    }
    iVar2 = (param_3 != 0) ? DAT_0221AC18 : DAT_0221AA24;
    iVar2 = iVar2 + param_1 * 100;
    uVar1 = *(u32 *)(iVar2 + 0x28);
    if ((uVar1 & 1) != 0) {
        *(u32 *)(iVar2 + 0x28) = uVar1 & ~param_2;
    }
}
