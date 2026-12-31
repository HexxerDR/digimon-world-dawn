#include "types.h"

typedef struct Digimon0228B260 {
    u8 pad0[0x78];
} Digimon0228B260;

typedef struct Status0228B260 {
    u8 pad0[0x54];
    u16 opened;         /* 0x54: bit n = window n exists */
    s8 font[0x10];      /* 0x56 */
    u8 window[0x10];    /* 0x66 */
    u8 pad76[0xA];
    u16 slot;           /* 0x80 */
} Status0228B260;

typedef struct WindowParam0228B260 {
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
} WindowParam0228B260;

extern u8 g_021391FC[] __attribute__((aligned(4)));
extern u8 g_0228F9E0[];
extern s32 g_0228F0B0[];
extern s32 g_0228F064[];

s8 sub_0204e8d4(s32 a, s32 b, s8 c);
u8 sub_0204f510(WindowParam0228B260 *param);
void sub_0204fe74(u8 win, s32 x, s32 y, s32 w, s32 h, u16 a);
u16 *sub_0203d714(void *file, s32 idx);
void sub_02051a04(u8 win, s32 x, u16 y, s32 w, s32 h, u16 *str, s32 tile, s32 a, s32 b, s32 c, s32 d);
void sub_0203d86c(s32 value, s32 digits, u16 *dst, s32 a);
s32 sub_020cd5dc(Digimon0228B260 *mon);
s32 sub_020cd310(Digimon0228B260 *mon, s32 a);
s32 sub_020cda6c(Digimon0228B260 *mon);

void func_ov09_0228B260(Status0228B260 *p)
{
    WindowParam0228B260 param;
    u16 str[10];
    s32 ofs;
    u8 *mons;
    u32 k = 10;
    s32 zero = 0;
    s32 rank;

    if ((p->opened & 0x400) == 0) {
        p->opened |= 0x400;
        p->font[k] = sub_0204e8d4(0xb2, -1, zero);
        param.unk0 = 0;
        param.x = 5;
        param.y = 7;
        param.font = p->font[k];
        param.w = 5;
        param.h = 0x1d;
        param.unk18 = 0x16;
        param.unk1C = 10;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x1b8;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    sub_02051a04(p->window[k], 2, 1, 10, 2, sub_0203d714(g_0228F9E0, 0x2c), 0x1a, 0, 3, 2, 0);
    sub_02051a04(p->window[k], 2, 3, 10, 2, sub_0203d714(g_0228F9E0, 0x2d), 0x46, 0, 3, 2, 0);
    sub_02051a04(p->window[k], 2, 5, 8, 2, sub_0203d714(g_0228F9E0, 0x2e), 0x72, 0, 3, 2, 0);
    sub_02051a04(p->window[k], 2, 7, 9, 2, sub_0203d714(g_0228F9E0, 0x38), 0x9e, 0, 3, 2, 0);

    mons = g_021391FC;
    ofs = p->slot * 0x78;
    if (sub_020cd5dc((Digimon0228B260 *)(mons + ofs)) < 8 && sub_020cd310((Digimon0228B260 *)(mons + ofs), 0) != 0) {
        sub_0203d86c(g_0228F0B0[sub_020cd5dc((Digimon0228B260 *)(mons + ofs)) - 4], 7, str, 0);
        str[7] = 0x5c;
        str[8] = 0xffff;
        sub_02051a04(p->window[k], 12, 5, 8, 2, str, 0x82, 0, 3, 2, 8);
    } else if (sub_020cd5dc((Digimon0228B260 *)(mons + ofs)) == 8) {
        str[0] = 0;
        str[1] = 0;
        str[2] = 0;
        str[3] = 0;
        str[4] = 0;
        str[5] = 0x2c;
        str[6] = 0x20;
        str[7] = 0x37;
        str[8] = 0xffff;
        sub_02051a04(p->window[k], 12, 5, 8, 2, str, 0x82, 0, 3, 2, 8);
    } else {
        str[0] = 0;
        str[1] = 0;
        str[2] = 0;
        str[3] = 0;
        str[4] = 0x18;
        str[5] = 0x18;
        str[6] = 0x18;
        str[7] = 0x18;
        str[8] = 0xffff;
        sub_02051a04(p->window[k], 12, 5, 8, 2, str, 0x82, 0, 3, 2, 8);
    }

    rank = sub_020cda6c((Digimon0228B260 *)(mons + ofs));
    if (rank == 0x20) {
        str[0] = 0;
        str[1] = 0;
        str[2] = 0;
        str[3] = 0;
        str[4] = 0;
        str[5] = 0x2c;
        str[6] = 0x20;
        str[7] = 0x37;
        str[8] = 0xffff;
    } else if (sub_020cd310((Digimon0228B260 *)(mons + ofs), 1) == 0) {
        str[0] = 0;
        str[1] = 0;
        str[2] = 0;
        str[3] = 0;
        str[4] = 0x18;
        str[5] = 0x18;
        str[6] = 0x18;
        str[7] = 0x18;
        str[8] = 0xffff;
    } else if (rank == 8) {
        sub_0203d86c(g_0228F064[0], 7, str, 0);
        str[7] = 0x5c;
        str[8] = 0xffff;
    } else if (rank == 0x10) {
        sub_0203d86c(g_0228F064[1], 7, str, 0);
        str[7] = 0x5c;
        str[8] = 0xffff;
    } else if (rank == 0x18) {
        sub_0203d86c(g_0228F064[2], 7, str, 0);
        str[7] = 0x5c;
        str[8] = 0xffff;
    } else {
        str[0] = 0;
        str[1] = 0;
        str[2] = 0;
        str[3] = 0;
        str[4] = 0x18;
        str[5] = 0x18;
        str[6] = 0x18;
        str[7] = 0x18;
        str[8] = 0xffff;
    }
    sub_02051a04(p->window[k], 12, 7, 8, 2, str, 0xb2, 0, 3, 2, 8);
}