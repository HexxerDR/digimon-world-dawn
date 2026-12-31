#include "types.h"

typedef struct {
    s16 x, y, w, h;
} Rect0202C294;

typedef struct {
    u16 kind;
    u16 pad2;
    s32 x;              /* 0x04 */
    s32 y;              /* 0x08 */
    u8 pal;             /* 0x0c */
    u8 padd[3];
    s32 f10;
    s32 f14;
    s32 w;              /* 0x18 */
    s32 h;              /* 0x1c */
    u16 f20;
    u16 f22;
    u16 tiles;          /* 0x24 */
    u16 f26;
    u16 f28;
    u16 pad2a;
    s32 f2c;
} WindowCfg0202C294;

typedef struct {
    u8 pad0[4];
    u16 h4;
    u8 pad6[8];
    s16 x;              /* 0x0e */
    s16 y;              /* 0x10 */
} Window0202C294;

typedef struct {
    u8 pad0[0x1c];
    s16 state;          /* 0x1c */
    s16 wait;           /* 0x1e */
    u8 pad20[8];
    u16 flags;          /* 0x28 */
    u8 pad2a[2];
    s16 cursor;         /* 0x2c */
    s16 choices;        /* 0x2e */
    s16 answer;         /* 0x30 */
    u8 pad32[2];
    s32 touch;          /* 0x34 */
    u8 pad38[2];
    s16 pal;            /* 0x3a */
    s8 bg;              /* 0x3c */
    s8 b3d;
    s8 b3e;
    u8 win;             /* 0x3f */
    u8 button0;         /* 0x40 */
    u8 button1;         /* 0x41 */
    u8 pad42[6];
    s8 x;               /* 0x48 */
    s8 y;               /* 0x49 */
    u8 pad4a[2];
    s32 text;           /* 0x4c */
    s8 b50;
    s8 b51;
    s8 b52;
    s8 b53;
    s8 b54;
    s8 b55;
    s8 b56;
    s8 b57;
    s8 b58;
    s8 b59;
} Dialog0202C294;

extern Dialog0202C294 *sub_0208245c(void);
extern u32 sub_02080abc(void);
extern u16 sub_0208114c(void);
extern void sub_0204bfa4(s32);
extern s32 sub_0204ece4(s32, s32, s32);
extern s32 sub_0204ed50(s32, s32, s32);
extern u8 sub_0204f510(WindowCfg0202C294 *);
extern Window0202C294 *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern void sub_020517e8(u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0204fc2c(u8, s32, s32, s32, s32);
extern s32 sub_0204fc64(u8);
extern void sub_0205014c(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0202a7c4(s32, s32, void (*)(s32, s16, u8 *));
extern u8 sub_0202b93c(s32, s32, s32, s32, s32, s32);
extern void sub_0204ffe4(u8, s32, Rect0202C294, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_02050304(u8, s32, s32, s32);
extern void sub_0202cb34(void);
extern s8 sub_0204d5d0(s32, s32, s32, s32, s32, s32, s32);
extern s8 sub_0204d620(s32, s32, s32, s32, s32, s32, s32);
extern void func_arm9_0202CA54(s32, s16, u8 *);

void func_arm9_0202C294(void)
{
    Dialog0202C294 *o = sub_0208245c();
    u32 keys = sub_02080abc();

    if (o->wait > 0) {
        o->wait--;
        return;
    }

    switch (o->state) {
    case 0: {
        WindowCfg0202C294 cfg;
        s8 bg;

        if (o->flags & 0x800) {
            o->x = 0;
            o->y = 0;
            o->b50 = 3;
            o->b51 = 0x13;
            o->b52 = 0x1a;
            o->b53 = 5;
            o->b54 = 1;
            o->b55 = 1;
            o->b56 = 0x1e;
            o->b57 = 0x10;
            o->b58 = 0x1e;
            o->b59 = 0x11;
            cfg.f10 = 0x20;
            cfg.f14 = 1;
            cfg.w = 0x20;
            cfg.h = 0x18;
            cfg.tiles = 0x1e0;
        } else {
            if (o->flags & 0x200) {
                o->x = 3;
                o->y = 3;
            } else if (o->flags & 0x400) {
                o->x = 3;
                o->y = 7;
            } else {
                o->x = 3;
                o->y = 5;
            }
            o->b50 = 0;
            o->b51 = 0xb;
            o->b52 = 0x1a;
            o->b53 = 5;
            if (o->flags & 0x4000) {
                o->b54 = 1;
                o->b55 = 2;
                o->b56 = 0x18;
                o->b57 = 6;
                cfg.tiles = 0xce;
            } else {
                o->b54 = 3;
                o->b55 = 2;
                o->b56 = 0x14;
                o->b57 = 6;
                cfg.tiles = 0x86;
            }
            o->b58 = 0x17;
            o->b59 = 8;
            cfg.f10 = 1;
            cfg.f14 = 0;
            cfg.w = 0x1a;
            cfg.h = 0x10;
        }
        if (o->flags & 8) {
            bg = -o->bg;
        } else {
            bg = o->bg;
        }
        if (o->flags & 4) {
            o->pal = sub_0204ece4(0xa8, -1, bg);
            cfg.kind = 0xc;
        } else {
            o->pal = sub_0204ed50(0xa8, -1, bg);
            cfg.kind = 0xd;
        }
        if (o->flags & 0x400) {
            cfg.x = o->x - 0x20;
            cfg.y = o->y;
            cfg.h = 9;
        } else {
            cfg.x = o->x;
            cfg.y = o->y + 0x18;
        }
        cfg.pal = o->pal;
        cfg.f20 = 0;
        cfg.f22 = 0;
        cfg.f26 = 0xffff;
        cfg.f28 = 0xffff;
        cfg.f2c = 0;
        o->win = sub_0204f510(&cfg);
        {
            Window0202C294 *win = sub_0204fbdc(o->win);

            if (!(o->flags & 0x400)) {
                sub_0204fe74(o->win, o->b50, o->b51, o->b52, o->b53, win->h4);
            }
        }
        sub_020517e8(o->win, o->b54, o->b55, o->b56, o->b57, o->text, 0, o->bg, 3, 2, 0);
        sub_0204fc2c(o->win, o->x, o->y, 4, 2);
        o->state++;
        break;
    }

    case 1:
        if (sub_0204fc64(o->win) == 0) {
            o->state = 200;
        }
        break;

    case 200: {
        Window0202C294 *win = sub_0204fbdc(o->win);

        sub_0205014c(0x15a, 999, 999, o->b3d, 0, 0, 0, 0, o->win, 0);
        if (o->flags & 0x400) {
            o->wait = 0x78;
            o->b3e = -1;
            o->state = 800;
            return;
        }
        if (!(o->flags & 2)) {
            Rect0202C294 rect;

            if (o->flags & 0x100) {
                o->choices = 1;
                o->touch = sub_0202a7c4(7, o->cursor, func_arm9_0202CA54);
                o->button0 = sub_0202b93c(win->x * 8 + 0x78, win->y * 8 + 0x60, 0x58, 0x20, 0, o->touch);
                rect.x = 1;
                rect.y = 0x15;
                rect.w = 0x1a;
                rect.h = 5;
                sub_0204ffe4(o->win, o->pal, rect, 0, 0xb);
                sub_0204ff40(o->win);
            } else {
                o->choices = 2;
                o->touch = sub_0202a7c4(7, o->cursor, func_arm9_0202CA54);
                o->button0 = sub_0202b93c((s16)((win->x + o->b50) * 8), (s16)((win->y + o->b51) * 8),
                                          0x60, 0x20, 0, o->touch);
                o->button1 = sub_0202b93c((s16)((win->x + o->b50) * 8 + 0x70), (s16)((win->y + o->b51) * 8),
                                          0x60, 0x20, 0, o->touch);
                rect.x = 1;
                rect.y = o->cursor * 5 + 0xb;
                rect.w = 0x1a;
                rect.h = 5;
                sub_0204ffe4(o->win, o->pal, rect, o->b50, o->b51);
                sub_0204ff40(o->win);
            }
            if (o->flags & 4) {
                o->b3e = sub_0204d5d0(o->bg * 16 + 0xf, 1, 0x7fff, 100, 0, 2, 10000);
            } else {
                o->b3e = sub_0204d620(o->bg * 16 + 0xf, 1, 0x7fff, 100, 0, 2, 10000);
            }
            o->state = 500;
        } else if (o->flags & 0x40) {
            o->state = 700;
        } else {
            sub_02050304(o->win, 0, (win->x + o->b58) * 8, (win->y + o->b59) * 8);
            o->state = 600;
            o->b3e = -1;
        }
        break;
    }

    case 500:
        if (o->answer > -1) {
            o->state = 700;
        }
        break;

    case 600:
        if ((keys & 3) || sub_0208114c() != 0) {
            sub_0204bfa4(1);
            o->answer = 0;
            o->state = 700;
        }
        break;

    case 700:
        break;

    case 800:
        sub_0204fc2c(o->win, o->x + 0x1e, o->y, 4, 0);
        o->state++;
        break;

    case 801:
        if (sub_0204fc64(o->win) != 0) {
            break;
        }
        /* fall through */
    case 10000:
        sub_0202cb34();
        break;
    }
}
