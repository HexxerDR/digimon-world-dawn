#include "types.h"
#include "ov01_w.h"

extern u16 DAT_02200ACE[];
extern u16 DAT_02200AD0[];
extern u32 DAT_0221DB70[];
extern s8 DAT_022278B4[];
extern u32 DAT_0221AE0C[];
extern u8 DAT_022074F4[];
extern u32 DAT_0221CE78[];
extern s8 DAT_02227574[];
extern u32 DAT_0221D4F4[];
extern u8 DAT_02207504[];
extern u8 DAT_0221E868[];

void sub_021feeb8(u32, u32, s32);
void sub_020c791c(u32, void *);
void sub_020c77e8(u32, void *);
void sub_020c80cc(void *, u32, u32);

void func_ov01_021FD478(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    u32 uVar2;
    u32 uVar3;
    s32 iVar1;

    uVar2 = *(u16 *)((u8 *)DAT_02200ACE + param_1 * 10);
    uVar3 = *(u16 *)((u8 *)DAT_02200AD0 + param_1 * 10);
    iVar1 = DAT_0221DB70[uVar2];
    if (iVar1 == 0 && DAT_022278B4[uVar2] == 0) {
        sub_021feeb8((u32)&DAT_0221AE0C[uVar2], (u32)DAT_022074F4, 3);
        sub_020c791c(DAT_0221AE0C[uVar2], &DAT_0221DB70[uVar2]);
    }
    iVar1 = DAT_0221CE78[uVar3];
    DAT_022278B4[uVar2] = DAT_022278B4[uVar2] + 1;
    if (iVar1 == 0 && DAT_02227574[uVar3] == 0) {
        sub_021feeb8((u32)&DAT_0221D4F4[uVar3], (u32)DAT_02207504, 4);
        sub_020c77e8(DAT_0221D4F4[uVar3], &DAT_0221CE78[uVar3]);
        sub_020c80cc(&DAT_0221E868[uVar3 * 0x54], *(u32 *)(DAT_0221CE78[uVar3] + 4), DAT_0221DB70[uVar2]);
    }
    DAT_02227574[uVar3] = DAT_02227574[uVar3] + 1;
}
