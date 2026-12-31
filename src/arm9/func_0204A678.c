#include "types.h"

typedef struct {
    u16 h0;
    u8 pad2[2];
    u16 *w4;
    s32 w8;
    u8 padc[8];
    u16 h14;
    u8 pad16[2];
} Blk6;

typedef struct {
    u8 pad0[6];
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
} R0204A678;

typedef struct {
    s16 w;
    s16 h;
} Lim0204A678;

extern Lim0204A678 g_arm9_0211E0E8[];
extern u16 *sub_0204ad28(s16, s16, s16, s16, R0204A678 *);
extern s32 sub_0204b078(s32, s16, s16);
extern void sub_02049f5c(Blk6 *);

/* Uploads the visible part of a tile map row by row. Every map starts with two halfwords before the tiles. */
u16 *func_arm9_0204A678(R0204A678 *o, s32 p2, s32 t)
{
    Blk6 blk;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 limw;
    s16 limh;
    u16 *map;
    s16 first;
    s16 rest;
    s32 i;

    limw = g_arm9_0211E0E8[t].w;
    limh = g_arm9_0211E0E8[t].h;
    if (o->h6 < 0) {
        x = 0;
        w = o->he + o->h6;
    } else {
        x = o->h6;
        w = o->he;
    }
    if (o->h8 < 0) {
        y = 0;
        h = o->h10 + o->h8;
    } else {
        y = o->h8;
        h = o->h10;
    }
    if (x + w > limw) {
        w = limw - x;
    }
    if (y + h > limh) {
        h = limh - y;
    }
    if (x >= limw || y >= limh) {
        return 0;
    }
    if (x + w < 0 || y + h < 0) {
        return 0;
    }
    if (w < 1 || h < 1) {
        return 0;
    }
    map = sub_0204ad28(o->ha + (x - o->h6), o->hc + (y - o->h8), w, h, o);
    if (x < 0x20 && x + w > 0x20) {
        first = 0x20 - x;
        rest = w - first;
    } else {
        first = w;
        rest = 0;
    }
    for (i = 0; i < h; i++) {
        blk.h0 = 2;
        blk.w4 = map + i * w + 2;
        blk.w8 = p2 + sub_0204b078(t, x, y + i);
        blk.h14 = first * 2;
        sub_02049f5c(&blk);
        if (rest != 0) {
            blk.h0 = 2;
            blk.w4 = map + i * w + first + 2;
            blk.w8 = p2 + sub_0204b078(t, x + first, y + i);
            blk.h14 = rest * 2;
            sub_02049f5c(&blk);
        }
    }
    return map;
}
