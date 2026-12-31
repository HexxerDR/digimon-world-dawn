/* arm9_020df9c0, 9 functions 0x020DF9C0-0x020E05B8: a menu of up to four choices and a notice that fades in and out
 * (the description is a GUESS). Merged from src\arm9\func_<ADDR>.c. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_h.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_h.h"
#include "shared/globals.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"
#include "shared/arm9_args.h"

/* Object of the task 020DFA00 */
typedef struct SelectTask {
    u8 task[0x1c];
    s32 state; /* 0x1c */
    u16 wait; /* 0x20 */
    u8 bg; /* 0x22: graphic of the windows */
    u8 unk23; /* given to 0203EBC4, 0xff = none */
    u8 win; /* 0x24 */
    u8 textWin; /* 0x25 */
    u8 unk26[2];
    s32 menu; /* 0x28 */
    s16 fade; /* 0x2c */
    s16 cursor; /* 0x2e */
    s16 result; /* 0x30 */
    s16 count; /* 0x32 */
    s16 choices[4]; /* 0x34: 020E0174 writes one for each of the four entries of the table at most */
} SelectTask;

/* Object of the task 020E029C */
typedef struct NoticeTask {
    u8 task[0x10];
    void (*unk10)(void); /* 020E0564 */
    u8 unk14[8];
    s32 state; /* 0x1c */
    u16 wait; /* 0x20 */
    s8 bg; /* 0x22 */
    u8 unk23; /* given to 0203EBC4 */
    s16 text; /* 0x24 */
    u8 win; /* 0x26 */
    u8 unk27;
    s16 mosaic; /* 0x28 */
    s16 time; /* 0x2a */
    s16 x; /* 0x2c */
    s16 y; /* 0x2e */
} NoticeTask;

typedef struct ChoiceEntry {
    s16 flag; /* 0202EAFC */
    s16 text;
    s16 unk4;
} ChoiceEntry;

void func_arm9_020DFA00(void);
void func_arm9_020DFF08(s32 a, s32 b);
void func_arm9_020DFFC4(SelectTask *p);
s16 func_arm9_020E0174(s16 *out);
void func_arm9_020E01C8(void);
void func_arm9_020E029C(void);
void func_arm9_020E0564(void);

/* the choices of g_arm9_0211C3B8 with the texts 22 further on; nothing in the ROM reads this table */
const ChoiceEntry g_arm9_0211C3A0[4] = {
    { 3235, 262, 3 },
    { 3236, 274, 5 },
    { 3237, 277, 5 },
    { 3238, 280, 5 },
};

const ChoiceEntry g_arm9_0211C3B8[4] = {
    { 3235, 240, 3 },
    { 3236, 252, 5 },
    { 3237, 255, 5 },
    { 3238, 258, 5 },
};

WindowDesc g_arm9_0212F954 = { 5, 0, -1, 21, 0, { 0, 0, 0 }, 0, 0, 30, 2, 0, 0, 0x3c, 0xffff, 0xffff, 0, 0 };
WindowDesc g_arm9_0212F984 = { 1, 0, 0, 1, 0, { 0, 0, 0 }, 32, 0, 32, 6, 0, 0, 0x78, 0xffff, 0xffff, 0, 0 };
WindowDesc g_arm9_0212F9B4 = { 1, 0, 0, 8, 0, { 0, 0, 0 }, 0, 53, 32, 8, 0, 0, 0xffff, 0xffff, 0xffff, 0, 0 };

/* task ids: [0] of the notice, [1] of the menu */
u32 g_arm9_021FA88C[2];

/* 0x020DF9C0 */
void func_arm9_020DF9C0(u32 a)
{
    SelectTask *p = sub_02082320(func_arm9_020DFA00, 0x12d);

    p->state = 0;
    p->wait = 0;
    p->unk23 = a;
    g_arm9_021FA88C[1] = sub_020824b8(p);
}

/* 0x020DFA00 */
void func_arm9_020DFA00(void)
{
    SelectTask *p = sub_0208245c();

    sub_02080abc();
    sub_02080aec();
    if (p->wait != 0) {
        p->wait--;
        return;
    }
    switch (p->state) {
    case 0:
        sub_0203d43c();
        sub_0204e848(0, 1);
        p->bg = sub_0204e95c(0x73, -1, 8);
        sub_0204ef08(2, -1, 0xf);
        p->state++;
        break;
    case 1: {
        WindowDesc cfg;

        p->count = func_arm9_020E0174(p->choices);
        p->cursor = -1;
        p->result = -1;
        cfg = g_arm9_0212F9B4;
        cfg.unkC = p->bg;
        p->win = sub_0204f510(&cfg);
        cfg = g_arm9_0212F984;
        cfg.unkC = p->bg;
        p->textWin = sub_0204f510(&cfg);
        p->fade = 0;
        sub_0202e298(2, 0);
        sub_0204bfa4(0x88);
        p->state++;
        break;
    }
    case 2:
        if (p->fade > 100) {
            sub_0205014c(0x1c0, 999, 999, 7, 0, 1, 0, 0, p->win, 3);
            sub_0205014c(0x1c0, 999, 999, 7, 0, 1, 0, 1, p->win, 4);
            sub_0205014c(0x1c0, 999, 999, 7, 0, 1, 0, 2, p->win, 5);
            sub_0205014c(0x1c0, 999, 999, 7, 0, 1, 0, 3, p->win, 6);
            func_arm9_020DFFC4(p);
            sub_0202e298(0, 0);
            p->fade = 0;
            p->state++;
        } else {
            p->fade += 8;
            sub_0202e298(2, p->fade);
        }
        break;
    case 3:
        if (p->fade <= 40) {
            p->fade += 2;
        } else {
            p->cursor = 0;
            p->fade = 40;
            p->state++;
        }
        sub_0202e298(0, p->fade);
        break;
    case 4:
        func_arm9_020DFFC4(p);
        sub_0205014c(0x16f, 0x38, 0xc0, 0, 0, 0, 0, 0, p->win, 0);
        sub_0205014c(0x16e, 0x10, 0xc0, 0, 0, 0, 0, 0, p->win, 1);
        sub_0205014c(0x1c2, (s16)(0x80 - p->count * 0x38 / 2 + p->cursor * 0x38), 0x48, 0, 0, 0, 0, 0, p->win, 2);
        p->state++;
        break;
    case 5: {
        s32 i;

        p->menu = sub_0202a7c4(0, 2, func_arm9_020DFF08);
        sub_0202ba14(sub_020502a0(p->win, 0), 8, p->menu);
        sub_0202ba14(sub_020502a0(p->win, 1), 8, p->menu);
        for (i = 0; i < p->count; i++) {
            sub_0202ba14(sub_020502a0(p->win, p->choices[i]), 0, p->menu);
        }
        p->state = 300;
        break;
    }
    case 300:
        if (p->result == -1) {
            return;
        }
        sub_0202b404(p->menu);
        if (p->result != 9999) {
            sub_02050368(p->win, 2, 1);
            sub_0204bfa4(0x8a);
            p->wait = 30;
        } else {
            sub_0204bfa4(0x88);
            p->wait = 15;
        }
        p->state = 10000;
        break;
    case 10000:
        sub_0203e8ec(0xffff801f, p->result);
        func_arm9_020E01C8();
        break;
    }
}

/* 0x020DFF08 */
void func_arm9_020DFF08(s32 a, s32 b)
{
    SelectTask *o;
    u32 fl;
    fl = sub_02080abc();
    o = sub_02082478(g_arm9_021FA88C[1]);
    if ((fl & 1) != 0 || sub_0202bf7c(sub_020502a0(o->win, 0)) != 0) {
        o->result = b - 2;
        return;
    }
    if (sub_0208117c() != 0) {
        if (a > 1) {
            o->result = a - 2;
            return;
        }
    }
    if ((fl & 2) != 0 || sub_0202bf7c(sub_020502a0(o->win, 1)) != 0) {
        o->result = 0x270f;
        return;
    }
    if (a > 1) {
        o->cursor = a - 2;
        func_arm9_020DFFC4(o);
    }
}

/* 0x020DFFC4 */
void func_arm9_020DFFC4(SelectTask *p)
{
    s32 n;
    s32 i;
    u16 *buf;
    const ChoiceEntry *t;

    t = g_arm9_0211C3B8;
    if (p->cursor == -1) {
        sub_02050304(p->win, 2, 999, 999);
        sub_0204fe74(p->win, -1, -1, -1, -1, 0xffff);
    } else {
        buf = sub_0203d440(0x2388);
        sub_0203db84(0, sub_0203441c(t[p->choices[p->cursor] - 3].text));
        sub_02051724(p->textWin, 1, 1, 0x1e, 4, buf, 0, 2, 0x84);
    }
    n = p->count;
    i = 0;
    if (n <= 0) {
        return;
    }
    do {
        sub_02050304(p->win, p->choices[i], (s16)((0x80 - (n * 0x38) / 2) + i * 0x38), 0x48);
        if (i == p->cursor) {
            sub_0205041c(p->win, p->choices[i]);
            sub_02050304(p->win, 2, (s16)((0x80 - (p->count * 0x38) / 2) + p->cursor * 0x38), 0x48);
        } else {
            sub_020503dc(p->win, p->choices[i]);
        }
        n = p->count;
        i++;
    } while (i < n);
}

/* 0x020E0174 */
s16 func_arm9_020E0174(s16 *out)
{
    s32 i;
    s32 n = 0;
    const ChoiceEntry *e = g_arm9_0211C3B8;
    i = n;
    do {
        if (sub_0202eafc(e->flag) != 0) {
            out[n] = i + 3;
            n++;
        }
        i++;
        e++;
    } while (i < 4);
    return n;
}

/* 0x020E01C8 */
void func_arm9_020E01C8(void)
{
    SelectTask *p;
    u8 c;
    if (g_arm9_021FA88C[1] == 0) return;
    p = sub_02082478(g_arm9_021FA88C[1]);
    sub_0203d524();
    sub_0204f99c(p->win);
    sub_0204f99c(p->textWin);
    sub_0204f25c(2);
    sub_0204f384((s8)p->bg);
    c = p->unk23;
    if (c != 0xff) sub_0203ebc4(c);
    sub_020823e8(g_arm9_021FA88C[1]);
    g_arm9_021FA88C[1] = 0;
}

/* 0x020E0238 */
void func_arm9_020E0238(u32 a, s16 b)
{
    NoticeTask *o = sub_02082320(func_arm9_020E029C, 0x12d);
    o->unk10 = func_arm9_020E0564;
    o->state = 0;
    o->wait = 0;
    o->unk23 = a;
    o->text = b;
    sub_0203e950((u8)a);
    g_arm9_021FA88C[0] = sub_020824b8(o);
}

/* 0x020E029C */
void func_arm9_020E029C(void)
{
    NoticeTask *o;
    u32 k;

    o = sub_0208245c();
    k = sub_02080aac();
    if (o->wait != 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0204a984(0, 0, 0, 0x40, 0x40, 0);
        sub_0204e848(0, 1);
        sub_0204ef08(7, -1, 0xf);
        o->state = o->state + 1;
        break;
    case 1: {
        WindowDesc c;
        c = g_arm9_0212F954;
        o->win = sub_0204f510(&c);
        sub_02051724(o->win, 0, 0, 0x1e, 2, sub_0203441c(o->text), 0, 7, 8);
        sub_0204b694(0, &o->x, &o->y);
        reg_G2S_DB_BG0CNT |= 0x40;
        o->mosaic = 0x64;
        o->state = o->state + 1;
    }
    case 2:
        if (o->mosaic < 1) {
            reg_G2S_DB_BG0CNT &= ~0x40;
            o->state = 300;
            o->wait = 10;
            o->time = 90;
        } else {
            s32 v = (o->mosaic * 15) / 100;
            *(volatile u8 *)REG_DB_MOSAIC_ADDR = v | (v << 4);
            o->mosaic -= 20;
        }
        break;
    case 300:
        o->time--;
        if (o->time >= 1) {
            if ((k & 0x4f0) == 0) return;
        }
        o->mosaic = 0;
        reg_G2S_DB_BG0CNT |= 0x40;
        o->state = o->state + 1;
        break;
    case 301:
        if (o->mosaic > 0x64) {
            sub_0204f99c(o->win);
            o->state = 10000;
        } else {
            s32 v = (o->mosaic * 15) / 100;
            *(volatile u8 *)REG_DB_MOSAIC_ADDR = v | (v << 4);
            o->mosaic += 20;
        }
        break;
    case 10000:
        sub_020823d8(o);
        break;
    }
}

/* 0x020E0564 */
void func_arm9_020E0564(void)
{
    NoticeTask *o = sub_0208245c();
    reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~0x40;
    sub_0204f99c(o->win);
    sub_0204f25c(7);
    sub_0204f384(o->bg);
    sub_0203ebc4(o->unk23);
    g_arm9_021FA88C[0] = 0;
}
