#include "types.h"

/* Opens the item list window: collects the entries, restores the cursor, sets up the scroll bar,
   the text list and one icon per visible row. */

typedef struct Select02299984 {
    s16 count;   /* 0x00 */
    s16 top;     /* 0x02 */
    s16 prevTop; /* 0x04 */
    s16 topMax;  /* 0x06 */
    s16 row;     /* 0x08 */
    s16 unkA;
    s16 visible; /* 0x0C */
} Select02299984;

typedef struct Item02299984 {
    s32 id;    /* 0x00 */
    u16 kind;  /* 0x04 */
    u16 unk6;
    s32 state; /* 0x08 */
} Item02299984;

typedef struct Data02299984 {
    u8 unk0[0x1C4];
    s32 *owner;            /* 0x1C4 */
    u8 unk1C8[0x218 - 0x1C8];
    u8 text[0x314 - 0x218]; /* 0x218 */
    s32 barSprite;         /* 0x314 */
    u8 unk318[0x354 - 0x318];
    Item02299984 *last;    /* 0x354 */
    s16 ids[0x84];         /* 0x358 */
    s32 names[0x100];      /* 0x460 */
    Item02299984 *items[0x83]; /* 0x860 */
    s32 icons[6];          /* 0xA6C */
} Data02299984;

typedef struct Work02299984 {
    u8 unk0[0x24];
    Data02299984 *data;  /* 0x24 */
    u8 unk28[0x44 - 0x28];
    Select02299984 *sel; /* 0x44 */
    u8 unk48[4];
    s32 bar;             /* 0x4C */
    u8 unk50[0x68 - 0x50];
    s32 list;            /* 0x68 */
    u8 unk6C[0x78 - 0x6C];
    s32 buttons;         /* 0x78 */
    u8 unk7C[0x82 - 0x7C];
    u8 win;              /* 0x82 */
} Work02299984;

typedef struct Window02299984 {
    u8 unk0[0xE];
    s16 x; /* 0x0E */
    s16 y; /* 0x10 */
} Window02299984;

typedef struct BarSetup {
    s16 pos;
    s16 page;
    s16 count;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s32 sprite; /* 0x10 */
    s16 ofsX;
    s16 ofsY;
} BarSetup;

typedef struct ListSetup {
    s32 *names;  /* 0x00 */
    s16 *ids;    /* 0x04 */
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
    u8 *text;    /* 0x20 */
    u8 win;      /* 0x24 */
    u8 grey[8];  /* 0x25 */
} ListSetup;

extern Item02299984 g_arm9_02139854[99];
extern u8 g_022A4490[];
extern s16 g_022A4548[]; /* button rectangles, 4 values each */

s16 sub_0205f6e0(s16 *out, Item02299984 *t);
s32 sub_0203d528(s16 id);
s16 sub_0205f748(Item02299984 **out, Item02299984 *t);
s16 sub_0205f5e8(void);
s32 sub_0207a944(s32 a, s32 x, s32 y, s32 pri, s32 e);
s32 sub_020774a4(s32 a, BarSetup *s);
u32 sub_0205f8fc(s32 a, s32 key);
s32 sub_0205fb14(ListSetup *s);
s32 sub_0202a7c4(s32 a, s32 sel, void *callback);
Window02299984 *sub_0204fbdc(u8 win);
void sub_0207c034(s32 sprite, s32 a, s32 b);
s32 sub_0206ea90(u16 kind);
void sub_0207c21c(s32 sprite, s32 mask);
s32 sub_0202b93c(s32 x, s32 y, s32 w, s32 h, s32 e, s32 obj);
void sub_0204c8ac(s32 a, s32 n, s32 add);
void sub_0206ebf4(s32 a, u16 kind);
void func_ov07_02299EFC(s32 sel, s32 unused, u8 *task);

void func_ov07_02299984(Work02299984 *work)
{
    Select02299984 *sel = work->sel;
    Window02299984 *win;
    s32 *names;
    ListSetup list;
    BarSetup bar;
    s32 i;

    sub_0205f6e0(work->data->ids, g_arm9_02139854);
    for (i = 0; i < 0x92; i++) {
        work->data->names[i] = sub_0203d528(i + 0x8f);
    }
    names = work->data->names;
    sub_0205f748(work->data->items, g_arm9_02139854);
    sel->row = 0;
    sel->top = 0;
    if (work->data->last) {
        for (i = 0; i < 99; i++) {
            if (work->data->items[i] == work->data->last) {
                if (i >= 6) {
                    sel->row = 5;
                    sel->top = i - 5;
                } else {
                    sel->row = i;
                    sel->top = 0;
                }
            }
        }
    }
    sel->count = sub_0205f5e8();
    sel->visible = sel->count;
    sel->topMax = 0;
    if (sel->count > 6) {
        work->data->barSprite = sub_0207a944(0x15c, 0, 0, 9, 0);
        sel->visible = 6;
        sel->topMax = sel->count - 6;
        bar.pos = sel->top;
        bar.page = 6;
        bar.count = sel->count;
        bar.x = 0xf0;
        bar.y = 0x28;
        bar.w = 0x10;
        bar.h = 0x60;
        bar.sprite = work->data->barSprite;
        bar.ofsX = 0;
        bar.ofsY = -8;
        work->bar = sub_020774a4(0, &bar);
    }
    if (sel->row >= sel->count) {
        sel->row = sel->count - 1;
    }
    if (sel->top > sel->topMax) {
        sel->top = sel->topMax;
    }
    list.names = names;
    list.ids = work->data->ids;
    list.unk8 = 2;
    list.unk9 = 10;
    list.unkA = 0xb1;
    list.unkC = 2;
    list.unkE = -1;
    list.visible = sel->visible;
    list.count = sel->count;
    list.unk14 = g_022A4490;
    list.unk18 = 0;
    list.unk1A = 1;
    list.top = sel->top;
    list.text = work->data->text;
    list.win = work->win;
    for (i = 0; i < 8; i++) {
        list.grey[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        Item02299984 *item = work->data->items[i + work->sel->top];

        if (item) {
            if (sub_0205f8fc(*work->data->owner, item->id)) {
                list.grey[i] = 0;
            } else {
                list.grey[i] = 1;
            }
        }
    }
    work->list = sub_0205fb14(&list);
    work->buttons = sub_0202a7c4(0x30, sel->row, func_ov07_02299EFC);
    win = sub_0204fbdc(work->win);
    for (i = 0; i < 6; i++) {
        Item02299984 *item = work->data->items[i + work->sel->top];
        s32 icon;

        if (work->data->icons[i] == -1) {
            work->data->icons[i] =
                sub_0207a944(0x200, win->x * 8 + 6, i * 0x10 + win->y * 8 + 8, 11, 0);
        }
        if (item) {
            if (item->state != 0 && item->state != -1) {
                icon = 3;
            } else {
                icon = sub_0206ea90(item->kind);
            }
        } else {
            icon = 6;
        }
        sub_0207c034(work->data->icons[i], icon, -1);
        if (work->data->ids[sel->top + i] == -1) {
            sub_0207c21c(work->data->icons[i], 0x10);
        }
    }
    for (i = 0; i < sel->visible; i++) {
        sub_0202b93c(g_022A4548[i * 4], g_022A4548[i * 4 + 1], g_022A4548[i * 4 + 2],
                     g_022A4548[i * 4 + 3], 0, work->buttons);
    }
    sub_0204c8ac(work->sel->row + 0x31, 1, 8);
    if (work->data->items[work->sel->row + work->sel->top]) {
        sub_0206ebf4(0, work->data->items[work->sel->row + work->sel->top]->kind);
    } else {
        sub_0206ebf4(0, 0xffff);
    }
}
