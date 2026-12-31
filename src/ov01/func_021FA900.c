#include "types.h"

extern u32 DAT_02209888[];
extern u32 DAT_0220A788[];
extern u32 DAT_0220DEC8[];
extern u32 DAT_0220B688[];
extern u8 DAT_02208E78[];
extern u8 DAT_02208468[];
extern u8 DAT_02207692[];
extern s8 DAT_0221A8AC[];
extern s8 DAT_0221A808[];
extern u32 DAT_02210708[];
extern u32 DAT_02215788[];
extern u8 DAT_02207B9A[];
extern u32 DAT_022081E4[];
extern u8 DAT_02207A58[];
extern u32 DAT_02207CDC[];
extern u16 DAT_02207916[];
extern u16 DAT_022077D4[];
extern u8 DAT_02207550[];
extern u8 DAT_02207540[];

s32 sub_0207d864(s32);
void sub_0207d83c(s32);
void sub_0201a154(void *, s32, s32);

void func_ov01_021FA900(void)
{
    if (sub_0207d864(6) != 0) {
        return;
    }
    sub_0207d83c(6);
    __clear(DAT_02209888, 0xf00);
    __clear(DAT_0220A788, 0xf00);
    __clear(DAT_0220DEC8, 0x2840);
    __clear(DAT_0220B688, 0x2840);
    sub_0201a154(DAT_02208E78, -1, 0xa10);
    sub_0201a154(DAT_02208468, -1, 0xa10);
    sub_0201a154(DAT_02207692, 0, 0x142);
    sub_0201a154(DAT_0221A8AC, -1, 0xa1);
    sub_0201a154(DAT_0221A808, -1, 0xa1);
    __clear(DAT_02210708, 0x5080);
    __clear(DAT_02215788, 0x5080);
    sub_0201a154(DAT_02207B9A, 0, 0x142);
    __clear(DAT_022081E4, 0x284);
    sub_0201a154(DAT_02207A58, 0, 0x142);
    __clear(DAT_02207CDC, 0x284);
    __clear(DAT_02207CDC, 0x284);
    sub_0201a154(DAT_02207916, 0xff, 0x142);
    sub_0201a154(DAT_022077D4, 0xff, 0x142);
    sub_0201a154(DAT_02207550, 0, 0x142);
    *(u32 *)(DAT_02207540 + 8) = 0;
    *(u32 *)(DAT_02207540 + 0xc) = 0;
    *(u16 *)(DAT_02207540 + 4) = 0;
    *(u16 *)(DAT_02207540 + 2) = 0;
    DAT_02207540[0] = 0;
}
