#include "types.h"

typedef struct Status0228A4EC {
    u8 pad0[0x54];
    u16 opened;         /* 0x54: bit n = window n exists */
    s8 font[0x10];      /* 0x56 */
    u8 window[0x10];    /* 0x66 */
    u8 pad76[0xA];
    u8 pad80[8];
    u16 top;            /* 0x88: first visible row */
} Status0228A4EC;

typedef struct WindowParam0228A4EC {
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
} WindowParam0228A4EC;

typedef struct Save0228A4EC {
    u8 pad0[0x244];
    u32 money;          /* 0x244 */
} Save0228A4EC;

extern Save0228A4EC data_021357C8;
extern u8 data_0228F9E0[] __attribute__((aligned(4)));

s8 sub_0204e8d4(s32 a, s32 b, s8 c);
u8 sub_0204f510(WindowParam0228A4EC *param);
void sub_0204fe74(u8 win, s32 x, s32 y, s32 w, s32 h, u16 a);
void sub_020cc7e0(u16 id, s32 on);
void sub_020cc7b4(u16 id, u16 a);
u16 *sub_0203d714(void *file, s32 idx);
void sub_0203d86c(u32 value, s32 digits, u16 *dst, s32 a);
void sub_02051a04(u8 win, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, s32 a, s32 b, s32 c, s32 d);

void func_ov09_0228A4EC(Status0228A4EC *p, s32 mode)
{
    WindowParam0228A4EC param;
    u16 str[10];
    u32 k = 8;
    s32 font = 0;

    if ((p->opened & 0x100) == 0) {
        p->opened |= 0x100;
        p->font[k] = sub_0204e8d4(0xb2, -1, font);
        param.unk0 = 0;
        param.x = 0;
        param.y = 0;
        param.font = p->font[k];
        param.w = 0;
        param.h = 0;
        param.unk18 = 0x20;
        param.unk1C = 5;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x140;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    if (mode == 0) {
        sub_020cc7e0(2, 1);
        sub_020cc7b4(2, 6);
    } else if (mode == 1) {
        sub_020cc7e0(2, 1);
        sub_020cc7b4(2, 7);
    } else if (mode == 2) {
        sub_020cc7e0(2, 1);
        sub_020cc7b4(2, 0);
    } else if (mode == 3) {
        sub_020cc7e0(2, 1);
        sub_020cc7b4(2, 1);
    }

    sub_02051a04(p->window[k], 0x12, 2, 6, 2, sub_0203d714(data_0228F9E0, 0x2b), 0, font + 1, 12, 2, 0);
    sub_0203d86c(data_021357C8.money, 7, str, 0);
    str[7] = 0x5c;
    str[8] = 0xffff;
    sub_02051a04(p->window[k], 0x17, 2, 8, 2, str, 0x57, font + 1, 12, 2, 0);
}