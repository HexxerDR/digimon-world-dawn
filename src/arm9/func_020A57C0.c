#include "types.h"

extern u8 *sub_0209FE30(void);
extern void sub_020AD500(s32);
extern void sub_020C2810(void);
extern void sub_0209FE1C(s32);
extern void sub_0209BAB8(s32, s32, s32);
extern void sub_020A18B0(void);
extern s32 data_021F527C;

void func_arm9_020A57C0(void) {
    if (sub_0209FE30() == NULL) {
        return;
    }
    if (*(u32 *)(sub_0209FE30() + 0xe4) != 0) {
        sub_020AD500(*(u32 *)(sub_0209FE30() + 0xe4));
        *(u32 *)(sub_0209FE30() + 0xe4) = 0;
    }
    sub_020C2810();
    sub_0209FE1C(0);
    if (data_021F527C != 0) {
        sub_0209BAB8(4, data_021F527C, 0);
        data_021F527C = 0;
    }
    sub_020A18B0();
    sub_0209FE30()[0x18] = 1;
}
