#include "types.h"
#include "nitro_hwreg.h"

extern u16 data_021F7C38[];
extern u16 data_022AB1E0[];
extern u16 data_022AB1F0[];
extern u8 data_022AB708[];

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
u8 *sub_02032e4c(u16);

void func_ov13_022A4CA0(u8 *p, u8 *a1)
{
    s32 i;
    u8 ui;
    u8 cu;

    *(u8 **)(p + 0x5c) = a1;
    *(u16 *)(p + 0x60) = 0;
    *(u16 *)(p + 0x82) = 0;
    *(u16 *)(p + 0x8e) = 0;
    *(u16 *)(p + 0xa2) = 0;

    ui = 0;
    do {
        *(u16 *)(p + 0x66 + ui * 2) = data_021F7C38[ui];
        ui++;
    } while (ui < 4);

    for (cu = *(u8 *)(p + 0xa5) = 0; cu < 4; cu++) {
        if (*(u16 *)(*(u8 **)(p + 0x5c) + 0x54 + cu * 2) != 0xffff) {
            *(u8 *)(p + 0xa5) = *(u8 *)(p + 0xa5) + 1;
        }
    }

    for (cu = *(u8 *)(p + 0xa4) = 0; cu < 4; cu++) {
        if (*(u16 *)(p + 0x66 + cu * 2) != 0xffff) {
            *(u8 *)(p + 0xa4) = *(u8 *)(p + 0xa4) + 1;
        }
    }

    ui = 0;
    do {
        data_022AB1E0[ui] = (u16)(ui + 0x1c);
        ui++;
    } while (ui < 8);

    sub_0202eb88(0xd);
    {
        u16 *reg = (u16 *)REG_POWCNT_ADDR;
        u16 v = *reg;
        v &= ~0x8000;
        *reg = v;
    }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);

    i = 0;
    do {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
        i++;
    } while (i < 4);

    sub_0207f158(p + 0x1c, 0x59, 3, 0xd);
    sub_0207f194(p + 0x34, 0x59, 3, 0xd);
    *(s32 *)(p + 0x4c) = sub_0204d1b0(0xd2, 0xe, 6, 1, 0x2710);
    *(s32 *)(p + 0x54) = sub_0204d180(0xd2, 0xe, 6, 1, 0x2710);
    *(u8 *)(p + 0x9f) = sub_0204ef08(2, -1, 0xe);
    *(u8 *)(p + 0x9e) = sub_0204edbc(2, -1, 0xe);
    sub_0204e848(0, 1);
    sub_0204e82c(1, 2);

    ui = 0;
    do {
        if (*(u16 *)(p + 0x66 + ui * 2) != 0xffff) {
            u8 *m = sub_02032e4c(*(u16 *)(p + 0x66 + ui * 2));
            *(u16 *)(data_022AB708 + ((u16)(ui + 0x1c) << 4)) = data_022AB1F0[m[4]];
        }
        if (*(u16 *)(*(u8 **)(p + 0x5c) + 0x54 + ui * 2) != 0xffff) {
            u8 *m = sub_02032e4c(*(u16 *)(*(u8 **)(p + 0x5c) + 0x54 + ui * 2));
            *(u16 *)(data_022AB708 + ((u16)(ui + 0x20) << 4)) = data_022AB1F0[m[4]];
        }
        ui++;
    } while (ui < 4);

    sub_020cc4c8((u32)data_022AB708, 0x2a);
}



