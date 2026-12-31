#include "types.h"
#include "ov13_m.h"
#include "nitro_hwreg.h"
extern u8 data_ov013_022ab4a8[];

void sub_0202eb88(s32);
void sub_02049d94(s32, s32, s32, s32);
void sub_02049e24(s32, s32, s32, s32);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s16, s16);
void sub_0207f158(u8 *, s32, s32, s32);
void sub_0207f194(u8 *, s32, s32, s32);
s32 sub_0204d1b0(s16, s16, s16, s32, s32);
s32 sub_0204d180(s16, s16, s16, s32, s32);
u8 sub_0204ef08(s32, s32, s32);
u8 sub_0204edbc(s32, s32, s32);
void sub_0204e848(s32, s32);
void sub_0204e82c(s32, s32);
void sub_020cc4c8(u32, s32);
void func_ov13_022A8544(void);

void func_ov13_022A6D18(u8 *param_1, s32 param_2, s32 param_3, s32 param_4)
{
    s32 i;
    u16 *reg;
    *(u16 *)(param_1 + 0x60) = 0;
    *(u16 *)(param_1 + 0x8e) = 0;
    *(u16 *)(param_1 + 0xa2) = 0;
    sub_0202eb88(0xd);
    reg = (u16 *)REG_POWCNT_ADDR;
    { u16 t = *reg; t &= ~0x8000; *reg = t; }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    i = 0;
    do {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
        i++;
    } while (i < 4);
    sub_0207f158(param_1 + 0x1c, 0x59, 3, 0xd);
    sub_0207f194(param_1 + 0x34, 0x59, 3, 0xd);
    *(s32 *)(param_1 + 0x4c) = sub_0204d1b0(0xd2, 0xe, 6, 1, 0x2710);
    *(s32 *)(param_1 + 0x54) = sub_0204d180(0xd2, 0xe, 6, 1, 0x2710);
    param_1[0x9f] = sub_0204ef08(2, -1, 0xe);
    param_1[0x9e] = sub_0204edbc(2, -1, 0xe);
    sub_0204e848(0, 1);
    sub_0204e82c(0, 1);
    sub_020cc4c8((u32)data_ov013_022ab4a8, 0x26);
    param_1[0xa6] = 0;
    func_ov13_022A8544();
}
