#include "types.h"
#include "ov00_t.h"

typedef struct { u16 a; u16 b; u16 c; u16 d; } R8;
extern u8 D_022066DC[];
extern s32 func_ov00_021FAC88(void);
extern void sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern void sub_0204fda8(u8, s32, s32, s32, s32, s32);
extern void sub_02050304(u8, s32, s16, s16);
extern void sub_021fd390(u8, s16);
extern void sub_0204ff5c(u8, s32, R8, s32, s32);
extern s32 sub_0203d440(s16);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern void sub_02050368(u8, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_021fcc40(u8, s32, s32, s32);

void func_ov00_021FC908(u8 a, s32 mode, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7)
{
    R8 u1;
    R8 u0;
    s16 sel;
    s32 i;
    u1 = *(R8 *)(D_022066DC + 0x30);
    u0 = *(R8 *)(D_022066DC + 0x28);
    sel = func_ov00_021FAC88();
    sub_0204fbdc(a);
    sub_0204fe74(a, -1, -1, -1, -1, 0xffff);
    sub_0204fda8(a, -1, -1, -1, -1, 0xffff);
    for (i = 0; i < 0xf; i++) {
        sub_02050304(a, i, 999, 999);
    }
    switch (mode) {
    case 0:
        sub_021fd390(a, sel);
        sub_02050304(a, 4, 0x10, 0xc0);
        sub_02050304(a, 5, 0xb2, 0xa0);
        return;
    case 1:
        sub_0204ff5c(a, -1, u1, 0, 1);
        sub_02051724(a, 1, 3, 0x1e, 2, (void *)sub_0203d440(0x23b6), 0, 2, 0x84);
        sub_02050304(a, 3, 0x38, 0xc0);
        sub_02050304(a, 4, 0x10, 0xc0);
        sub_02050304(a, 1, 0x80, 0x48);
        sub_02050368(a, 1, 1);
        sub_02050304(a, 2, 0x80, 0x66);
        if (sel != -1) {
            sub_02050368(a, 2, 2);
        } else {
            sub_02050368(a, 2, 4);
        }
        return;
    case 2:
        sub_0204ff5c(a, -1, u0, 0, 0);
        sub_02051724(a, 1, 1, 0x1e, 4, (void *)sub_0203d440(0x23c6), 0, 2, 0x84);
        sub_02050304(a, 3, 0x38, 0xc0);
        sub_02050304(a, 4, 0x10, 0xc0);
        sub_02050304(a, 5, 0xb2, 0xa0);
        sub_021fcc40(a, p3, p5, p7);
        return;
    case 3:
        sub_0204ff40(a);
    default:
        return;
    }
}
