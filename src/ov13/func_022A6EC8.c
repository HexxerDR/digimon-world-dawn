#include "types.h"
#include "ov13_m.h"

void sub_020cc7e0(u16, s32);
void sub_020cc7b4(u16, u16);
void sub_020cc61c(void);
s32 sub_0204cf44(void);
s32 sub_022a7b78(u8 *);
void sub_0202e000(s32, s32, s32);
void sub_0202e088(s32, s32, s32);
void sub_0202e110(s32, s32, s32);
void sub_0202e1bc(s32, s32, s32);
void sub_022a7a7c(u8 *);
void sub_022a7084(u8 *, u16, s32);
void sub_022a718c(u8 *, s32);
void sub_022a5a24(u8 *, s32);
void sub_022a72ac(u8 *, s32);
void sub_022a73c4(u8 *, s32);
extern u16 D_021F7C38[];
extern u16 D_022AB9C0[];

void func_ov13_022A6EC8(u8 *param_1)
{
    u16 *st = (u16 *)(param_1 + 0x60);
    u32 k;
    s32 r;
    switch (*st) {
    case 0:
        k = 0;
        do {
            *(u16 *)(param_1 + k * 2 + 0x84) = D_021F7C38[k];
            k = (k + 1) & 0xff;
        } while (k < 5);
        sub_022a7a7c(param_1);
        sub_020cc7e0(6, 0);
        sub_020cc7e0(4, 1);
        sub_020cc7e0(5, 1);
        sub_022a7084(param_1, D_022AB9C0[8], 0);
        sub_022a718c(param_1, 0);
        sub_022a5a24(param_1, 2);
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        *st = 1;
        break;
    case 1:
        if (sub_0204cf44() == 0) {
            *st = 3;
            param_1[0xa6] = 0;
            *(u16 *)(param_1 + 0x62) = 0;
            sub_020cc7e0(0, 1);
            sub_020cc7e0(1, 1);
            sub_020cc7b4(0, 0);
            sub_020cc7b4(1, 2);
        }
        break;
    case 2:
        break;
    case 3:
        if (sub_022a7b78(param_1) != 0) {
            *st = 6;
        }
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        *st = 7;
        break;
    case 7:
        if (sub_0204cf44() == 0) {
            sub_022a72ac(param_1, 0);
            sub_022a73c4(param_1, 0);
            *(u16 *)(param_1 + 0x8e) = *(u16 *)(param_1 + 0x8e) + 1;
            *st = 2;
        }
        break;
    }
    sub_020cc61c();
}
