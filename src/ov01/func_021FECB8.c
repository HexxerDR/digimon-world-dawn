#include "types.h"
#include "ov01_w.h"

void sub_021fec18(u32 a, u32 b, s32 c);

void func_ov01_021FECB8(u32 param_1, s32 param_2)
{
    s32 iVar1;

    iVar1 = 0;
    if (param_2 == 0) {
        do {
            sub_021fec18(iVar1, param_1, 0);
            iVar1 = iVar1 + 1;
        } while (iVar1 < 5);
        return;
    }
    do {
        sub_021fec18(iVar1, param_1, 0x40);
        iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
}
