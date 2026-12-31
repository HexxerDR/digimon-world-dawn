#include "types.h"
#include "ov13_m.h"

void sub_020cc7e0(u16, s32);
void sub_020cc7b4(u16, u16);
void sub_022a8a1c(u8 *, u16, s32);
void sub_022a8b24(u8 *, s32);
void sub_0202e000(s32, s32, s32);
void sub_0202e088(s32, s32, s32);
s32 sub_0204cf44(void);
s32 sub_022a94b4(u8 *);
void func_ov13_022A5EA4(u8 *);
void sub_0202e110(u16, s32, s32);
void sub_0202e1bc(u16, s32, s32);
void sub_022a9334(u8 *, s32);
void sub_022a93c0(u8 *, s32);
void sub_020cc61c(void);
typedef struct { u16 a; u8 pad[0x12]; } Ent22ABA0C;
extern Ent22ABA0C D_022ABA0C[];


void func_ov13_022A8898(u8 *param_1)
{
    switch (*(u16 *)(param_1 + 0x60)) {
    case 0:
        sub_020cc7e0(4, 1);
        sub_020cc7e0(5, 1);
        sub_020cc7e0(0, 1);
        sub_020cc7b4(0, 0);
        sub_020cc7e0(1, 1);
        sub_020cc7b4(1, 2);
        sub_022a8a1c(param_1, D_022ABA0C[param_1[0x90]].a, 0);
        sub_022a8b24(param_1, 0);
        *(u16 *)(param_1 + 0x60) = 2;
        break;
    case 1:
        break;
    case 2:
        *(u16 *)(param_1 + 0x60) = 3;
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        break;
    case 3:
        if (sub_0204cf44() == 0) {
            *(u16 *)(param_1 + 0x60) = 4;
        }
        break;
    case 4:
        if (sub_022a94b4(param_1) != 0) {
            *(u16 *)(param_1 + 0x60) = 5;
            func_ov13_022A5EA4(param_1);
        }
        break;
    case 5:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        *(u16 *)(param_1 + 0x60) = 6;
        break;
    case 6:
        if (sub_0204cf44() == 0) {
            sub_022a9334(param_1, 0);
            sub_022a93c0(param_1, 0);
            *(u16 *)(param_1 + 0x8e) = *(u16 *)(param_1 + 0x8e) + 1;
            *(u16 *)(param_1 + 0x60) = 2;
        }
        break;
    }
    sub_020cc61c();
}
