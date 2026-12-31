#include "types.h"

typedef struct Status0228D130 {
    u8 pad0[0x54];
    u16 opened;         /* 0x54: bit n = window n exists */
    s8 font[0x10];      /* 0x56 */
    u8 window[0x10];    /* 0x66 */
    u8 pad76[0xA];
    u8 pad80[8];
    u16 top;            /* 0x88: first visible row */
} Status0228D130;

typedef struct WindowParam0228D130 {
    u16 unk0;           /* 0x00 */
    s32 x;              /* 0x04 */
    s32 y;              /* 0x08 */
    s8 font;            /* 0x0C */
    s32 w;              /* 0x10 */
    s32 h;              /* 0x14 */
    s32 unk18;          /* 0x18 */
    s32 unk1C;          /* 0x1C */
    u16 unk20;          /* 0x20 */
    u16 unk22;          /* 0x22 */
    u16 unk24;          /* 0x24 */
    u16 tile;           /* 0x26 */
    u16 unk28;          /* 0x28 */
    s32 unk2C;          /* 0x2C */
} WindowParam0228D130;

typedef struct Price0228D130 {
    u8 cost[12];
} Price0228D130;

typedef struct Save0228D130 {
    u8 pad0[0x244];
    u32 money;          /* 0x244 */
    u8 pad248[0x7B2C - 0x248]; /* size passed to the save checksum in 0205A928 */
} Save0228D130;

extern u16 data_022914A8[] __attribute__((aligned(4)));
extern u8 data_0228F19C[];
extern Save0228D130 data_021357C8;

s8 sub_0204e8d4(s32 a, s32 b, s8 c);
u8 sub_0204f510(WindowParam0228D130 *param);
void sub_0204fe74(u8 win, s32 x, s32 y, s32 w, s32 h, u16 a);
Price0228D130 *sub_020cea54(u16 id);
s32 sub_020ce934(u16 id);
u16 *sub_0203d714(void *file, s32 idx);
void sub_02051a04(u8 win, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, s32 a, s32 b, s32 c, s32 d);
void sub_0203d86c(u32 value, s32 digits, u16 *dst, s32 a);
void sub_020cc7e0(u16 id, s32 on);
void sub_020cc7b4(u16 id, u16 a);
void sub_020cc81c(u16 id, s16 x, s16 y);

void func_ov09_0228D130(Status0228D130 *p)
{
    WindowParam0228D130 param;
    Price0228D130 price;
    u16 str[10];
    u32 k = 13;
    s32 zero = 0;
    u32 i;
    u32 cost;
    u16 tile;
    u16 *name;
    s32 count;

    if ((p->opened & 0x2000) == 0) {
        p->opened |= 0x2000;
        p->font[k] = sub_0204e8d4(0xb2, -1, zero);
        param.unk0 = 0;
        param.x = 7;
        param.y = 5;
        param.font = p->font[k];
        param.w = 7;
        param.h = 0xf;
        param.unk18 = 0x18;
        param.unk1C = 0xe;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x150;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    tile = 0;
    for (i = 0; i < 6; i++) {
        if (data_022914A8[i + p->top] <= 0x56) {
            price = *sub_020cea54(data_022914A8[i + p->top]);
            cost = *(u32 *)price.cost;
            name = sub_0203d714(data_0228F19C, sub_020ce934(data_022914A8[i + p->top]));
            if (cost > data_021357C8.money) {
                sub_02051a04(p->window[k], 4, i * 2 + 1, 9, 2, name, tile, 0, 3, 2, 0x40);
            } else {
                sub_02051a04(p->window[k], 4, i * 2 + 1, 9, 2, name, tile, 0, 3, 2, 0);
            }
            tile += 0x12;
            sub_0203d86c(cost, 7, str, 0);
            str[7] = 0x5c;
            str[8] = 0xffff;
            if (cost > data_021357C8.money) {
                sub_02051a04(p->window[k], 12, i * 2 + 1, 8, 2, str, tile, 0, 3, 2, 0x48);
            } else {
                sub_02051a04(p->window[k], 12, i * 2 + 1, 8, 2, str, tile, 0, 3, 2, 8);
            }
            tile += 0x10;
        }
        sub_020cc7e0(i + 9, 1);
        sub_020cc7b4(i + 9, 0);
    }

    count = 0;
    for (i = 0; i < 0x30; i++) {
        if (data_022914A8[i] != 0xffff) {
            count++;
        }
    }
    if ((u32)count > 6) {
        sub_020cc7e0(8, 1);
        sub_020cc81c(8, 0xe8, p->top * 0x60 / (u32)(count - 6) + 0x28);
    }
}