/* arm9_020e8f24: the Digimon list (choose a Digimon from the party or a farm), 29 functions 0x020E8F24-0x020EB2F8. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_game_h.h"
#include "shared/globals.h"
#include "shared/globals_c.h"
#include "shared/heap.h"
#include "shared/overlays.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_e.h"

typedef struct {
    u32 v[4];
} Frames020E8F24;

/* One line of the list, 8 bytes: the things that 020EA6DC sorts. */
typedef struct {
    DigimonData *mon; /* 0 = empty line */
    u8 rate;
    u8 place; /* 020EA3D0 */
} Entry020E8F24;

/* The task of the Digimon list. */
typedef struct {
    u8 pad0[0x10];
    void (*f10)(void); /* destructor */
    u8 pad14[8];
    DigimonData *digimon; /* 0x1c */
    SaveFarm *farms;      /* 0x20 */
    SaveItem *items;      /* 0x24 */
    u8 sort;              /* 0x28 */
    u8 pad29;
    u16 pages;            /* 0x2a: bit n = page n can be chosen */
    u16 startPage;        /* 0x2c */
    s8 pal;               /* 0x2e */
    u8 spriteBase;        /* 0x2f */
    u32 flags;            /* 0x30 */
    DigimonData *selected; /* 0x34 */
    s32 w38;
    u32 result;           /* 0x3c */
    s32 active;           /* 0x40 */
    s32 wait;             /* 0x44 */
    DigimonData *reported; /* 0x48 */
    s8 winBase;           /* 0x4c */
    u8 winList;           /* 0x4d */
    u8 winTitle;          /* 0x4e */
    u8 winCount;          /* 0x4f */
    s32 sprites;          /* 0x50 */
    Entry020E8F24 *list;  /* 0x54 */
    s32 count;            /* 0x58 */
    s32 total;            /* 0x5c */
    s16 cursor;           /* 0x60 */
    s16 top;              /* 0x62 */
    s16 row;              /* 0x64 */
    u16 page;             /* 0x66 */
} Task020E8F24;

void *func_arm9_020E8F24(void);
u16 func_arm9_020E8F48(u32 p);
s32 func_arm9_020E8F74(s32 mask, s32 start);
s32 func_arm9_020E8FB0(s32 mask, s32 start);
void func_arm9_020E8FEC(DigimonListState s, s32 a, s32 b, s32 c);
void func_arm9_020E905C(DigimonData *digimon, SaveFarm *farms, SaveItem *items, DigimonListState s, s32 a, s32 b, u32 flags);
void func_arm9_020E92E4(void);
s32 func_arm9_020E9304(void);
u32 func_arm9_020E9320(void);
void func_arm9_020E9330(s32 a);
void *func_arm9_020E9400(void);
void func_arm9_020E9424(DigimonListState *d);
void func_arm9_020E946C(Task020E8F24 *o, DigimonListState s);
void func_arm9_020E9804(void);
void func_arm9_020E98FC(Task020E8F24 *o);
s32 func_arm9_020E99CC(Task020E8F24 *o);
void func_arm9_020E99D4(void);
u16 *func_arm9_020EA304(DigimonData *mon, SaveFarm *farms);
u8 func_arm9_020EA36C(DigimonData mon, SaveFarm *farms, DigimonData *digimon, SaveItem *items);
u8 func_arm9_020EA3D0(DigimonData mon, SaveFarm *farms);
s32 func_arm9_020EA420(s32 id, SaveFarm *farms, u32 page);
s32 func_arm9_020EA4F8(Task020E8F24 *o, s32 page);
void func_arm9_020EA6DC(Entry020E8F24 *list, s32 count, u32 sort);
void func_arm9_020EA7D8(Task020E8F24 *o);
void func_arm9_020EA920(Task020E8F24 *o);
s32 func_arm9_020EB084(Entry020E8F24 *a, Entry020E8F24 *b);
s32 func_arm9_020EB120(Entry020E8F24 *a, Entry020E8F24 *b);
s32 func_arm9_020EB1BC(Entry020E8F24 *a, Entry020E8F24 *b);
s32 func_arm9_020EB24C(Entry020E8F24 *a, Entry020E8F24 *b);

/* boxes of one row of the list and two rectangles; the definition order gives the ROM's order of the equal sizes */
const Box8 g_arm9_0211CD3C = { 2, 6, 26, 2 };     /* rows */
const Box8 g_arm9_0211CD40 = { 14, 1, 2, 2 };     /* level */
const Box8 g_arm9_0211CD34 = { 2, 1, 8, 2 };      /* name */
const Box8 g_arm9_0211CD38 = { 16, 1, 10, 2 };    /* price */
const Rect16 g_arm9_0211CD44 = { 0, 0, 31, 14 };  /* list */
const Rect16 g_arm9_0211CD4C = { 0, 22, 32, 4 };  /* title */

/* sprite frames of the sort button; 020E99D4 reads the first row */
const Frames020E8F24 g_arm9_0211CD54[3] = { { { 0, 1, 2, 3 } }, { { 0, 1, 2, 3 } }, { { 4, 5, 6, 7 } } };

u16 g_arm9_02130464[2] = { 0, 0xffff }; /* empty text */

/* sprites of the list screen */
SpriteEntry g_arm9_02130468[29] = {
    { 241, 0, 0, 0, 0, 0, 1, 0, -1, 0 },
    { 366, 8, 192, 1, 0, 0, 1, 0, -1, 0 },
    { 375, 44, 160, 1, 0, 0, 1, 0, -1, 0 },
    { 351, 24, 48, 1, 0, 0, 1, 0, -1, 0 },
    { 351, 216, 48, 1, 0, 0, 1, 2, -1, 0 },
    { 353, 120, 40, 1, 0, 0, 1, 0, -1, 0 },
    { 353, 120, 144, 1, 0, 0, 1, 1, -1, 0 },
    { 348, 232, 40, 1, 0, 0, 1, 0, -1, 0 },
    { 357, 120, 8, 1, 0, 0, 1, 0, -1, 0 },
    { 357, 216, 8, 1, 0, 0, 1, 1, -1, 0 },
    { 147, 96, 64, 2, 0, 1, 1, 0, -1, 0 },
    { 147, 96, 80, 2, 0, 1, 1, 1, -1, 0 },
    { 147, 96, 96, 2, 0, 1, 1, 2, -1, 0 },
    { 147, 96, 112, 2, 0, 1, 1, 3, -1, 0 },
    { 147, 96, 128, 2, 0, 1, 1, 4, -1, 0 },
    { 147, 96, 144, 2, 0, 1, 1, 5, -1, 0 },
    { 147, 96, 64, 2, 0, 0, 1, 18, -1, 0 },
    { 147, 96, 80, 2, 0, 0, 1, 19, -1, 0 },
    { 147, 96, 96, 2, 0, 0, 1, 20, -1, 0 },
    { 147, 96, 112, 2, 0, 0, 1, 21, -1, 0 },
    { 147, 96, 128, 2, 0, 0, 1, 22, -1, 0 },
    { 147, 96, 144, 2, 0, 0, 1, 23, -1, 0 },
    { 495, 96, 64, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 80, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 96, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 112, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 128, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 144, 2, 0, 1, 1, 0, 1, 0 },
    { 399, 156, 48, 2, 0, 1, 1, 0, -1, 0 },
};

/* the same with flag 0x20: other first two entries */
SpriteEntry g_arm9_02130638[29] = {
    { 229, 12, 8, 0, 0, 0, 1, 0, -1, 0 },
    { 1625, 208, 192, 1, 0, 0, 1, 0, -1, 0 },
    { 375, 44, 160, 1, 0, 0, 1, 0, -1, 0 },
    { 351, 24, 48, 1, 0, 0, 1, 0, -1, 0 },
    { 351, 216, 48, 1, 0, 0, 1, 2, -1, 0 },
    { 353, 120, 40, 1, 0, 0, 1, 0, -1, 0 },
    { 353, 120, 144, 1, 0, 0, 1, 1, -1, 0 },
    { 348, 232, 40, 1, 0, 0, 1, 0, -1, 0 },
    { 357, 120, 8, 1, 0, 0, 1, 0, -1, 0 },
    { 357, 216, 8, 1, 0, 0, 1, 1, -1, 0 },
    { 147, 96, 64, 2, 0, 1, 1, 0, -1, 0 },
    { 147, 96, 80, 2, 0, 1, 1, 1, -1, 0 },
    { 147, 96, 96, 2, 0, 1, 1, 2, -1, 0 },
    { 147, 96, 112, 2, 0, 1, 1, 3, -1, 0 },
    { 147, 96, 128, 2, 0, 1, 1, 4, -1, 0 },
    { 147, 96, 144, 2, 0, 1, 1, 5, -1, 0 },
    { 147, 96, 64, 2, 0, 0, 1, 18, -1, 0 },
    { 147, 96, 80, 2, 0, 0, 1, 19, -1, 0 },
    { 147, 96, 96, 2, 0, 0, 1, 20, -1, 0 },
    { 147, 96, 112, 2, 0, 0, 1, 21, -1, 0 },
    { 147, 96, 128, 2, 0, 0, 1, 22, -1, 0 },
    { 147, 96, 144, 2, 0, 0, 1, 23, -1, 0 },
    { 495, 96, 64, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 80, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 96, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 112, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 128, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 144, 2, 0, 1, 1, 0, 1, 0 },
    { 399, 156, 48, 2, 0, 1, 1, 0, -1, 0 },
};

u32 g_arm9_021FA8E4; /* the task */

static inline u32 Clz(u32 x)
{
    asm {
        clz x, x
    }
    return x;
}
static inline s32 Log2(u32 x)
{
    return 31 - Clz(x);
}

/* 0x020E8F24 */
void *func_arm9_020E8F24(void)
{
    u32 v = g_arm9_021FA8E4;
    if (v != 0) {
        return sub_02082478(v);
    }
    return 0;
}

/* 0x020E8F48 */
u16 func_arm9_020E8F48(u32 p)
{
    s32 i;
    for (i = 0; i < 7; i++) {
        if (p & (1 << i)) {
            return (u16)i;
        }
    }
    return 0;
}

/* 0x020E8F74 */
s32 func_arm9_020E8F74(s32 mask, s32 start)
{
    s32 i = start;

    for (;;) {
        if (i == 7) {
            i = 0;
        } else {
            i = (u16)(i + 1);
        }
        if (mask & (1 << i)) {
            return i;
        }
        if (i == start) {
            return start;
        }
    }
}

/* 0x020E8FB0 */
s32 func_arm9_020E8FB0(s32 mask, s32 start)
{
    s32 i = start;

    for (;;) {
        if (i == 0) {
            i = 6;
        } else {
            i = (u16)(i - 1);
        }
        if (mask & (1 << i)) {
            return i;
        }
        if (i == start) {
            return start;
        }
    }
}

/* 0x020E8FEC */
void func_arm9_020E8FEC(DigimonListState s, s32 a, s32 b, s32 c)
{
    func_arm9_020E905C(g_021357C8.digimon, g_021357C8.farms, g_021357C8.items, s, a, b, c);
}

/* 0x020E905C */
void func_arm9_020E905C(DigimonData *digimon, SaveFarm *farms, SaveItem *items, DigimonListState s, s32 a, s32 b, u32 flags)
{
    Task020E8F24 *o;

    o = sub_02082320(func_arm9_020E99D4, 0x110);
    o->f10 = func_arm9_020E9804;
    o->w38 = 0;
    o->digimon = digimon;
    o->farms = farms;
    o->items = items;
    o->pages = s.pages;
    o->startPage = s.page;
    o->sort = s.sort;
    o->selected = s.selected;
    if (o->startPage == 0 && (o->pages & 1) == 0) {
        o->pages = o->pages & ~1;
        o->startPage = func_arm9_020E8F48(o->pages);
    }
    if (o->startPage == 1 && (o->pages & 2) == 0) {
        o->pages = o->pages & ~2;
        o->startPage = func_arm9_020E8F48(o->pages);
    }
    if (farms[3].id == 0) {
        o->pages = o->pages & ~0x20;
        if (o->startPage == 5) {
            o->startPage = func_arm9_020E8F48(o->pages);
        }
    }
    if (farms[2].id == 0) {
        o->pages = o->pages & ~0x10;
        if (o->startPage == 4) {
            o->startPage = func_arm9_020E8F48(o->pages);
        }
    }
    if (farms[1].id == 0) {
        o->pages = o->pages & ~8;
        if (o->startPage == 3) {
            o->startPage = func_arm9_020E8F48(o->pages);
        }
    }
    if (farms[0].id == 0) {
        o->pages = o->pages & ~4;
        if (o->startPage == 2) {
            o->startPage = func_arm9_020E8F48(o->pages);
        }
    }
    if (o->startPage == 6 && (o->pages & 0x40) == 0) {
        o->pages = o->pages & ~0x40;
        o->startPage = func_arm9_020E8F48(o->pages);
    }
    if (sub_0201926c(o->pages) == 0) {
        o->pages = 1;
        o->startPage = 0;
    }
    if (sub_0201926c(o->pages) == 1) {
        flags = flags | 4;
    }
    o->pal = a;
    o->spriteBase = b;
    o->flags = flags;
    o->winBase = -1;
    o->winList = 0xff;
    o->winTitle = 0xff;
    o->winCount = 0xff;
    o->sprites = -1;
    o->list = 0;
    o->count = 0;
    o->total = 0;
    o->active = 1;
    o->wait = 0;
    o->reported = 0;
    func_arm9_020E946C(o, s);
    g_arm9_021FA8E4 = sub_020824b8(o);
}

/* 0x020E92E4 */
void func_arm9_020E92E4(void)
{
    if (g_arm9_021FA8E4 != 0) {
        sub_020823e8(g_arm9_021FA8E4);
    }
}

/* 0x020E9304 */
s32 func_arm9_020E9304(void)
{
    return g_arm9_021FA8E4 == 0;
}

/* 0x020E9320 */
u32 func_arm9_020E9320(void)
{
    Task020E8F24 *p = func_arm9_020E8F24();
    return p->result;
}

/* 0x020E9330 */
void func_arm9_020E9330(s32 a)
{
    Task020E8F24 *o = func_arm9_020E8F24();
    if (a == 1) {
        o->active = 0;
        sub_020cfc44(o->sprites, 3, 1, 1);
        sub_020cfc44(o->sprites, 4, 3, 1);
        sub_020cfd94(o->sprites, 1);
        sub_020cfd94(o->sprites, 2);
    } else if (a == 2) {
        o->active = 1;
        sub_020cfc44(o->sprites, 3, 0, -1);
        sub_020cfc44(o->sprites, 4, 2, -1);
        if ((o->flags & 2) == 0) {
            sub_020cfd04(o->sprites, 1);
        }
        if ((o->flags & 8) == 0) {
            sub_020cfd04(o->sprites, 2);
        }
    }
}

/* 0x020E9400 */
void *func_arm9_020E9400(void)
{
    Task020E8F24 *p = func_arm9_020E8F24();
    if (p->count == 0) {
        return 0;
    }
    return p->list[p->cursor].mon;
}

/* 0x020E9424 */
void func_arm9_020E9424(DigimonListState *d)
{
    Task020E8F24 *s = func_arm9_020E8F24();

    if (d == 0) {
        return;
    }
    d->pages = s->pages;
    d->page = s->page;
    d->sort = s->sort;
    d->cursor = s->cursor;
    d->top = s->top;
    d->row = s->row;
}

/* 0x020E946C */
/* Fits only with the s32 result of 0204E95C (UNDECIDABLE otherwise, ruling in arm9_game.h). The ROM refutes the other ways to the same bytes: pal as u8
 * (020EA920 +0x1c8, +0x234, +0x2e0, +0x3f8: ldrsb in front of an addition), a u16 third parameter of 0204E95C (ov13 022A5808,
 * ov14 022A6C88, ov17 022A7170), an s32 result of 0204F510 (0204D8BC, 020D4B88, ov06 02290F6C, ov12 022AB12C) */
void func_arm9_020E946C(Task020E8F24 *o, DigimonListState a)
{
    WindowDesc c1;
    WindowDesc c2;
    WindowDesc c3;
    s32 k;

    o->w38 = 0;
    o->winBase = sub_0204e95c(0xa0, -1, o->pal);
    c1.unk0 = 3;
    c1.unk4 = 1;
    c1.unk8 = 5;
    c1.unkC = o->winBase;
    c1.unk10 = 0;
    c1.unk14 = 0;
    c1.unk18 = 0x1f;
    c1.unk1C = 0xe;
    c1.unk20 = 0;
    c1.unk22 = 0;
    c1.unk24 = 0xffff;
    c1.unk26 = 0x120;
    c1.unk28 = 0xffff;
    c1.unk2C = 0;
    o->winList = sub_0204f510(&c1);
    c2.unk0 = 3;
    c2.unk4 = 0;
    c2.unk8 = 0;
    c2.unkC = o->winBase;
    c2.unk10 = 0;
    c2.unk14 = 0x16;
    c2.unk18 = 0x20;
    c2.unk1C = 4;
    c2.unk20 = 0;
    c2.unk22 = 0;
    c2.unk24 = 0xffff;
    c2.unk26 = 0x12;
    c2.unk28 = 0xffff;
    c2.unk2C = 0;
    o->winTitle = sub_0204f510(&c2);
    c3.unk0 = 3;
    c3.unk4 = 0x19;
    c3.unk8 = 0x13;
    c3.unkC = o->winBase;
    c3.unk10 = 0x19;
    c3.unk14 = 0x13;
    c3.unk18 = 9;
    c3.unk1C = 2;
    c3.unk20 = 0;
    c3.unk22 = 0;
    c3.unk24 = 0xffff;
    c3.unk26 = 0x12;
    c3.unk28 = 0xffff;
    c3.unk2C = 0;
    o->winCount = sub_0204f510(&c3);
    if ((o->flags & 0x20) == 0) {
        o->sprites = sub_020cf314(g_arm9_02130468, 0x1d, o->spriteBase, 1);
    } else {
        o->sprites = sub_020cf314(g_arm9_02130638, 0x1d, o->spriteBase, 1);
        o->flags = o->flags & ~3;
    }
    if ((o->flags & 2) != 0) {
        sub_020cfd94(o->sprites, 1);
    }
    if ((o->flags & 4) != 0) {
        sub_020cfd94(o->sprites, 8);
        sub_020cfd94(o->sprites, 9);
    }
    if ((o->flags & 8) != 0) {
        sub_020cfd94(o->sprites, 2);
    }
    o->cursor = a.cursor;
    o->top = a.top;
    o->row = a.row;
    o->list = HeapAlloc(0x140, 4);
    sub_02007528(o->list, 0, 0x140);
    o->page = o->startPage;
    o->count = func_arm9_020EA4F8(o, o->page);
    func_arm9_020EA6DC(o->list, o->count, o->sort);
    func_arm9_020EA920(o);
    sub_020cfd94(o->sprites, 5);
    sub_020cfd94(o->sprites, 6);
    if (o->cursor > o->count) {
        o->cursor = 0;
        o->top = 0;
        o->row = 0;
    }
    sub_020cfd94(o->sprites, 3);
    sub_020cfd94(o->sprites, 4);
    sub_020cfec4(o->sprites, 3, o->row * 16 + 0x30, 0);
    sub_020cfec4(o->sprites, 4, o->row * 16 + 0x30, 0);
    k = (s32)((96.0f * (float)o->top) / (float)(o->count - 6));
    sub_020cfec4(o->sprites, 7, k + 0x28, 0);
    sub_020cfd94(o->sprites, 7);
}

/* 0x020E9804 */
void func_arm9_020E9804(void)
{
    Task020E8F24 *p;
    u8 a8;
    u8 a9;

    p = sub_0208245c();
    if (p->list != 0) {
        HeapFree(p->list);
        p->list = 0;
    }
    if (p->sprites >= 0) {
        sub_020cf6bc(p->sprites);
        p->sprites = -1;
    }
    if (p->winList != 0xff) {
        sub_0204f99c(p->winList);
        p->winList = 0xff;
    }
    if (p->winTitle != 0xff) {
        sub_0204f99c(p->winTitle);
        p->winTitle = 0xff;
    }
    if (p->winCount != 0xff) {
        sub_0204f99c(p->winCount);
        p->winCount = 0xff;
    }
    if (p->winBase >= 0) {
        sub_0204f384(p->winBase);
        p->winBase = -1;
    }
    sub_0204e864(&a8, &a9);
    sub_0204a984(a9, 0, 0, 0x20, 0x18, 0);
    g_arm9_021FA8E4 = 0;
}

/* 0x020E98FC */
void func_arm9_020E98FC(Task020E8F24 *o)
{
    s32 c = 0;
    DigimonData *v;

    if (sub_020ccba0(1) == 1) {
        return;
    }
    if (sub_020ccba0(c) == 1) {
        return;
    }
    if (sub_020cccd4(7) != 0) {
        o->wait = 10;
    } else if (o->wait > 0) {
        o->wait = o->wait - 1;
    }
    if (o->wait <= 0) {
        if (o->count == 0) {
            v = 0;
        } else {
            v = o->list[o->cursor].mon;
        }
        if (o->reported != v) {
            o->reported = v;
            c = 1;
        }
    }
    if (D_02134BDC != 0 && c == 1) {
        sub_02286030(o->reported);
    }
    if (sub_020edc44() == 0) {
        return;
    }
    if (o->wait >= 6) {
        return;
    }
    sub_020edc5c(o->page);
}

/* 0x020E99CC */
s32 func_arm9_020E99CC(Task020E8F24 *o)
{
    return 1;
}

/* 0x020E99D4 */
void func_arm9_020E99D4(void)
{
    Task020E8F24 *o;
    s32 cur;
    u32 fl;
    s32 row;
    u32 y;
    u32 x;
    s32 top;
    s32 sel;
    s32 n;
    s16 pos;
    float step;

    o = sub_0208245c();
    fl = 0;
    o->result = 0;
    if (o->active == 0) {
        func_arm9_020E98FC(o);
        return;
    }
    if (o->count <= 6) {
        sub_020cfd94(o->sprites, 7);
    } else {
        sub_020cfd04(o->sprites, 7);
    }
    if (o->count == 0) {
        sub_020cfd94(o->sprites, 3);
        sub_020cfd94(o->sprites, 4);
    } else {
        sub_020cfd04(o->sprites, 3);
        sub_020cfd04(o->sprites, 4);
    }
    cur = o->row;
    top = o->top;
    sel = o->cursor;
    if (sub_0208113c() != 0) {
        x = sub_0208118c();
        y = sub_0208119c();
        row = sub_020ccd2c(g_arm9_0211CD3C, 6, x, y);
        if (o->count < 6 && row >= o->count) {
            row = -1;
        }
        if (sub_0208114c() != 0) {
            switch (sub_020cfb40(o->sprites, -1, x, y)) {
            case 1:
                if (!(o->flags & 0x20)) {
                    fl |= 2;
                } else {
                    fl |= 1;
                }
                break;
            case 2:
                fl |= 4;
                break;
            case 5:
                if (o->top > 0 && o->count > 0) {
                    o->top--;
                    o->cursor--;
                    fl |= 0x200;
                }
                break;
            case 6:
                if (o->top < o->count - 6 && o->count > 0) {
                    o->top++;
                    o->cursor++;
                    fl |= 0x200;
                }
                break;
            case 9:
                fl = 0x400;
                break;
            case 8:
                fl = 0x800;
                break;
            case -1:
                if (o->cursor == o->top + row && o->count > 0) {
                    fl |= 1;
                }
                break;
            }
        }
        if (fl == 0 && o->count > 0 && row >= 0) {
            o->cursor = o->top + row;
            fl |= 0x100;
        }
        if (fl == 0 && o->count > 6 && x >= 0xe8 && x <= 0xf8 && y >= 0x28 && y <= 0x98) {
            n = o->count - 6;
            step = 96.0f / n;
            pos = (s32)(y - 0x30) / step;
            if (pos < 0) {
                pos = 0;
            }
            if (pos > n) {
                pos = n;
            }
            n = o->cursor - o->top;
            o->top = pos;
            o->cursor = pos + n;
            fl |= 0x200;
        }
    } else if (sub_02080abc() & 1) {
        if (!(o->flags & 0x20)) {
            if (o->count > 0) {
                fl |= 1;
            }
        } else {
            fl |= 1;
        }
    } else if (sub_02080abc() & 2) {
        if (!(o->flags & 0x20)) {
            fl |= 2;
        }
    } else if (sub_02080abc() & 0x400) {
        fl |= 4;
    } else if (sub_020ccbdc(0x40, o->cursor == 0) != 0 && o->count > 0) {
        fl |= 8;
    } else if (sub_020ccbdc(0x80, o->cursor == o->count - 1) != 0 && o->count > 0) {
        fl |= 0x10;
    } else if ((sub_02080aec() & 0x20) && o->count > 0) {
        fl |= 0x20;
    } else if ((sub_02080aec() & 0x10) && o->count > 0) {
        fl |= 0x40;
    } else if (sub_02080abc() & 0x100) {
        fl = 0x400;
    } else if (sub_02080abc() & 0x200) {
        fl = 0x800;
    }

    if (o->flags & 1) {
        fl &= ~1;
    }
    if (o->flags & 2) {
        fl &= ~2;
    }
    if (o->flags & 4) {
        fl &= ~0xc00;
    }
    if (o->flags & 8) {
        fl &= ~4;
    }
    if (fl & 2) {
        sub_0204bfa4(3);
        o->result = 2;
        return;
    }
    if (fl & 4) {
        Frames020E8F24 tab = g_arm9_0211CD54[0];

        o->sort = (o->sort + 5) % 4;
        sub_020cfc44(o->sprites, 2, tab.v[o->sort], -1);
        func_arm9_020EA6DC(o->list, o->count, o->sort);
        func_arm9_020EA920(o);
        sub_0204bfa4(0xe);
    } else if (fl & 1) {
        if (func_arm9_020E99CC(o) != 0) {
            sub_0204bfa4(1);
            o->result = 1;
        }
    }

    if (fl != 0) {
        if (fl & 8) {
            o->cursor = (o->cursor + o->count - 1) % o->count;
        } else if (fl & 0x10) {
            o->cursor = (o->cursor + o->count + 1) % o->count;
        } else if (fl & 0x20) {
            if (o->count <= 6) {
                if (o->cursor != 0) {
                    o->cursor = 0;
                }
            } else {
                n = o->cursor - o->top;
                if (o->top == 0) {
                    n = 0;
                } else {
                    o->top -= 6;
                    if (o->top < 0) {
                        o->top = 0;
                    }
                }
                o->cursor = o->top + n;
            }
        } else if (fl & 0x40) {
            if (o->count <= 6) {
                if (o->cursor != o->count - 1) {
                    o->cursor = o->count - 1;
                }
            } else {
                n = o->cursor - o->top;
                if (o->top == o->count - 6) {
                    n = 5;
                } else {
                    o->top += 6;
                    if (o->top >= o->count - 6) {
                        o->top = o->count - 6;
                    }
                }
                o->cursor = o->top + n;
            }
        }

        if (o->cursor < o->top || o->cursor >= o->top + 6) {
            if (o->cursor < o->top) {
                o->top = o->cursor;
            } else if (o->cursor >= o->top + 6) {
                o->top = o->cursor - 5;
            }
        }
        if (o->cursor < o->top || o->cursor >= o->top + 6) {
            if (o->cursor < o->top) {
                o->row = 0;
            } else if (o->cursor >= o->top + 6) {
                o->row = 5;
            }
        } else {
            o->row = o->cursor - o->top;
        }
        if (cur != o->row) {
            sub_020cfec4(o->sprites, 3, o->row * 0x10 + 0x30, 1);
            sub_020cfec4(o->sprites, 4, o->row * 0x10 + 0x30, 1);
        }
        if (top != o->top || (fl & 0x200)) {
            func_arm9_020EA920(o);
        }
        if (cur != o->row || sel != o->cursor) {
            sub_0204bfa4(0);
        }
        if (o->count > 6) {
            sub_020cfec4(o->sprites, 7, (s32)(96.0f * o->top / (o->count - 6)) + 0x28, 1);
        }
    }

    if (o->top == 0) {
        sub_020cfd94(o->sprites, 5);
    } else {
        sub_020cfd04(o->sprites, 5);
    }
    if (o->top >= o->count - 6) {
        sub_020cfd94(o->sprites, 6);
    } else {
        sub_020cfd04(o->sprites, 6);
    }

    if (fl & 0x400) {
        o->page = func_arm9_020E8F74(o->pages, o->page);
        o->count = func_arm9_020EA4F8(o, o->page);
        func_arm9_020EA6DC(o->list, o->count, o->sort);
        func_arm9_020EA920(o);
        o->cursor = 0;
        o->top = 0;
        o->row = 0;
        sub_020cfec4(o->sprites, 3, o->row * 0x10 + 0x30, 0);
        sub_020cfec4(o->sprites, 4, o->row * 0x10 + 0x30, 0);
        sub_020cfec4(o->sprites, 7, 0x28, 0);
        sub_020cfd94(o->sprites, 3);
        sub_020cfd94(o->sprites, 4);
        sub_020cfd94(o->sprites, 7);
        func_arm9_020EA920(o);
        sub_0204bfa4(0xd);
    } else if (fl & 0x800) {
        o->page = func_arm9_020E8FB0(o->pages, o->page);
        o->count = func_arm9_020EA4F8(o, o->page);
        func_arm9_020EA6DC(o->list, o->count, o->sort);
        func_arm9_020EA920(o);
        o->cursor = 0;
        o->top = 0;
        o->row = 0;
        sub_020cfec4(o->sprites, 3, o->row * 0x10 + 0x30, 0);
        sub_020cfec4(o->sprites, 4, o->row * 0x10 + 0x30, 0);
        sub_020cfec4(o->sprites, 7, 0x28, 0);
        sub_020cfd94(o->sprites, 3);
        sub_020cfd94(o->sprites, 4);
        sub_020cfd94(o->sprites, 7);
        func_arm9_020EA920(o);
        sub_0204bfa4(0xd);
    }
    func_arm9_020E98FC(o);
}

/* 0x020EA304 */
u16 *func_arm9_020EA304(DigimonData *mon, SaveFarm *farms)
{
    s32 r;
    if (mon == 0) return g_arm9_02130464;
    if (sub_02030b2c(mon->id) != -1) return sub_0203deb4(0x12);
    r = sub_020cd834(mon->id, farms);
    if (r >= 0) return sub_020cd308(&farms[r]);
    return sub_0203deb4(0x13);
}

/* 0x020EA36C */
u8 func_arm9_020EA36C(DigimonData mon, SaveFarm *farms, DigimonData *digimon, SaveItem *items)
{
    s32 out[8];
    s32 r = sub_020cd834(mon.id, farms);
    if (r < 0) {
        return 0;
    }
    sub_020ce180(sub_020cd158(r), digimon, items, out);
    return out[mon.unk1A];
}

/* 0x020EA3D0 */
u8 func_arm9_020EA3D0(DigimonData mon, SaveFarm *farms)
{
    s32 r = sub_02030b2c(mon.id);
    if (r != -1) {
        return r;
    }
    r = sub_020cd834(mon.id, farms);
    if (r >= 0) {
        return r + 0x64;
    }
    return 0xc8;
}

/* 0x020EA420 */
s32 func_arm9_020EA420(s32 a, SaveFarm *b, u32 k)
{
    switch (k) {
    default:
    case 0:
        return 1;
    case 1:
        if (sub_02030b2c(a) != -1) {
            return 1;
        }
        break;
    case 2:
        if (sub_020cd834(a, b) == 0) {
            return 1;
        }
        break;
    case 3:
        if (sub_020cd834(a, b) == 1) {
            return 1;
        }
        break;
    case 4:
        if (sub_020cd834(a, b) == 2) {
            return 1;
        }
        break;
    case 5:
        if (sub_020cd834(a, b) == 3) {
            return 1;
        }
        break;
    case 6:
        if (sub_02030b2c(a) == -1) {
            if (sub_020cd834(a, b) == -1) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* 0x020EA4F8 */
s32 func_arm9_020EA4F8(Task020E8F24 *o, s32 page)
{
    s32 n;
    Entry020E8F24 *out;
    DigimonData *p;
    s32 i;
    u32 k;
    u32 k2;

    n = 0;
    out = o->list;
    p = o->digimon;
    i = 0;
    do {
        if (p->id != 0 && (sub_02030c20(p) & 0x100) == 0 && func_arm9_020EA420(p->id, o->farms, page) != 0) {
            out[n].mon = p;
            out[n].rate = func_arm9_020EA36C(*p, o->farms, o->digimon, o->items);
            out[n].place = func_arm9_020EA3D0(*p, o->farms);
            n++;
        }
        i++;
        p++;
    } while (i < 0x28);
    o->total = n;
    if ((o->flags & 0x10) == 0) {
        return n;
    }
    k = 0;
    if (page == 1) {
        k = 6 - sub_02030c34();
    } else if (page == 6) {
        k = 1;
    } else if ((u16)(page + 0xfffe) <= 3) {
        k2 = k;
        if (page != 2) {
            if (page == 3) {
                k2 = 1;
            } else if (page == 4) {
                k2 = 2;
            } else if (page == 5) {
                k2 = 3;
            }
        }

        if (o->farms[k2].id != 0) {
            k = sub_020cd5dc(&o->farms[k2]) - sub_020cd5f4(&o->farms[k2]);
        }
    }
    i = 0;
    if ((s32)k > 0) {
        do {
            i++;
            out[n].mon = 0;
            out[n].rate = 0;
            n++;
        } while (i < (s32)k);
    }
    return n;
}

/* 0x020EA6DC */
void func_arm9_020EA6DC(Entry020E8F24 *a0, s32 a1, u32 a2)
{
    s32 bits;
    u32 v;
    u32 size;
    s16 *p;
    v = 0x28;
    bits = Log2(v);
    if (bits <= 0) {
        size = 4;
    } else {
        size = (u32)((Log2(v) + 1) << 2) << 1;
    }
    p = sub_0204a05c(size);
    switch (a2) {
    case 0:
        sub_020194ec(a0, a1, 8, func_arm9_020EB084, p);
        break;
    case 1:
        sub_020194ec(a0, a1, 8, func_arm9_020EB120, p);
        break;
    case 2:
        sub_020194ec(a0, a1, 8, func_arm9_020EB1BC, p);
        break;
    case 3:
        sub_020194ec(a0, a1, 8, func_arm9_020EB24C, p);
        break;
    default:
        break;
    }
}

/* 0x020EA7D8 */
void func_arm9_020EA7D8(Task020E8F24 *o)
{
    u16 *r;

    sub_0204ff5c(o->winTitle, o->winBase, g_arm9_0211CD4C, 0, 0);
    switch (o->page) {
    case 0:
        r = sub_0203deb4(0x14);
        break;
    case 1:
        r = sub_0203deb4(0x12);
        break;
    case 2:
        r = sub_020cd308(&o->farms[0]);
        break;
    case 3:
        r = sub_020cd308(&o->farms[1]);
        break;
    case 4:
        r = sub_020cd308(&o->farms[2]);
        break;
    case 5:
        r = sub_020cd308(&o->farms[3]);
        break;
    case 6:
        r = sub_0203deb4(0x13);
        break;
    }
    sub_02051a04(o->winTitle, 0x12, 1, 9, 2, r, 0, (u8)o->pal, 3, 2, 4);
    sub_0204ff40(o->winTitle);
}

/* 0x020EA920 */
void func_arm9_020EA920(Task020E8F24 *o)
{
    u16 rateText[8];
    u16 text[8];
    Box8 name = g_arm9_0211CD34;
    Box8 level = g_arm9_0211CD40;
    Box8 price = g_arm9_0211CD38;
    u16 levelText[4];
    Entry020E8F24 *e;
    u16 tile = 0;
    u8 win;
    s32 j;
    s32 i;
    s32 first;
    s32 showRate;
    u16 *p;

    func_arm9_020EA7D8(o);
    if (o->page == 2 || o->page == 3 || o->page == 4 || o->page == 5) {
        sub_020cfd04(o->sprites, 0x1c);
        showRate = 1;
    } else {
        sub_020cfd94(o->sprites, 0x1c);
        showRate = 0;
    }

    win = o->winList;
    sub_0204ff5c(win, o->winBase, g_arm9_0211CD44, 0, 0);

    for (i = 0; i < 6; i++) {
        sub_020cfe24(o->sprites, i + 10, 999, 0);
        sub_020cfe24(o->sprites, i + 16, 999, 0);
        sub_020cfe24(o->sprites, i + 22, 999, 0);
    }

    first = o->top;
    for (i = 0; i < 6 && first + i < o->count; i++) {
        s32 icon;

        j = first + i;
        e = &o->list[j];
        icon = sub_020cce9c(e->mon);
        if (e->mon == 0) {
            sub_02051a04(win, name.x, name.y, name.w, name.h, sub_0203deb4(0x10b), tile, (u8)(o->pal + 1), 3, 1, 0);
        } else {
            s32 d = 1;

            if (e->mon == o->selected) {
                d = 0;
            }
            sub_02051a04(win, name.x, name.y, name.w, name.h, sub_020ccee8(e->mon), tile, (u8)(o->pal + d), 3, 1, 0);
        }
        tile += name.w * name.h;
        name.y += name.h;

        if (e->mon != 0 && icon == -1) {
            p = sub_0203d86c(e->mon->level, 2, levelText, 0);
            *p = 0xffff;
            sub_02051a04(win, level.x, (s16)(level.y + 1), level.w, (s16)(level.h - 1), levelText, tile, (u8)(o->pal + 1), 3, 5, 2);
            tile += level.w * level.h;
        }
        level.y += level.h;

        if (e->mon != 0) {
            if (!showRate) {
                sub_02051a04(win, price.x, price.y, price.w, price.h, func_arm9_020EA304(e->mon, o->farms), tile,
                             (u8)o->pal, 3, 2, 8);
            } else {
                s32 color = 0x80;
                s32 rate = e->rate;

                if (rate > 100) {
                    color = 0x20;
                }
                if (rate < 100) {
                    color = 0x400;
                }
                p = sub_0203d86c(rate, 3, rateText, 2);
                *p = 0xffff;
                sub_02051a04(win, price.x, price.y, price.w, price.h, rateText, tile, (u8)(o->pal + 1), 3, 2, color | 0xa);
            }
            tile += price.w * price.h;
        }
        price.y += price.h;

        if (e->mon != 0) {
            sub_020cfc44(o->sprites, i + 16, sub_020cce50(e->mon->stage, e->mon), -1);
            sub_020cfe24(o->sprites, i + 16, 0x60, 0);
            sub_020cfc44(o->sprites, i + 10, sub_020cce24(e->mon->unk1A), -1);
            sub_020cfe24(o->sprites, i + 10, 0x60, 0);
            sub_020cfe24(o->sprites, i + 22, 0x60, 0);
            if (icon != -1) {
                sub_020cfc44(o->sprites, i + 16, icon, -1);
                sub_020cfe24(o->sprites, i + 16, 0x5c, 0);
            }
        }
    }

    p = text;
    switch (o->page) {
    case 0:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(0x28, 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 1:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(6, 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 2:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(sub_020cd5dc(&o->farms[0]), 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 3:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(sub_020cd5dc(&o->farms[1]), 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 4:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(sub_020cd5dc(&o->farms[2]), 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 5:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(sub_020cd5dc(&o->farms[3]), 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 6:
        p[0] = 0;
        p[1] = 0xffff;
        break;
    }
    sub_02051940(o->winCount, 0, 0, 6, 2, text, 0, 4, 2);
    sub_0204ff40(win);
}

/* 0x020EB084 */
s32 func_arm9_020EB084(Entry020E8F24 *a, Entry020E8F24 *b)
{
    s32 r;

    if (a->mon == 0 && b->mon == 0) {
        return 0;
    }
    if (a->mon == 0) {
        return 1;
    }
    if (b->mon == 0) {
        return -1;
    }
    if (a->place < b->place) {
        return -1;
    }
    if (a->place > b->place) {
        return 1;
    }
    if (a->mon->level > b->mon->level) {
        return -1;
    }
    if (a->mon->level < b->mon->level) {
        return 1;
    }
    r = sub_020ccf04(sub_020ccee8(a->mon), sub_020ccee8(b->mon));
    if (r != 0) {
        return r;
    }
    return 0;
}

/* 0x020EB120 */
s32 func_arm9_020EB120(Entry020E8F24 *a, Entry020E8F24 *b)
{
    s32 r;

    if (a->mon == 0 && b->mon == 0) {
        return 0;
    }
    if (a->mon == 0) {
        return 1;
    }
    if (b->mon == 0) {
        return -1;
    }
    if (a->mon->level > b->mon->level) {
        return -1;
    }
    if (a->mon->level < b->mon->level) {
        return 1;
    }
    if (a->place < b->place) {
        return -1;
    }
    if (a->place > b->place) {
        return 1;
    }
    r = sub_020ccf04(sub_020ccee8(a->mon), sub_020ccee8(b->mon));
    if (r != 0) {
        return r;
    }
    return 0;
}

/* 0x020EB1BC */
s32 func_arm9_020EB1BC(Entry020E8F24 *a, Entry020E8F24 *b)
{
    DigimonData *x = a->mon;
    DigimonData *y;
    if (x == 0 && b->mon == 0) {
        return 0;
    }
    if (x == 0) {
        return 1;
    }
    y = b->mon;
    if (y == 0) {
        return -1;
    }
    if (x->unk1A < y->unk1A) {
        return -1;
    }
    if (x->unk1A > y->unk1A) {
        return 1;
    }
    if (x->level > y->level) {
        return -1;
    }
    if (x->level < y->level) {
        return 1;
    }
    if (a->place < b->place) {
        return -1;
    }
    if (a->place > b->place) {
        return 1;
    }
    return 0;
}

/* 0x020EB24C */
s32 func_arm9_020EB24C(Entry020E8F24 *a, Entry020E8F24 *b)
{
    s32 r;

    if (a->mon == 0 && b->mon == 0) {
        return 0;
    }
    if (a->mon == 0) {
        return 1;
    }
    if (b->mon == 0) {
        return -1;
    }
    r = sub_020ccf04(sub_020ccee8(a->mon), sub_020ccee8(b->mon));
    if (r != 0) {
        return r;
    }
    if (a->place < b->place) {
        return -1;
    }
    if (a->place > b->place) {
        return 1;
    }
    if (a->mon->level > b->mon->level) {
        return -1;
    }
    if (a->mon->level < b->mon->level) {
        return 1;
    }
    return 0;
}
