#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02200ACC[];
extern u32 DAT_0221E1EC[];
extern s8 DAT_02227714[];
extern u32 DAT_0221B488[];
extern u8 DAT_022074D4[];

void sub_021feeb8(u32, u32, s32);
void sub_020c7a10(u32, void *);

void func_ov01_021FD394(s32 param_1)
{
    u32 uVar2;

    uVar2 = *(u16 *)(DAT_02200ACC + param_1 * 10);
    if (DAT_0221E1EC[uVar2] == 0 && DAT_02227714[uVar2] == 0) {
        sub_021feeb8((u32)&DAT_0221B488[uVar2], (u32)DAT_022074D4, 1);
        sub_020c7a10(DAT_0221B488[uVar2], &DAT_0221E1EC[uVar2]);
    }
    DAT_02227714[uVar2] = DAT_02227714[uVar2] + 1;
}
