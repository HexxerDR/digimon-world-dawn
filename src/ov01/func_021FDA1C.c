#include "types.h"
#include "ov01_w.h"

void sub_021fd9d4(void *p, u16 v);

s32 func_ov01_021FDA1C(u8 *param_1)
{
    u32 local_10;
    s16 sVar1;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;

    local_10 = *(u32 *)(param_1 + 0x58);
    sVar1 = *(s16 *)(param_1 + 0x30);
    sub_021fd9d4(&local_10, *(u16 *)(param_1 + 0x32));
    uVar3 = 0;
    uVar4 = 0;
    for (;;) {
        uVar2 = *(u16 *)((u8 *)local_10 + uVar3 * 4 + 2);
        if (uVar2 == 0xffff) {
            return -1;
        }
        uVar4 = (uVar4 + uVar2) & 0xffff;
        if (sVar1 <= (s32)uVar4) {
            *(u16 *)(param_1 + 0x34) = uVar3;
            return *(s16 *)((u8 *)local_10 + uVar3 * 4);
        }
        uVar3 = (uVar3 + 1) & 0xffff;
    }
}
