#include "types.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 bg;                  /* 0x0c */
    u8 padd[0x23];
} WindowCfg020DFA00;

typedef struct {
    u8 pad0[0x1c];
    s32 state;              /* 0x1c */
    u16 wait;               /* 0x20 */
    u8 bg;                  /* 0x22 */
    u8 b23;
    u8 win;                 /* 0x24 */
    u8 textWin;             /* 0x25 */
    u8 pad26[2];
    s32 menu;               /* 0x28 */
    s16 fade;               /* 0x2c */
    s16 cursor;             /* 0x2e */
    s16 result;             /* 0x30 */
    s16 count;              /* 0x32 */
    s16 choices[1];         /* 0x34 */
} Select020DFA00;

extern WindowCfg020DFA00 g_arm9_0212F9B4;
extern WindowCfg020DFA00 g_arm9_0212F984;

extern Select020DFA00 *sub_0208245c(void);
extern u16 sub_02080abc(void);
extern u16 sub_02080aec(void);
extern void sub_0203d43c(void);
extern void sub_0204e848(u8 a, u8 b);
extern s8 sub_0204e95c(s32 a, s32 b, s32 c);
extern s32 sub_0204ef08(s32 a, s32 b, s32 c);
extern s16 sub_020e0174(s16 *out);
extern u8 sub_0204f510(WindowCfg020DFA00 *cfg);
extern s32 sub_0202e298(u32 a, s32 b);
extern void sub_0204bfa4(u16 se);
extern s32 sub_0205014c(u16 id, s16 x, s16 y, s32 d, s32 e, s32 f, u16 g, s16 h, s32 win, s32 slot);
extern void sub_020dffc4(Select020DFA00 *p);
extern void sub_020dff08(void);
extern s32 sub_0202a7c4(s16 a, s16 b, void (*func)(void));
extern u8 sub_020502a0(u8 win, s8 slot);
extern s32 sub_0202ba14(s32 id, u16 key, s32 menu);
extern void sub_0202b404(s32 menu);
extern void sub_02050368(s32 a, s32 b, s32 c);
extern void sub_0203e8ec(s32 a, s16 b);
extern void sub_020e01c8(void);

void func_arm9_020DFA00(void)
{
    Select020DFA00 *p = sub_0208245c();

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
        WindowCfg020DFA00 cfg;

        p->count = sub_020e0174(p->choices);
        p->cursor = -1;
        p->result = -1;
        cfg = g_arm9_0212F9B4;
        cfg.bg = p->bg;
        p->win = sub_0204f510(&cfg);
        cfg = g_arm9_0212F984;
        cfg.bg = p->bg;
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
            sub_020dffc4(p);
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
        sub_020dffc4(p);
        sub_0205014c(0x16f, 0x38, 0xc0, 0, 0, 0, 0, 0, p->win, 0);
        sub_0205014c(0x16e, 0x10, 0xc0, 0, 0, 0, 0, 0, p->win, 1);
        sub_0205014c(0x1c2, 0x80 - p->count * 0x38 / 2 + p->cursor * 0x38, 0x48, 0, 0, 0, 0, 0, p->win, 2);
        p->state++;
        break;
    case 5: {
        s32 i;

        p->menu = sub_0202a7c4(0, 2, sub_020dff08);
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
        sub_020e01c8();
        break;
    }
}

