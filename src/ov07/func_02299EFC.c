#include "types.h"

/* Item list window callback: scrolling, cursor, icon refresh, accept / cancel. */

typedef struct Select02299EFC {
    s16 count;   /* 0x00 */
    s16 top;     /* 0x02 */
    s16 prevTop; /* 0x04 */
    s16 topMax;  /* 0x06 */
    s16 row;     /* 0x08 */
    s16 unkA;
    s16 visible; /* 0x0C */
} Select02299EFC;

typedef struct Item02299EFC {
    s32 id;    /* 0x00 */
    u16 kind;  /* 0x04 */
    u16 unk6;
    s32 state; /* 0x08 */
} Item02299EFC;

typedef struct Data02299EFC {
    u8 unk0[0x1C4];
    s32 *owner;            /* 0x1C4 */
    u8 unk1C8[0x218 - 0x1C8];
    u8 text[0x314 - 0x218]; /* 0x218 */
    s32 barSprite;         /* 0x314 */
    u8 unk318[0x354 - 0x318];
    Item02299EFC *last;    /* 0x354 */
    s16 ids[0x84];         /* 0x358 */
    s32 names[0x100];      /* 0x460 */
    Item02299EFC *items[0x83]; /* 0x860 */
    s32 icons[6];          /* 0xA6C */
} Data02299EFC;

typedef struct Work02299EFC {
    u8 unk0[0x1C];
    u16 next;            /* 0x1C */
    u8 unk1E[6];
    Data02299EFC *data;  /* 0x24 */
    u8 unk28[0x44 - 0x28];
    Select02299EFC *sel; /* 0x44 */
    u8 unk48[4];
    s32 bar;             /* 0x4C */
    u8 unk50[0x68 - 0x50];
    s32 list;            /* 0x68 */
    u8 unk6C[0x78 - 0x6C];
    s32 buttons;         /* 0x78 */
    u8 unk7C[0x82 - 0x7C];
    u8 win;              /* 0x82 */
} Work02299EFC;

typedef struct Window02299EFC {
    u8 unk0[0xE];
    s16 x; /* 0x0E */
    s16 y; /* 0x10 */
} Window02299EFC;

typedef struct Sprite02299EFC {
    u16 unk0;
    s16 x; /* 0x02 */
    u16 unk4;
    s16 y; /* 0x06 */
} Sprite02299EFC;

extern s32 g_022A4828[];
extern s16 g_022A4548[]; /* button rectangles, 4 values each */

Work02299EFC *func_02082478(u32 key);
s32 func_020824B8(u8 *task);
u16 sub_0208118c(void);
u16 sub_0208119c(void);
s32 sub_020778ac(s32 bar);
u16 sub_02080aec(void);
u16 sub_02080abc(void);
s32 sub_02073428(s16 *rects, s32 n);
void sub_0204bfa4(s32 se);
void sub_020778c4(s32 bar, s32 pos);
u32 sub_0205f8fc(s32 a, s32 key);
void sub_0205ffd0(s32 list, s16 i, s32 grey);
void sub_0205ffa0(s32 list, s32 top);
void sub_0205ffb8(s32 list);
void sub_0206ebf4(s32 a, u16 kind);
void sub_0204c8ac(s32 a, s32 n, s32 add);
Window02299EFC *sub_0204fbdc(u8 win);
Sprite02299EFC *sub_0207c2f4(s32 sprite);
void sub_0207c034(s32 sprite, s32 a, s32 b);
s32 sub_0206ea90(u16 kind);
s32 sub_0202b828(s32 task);
void sub_02299edc(Work02299EFC *work);
void sub_020677e0(void);
s32 sub_020801a8(s32 x, s32 y, s32 w, s32 h);

void func_ov07_02299EFC(s32 button, s32 unused, u8 *task)
{
    Work02299EFC *work = func_02082478(g_022A4828[0]);
    s32 changed = 0;
    s32 buttons = func_020824B8(task);
    Window02299EFC *win;
    s32 i;

    sub_0208118c();
    sub_0208119c();
    if (work->bar != -1) {
        work->sel->top = sub_020778ac(work->bar);
        switch (work->sel->row) {
        case 0:
            if (work->sel->top > 0 && (sub_02080aec() & 0x40)
                && sub_02073428(g_022A4548, work->sel->visible) != 1) {
                work->sel->top--;
                sub_0204bfa4(changed);
                sub_020778c4(work->bar, work->sel->top);
                changed = 1;
            }
            break;
        case 5:
            if (work->sel->top < work->sel->topMax && (sub_02080aec() & 0x80)
                && sub_02073428(g_022A4548, work->sel->visible) != 1) {
                work->sel->top++;
                sub_0204bfa4(changed);
                sub_020778c4(work->bar, work->sel->top);
                changed = 1;
            }
            break;
        }
        if (sub_02080aec() & 0x20) {
            if (work->sel->top > 0) {
                work->sel->top -= 5;
                if (work->sel->top <= 0) {
                    work->sel->top = 0;
                }
                sub_0204bfa4(0);
                sub_020778c4(work->bar, work->sel->top);
                changed = 1;
            }
        } else if (sub_02080aec() & 0x10) {
            if (work->sel->top < work->sel->topMax) {
                work->sel->top += 5;
                if (work->sel->top >= work->sel->topMax) {
                    work->sel->top = work->sel->topMax;
                }
                sub_0204bfa4(0);
                sub_020778c4(work->bar, work->sel->top);
                changed = 1;
            }
        }
    }
    if (button != -1 && work->sel->row != button) {
        work->sel->row = button;
        changed = 1;
    }
    if (work->sel->prevTop != work->sel->top) {
        for (i = 0; i < 6; i++) {
            Item02299EFC *item = work->data->items[i + work->sel->top];

            if (item) {
                if (sub_0205f8fc(*work->data->owner, item->id)) {
                    sub_0205ffd0(work->list, i, 0);
                } else {
                    sub_0205ffd0(work->list, i, 1);
                }
            }
        }
        sub_0205ffa0(work->list, work->sel->top);
        sub_0205ffb8(work->list);
        work->sel->prevTop = work->sel->top;
        changed = 1;
    }
    if (changed == 1) {
        Item02299EFC *item = work->data->items[work->sel->row + work->sel->top];

        if (item) {
            sub_0206ebf4(0, item->kind);
        } else {
            sub_0206ebf4(0, 0xffff);
        }
        sub_0204c8ac(0x31, 6, 0);
        sub_0204c8ac(work->sel->row + 0x31, 1, 8);
    }
    win = sub_0204fbdc(work->win);
    for (i = 0; i < 6; i++) {
        if (work->data->icons[i] != -1) {
            Sprite02299EFC *sprite = sub_0207c2f4(work->data->icons[i]);
            Item02299EFC *item = work->data->items[i + work->sel->top];

            sprite->x = win->x * 8 + 6;
            sprite->y = i * 0x10 + win->y * 8 + 8;
            if (item) {
                if (item->state != 0 && item->state != -1) {
                    sub_0207c034(work->data->icons[i], 3, -1);
                } else {
                    sub_0207c034(work->data->icons[i], sub_0206ea90(item->kind), -1);
                }
            } else {
                sub_0207c034(work->data->icons[i], 6, -1);
            }
        }
    }
    if (work->sel->count != 0 && ((sub_02080abc() & 1) || sub_0202b828(buttons))) {
        sub_0204bfa4(1);
        sub_02299edc(work);
        sub_020677e0();
        work->next = 0x140;
    } else if ((sub_02080abc() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10)) {
        sub_0204bfa4(3);
        work->next = 0xcf7;
    }
}