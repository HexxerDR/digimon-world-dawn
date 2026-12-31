#include "types.h"

extern u8 data_02296D70[];

extern s32 sub_020306DC(s32);
extern s16 *sub_0208020C(u16);
extern void sub_021FC7D0(u16, s32, s32, s32, s32, s32, s32, s32, s32);
extern s16 *sub_021FD930(s32, s32);
extern void sub_021FD8F4(s32, s32, s32);
extern void sub_021FEC18(s32, s32, s32);
extern void sub_021FD8BC(s32, s32, s32);

void func_ov08_02285AB4(s32 u0, s32 p1, s32 p2, s32 p3, s16 e, s16 f, s16 h)
{
    s32 r;
    s16 *ptr;

    if (data_02296D70[3] != 0) {
        if (p1 != -1) {
            r = sub_020306DC(p1);
            ptr = sub_0208020C((u16)r);
            if (data_02296D70[2] == 0) {
                sub_021FC7D0((u16)r, p3 + ptr[1], e + ptr[2], 0, 0, 0, 0, 0, 0x40);
            } else {
                sub_021FC7D0((u16)r, p3 + ptr[1], e + ptr[2], 0, 0, 0, 0, 0, 0);
            }
            *(s32 *)(data_02296D70 + 8) = (s32)sub_021FD930(0, 0);
            data_02296D70[1] |= 2;
        }
        if (p2 != -1) {
            r = sub_020306DC(p2);
            ptr = sub_0208020C((u16)r);
            if (data_02296D70[2] == 0) {
                sub_021FC7D0((u16)r, f + ptr[1], h + ptr[2], 1, 1, 0, 0, 0, 0x40);
            } else {
                sub_021FC7D0((u16)r, f + ptr[1], h + ptr[2], 1, 1, 0, 0, 0, 0);
            }
            *(s32 *)(data_02296D70 + 0x1C) = (s32)sub_021FD930(1, 0);
            data_02296D70[1] |= 4;
        }
        data_02296D70[3] = 0;
    }

    if (p1 != -1) {
        if (data_02296D70[2] == 0) {
            sub_021FD8F4(0, 0x10, 0x40);
            sub_021FEC18(0, 0, 0x40);
        } else {
            sub_021FD8F4(0, 0x10, 0);
            sub_021FEC18(0, 0, 0);
        }
    } else {
        if (data_02296D70[2] == 0) {
            sub_021FD8BC(0, 0x10, 0x40);
        } else {
            sub_021FD8BC(0, 0x10, 0);
        }
    }

    if (p2 != -1) {
        if (data_02296D70[2] == 0) {
            sub_021FD8F4(1, 0x10, 0x40);
            sub_021FEC18(1, 0, 0x40);
        } else {
            sub_021FD8F4(1, 0x10, 0);
            sub_021FEC18(1, 0, 0);
        }
    } else {
        if (data_02296D70[2] == 0) {
            sub_021FD8BC(1, 0x10, 0x40);
        } else {
            sub_021FD8BC(1, 0x10, 0);
        }
    }
}
