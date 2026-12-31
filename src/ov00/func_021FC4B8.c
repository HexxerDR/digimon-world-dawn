#include "types.h"

/* List menu: cursor movement (keys, page keys, touch scroll bar), accept / cancel / sort. */

typedef struct ListMenu021FC4B8 {
    u8 unk0[0x20];
    u16 flags;      /* 0x20: bit 0 = more than 3 entries (scroll bar) */
    u8 unk22[2];
    s16 result;     /* 0x24 */
    u8 unk26[3];
    u8 win;         /* 0x29 */
    u8 unk2A[2];
    s16 top;        /* 0x2C */
    s16 row;        /* 0x2E */
    s16 unk30;
    u8 unk32[2];
    s32 count;      /* 0x34 */
    s16 list[22];   /* 0x38 */
    u8 unk64[0x54];
    s32 barTarget;  /* 0xB8 */
    s32 barY;       /* 0xBC */
    s32 curX;       /* 0xC0 */
    s32 curY;       /* 0xC4 */
    s16 page;       /* 0xC8 */
} ListMenu021FC4B8;

typedef struct Entry021FA95C {
    u8 unk0[0x30];
    s16 flag; /* 0x30 */
} Entry021FA95C;

extern u32 D_022141E0;
extern ListMenu021FC4B8 *func_02082478(u32 key);
extern u16 sub_02080aec(void);
extern u16 sub_02080abc(void);
extern void sub_0204fbdc(u8 win);
extern u8 sub_020502a0(u8 win, s32 i);
extern s32 sub_0202bf7c(s32 i);
extern u16 sub_0208117c(void);
extern void sub_0204bfa4(u16 se);
extern Entry021FA95C *func_ov00_021FA95C(s32 i);
extern s32 func_0202EAFC(s16 flag);
extern u16 sub_02080aac(void);
extern u16 sub_0208113c(void);
extern u16 sub_0208118c(void);
extern u16 sub_0208119c(void);
extern s32 sub_02028d40(s32 a, s32 b);
extern void sub_021fc908(u8 win, s32 mode, s32 top, s32 row, s16 *list, s32 a, void *b);
extern void sub_021fde30(s32 page, s32 id);
extern void sub_02050304(u8 win, s32 i, s32 x, s32 y);

void func_ov00_021FC4B8(s32 touched)
{
    ListMenu021FC4B8 *m;
    s16 top;
    s16 row;
    s16 page;
    u32 repeat;
    u32 trigger;
    s32 tx;
    s32 ty;
    s32 pct;

    m = func_02082478(D_022141E0);
    top = m->top;
    row = m->row;
    page = m->page;
    repeat = sub_02080aec();
    trigger = sub_02080abc();
    sub_0204fbdc(m->win);

    if ((trigger & 1) || sub_0202bf7c(sub_020502a0(m->win, 3)) || (sub_0208117c() && touched > 2)) {
        if (func_0202EAFC(func_ov00_021FA95C(m->list[top + row])->flag)) {
            sub_0204bfa4(4);
        } else {
            sub_0204bfa4(1);
            m->result = m->top + m->row;
        }
    } else if ((trigger & 2) || sub_0202bf7c(sub_020502a0(m->win, 4))) {
        sub_0204bfa4(3);
        m->result = 9999;
    } else if ((trigger & 0x800) || sub_0202bf7c(sub_020502a0(m->win, 5))) {
        if (page == 1) {
            page = 2;
        } else {
            page = 1;
        }
    } else if (repeat & 0x40) {
        row--;
        if (row < 0) {
            top--;
            row = 0;
            if (top < 0) {
                top = 0;
            }
        }
    } else if (repeat & 0x80) {
        row++;
        if (!(m->flags & 1)) {
            if (row >= m->count) {
                row = m->count - 1;
            }
        } else if (row > 2) {
            top++;
            row = 2;
            if (top > m->count - 3) {
                top = m->count - 3;
            }
        }
    } else if (repeat & 0x20) {
        top -= 2;
        if (top < 0) {
            row = 0;
            top = 0;
        }
    } else if (repeat & 0x10) {
        top += 2;
        if (!(m->flags & 1)) {
            top = 0;
            row = m->count - 1;
        } else if (top > m->count - 3) {
            top = m->count - 3;
            row = 2;
        }
    } else if (!sub_02080aac() && touched > 2) {
        row = touched - 3;
    } else if (sub_0208113c() && (m->flags & 1)) {
        tx = sub_0208118c();
        ty = sub_0208119c();
        if (tx > 0xe8 && tx < 0xf8 && ty > 0x30 && ty < 0xa0) {
            pct = (ty - 0x30) * 100 / 0x60;
            if (pct < 0) {
                pct = 0;
            }
            if (pct > 100) {
                pct = 100;
            }
            top = (m->count - 3) * pct / 100;
        }
    }

    if (top != m->top || row != m->row || page != m->page) {
        if (page != m->page) {
            sub_0204bfa4(0xe);
        } else {
            sub_0204bfa4(0);
        }
        m->top = top;
        m->row = row;
        m->page = page;
        m->barTarget = top * 0x60 / (m->count - 3) + 0x30;
        sub_021fc908(m->win, 2, m->top, m->row, m->list, m->unk30, m->unk64);
        sub_021fde30(m->page, m->list[top + row]);
    }
    m->curY += (m->row * 0x20 + 0x38 - m->curY) / 2;
    sub_02050304(m->win, 0xc, m->curX, m->curY);
    sub_02050304(m->win, 0xd, m->curX + 0xd0, m->curY);
    if (m->flags & 1) {
        m->barY += (m->barTarget - m->barY) / 2 + (m->barTarget - m->barY) % 2;
        if (m->barY < 0x30) {
            m->barY = 0x30;
        }
        if (m->barY > 0x90) {
            m->barY = 0x90;
        }
        sub_02050304(m->win, 0xe, 0xe8, m->barY);
    }
}
