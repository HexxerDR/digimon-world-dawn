#include "types.h"

typedef struct Work022A1BC4 {
    u8 pad0[0x20];
    u16 state;          /* 0x20 */
    u8 pad22[6];
    s32 scrollBar;      /* 0x28 */
    u8 pad2C[0x37];
    s8 cursor;          /* 0x63 */
    u8 pad64[2];
    s16 top;            /* 0x66 */
    u8 pad68[2];
    s16 topMax;         /* 0x6A */
} Work022A1BC4;

typedef struct Scroll022A1BC4 {
    u8 pad0[0x10];
    u16 *list;          /* 0x10 */
    Work022A1BC4 *work; /* 0x14 */
} Scroll022A1BC4;

typedef struct Menu022A1BC4 {
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
    u8 pad54[6];
    s16 glow;           /* 0x5A */
    s16 glowStep;       /* 0x5C */
    s16 locked;         /* 0x5E */
} Menu022A1BC4;

extern Scroll022A1BC4 g_022A4880;
extern s16 g_022A470C[];

s32 func_020824B8(Menu022A1BC4 *menu);
s32 sub_0208113c(void);
s32 sub_0208115c(void);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
void func_0204C8AC(s32 pal, s16 count, s16 level);
void sub_0204c1fc(void);
s32 sub_022a2aa4(s16 *rects, s32 count);
s32 sub_0208114c(void);
u32 func_02080ABC(void);
s32 sub_020801a8(s32 x, s32 y, s32 w, s32 h);
void sub_020677e0(void);
void sub_022a1b9c(Work022A1BC4 *work);
void sub_0229fd44(void);
s32 sub_0202b868(s32 id);
void sub_0204bfa4(s32 se);
void sub_0207c21c(s32 spr, s32 flag);
void sub_0207c284(s32 spr, s32 flag);
u32 sub_02080aec(void);
void sub_020778c4(s32 bar, s32 pos);

void func_ov07_022A1BC4(s32 hit, s32 unused, Menu022A1BC4 *menu)
{
    s32 i;
    s32 moved;
    s32 chosen;
    Work022A1BC4 *work;
    s32 id;

    work = g_022A4880.work;
    id = func_020824B8(menu);
    moved = 0;
    chosen = 0;

    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        sub_0208118c();
        sub_0208119c();
        if (sub_0208115c() != 0) {
            menu->locked = 0;
        }
        for (i = 0; i < 8; i++) {
            func_0204C8AC(i + 0x31, 1, 0);
        }
        sub_0204c1fc();
    }
    if (sub_022a2aa4(g_022A470C, 8) == 0 && sub_0208114c() != 0) {
        menu->locked = 1;
    }
    if (menu->locked == 1) {
        return;
    }

    if ((func_02080ABC() & 1) || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
        if (g_022A4880.list[work->top + work->cursor] != 0xfffe && g_022A4880.list[work->top + work->cursor] != 0xffff) {
            chosen = 1;
            work->state++;
            sub_020677e0();
            sub_022a1b9c(work);
        }
        sub_0229fd44();
    } else if (sub_0202b868(id) != 0) {
        if (g_022A4880.list[work->top + work->cursor] != 0xfffe && g_022A4880.list[work->top + work->cursor] != 0xffff) {
            chosen = 1;
            work->state++;
            sub_020677e0();
            sub_022a1b9c(work);
        }
    } else if ((func_02080ABC() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(3);
        work->state = 900;
        sub_022a1b9c(work);
    }

    if (hit == -1) {
        menu->h50 = 0x20;
        menu->h52 = 0x20;
    }
    if (work->top <= 0) {
        sub_0207c21c(3, 0x10);
    } else {
        sub_0207c284(3, 0x10);
    }
    if (work->top >= work->topMax) {
        sub_0207c21c(4, 0x10);
    } else {
        sub_0207c284(4, 0x10);
    }

    switch (work->cursor) {
    case 0:
        if (work->top > 0 && (sub_02080aec() & 0x40) && sub_022a2aa4(g_022A470C, 8) != 1) {
            work->top--;
            sub_020778c4(work->scrollBar, work->top);
            sub_0229fd44();
            sub_0204bfa4(0);
            moved = 1;
        }
        break;
    case 7:
        if (work->top < work->topMax && (sub_02080aec() & 0x80) && sub_022a2aa4(g_022A470C, 8) != 1) {
            work->top++;
            sub_020778c4(work->scrollBar, work->top);
            sub_0229fd44();
            sub_0204bfa4(0);
            moved = 1;
        }
        break;
    }

    if (chosen != 1) {
        switch (hit) {
        case 0:
        case 7:
            if (work->cursor != hit) {
                work->cursor = hit;
                sub_0229fd44();
                moved = 1;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            menu->h50 = 0x20;
            menu->h52 = 0x20;
            if (work->cursor != hit) {
                work->cursor = hit;
                sub_0229fd44();
                moved = 1;
            }
            break;
        }
    }

    if (chosen == 1) {
        for (i = 0; i < 8; i++) {
            func_0204C8AC(i + 0x31, 1, 0);
        }
        sub_0204c1fc();
        sub_0204bfa4(1);
    } else if (moved == 1) {
        menu->glow = 0x40;
        menu->glowStep = -4;
        for (i = 0; i < 8; i++) {
            if (work->cursor == i) {
                func_0204C8AC(i + 0x31, 1, 8);
            } else {
                func_0204C8AC(i + 0x31, 1, 0);
            }
        }
        sub_0204c1fc();
    } else {
        menu->glow += menu->glowStep;
        if (menu->glow < 0) {
            menu->glow = 0;
            menu->glowStep *= -1;
        } else if (menu->glow > 0x40) {
            menu->glow = 0x40;
            menu->glowStep *= -1;
        }
        func_0204C8AC(work->cursor + 0x31, 1, menu->glow / 8);
        sub_0204c1fc();
    }
}