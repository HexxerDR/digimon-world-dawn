#include "types.h"

typedef struct {
    u16 h0;
    u16 pad2;
    s32 w4;
    s32 w8;
} Ov13State542C;

extern Ov13State542C data_022AB9C0;

void sub_020603f0(void);
u32 sub_02030698(u32);
u16 sub_02060a74(u16, s16, s16, u16);
u8 *sub_02062370(u16);
void sub_02061a00(u16, s32);
void sub_02066c44(u16);
void sub_02062b9c(u8 *, s32);
void sub_02061d5c(u16);
void sub_02060524(void);

void func_ov13_022A542C(u8 *p)
{
    u16 st;
    u8 *r5;
    u16 t;

    st = *(u16 *)(p + 0xaa);
    switch (st) {
    case 0:
        sub_020603f0();
        t = (u16)sub_02030698(*(u32 *)(*(u8 **)(p + 0x5c) + 4));
        data_022AB9C0.h0 = sub_02060a74(t, -32, 0xb4, 0);
        r5 = sub_02062370(data_022AB9C0.h0);
        *(u16 *)(r5 + 0x84) = 0;
        sub_02061a00(data_022AB9C0.h0, 0x70);
        sub_02066c44(data_022AB9C0.h0);
        sub_02062b9c(r5, 0xa);
        data_022AB9C0.w4 = -32;
        *(u16 *)(p + 0xaa) += 1;
        break;
    case 1:
        if (data_022AB9C0.w4 <= 0x80) {
            data_022AB9C0.w4 += 2;
            r5 = sub_02062370(data_022AB9C0.h0);
            *(u16 *)(r5 + 2) = (u16)data_022AB9C0.w4;
        } else {
            sub_02062b9c(sub_02062370(data_022AB9C0.h0), 0xf);
            *(u16 *)(p + 0xaa) += 1;
            data_022AB9C0.w8 = 0;
        }
        break;
    case 2:
        data_022AB9C0.w8 += 1;
        if (data_022AB9C0.w8 > 6) {
            sub_02062b9c(sub_02062370(data_022AB9C0.h0), 0xd);
            *(u16 *)(p + 0xaa) += 1;
            data_022AB9C0.w8 = 0;
        }
        break;
    case 3:
        data_022AB9C0.w8 += 1;
        if (data_022AB9C0.w8 > 6) {
            sub_02062b9c(sub_02062370(data_022AB9C0.h0), 8);
            *(u16 *)(p + 0xaa) += 1;
            data_022AB9C0.w8 = 0;
        }
        break;
    case 4:
        data_022AB9C0.w8 += 1;
        if (data_022AB9C0.w8 > 6) {
            sub_02062b9c(sub_02062370(data_022AB9C0.h0), 8);
            *(u16 *)(p + 0xaa) += 1;
            data_022AB9C0.w8 = 0;
        }
        break;
    case 5:
        data_022AB9C0.w8 += 1;
        if (data_022AB9C0.w8 > 6) {
            sub_02062b9c(sub_02062370(data_022AB9C0.h0), 0x11);
            *(u16 *)(p + 0xaa) += 1;
            data_022AB9C0.w8 = 0;
        }
        break;
    case 6:
        data_022AB9C0.w8 += 1;
        if (data_022AB9C0.w8 > 0x50) {
            sub_02062b9c(sub_02062370(data_022AB9C0.h0), 0xa);
            *(u16 *)(p + 0xaa) += 1;
        }
        break;
    case 7:
        if (data_022AB9C0.w4 <= 0x110) {
            data_022AB9C0.w4 += 2;
            r5 = sub_02062370(data_022AB9C0.h0);
            *(u16 *)(r5 + 2) = (u16)data_022AB9C0.w4;
        } else {
            data_022AB9C0.w4 = -32;
            *(u16 *)(p + 0xaa) = 1;
        }
        break;
    case 100:
        sub_02061d5c(data_022AB9C0.h0);
        sub_02060524();
        *(u16 *)(p + 0xaa) += 1;
        break;
    default:
        break;
    }
}
