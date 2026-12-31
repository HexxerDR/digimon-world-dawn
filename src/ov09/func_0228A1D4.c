#include "types.h"

typedef struct Status0228A1D4 {
    u8 pad0[0x54];
    u16 opened;         /* 0x54: bit n = window n exists */
    s8 font[0x10];      /* 0x56 */
    u8 window[0x10];    /* 0x66 */
    u8 pad76[0xA];
    u8 pad80[8];
    u16 top;            /* 0x88: first visible row */
} Status0228A1D4;

typedef struct WindowParam0228A1D4 {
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
} WindowParam0228A1D4;

extern u8 data_0228F9E0[] __attribute__((aligned(4)));

s8 sub_0204e8d4(s32 a, s32 b, s8 c);
u8 sub_0204f510(WindowParam0228A1D4 *param);
void sub_0204fe74(u8 win, s32 x, s32 y, s32 w, s32 h, u16 a);
u16 *sub_0203d714(void *file, s32 idx);
void sub_02051a04(u8 win, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, s32 a, s32 b, s32 c, s32 d);

void func_ov09_0228A1D4(Status0228A1D4 *p, s32 mode)
{
    WindowParam0228A1D4 param;
    u32 k = 7;
    s32 zero = 0;

    if ((p->opened & 0x80) == 0) {
        p->opened |= 0x80;
        p->font[k] = sub_0204e8d4(0xb2, -1, zero);
        param.unk0 = 0;
        param.x = 0;
        param.y = 5;
        param.font = p->font[k];
        param.w = 0;
        param.h = 5;
        param.unk18 = 8;
        param.unk1C = 10;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0xa0;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    if (mode == 0) {
        sub_02051a04(p->window[k], 2, 1, 5, 2, sub_0203d714(data_0228F9E0, 0x17), 0xa, 2, 3, 2, 0);
        sub_02051a04(p->window[k], 2, 3, 5, 2, sub_0203d714(data_0228F9E0, 0x18), 0x1a, 2, 3, 2, 0);
        sub_02051a04(p->window[k], 2, 5, 5, 2, sub_0203d714(data_0228F9E0, 0x19), 0x2a, 2, 3, 2, 0);
    } else if (mode == 1) {
        sub_02051a04(p->window[k], 2, 1, 5, 2, sub_0203d714(data_0228F9E0, 0x1a), 0xa, 2, 3, 2, 0);
        sub_02051a04(p->window[k], 2, 3, 5, 2, sub_0203d714(data_0228F9E0, 0x1b), 0x1a, 2, 3, 2, 0);
        sub_02051a04(p->window[k], 2, 5, 5, 2, sub_0203d714(data_0228F9E0, 0x19), 0x2a, 2, 3, 2, 0);
    }
}