#include "types.h"

typedef struct Status0228E9DC {
    u8 pad0[0x54];
    u16 opened;         /* 0x54: bit n = window n exists */
    s8 font[0x10];      /* 0x56 */
    u8 window[0x10];    /* 0x66 */
    u8 pad76[0xA];
    u8 pad80[8];
    u16 top;            /* 0x88: first visible row */
} Status0228E9DC;

typedef struct WindowParam0228E9DC {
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
} WindowParam0228E9DC;

typedef struct Record0228E9DC {
    u8 pad0[2];
    u8 level;           /* 0x02 */
    u8 rank;            /* 0x03 */
} Record0228E9DC;

extern u8 data_0228F9E0[] __attribute__((aligned(4)));

Record0228E9DC *sub_02032ccc(u32 id);
s8 sub_0204e95c(s32 a, s32 b, s8 c);
u8 sub_0204f510(WindowParam0228E9DC *param);
void sub_0204fe74(u8 win, s32 x, s32 y, s32 w, s32 h, u16 a);
u16 *sub_0203d528(s16 id);
u16 *sub_0203d5d0(s16 id);
u16 *sub_0203d714(void *file, s32 idx);
void sub_0203d86c(u32 value, s32 digits, u16 *dst, s32 a);
void sub_02051724(u8 win, s32 x, s32 y, s32 w, s32 h, u16 *str, u16 tile, s32 a, s32 b);
void sub_020cc7e0(u16 id, s32 on);
void sub_020cc7b4(u16 id, u16 a);

void func_ov09_0228E9DC(Status0228E9DC *p, u32 id)
{
    WindowParam0228E9DC param;
    u16 str[10];
    u16 *name;
    Record0228E9DC *rec = sub_02032ccc(id);
    u32 k = 5;
    u16 tile;
    s32 font = 3;

    if ((p->opened & 0x20) == 0) {
        p->opened |= 0x20;
        p->font[k] = sub_0204e95c(0x66, -1, font);
        param.unk0 = 1;
        param.x = 0x10;
        param.y = 4;
        param.font = p->font[k];
        param.w = 0x10;
        param.h = 0;
        param.unk18 = 0xf;
        param.unk1C = 0x11;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0x180;
        param.tile = 0;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    tile = 0;
    sub_02051724(p->window[k], 3, 1, 10, 2, sub_0203d528(id), tile * 2, 2, 0x80);
    tile += 0x14;
    sub_02051724(p->window[k], 1, 3, 13, 8, sub_0203d5d0(id), tile * 2, 2, 0x80);
    tile += 0x68;
    if (rec->rank < 8) {
        name = sub_0203d714(data_0228F9E0, rec->rank + 0x41);
    } else {
        name = sub_0203d714(data_0228F9E0, 0x49);
    }
    sub_02051724(p->window[k], 2, 0xe, 6, 2, name, tile * 2, 2, 0x80);
    tile += 12;
    sub_0203d86c(rec->level, 2, &str[3], 0);
    str[0] = 0xb;
    str[1] = 0x2b;
    str[2] = 0x35;
    str[5] = 0x1b;
    str[6] = 0xffff;
    sub_02051724(p->window[k], 8, 0xe, 6, 2, str, tile * 2, 2, 0x80);

    sub_020cc7e0(15, 1);
    if (id < 0xb1) {
        sub_020cc7b4(15, 0);
    } else if (id < 0xeb) {
        sub_020cc7b4(15, 1);
    } else {
        sub_020cc7b4(15, 2);
    }
    if (rec->rank < 8) {
        sub_020cc7e0(16, 1);
        sub_020cc7b4(16, rec->rank);
    } else {
        sub_020cc7e0(16, 0);
    }
}