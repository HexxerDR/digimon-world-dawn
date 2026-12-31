/* ov00 0x02204B48-0x022066DC: the collision bit maps of the two screens (build with -ipa file).
 * .data 0x022141C0, .bss 0x02217614. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/overlays.h"
#include "shared/ov00.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/arm9_args.h"

/* A layer's collision bit map (file in memory; also the two buffers of the same size that are drawn into) */
typedef struct { u32 w; u32 h; u8 bits[1]; } Map;
typedef struct MapBuffers {
    s32 subSize;
    s32 mainSize;
    Map *main; /* buffer for the main screen */
    Map *sub;  /* buffer for the sub screen */
} MapBuffers;
static inline void Pre(void *p)
{
    if (p != 0) {
        sub_020807cc();
    }
}
/* the collision files of each map (up to eight a map; the ROM uses the first only); defined in ov00_data_0220930c.c */
extern char *const D_0220CD04[265][8];
/* .data */
char D_022141C0[12] = "/dat/map/";
char D_022141CC[20] = "/dat/map/";
/* .bss 0x02217614: buffers and sizes, then the loaded maps of the sub (0x02217624) and the main screen (0x02217644) */
MapBuffers D_02217614;
Map *D_02217624[8];
Map *D_02217644[15];

typedef struct {
    u8 pad0[2]; s16 x; u8 pad4[2]; s16 y; u8 pad8[0x16]; u16 idx; u8 pad20[9]; u8 layer;
    s16 halfW; s16 halfH; u8 pad2e[0x66]; u16 *anim; s16 *off;
} Ent;

s32 func_ov00_02204E58(s32 *pos, s32 *prev, u8 *obj, s32 dir, u8 flag, s32 mode);

/* 0x02204B48 */
void func_ov00_02204B48(s32 idx)
{
    char buf[0x40];
    s32 i;
    char *const *src = D_0220CD04[idx];
    for (i = 0; i < 8; i++) {
        const char *v = src[i];
        D_02217644[i] = 0;
        if (v != 0) {
            s32 r;
            sub_0207df58(buf, D_022141C0, v);
            r = sub_0207dd30(&D_02217644[i], buf);
            D_02217614.mainSize = r;
            if (i == 0 && r != 0) {
                Map *m = sub_020c6d68(g_0218EA0C, r, 0x10);
                if (m != 0) {
                    sub_020807b4();
                }
                if (sub_0202a5f4() != 0) {
                    u32 a = sub_020807f4();
                    u32 b = g_0218EA10;
                    if (a <= b) {
                        a = b;
                    }
                    g_0218EA10 = a;
                }
                D_02217614.main = m;
                sub_0201a154(m, 0, D_02217614.mainSize);
            }
        }
    }
}

/* 0x02204C34 */
void func_ov00_02204C34(s32 idx)
{
    char buf[0x40];
    s32 i;
    char *const *src = D_0220CD04[idx];
    for (i = 0; i < 8; i++) {
        const char *v = src[i];
        D_02217624[i] = 0;
        if (v != 0) {
            s32 r;
            sub_0207df58(buf, D_022141CC, v);
            r = sub_0207dd30(&D_02217624[i], buf);
            D_02217614.subSize = r;
            if (i == 0 && r != 0) {
                Map *m = sub_020c6d68(g_0218EA0C, r, 0x10);
                if (m != 0) {
                    sub_020807b4();
                }
                if (sub_0202a5f4() != 0) {
                    u32 a = sub_020807f4();
                    u32 b = g_0218EA10;
                    if (a <= b) {
                        a = b;
                    }
                    g_0218EA10 = a;
                }
                D_02217614.sub = m;
                sub_0201a154(m, 0, D_02217614.subSize);
            }
        }
    }
}

/* 0x02204D20 */
void func_ov00_02204D20(s32 *a, s32 *b, void *character)
{
    u8 *o = character;
    s32 k;
    s32 i;
    if (D_02217644[o[0x29]] == 0) return;
    if (*(s32 *)(o + 0x14) != 0) {
        k = 0;
        if (*(s32 *)(o + 0x10) != 0) k = 8;
    } else {
        if (*(s32 *)(o + 0x10) != 0) k = 1;
    }
    i = 0;
    do {
        if (func_ov00_02204E58(a, b, o, k, 0, i) == 0) return;
        i++;
        k++;
    } while (i < 8);
}

/* 0x02204DBC */
void func_ov00_02204DBC(s32 *a, s32 *b, void *character)
{
    u8 *o = character;
    s32 k;
    s32 i;
    if (D_02217624[o[0x29]] == 0) return;
    if (*(s32 *)(o + 0x14) != 0) {
        k = 0;
        if (*(s32 *)(o + 0x10) != 0) k = 8;
    } else {
        if (*(s32 *)(o + 0x10) != 0) k = 1;
    }
    i = 0;
    do {
        if (func_ov00_02204E58(a, b, o, k, 1, i) == 0) return;
        i++;
        k++;
    } while (i < 8);
}

/* 0x02204E58 */
s32 func_ov00_02204E58(s32 *pos, s32 *prev, u8 *obj, s32 dir, u8 flag, s32 mode)
{
    u32 fl;
    u16 j;
    u8 *bmA;
    u8 *bmB;
    s32 kind;
    Map *e;
    Map *sel;
    s32 p;
    u16 w;
    u8 hit;
    s16 dx;
    s16 dy;
    s16 x0;
    s16 y0;
    s16 xe;
    s16 ye;
    u16 i;
    s32 found;
    s32 wrap;
    s32 mask;
    s32 ret;

    kind = 2;
    hit = 0;
    e = flag ? D_02217624[obj[0x29]] : D_02217644[obj[0x29]];
    fl = *(u32 *)(obj + 0x24);
    sel = flag ? D_02217614.sub : D_02217614.main;
    w = e->w;
    bmB = sel->bits;
    dx = pos[0] - pos[2];
    wrap = dir & 1;
    bmA = e->bits;
    dy = pos[1] - pos[3];
    x0 = pos[0];
    y0 = pos[1];
    if (fl & 0x200) {
        kind = 0;
    } else if (fl & 0x400) {
        kind = 1;
    }

    if (dx < 0 || dy < 0 || x0 > w || y0 > e->h) {
        pos[0] = prev[0];
        pos[1] = prev[1];
        return 0;
    }

    /* left edge, top to bottom */
    p = dy * w + dx;
    for (i = dx; i < x0; i++) {
        mask = 1 << (i & 7);
        found = 0;
        for (j = dy; j < y0; j++) {
            if (kind == 2) {
                if ((bmA[p >> 3] & mask) || (bmB[p >> 3] & mask)) {
                    hit |= 1;
                    found = 1;
                    break;
                }
            } else if (kind == 1) {
                if (bmA[p >> 3] & mask) {
                    hit |= 1;
                    found = 1;
                    break;
                }
            } else {
                if (bmB[p >> 3] & mask) {
                    hit |= 1;
                    found = 1;
                    break;
                }
            }
            p += w;
        }
        if (found) {
            break;
        }
        p = p - (y0 - dy) * w + 1;
    }

    /* left edge, bottom to top */
    y0 = pos[1];
    ye = pos[1] + pos[3] - 1;
    p = ye * w + dx;
    for (i = dx; i < x0; i++) {
        mask = 1 << (i & 7);
        found = 0;
        for (j = ye; j >= y0; j--) {
            if (kind == 2) {
                if ((bmA[p >> 3] & mask) || (bmB[p >> 3] & mask)) {
                    hit |= 2;
                    found = 1;
                    break;
                }
            } else if (kind == 1) {
                if (bmA[p >> 3] & mask) {
                    hit |= 2;
                    found = 1;
                    break;
                }
            } else {
                if (bmB[p >> 3] & mask) {
                    hit |= 2;
                    found = 1;
                    break;
                }
            }
            p -= w;
        }
        if (found) {
            break;
        }
        p = p + (ye + 1 - y0) * w + 1;
    }

    /* right edge, top to bottom */
    dy = pos[1] - pos[3];
    x0 = pos[0];
    xe = pos[0] + pos[2] - 1;
    y0 = pos[1];
    p = dy * w + xe;
    for (i = xe; i >= x0; i--) {
        mask = 1 << (i & 7);
        found = 0;
        for (j = dy; j < y0; j++) {
            if (kind == 2) {
                if ((bmA[p >> 3] & mask) || (bmB[p >> 3] & mask)) {
                    hit |= 4;
                    found = 1;
                    break;
                }
            } else if (kind == 1) {
                if (bmA[p >> 3] & mask) {
                    hit |= 4;
                    found = 1;
                    break;
                }
            } else {
                if (bmB[p >> 3] & mask) {
                    hit |= 4;
                    found = 1;
                    break;
                }
            }
            p += w;
        }
        if (found) {
            break;
        }
        p = p - (y0 - dy) * w - 1;
    }

    /* right edge, bottom to top */
    y0 = pos[1];
    ye = pos[1] + pos[3] - 1;
    p = ye * w + xe;
    for (i = xe; i >= x0; i--) {
        mask = 1 << (i & 7);
        found = 0;
        for (j = ye; j >= y0; j--) {
            if (kind == 2) {
                if ((bmA[p >> 3] & mask) || (bmB[p >> 3] & mask)) {
                    hit |= 8;
                    found = 1;
                    break;
                }
            } else if (kind == 1) {
                if (bmA[p >> 3] & mask) {
                    hit |= 8;
                    found = 1;
                    break;
                }
            } else {
                if (bmB[p >> 3] & mask) {
                    hit |= 8;
                    found = 1;
                    break;
                }
            }
            p -= w;
        }
        if (found) {
            break;
        }
        p = p + (ye + 1 - y0) * w - 1;
    }

    if (mode == 7 && hit != 0) {
        pos[0] = prev[0];
        pos[1] = prev[1];
        return 0;
    }

    switch (hit) {
    case 0:
        return 0;
    case 3:
        pos[0]++;
        return 1;
    case 5:
        pos[1]++;
        return 1;
    case 12:
        pos[0]--;
        return 1;
    case 10:
        pos[1]--;
        return 1;
    case 6:
    case 9:
    case 15:
        pos[0] = prev[0];
        pos[1] = prev[1];
        return 0;
    }

    ret = 0;
    if (hit & 1) {
        if (dir >= 8) {
            if (!wrap) {
                pos[0]++;
            }
            pos[1]++;
        } else if (!wrap) {
            pos[0]++;
        } else {
            pos[1]++;
        }
        ret = 1;
    }
    if (hit & 2) {
        if (dir >= 8) {
            if (!wrap) {
                pos[0]++;
            }
            pos[1]--;
        } else if (!wrap) {
            pos[0]++;
        } else {
            pos[1]--;
        }
        ret = 1;
    }
    if (hit & 4) {
        if (dir >= 8) {
            if (!wrap) {
                pos[0]--;
            }
            pos[1]++;
        } else if (!wrap) {
            pos[0]--;
        } else {
            pos[1]++;
        }
        ret = 1;
    }
    if (hit & 8) {
        if (dir >= 8) {
            if (!wrap) {
                pos[0]--;
            }
            pos[1]--;
        } else if (!wrap) {
            pos[0]--;
        } else {
            pos[1]--;
        }
        ret = 1;
    }
    return ret;
}

/* 0x0220572C */
void func_ov00_0220572C(void)
{
    Map **arr = D_02217644;
    s32 i = 0;
    Map *p;
    do {
        p = arr[i];
        if (p != 0) {
            Pre(p);
            sub_020c6d28(g_0218EA0C, p);
            arr[i] = 0;
        }
        i = i + 1;
    } while (i < 8);
    p = D_02217614.main;
    if (p == 0) return;
    Pre(p);
    sub_020c6d28(g_0218EA0C, p);
    D_02217614.main = 0;
}

/* 0x022057B4 */
void func_ov00_022057B4(void)
{
    Map **arr = D_02217624;
    s32 i = 0;
    Map *p;
    do {
        p = arr[i];
        if (p != 0) {
            Pre(p);
            sub_020c6d28(g_0218EA0C, p);
            arr[i] = 0;
        }
        i = i + 1;
    } while (i < 8);
    p = D_02217614.sub;
    if (p == 0) return;
    Pre(p);
    sub_020c6d28(g_0218EA0C, p);
    D_02217614.sub = 0;
}

/* 0x0220583C */
void func_ov00_0220583C(s32 *r)
{
    s32 y;
    Map *d;
    s32 x0;
    s32 x1;
    s32 y1;
    s32 y0;
    s32 w;
    u32 h;
    if (D_02217614.main == 0) {
        return;
    }
    d = D_02217644[0];
    w = d->w & 0xffff;
    x0 = r[0] - r[2];
    x1 = r[0] + r[2];
    y0 = r[1] - r[3];
    y1 = r[1] + r[3];
    if (x0 < 0) {
        x0 = 0;
    }
    h = d->h;
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if (y1 >= h) {
        y1 = (s16)(h - 1);
    }
    if (x0 >= x1) {
        return;
    }
    do {
        s32 m = 1 << (x0 & 7);
        for (y = y0; y < y1; y++) {
            D_02217614.main->bits[(x0 + y * w) >> 3] |= m;
        }
        x0++;
    } while (x0 < x1);
}

/* 0x0220590C */
void func_ov00_0220590C(s32 *r)
{
    s32 y;
    Map *d;
    s32 x0;
    s32 x1;
    s32 y1;
    s32 y0;
    s32 w;
    u32 h;
    if (D_02217614.sub == 0) {
        return;
    }
    d = D_02217624[0];
    w = d->w & 0xffff;
    x0 = r[0] - r[2];
    x1 = r[0] + r[2];
    y0 = r[1] - r[3];
    y1 = r[1] + r[3];
    if (x0 < 0) {
        x0 = 0;
    }
    h = d->h;
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if (y1 >= h) {
        y1 = h - 1;
    }
    if (x0 >= x1) {
        return;
    }
    do {
        s32 m = 1 << (x0 & 7);
        for (y = y0; y < y1; y++) {
            D_02217614.sub->bits[(x0 + y * w) >> 3] |= m;
        }
        x0++;
    } while (x0 < x1);
}

/* 0x022059D4 */
void func_ov00_022059D4(s32 *r)
{
    s32 y;
    Map *d;
    s32 x0;
    s32 x1;
    s32 y1;
    s32 y0;
    s32 w;
    u32 h;
    if (D_02217614.main == 0) {
        return;
    }
    d = D_02217644[0];
    x0 = r[0] - r[2];
    y0 = r[1] - r[3];
    x1 = r[0] + r[2];
    y1 = r[1] + r[3];
    w = d->w & 0xffff;
    if (x0 < 0) {
        x0 = 0;
    }
    h = d->h;
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if (y1 >= h) {
        y1 = h - 1;
    }
    if (x0 >= x1) {
        return;
    }
    do {
        s32 m = 1 << (x0 & 7);
        for (y = y0; y < y1; y++) {
            D_02217614.main->bits[(x0 + y * w) >> 3] &= ~m;
        }
        x0++;
    } while (x0 < x1);
}

/* 0x02205AA0 */
void func_ov00_02205AA0(s32 *r)
{
    s32 y;
    Map *d;
    s32 x0;
    s32 x1;
    s32 y1;
    s32 y0;
    s32 w;
    u32 h;
    if (D_02217614.sub == 0) {
        return;
    }
    d = D_02217624[0];
    x0 = r[0] - r[2];
    y0 = r[1] - r[3];
    x1 = r[0] + r[2];
    y1 = r[1] + r[3];
    w = d->w & 0xffff;
    if (x0 < 0) {
        x0 = 0;
    }
    h = d->h;
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if (y1 >= h) {
        y1 = h - 1;
    }
    if (x0 >= x1) {
        return;
    }
    do {
        s32 m = 1 << (x0 & 7);
        for (y = y0; y < y1; y++) {
            D_02217614.sub->bits[(x0 + y * w) >> 3] &= ~m;
        }
        x0++;
    } while (x0 < x1);
}

/* 0x02205B6C */
/* Marks the area under an object in its layer's bit map: by its mask if it has one, else the box of its picture.
   Twin of 0x02205E94. */
void func_ov00_02205B6C(s32 idx)
{
    MapMask *src;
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
    e->halfW = D_021721F0[D_020FEDDA[e->idx].id]->frames[0].width >> 1;
    e->halfH = D_021721F0[D_020FEDDA[e->idx].id]->frames[0].height >> 1;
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

/* 0x02205E94 */
/* Marks the area under an object in its layer's bit map: by its mask if it has one, else the box of its picture.
   Twin of 0x02205B6C. */
void func_ov00_02205E94(s32 idx)
{
    MapMask *src;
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

    e = sub_02062370(idx);
    map = D_02217624[e->layer];
    if (map == 0) {
        return;
    }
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
    id = D_020FEDD8[e->idx].id;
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
    e->halfW = D_021721F0[D_020FEDDA[e->idx].id]->frames[0].width >> 1;
    e->halfH = D_021721F0[D_020FEDDA[e->idx].id]->frames[0].height >> 1;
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

/* 0x022061BC */
/* Clears the area under an object in its layer's bit map: by its mask if it has one, else the box of its picture.
   Twin of 0x02206448. */
void func_ov00_022061BC(s32 idx)
{
    MapMask *src;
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
    if (id != 0xffff && (src = D_02171408[id]) != 0) {
        x0 = e->x - e->off[0];
        y0 = e->y - e->off[1];
        bits = src->bits;
        x1 = x0 + src->w;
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
                        map->bits[(x + base) >> 3] &= ~((bits[(u32)(row * D_02171408[id]->w + u) >> 3] >> (u & 7)) << (x & 7));
                    }
                    row++;
                    y++;
                    base += w;
                } while (y < y1);
            }
        }
        return;
    }
    e->halfW = D_021721F0[D_020FEDDA[e->idx].id]->frames[0].width >> 1;
    e->halfH = D_021721F0[D_020FEDDA[e->idx].id]->frames[0].height >> 1;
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
            map->bits[(x + y * w) >> 3] &= ~bit;
        }
    }
}

/* 0x02206448 */
/* Clears the area under an object in its layer's bit map: by its mask if it has one, else the box of its picture. */
void func_ov00_02206448(s32 idx)
{
    MapMask *src;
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

    e = sub_02062370(idx);
    map = D_02217624[e->layer];
    if (map == 0) {
        return;
    }
    id = D_020FEDDE[e->idx].id;
    if (id != 0xffff && (src = D_02171408[id]) != 0) {
        x0 = e->x - e->off[0];
        y0 = e->y - e->off[1];
        bits = src->bits;
        x1 = x0 + src->w;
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
                        map->bits[(x + base) >> 3] &= ~((bits[(u32)(row * D_02171408[id]->w + u) >> 3] >> (u & 7)) << (x & 7));
                    }
                    row++;
                    y++;
                    base += w;
                } while (y < y1);
            }
        }
        return;
    }
    e->halfW = D_021721F0[D_020FEDDA[e->idx].id]->frames[0].width >> 1;
    e->halfH = D_021721F0[D_020FEDDA[e->idx].id]->frames[0].height >> 1;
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
        u16 bit = 1 << (x & 7);
        for (y = y0; y < y1; y++) {
            map->bits[(x + y * w) >> 3] &= ~bit;
        }
    }
}
