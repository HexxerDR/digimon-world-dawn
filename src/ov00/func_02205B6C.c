#include "types.h"
#include "ov00_t.h"

typedef struct { u32 w; u32 h; u8 bits[1]; } Map;
typedef struct { u8 pad0[0xe]; u16 width; u16 height; } Spr;
typedef struct { s32 w; s32 h; u8 bits[1]; } Mask;
typedef struct {
    u8 pad0[2]; s16 x; u8 pad4[2]; s16 y; u8 pad8[0x16]; u16 idx; u8 pad20[9]; u8 layer;
    s16 halfW; s16 halfH; u8 pad2e[0x66]; u16 *anim; s16 *off;
} Ent;
typedef struct { u16 id; u8 pad2[6]; } Row8;
extern Map *D_02217644[4];
extern const Row8 D_020FEDDE[890];
extern Mask *D_02171408[890];
extern const Row8 D_020FEDDA[890];
extern Spr *D_021721F0[890];
extern Ent *sub_02062338(s32);

/* Marks the area under an object in its layer's bit map: by its mask if it has one, else the box of its picture.
   Twin of 0x02205E94. */
void func_ov00_02205B6C(s32 idx)
{
    Mask *src;
    s32 n;
    s32 x;
    s32 u;
    s32 x1;
    Map *map;
    u8 *bits;
    u32 id;
    s32 y0, y, y1, x0, w;
    s32 base;
    s32 row;
    Ent *e;
    s32 rect[4]; /* middle and half sizes, as 0x022059D4 takes them */

    e = sub_02062338(idx);
    map = D_02217644[e->layer];
    if (map == 0) {
        return;
    }
    id = D_020FEDDE[e->idx].id;
    switch (*e->anim) {
    case 0: n = 8; break;
    case 1: n = 0x10; break;
    case 2: n = 0x20; break;
    case 3: n = 0x40; break;
    case 4: n = 0x10; break;
    case 5: n = 0x20; break;
    case 6: n = 0x20; break;
    case 7: n = 0x40; break;
    case 8: n = 8; break;
    case 9: n = 8; break;
    case 10: n = 0x10; break;
    case 11: n = 0x20; break;
    default: n = 8; break;
    }
    if (id != 0xffff && (src = D_02171408[id]) != 0) {
        x0 = e->x - e->off[0];
        y0 = e->y - e->off[1];
        bits = src->bits;
        x1 = x0 + n;
        y1 = y0 + src->h;
        w = (u16)map->w;
        if (x0 < 0) {
            x0 = 0;
        }
        if (y0 < 0) {
            y0 = 0;
        }
        if (x1 >= w) {
            x1 = w - 1;
        }
        if ((u32)y1 >= map->h) {
            y1 = map->h - 1;
        }
        row = 0;
        if (y0 < y1) {
            y = y0;
            if (y < y1) {
                base = y * w;
                do {
                    u = 0;
                    for (x = x0; x < x1; x++, u++) {
                        map->bits[(x + base) >> 3] |= (bits[(u32)(row * D_02171408[id]->w + u) >> 3] >> (u & 7)) << (x & 7);
                    }
                    row++;
                    y++;
                    base += w;
                } while (y < y1);
            }
        }
        return;
    }
    e->halfW = D_021721F0[D_020FEDDA[e->idx].id]->width >> 1;
    e->halfH = D_021721F0[D_020FEDDA[e->idx].id]->height >> 1;
    rect[0] = e->x;
    rect[1] = e->y - e->halfH;
    rect[2] = e->halfW;
    rect[3] = e->halfH;
    x0 = rect[0] - rect[2];
    y0 = rect[1] - rect[3];
    x1 = rect[0] + rect[2];
    y1 = rect[1] + rect[3];
    w = (u16)map->w;
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if ((u32)y1 >= map->h) {
        y1 = map->h - 1;
    }
    for (x = x0; x < x1; x++) {
        s32 bit = 1 << (x & 7);
        for (y = y0; y < y1; y++) {
            map->bits[(x + y * w) >> 3] |= bit;
        }
    }
}
