/* ov00 0x02203EE8-0x02204B48: the maps' places (areas that show a message) and their layers' files (build with -str noreuse).
 * .data 0x022141A8, .bss 0x02217344. */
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

static inline void Pre(void *p)
{
    if (p != 0) {
        sub_020807cc();
    }
}
typedef struct { u32 w; u32 h; u8 cells[1]; } Map;
/* A place of the map, in units of 8 pixels */
typedef struct MapArea {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 mask; /* 1 = up, 2 = left, 4 = down, 8 = right: only from that side (+0xa0 of the character); 0x10: only when A is
                 pressed (02080ABC, bit 0); 0 = always */
} MapArea;

typedef struct { u8 pad[0x5a]; u16 step; } St2; /* task object of 0203E4F4 */

void func_ov00_022049C4(u32 t);

/* one file name a map; defined in ov00_data_0220930c.c */
extern char *D_02213D84[265];

/* .data 0x022141A8 and 0x022141B4: the string literals of 02203F28 and 02203FB0 (-str noreuse) */

/* .bss 0x02217344. Which screen is which: 022041A8 (02217350, 02217344, 022174D4) is called by 02062C6C, the task that draws the
 * characters into the OBJ memory of the main screen (0x06400000), 022043FC by the one of the sub screen. The six
 * small ones have a start value: the ROM reaches
 * them through one literal, the start of the section, and they stand first, sorted by size (their order inside one size fits
 * the ROM, it is not proven to be the original's). The arrays have none: a literal each, last defined = first in memory */
u8 D_02217345 = 0;      /* sub screen: places on */
u8 D_02217344 = 0;      /* main screen: places on */
u16 D_02217348 = 0;     /* place last shown, main screen, 0xffff = none */
u16 D_02217346 = 0;     /* the same, sub screen */
Map *D_0221734C = 0;    /* sub screen: layer file */
Map *D_02217350 = 0;    /* main screen: layer file */
MapArea D_022174D4[32]; /* main screen */
MapArea D_02217394[32]; /* sub screen */
u16 D_02217374[16];     /* sub screen: sprite files loaded */
u16 D_02217354[16];     /* main screen */

/* 0x02203EE8 */
void func_ov00_02203EE8(u16 i, u16 v)
{
    D_02217374[i] = v;
    func_ov00_021FEED8(v, i);
    func_ov00_021FEED8(v + 1, i);
}

/* 0x02203F28 */
void func_ov00_02203F28(s32 i)
{
    char buf[0x40];
    const char *v;
    D_02217350 = 0;
    v = D_02213D84[i];
    if (v != 0) {
        sub_0207df58(buf, "/dat/map/", v);
        sub_0207dd30(&D_02217350, buf);
    }
    sub_0201a154(D_02217354, -1, 0x20);
    sub_0201a154(D_022174D4, -1, 0x140);
    D_02217344 = 0;
}

/* 0x02203FB0 */
void func_ov00_02203FB0(s32 i)
{
    char buf[0x40];
    const char *v;
    D_0221734C = 0;
    v = D_02213D84[i];
    if (v != 0) {
        sub_0207df58(buf, "/dat/map/", v);
        sub_0207dd30(&D_0221734C, buf);
    }
    sub_0201a154(D_02217374, 0xff, 0x20);
    sub_0201a154(D_02217394, 0xff, 0x140);
    D_02217345 = 0;
}

/* 0x02204038 */
void func_ov00_02204038(void)
{
    Map *p = D_02217350;
    u16 *arr;
    s32 i;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(g_0218EA0C, p);
        D_02217350 = 0;
    }
    arr = D_02217354;
    i = 0;
    do {
        if (arr[i] != 0xFFFF) {
            func_ov00_021FEF0C(arr[i]);
            func_ov00_021FEF0C(arr[i] + 1);
            arr[i] = 0xFFFF;
        }
        i = i + 1;
    } while (i < 0x10);
    sub_0201a154(D_022174D4, 0xff, 0x140);
    D_02217344 = 0;
}

/* 0x022040F0 */
void func_ov00_022040F0(void)
{
    Map *p = D_0221734C;
    u16 *arr;
    s32 i;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(g_0218EA0C, p);
        D_0221734C = 0;
    }
    arr = D_02217374;
    i = 0;
    do {
        if (arr[i] != 0xFFFF) {
            func_ov00_021FEF7C(arr[i]);
            func_ov00_021FEF7C(arr[i] + 1);
            arr[i] = 0xFFFF;
        }
        i = i + 1;
    } while (i < 0x10);
    sub_0201a154(D_02217394, 0xff, 0x140);
    D_02217345 = 0;
}

/* 0x022041A8 */
void func_ov00_022041A8(void *character)
{
    u8 *p = character;
    Map *m;
    s32 x, y;
    u32 w, h, tx, ty;
    s16 i;
    s32 ok;
    u16 mk;
    u32 t;
    m = D_02217350;
    if (m == 0) {
        return;
    }
    x = *(s16 *)(p + 2);
    y = *(s16 *)(p + 6);
    if (x < 0 || y < 0) {
        return;
    }
    tx = x >> 3;
    ty = y >> 3;
    w = m->w;
    h = m->h;
    if (tx >= w) {
        return;
    }
    if (ty >= h) {
        return;
    }
    tx = x >> 3;
    if (D_02217344 != 0 && (*(u32 *)(p + 0x24) & 0xf0) == 0x10) {
        MapArea *r = D_022174D4;
        i = 0;
        do {
            if ((s32)tx >= r->x0 && (s32)tx <= r->x1 && (s32)ty >= r->y0 && (s32)ty <= r->y1) {
                mk = D_022174D4[i].mask;
                ok = 0;
                if ((mk & 0xf) != 0 && (*(u8 *)(p + 0xa0) & mk) != 0) {
                    if ((mk & 0x10) != 0) {
                        if ((sub_02080abc() & 1) != 0) {
                            ok = 1;
                        }
                    } else {
                        ok = 1;
                    }
                } else {
                    if (mk == 0) {
                        ok = 1;
                    } else if (mk == 0x10 && (sub_02080abc() & 1) != 0) {
                        ok = 1;
                    }
                }
                if (ok != 0 && D_02217348 != i) {
                    sub_0203e8ec(0xffff800a, i);
                    D_02217348 = i;
                }
                break;
            }
            i = i + 1;
            r++;
        } while (i < 0x20);
        if (i == 0x20) {
            D_02217348 = 0xffff;
        }
    }
    if (*(s16 *)(p + 0x7a) < 8) {
        *(s16 *)(p + 0x8e) = 0;
        return;
    }
    *(s16 *)(p + 0x8e) = *(s16 *)(p + 0x8e) + 1;
    if (*(s16 *)(p + 0x8e) % 8 != 0) {
        return;
    }
    if (*(s16 *)(p + 0x8e) >= 8) {
        *(s16 *)(p + 0x8e) = 0;
    }
    t = *((u8 *)D_02217350 + tx + ty * w + 8);
    if (D_02217354[t] == 0xffff) {
        return;
    }
    switch (*(u16 *)(*(s32 *)(p + 0x94) + 8)) {
    case 0: {
        u8 *q;
        q = func_ov00_021FFDCC(func_ov00_021FEFEC(D_02217354[t], x, y, t));
        *(s16 *)(q + 0x3a) = 0x60;
        *(s16 *)(q + 0x32) = *(s16 *)(p + 0x7a);
        break;
    }
    case 1: {
        u8 *q;
        q = func_ov00_021FFDCC(func_ov00_021FEFEC(D_02217354[t] + 1, x, y, t));
        *(s16 *)(q + 0x3a) = 0x60;
        *(s16 *)(q + 0x32) = *(s16 *)(p + 0x7a);
        break;
    }
    case 2:
        break;
    }
}

/* 0x022043FC */
void func_ov00_022043FC(void *character)
{
    u8 *p = character;
    Map *m;
    s32 x, y;
    u32 w, h, tx, ty;
    s16 i;
    s32 ok;
    u16 mk;
    u32 t;
    m = D_0221734C;
    if (m == 0) {
        return;
    }
    x = *(s16 *)(p + 2);
    y = *(s16 *)(p + 6);
    if (x < 0 || y < 0) {
        return;
    }
    tx = x >> 3;
    ty = y >> 3;
    w = m->w;
    h = m->h;
    if (tx >= w) {
        return;
    }
    if (ty >= h) {
        return;
    }
    tx = x >> 3;
    if (D_02217345 != 0 && (*(u32 *)(p + 0x24) & 0xf0) == 0x10) {
        MapArea *r = D_02217394;
        i = 0;
        do {
            if ((s32)tx >= r->x0 && (s32)tx <= r->x1 && (s32)ty >= r->y0 && (s32)ty <= r->y1) {
                mk = D_02217394[i].mask;
                ok = 0;
                if ((mk & 0xf) != 0 && (*(u8 *)(p + 0xa0) & mk) != 0) {
                    if ((mk & 0x10) != 0) {
                        if ((sub_02080abc() & 1) != 0) {
                            if (sub_0202eafc(0xc2c) == 0) {
                                ok = 1;
                            }
                        }
                    } else {
                        ok = 1;
                    }
                } else {
                    if (mk == 0) {
                        ok = 1;
                    } else if (mk == 0x10 && (sub_02080abc() & 1) != 0 && sub_0202eafc(0xc2c) == 0) {
                        ok = 1;
                    }
                }
                if (ok != 0 && D_02217346 != i) {
                    sub_0203e8ec(0xffff800b, i);
                    D_02217346 = i;
                }
                break;
            }
            i = i + 1;
            r++;
        } while (i < 0x20);
        if (i == 0x20) {
            D_02217346 = 0xffff;
        }
    }
    t = *((u8 *)D_0221734C + tx + ty * w + 8);
    if (D_02217345 == 1 && (*(u32 *)(p + 0x24) & 0xf0) == 0x10 && sub_0202eafc(0xc1e) == 0) {
        if (*(s32 *)p != *(s32 *)(p + 8) || *(s32 *)(p + 4) != *(s32 *)(p + 12)) {
            func_ov00_022049C4(t);
        }
    }
    if (*(s16 *)(p + 0x7a) < 8) {
        *(s16 *)(p + 0x8e) = 0;
        return;
    }
    *(s16 *)(p + 0x8e) = *(s16 *)(p + 0x8e) + 1;
    if (*(s16 *)(p + 0x8e) % 8 != 0) {
        return;
    }
    if (*(s16 *)(p + 0x8e) >= 8) {
        *(s16 *)(p + 0x8e) = 0;
    }
    if (D_02217374[t] == 0xffff) {
        return;
    }
    switch (*(u16 *)(*(s32 *)(p + 0x94) + 8)) {
    case 0: {
        u8 *q;
        q = func_ov00_021FFDE8(func_ov00_021FF2B8(D_02217374[t], x, y, t));
        *(s16 *)(q + 0x3a) = 0x60;
        *(s16 *)(q + 0x32) = *(s16 *)(p + 0x7a);
        break;
    }
    case 1: {
        u8 *q;
        q = func_ov00_021FFDE8(func_ov00_021FF2B8(D_02217374[t] + 1, x, y, t));
        *(s16 *)(q + 0x3a) = 0x60;
        *(s16 *)(q + 0x32) = *(s16 *)(p + 0x7a);
        break;
    }
    case 2:
        break;
    }
}

/* 0x022046CC */
void func_ov00_022046CC(u16 idx, s16 a, s16 b, s16 c, s16 d, u16 e)
{
    if (idx == 0xFFFF) {
        u32 k = 0;
        MapArea *p = D_022174D4;
        do {
            if (p->x0 == -1) {
                idx = (u16)k;
                break;
            }
            k++;
            p++;
        } while ((s32)k < 0x20);
    }
    D_022174D4[idx].x0 = a;
    D_022174D4[idx].y0 = b;
    D_022174D4[idx].x1 = c;
    D_022174D4[idx].y1 = d;
    D_022174D4[idx].mask = e;
}

/* 0x02204760 */
void func_ov00_02204760(u16 idx, s16 a, s16 b, s16 c, s16 d, u16 e)
{
    if (idx == 0xFFFF) {
        u32 k = 0;
        MapArea *p = D_02217394;
        do {
            if (p->x0 == -1) {
                idx = (u16)k;
                break;
            }
            k++;
            p++;
        } while ((s32)k < 0x20);
    }
    D_02217394[idx].x0 = a;
    D_02217394[idx].y0 = b;
    D_02217394[idx].x1 = c;
    D_02217394[idx].y1 = d;
    D_02217394[idx].mask = e;
}

/* 0x022047F4 */
void func_ov00_022047F4(u16 idx, s16 *a, s16 *b, s16 *c, s16 *d, u16 *e)
{
    if (a != 0) {
        *a = D_022174D4[idx].x0;
    }
    if (b != 0) {
        *b = D_022174D4[idx].y0;
    }
    if (c != 0) {
        *c = D_022174D4[idx].x1;
    }
    if (d != 0) {
        *d = D_022174D4[idx].y1;
    }
    if (e != 0) {
        *e = D_022174D4[idx].mask;
    }
}

/* 0x022048A4 */
void func_ov00_022048A4(s32 i, s16 *a, s16 *b, s16 *c, s16 *d, u16 *e)
{
    if (a != 0) {
        *a = D_02217394[i].x0;
    }
    if (b != 0) {
        *b = D_02217394[i].y0;
    }
    if (c != 0) {
        *c = D_02217394[i].x1;
    }
    if (d != 0) {
        *d = D_02217394[i].y1;
    }
    if (e != 0) {
        *e = D_02217394[i].mask;
    }
}

/* 0x02204954 */
void func_ov00_02204954(void)
{
    D_02217344 = 1;
}

/* 0x02204968 */
void func_ov00_02204968(void)
{
    D_02217345 = 1;
    sub_0202ea98(0xbb9);
}

/* 0x0220498C */
void func_ov00_0220498C(void)
{
    D_02217344 = 0;
}

/* 0x022049A0 */
void func_ov00_022049A0(void)
{
    D_02217345 = 0;
    sub_0202ea00(0xbb9);
}

/* 0x022049C4 */
void func_ov00_022049C4(u32 t)
{
    u16 id;
    MapScroll *g;
    s16 *e;
    St2 *o;
    g = &D_0218A504;
    id = g->id;
    if (id == 0xFFFF) {
        return;
    }
    e = sub_020ce81c(id);
    if (g->cnt == 0) {
        g->step = e[1] + sub_02082090(e[2] - e[1]);
    }
    g->cnt = g->cnt + 1;
    if (g->cnt >= 100) {
        g->cnt = 0;
    }
    if (g->acc >= 50000) {
        g->acc = 0;
        g->step = 0;
        if (sub_0202eafc(0xc1e) == 0) {
            o = sub_0203e4f4();
            o->step = func_ov00_021FA900();
            sub_02054304(id, 0);
            sub_0203e8ec(-32750, 0x13);
            sub_0203e8ec(-32736, 1);
        }
    }
    g->acc = g->acc + g->step;
}

/* 0x02204AB8 */
s32 func_ov00_02204AB8(void)
{
    return D_0218A504.id;
}

/* 0x02204AC8 */
void func_ov00_02204AC8(void)
{
    /* the field .unk2594; written as an offset because the ROM loads the start 0213AC20 and adds 0x2594 (with the field: one
       literal, 7 words off) */
    sub_0201a0e8((void *)((u32)&g_021357C8.map + 0x2594), D_02217394, 0x140);
}

/* 0x02204AF0 */
void func_ov00_02204AF0(void)
{
    sub_0201a0e8(D_02217394, (void *)((u32)&g_021357C8.map + 0x2594), 0x140);
}

/* 0x02204B18 */
void func_ov00_02204B18(void)
{
    D_02217348 = 0xffff;
}

/* 0x02204B30 */
void func_ov00_02204B30(void)
{
    D_02217346 = 0xffff;
}
