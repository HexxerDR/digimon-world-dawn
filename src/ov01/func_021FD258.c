#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0221AA24[];
extern u8 DAT_0221AC18[];
extern s32 DAT_0221A98C[];
extern s32 DAT_0221A9A0[];

void sub_021fe7f0(s32 a);
void sub_021fd0c0(u32 a, u32 b);
void sub_021fd65c(u32 a);
void sub_0207ac54(u32 a);
void sub_0201a154(void *obj, s32 c, s32 n);
void sub_020823d8(void);
void sub_021fe830(s32 a);
void sub_0207ad14(u32 a);

void func_ov01_021FD258(u32 param_1, s32 param_2)
{
    u8 *iVar1;

    if (param_2 == 0) {
        if (param_1 >= 5) {
            return;
        }
        iVar1 = DAT_0221AA24 + param_1 * 100;
        if ((*(u32 *)(iVar1 + 0x28) & 1) != 0) {
            if (*(u16 *)(iVar1 + 0x36) != 0xffff) {
                sub_021fe7f0((s16)*(u16 *)(iVar1 + 0x36));
            }
            sub_021fd0c0(*(u16 *)(iVar1 + 0x36), 0);
            sub_021fd65c(*(u16 *)(iVar1 + 0x20));
            sub_0207ac54(*(u16 *)(iVar1 + 0x42));
            sub_0201a154(iVar1, 0, 100);
        }
        if (DAT_0221A98C[param_1] == 0) {
            return;
        }
        sub_020823d8();
        DAT_0221A98C[param_1] = 0;
        return;
    }
    if (param_1 >= 5) {
        return;
    }
    iVar1 = DAT_0221AC18 + param_1 * 100;
    if ((*(u32 *)(iVar1 + 0x28) & 1) != 0) {
        if (*(u16 *)(iVar1 + 0x36) != 0xffff) {
            sub_021fe830((s16)*(u16 *)(iVar1 + 0x36));
        }
        sub_021fd0c0(*(u16 *)(iVar1 + 0x36), 0x40);
        sub_021fd65c(*(u16 *)(iVar1 + 0x20));
        sub_0207ad14(*(u16 *)(iVar1 + 0x42));
        sub_0201a154(iVar1, 0, 100);
    }
    if (DAT_0221A9A0[param_1] == 0) {
        return;
    }
    sub_020823d8();
    DAT_0221A9A0[param_1] = 0;
}
