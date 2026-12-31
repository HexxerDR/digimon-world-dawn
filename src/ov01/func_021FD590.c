#include "types.h"
#include "ov01_w.h"

extern u16 DAT_02200AD2[];
extern u32 DAT_0221BB04[];
extern s8 DAT_02227094[];
extern u32 DAT_0221C180[];
extern u8 DAT_02207514[];

void sub_021feeb8(u32, u32, s32);
void sub_020c7ad0(u32, void *);
void sub_0204cba0(u32 a, u32 b, u32 c);
void sub_0204cbb4(u32 a, u32 b, u32 c);

void func_ov01_021FD590(s32 param_1, s32 param_2, s32 param_3)
{
    u32 uVar2;
    s32 iVar1;

    uVar2 = *(u16 *)((u8 *)DAT_02200AD2 + param_1 * 10);
    iVar1 = DAT_0221BB04[uVar2];
    if (iVar1 == 0 && DAT_02227094[uVar2] == 0) {
        sub_021feeb8((u32)&DAT_0221C180[uVar2], (u32)DAT_02207514, 2);
        sub_020c7ad0(DAT_0221C180[uVar2], &DAT_0221BB04[uVar2]);
    }
    if (param_3 == 0) {
        sub_0204cba0(param_2 * 0x100 + 0xa00, 0x100,
                     *(u32 *)(DAT_0221BB04[uVar2] + 0xc));
    } else {
        sub_0204cbb4(param_2 * 0x100 + 0xa00, 0x100,
                     *(u32 *)(DAT_0221BB04[uVar2] + 0xc));
    }
    DAT_02227094[uVar2] = DAT_02227094[uVar2] + 1;
}
