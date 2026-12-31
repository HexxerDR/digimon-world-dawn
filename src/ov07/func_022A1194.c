#include "types.h"

/* Opens a scrolling list of 8 rows: selects the g_022A4880.ids[work->top + i] table of the current tab, allocates one text
   object per row, places the icons and draws the row numbers. */

typedef struct ListSetup {
    s32 *names;  /* 0x00 */
    u16 *ids;    /* 0x04 */
    u8 unk8;
    u8 unk9;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 visible; /* 0x10 */
    s16 count;   /* 0x12 */
    void *unk14;
    s16 unk18;
    s16 unk1A;
    s16 top;     /* 0x1C */
    void *text;  /* 0x20 */
    u8 win;      /* 0x24 */
    u8 grey[8];  /* 0x25 */
} ListSetup;

typedef struct Text022A1194 {
    s32 unk0;
    s16 unk4;
    u8 unk6[4];
    s16 unkA;
    s16 unkC;
    u8 unkE[4];
    s16 width;  /* 0x12 */
    s16 height; /* 0x14 */
    u8 unk16[6];
    void *tiles; /* 0x1C */
    void *map;   /* 0x20 */
    u8 unk24[4];
} Text022A1194;

typedef struct Work022A1194 {
    u8 unk0[0x1C];
    u16 *tables; /* 0x1C */
    u8 unk20[0xC];
    s32 list;    /* 0x2C */
    u8 unk30[0x2E];
    u8 win;      /* 0x5E */
    u8 unk5F[5];
    s8 visible;  /* 0x64 */
    s16 top;     /* 0x66 */
    s16 unk68;
    s16 topMax;  /* 0x6A */
    u8 unk6C[4];
    s32 *names;  /* 0x70 */
    s32 unk74;
    s16 tab;     /* 0x78 */
} Work022A1194;

typedef struct Global022A4880 {
    u8 unk0[0x10];
    u16 *ids; /* 0x10 */
    u8 unk14[0x2C];
} Global022A4880;

typedef struct Window022A1194 {
    u8 unk0[0xE];
    s16 x; /* 0x0E */
    s16 y; /* 0x10 */
} Window022A1194;

extern Global022A4880 g_022A4880;
extern u8 g_022A46CC[];
extern Text022A1194 g_022A4B60[8];
extern s32 g_022A4960[8];
extern void *g_0218EA0C;
extern u32 g_0218EA10;

void sub_0204f4a4(s32);
void sub_0204edbc(s32, s32, s32);
s32 *sub_0206006c(void);
s32 sub_020600f4(void);
s16 sub_022a2b54(void);
Window022A1194 *sub_0204fbdc(u8);
void *sub_020c6d68(void *heap, u32 size, s32 align);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_0207ee30(void *);
s32 sub_0207a944(s32, s32, s32, s32, s32);
s32 sub_020330f0(s32);
void sub_0207c21c(s32, s32);
void sub_022a40f0(u16, s16, s16, s16, u8);
s32 sub_0205fb14(ListSetup *);

static inline void *AllocTail(u32 size)
{
    void *p = sub_020c6d68(g_0218EA0C, size, -8);

    if (p) {
        sub_020807b4();
    }
    if (sub_0202a5f4()) {
        u32 used = sub_020807f4();

        g_0218EA10 = (used > g_0218EA10) ? used : g_0218EA10;
    }
    return p;
}

void func_ov07_022A1194(Work022A1194 *work)
{
    ListSetup list;
    Window022A1194 *win;
    s32 i;
    s32 no;

    sub_0204f4a4(2);
    sub_0204edbc(1, 2, 0xe);
    if (work->names == 0) {
        work->names = sub_0206006c();
        work->unk74 = sub_020600f4();
    }
    switch (work->tab) {
    case 0:
        g_022A4880.ids = work->tables;
        break;
    case 3:
        g_022A4880.ids = work->tables + 0x3a4;
        break;
    case 2:
        g_022A4880.ids = work->tables + 0x748;
        break;
    case 1:
        g_022A4880.ids = work->tables + 0xaec;
        break;
    case -1:
        g_022A4880.ids = work->tables + 0xe90;
        break;
    }
    list.unk8 = 2;
    work->visible = 8;
    work->topMax = sub_022a2b54() - work->visible;
    list.unk9 = 9;
    list.unkA = 1;
    list.unkC = 1;
    list.names = work->names;
    list.ids = g_022A4880.ids;
    list.unkE = -1;
    list.visible = work->visible;
    list.count = work->topMax + work->visible;
    list.unk14 = g_022A46CC;
    list.top = work->top;
    list.win = work->win;
    list.unk18 = 0;
    list.unk1A = 0;
    win = sub_0204fbdc(work->win);
    for (i = 0; i < list.visible; i++) {
        g_022A4B60[i].unk4 = list.unk8;
        g_022A4B60[i].unkA = list.unkA;
        g_022A4B60[i].unkC = 1;
        g_022A4B60[i].width = list.unk9;
        g_022A4B60[i].height = 2;
        g_022A4B60[i].tiles = AllocTail(list.unk9 * 0x40);
        g_022A4B60[i].map = AllocTail(list.unk9 * 4);
        sub_0207ee30(g_022A4B60[i].tiles);
        sub_0207ee30(g_022A4B60[i].map);
        g_022A4B60[i].unk0 = 0;
        g_022A4960[i] = sub_0207a944(0x240, win->x * 8 + 8, (win->y + (i * 2 + 1)) * 8, 4, 0);
        if (g_022A4880.ids[work->top + i] == 0xfffe || g_022A4880.ids[work->top + i] == 0xffff || !sub_020330f0(g_022A4880.ids[work->top + i])) {
            sub_0207c21c(g_022A4960[i], 0x10);
        }
        if (g_022A4880.ids[work->top + i] != 0xfffe && g_022A4880.ids[work->top + i] != 0xffff) {
            if (work->tab == 0) {
                no = work->top + i;
            } else if (work->tab == 1 || work->tab == 2 || work->tab == 3) {
                for (no = 0; no < 501; no++) {
                    if (work->tables[no] == g_022A4880.ids[work->top + i]) {
                        break;
                    }
                }
            }
            no++;
        } else {
            no = g_022A4880.ids[work->top + i];
        }
        sub_022a40f0(no, 0xc, i * 2 + 1, i * 10 + 0x91, work->win);
    }
    list.text = g_022A4B60;
    for (i = 0; i < 8; i++) {
        list.grey[i] = 0;
    }
    work->list = sub_0205fb14(&list);
}
