#include "types.h"
#include "ov01_w.h"
extern void func_ov01_021FD050(void);
extern void func_ov01_021FD060(void);

extern s32 DAT_0221A98C[];
extern s32 DAT_0221A9A0[];
extern u8 DAT_0221AA24[];
extern u8 DAT_0221AC18[];

void sub_020823d8(void);
void sub_021fd258(s32, s32);
u8 *sub_02082320(u32, u32);

void func_ov01_021FCD24(u16 param_1, s16 param_2, s16 param_3, s16 param_4, u32 param_5, u16 param_6,
                        u8 param_7, u8 param_8, u32 param_9, u16 param_10, u8 param_11, u8 param_12)
{
    u8 *iVar1;
    u8 *iVar3;

    if (param_5 >= 5) {
        return;
    }
    if (param_12 == 0) {
        if (DAT_0221A98C[param_5] != 0) {
            sub_020823d8();
            DAT_0221A98C[param_5] = 0;
        }
        iVar3 = DAT_0221AA24 + param_5 * 100;
        if ((*(u32 *)(iVar3 + 0x28) & 1) == 0 || *(u16 *)(iVar3 + 0x20) != param_1) {
            sub_021fd258(param_5, 0);
        }
        iVar1 = sub_02082320((u32)func_ov01_021FD050, param_10);
        *(u32 *)(iVar1 + 0x10) = 0;
        DAT_0221A98C[param_5] = (s32)iVar1;
    } else {
        if (DAT_0221A9A0[param_5] != 0) {
            sub_020823d8();
            DAT_0221A9A0[param_5] = 0;
        }
        iVar3 = DAT_0221AC18 + param_5 * 100;
        if ((*(u32 *)(iVar3 + 0x28) & 1) == 0 || *(u16 *)(iVar3 + 0x20) != param_1) {
            sub_021fd258(param_5, 0x40);
        }
        iVar1 = sub_02082320((u32)func_ov01_021FD060, param_10);
        *(u32 *)(iVar1 + 0x10) = 0;
        DAT_0221A9A0[param_5] = (s32)iVar1;
    }
    *(u16 *)(iVar1 + 0x24) = 0xFFFF;
    *(u16 *)(iVar1 + 0x26) = 0;
    *(u16 *)(iVar1 + 0x28) = param_1;
    *(u16 *)(iVar1 + 0x2a) = param_2;
    *(u16 *)(iVar1 + 0x2c) = param_3;
    *(u16 *)(iVar1 + 0x2e) = param_4;
    *(u32 *)(iVar1 + 0x1c) = param_5;
    *(u16 *)(iVar1 + 0x30) = param_6;
    *(u8 *)(iVar1 + 0x32) = param_7;
    *(u8 *)(iVar1 + 0x33) = param_8;
    *(u32 *)(iVar1 + 0x20) = param_9;
    if (param_12 != 0) {
        *(u8 *)(iVar1 + 0x34) = param_11;
    }
}
