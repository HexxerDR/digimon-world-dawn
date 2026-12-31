/* arm9_02056c7c: 28 functions 0x02056C7C-0x02058908 (merged from src\arm9\func_<ADDR>.c). Name entry screen. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/arm9_args.h"

/* Task object (0x118 bytes) of the name entry screen. */
typedef struct {
    u8 unk0[0x1c];
    u8 f1c;
    u8 state;
    u8 step;
    u8 unk1F[2];
    u8 mode;
    u8 x22;
    u8 x23;
    u8 b24;
    u8 b25;
    u8 b26;
    s8 b27;
    s8 b28;
    u8 f29;
    u8 len;
    u8 cur;
    u8 max;
    u8 col;
    u8 row;
    u8 unk2F;
    u16 a30[0x14];
    u16 *buf;
    u16 a5c[14];
    s32 wait;
} NameEntry;

/* Task object of the closing sequence (0205871C). */
typedef struct {
    u8 unk0[0x1c];
    s32 step;
    s32 wait;
} Task0205871C;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u16 *unk8;
    u32 unkC;
} State0216CF5C;

typedef struct {
    u8 unk0[0xc];
    s32 unkC;
} Rec02058EA4;

typedef struct {
    u8 unk0[0x3a];
    u16 name[1];
} Obj0203E4F4;

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg020571A0;
typedef struct {
    s32 idx;
    u16 a;
    s16 b;
    s16 c;
    u16 d;
    u16 e;
    u16 f;
    u16 g;
    u16 h;
} Ent020571A0;
typedef struct {
    u16 a, b, c, d;
} Ent;

void func_arm9_02056E24(void);
void func_arm9_02056E8C(NameEntry *o);
void func_arm9_02056EF0(NameEntry *obj);
void func_arm9_02056FF8(NameEntry *p);
void func_arm9_020571A0(NameEntry *o);
void func_arm9_020574CC(NameEntry *p);
void func_arm9_020575AC(NameEntry *o);
s32 func_arm9_020584DC(NameEntry *p);
void func_arm9_0205855C(NameEntry *p);
void func_arm9_020585F8(NameEntry *p);
void func_arm9_0205861C(NameEntry *p);
void func_arm9_0205871C(void);
void func_arm9_02058820(u8 v);
u8 func_arm9_02058830(void);
u8 func_arm9_02058868(void);
u8 func_arm9_02058878(void);
u16 *func_arm9_02058888(void);
u8 func_arm9_020588B4(void);
u8 func_arm9_020588C4(void);
u32 func_arm9_020588E8(void);
void func_arm9_02056C7C(void);

/* .data */
u32 g_arm9_0211F530[4] = {
    70307991, 2619020, 82607991, 19970628
};
/* Definition order of equal-sized tables is chosen so that the compiler lays them out in ROM order. */
u16 g_arm9_0211F558[12] = {
    105, 106, 26, 19, 20, 27, 107, 108, 16, 102, 103, 104
};
u16 g_arm9_0211F540[12] = {
    2, 3, 4, 5, 6, 7, 8, 9, 10, 1, 0, 0
};
Ent g_arm9_0211F570[11] = {
    { 12, 128, 27, 143 },
    { 28, 128, 43, 143 },
    { 44, 128, 59, 143 },
    { 60, 128, 75, 143 },
    { 76, 128, 91, 143 },
    { 100, 128, 115, 143 },
    { 116, 128, 131, 143 },
    { 132, 128, 147, 143 },
    { 148, 128, 163, 143 },
    { 164, 128, 179, 143 },
    { 188, 148, 235, 164 }
};
Ent g_arm9_0211F5C8[11] = {
    { 12, 144, 27, 159 },
    { 28, 144, 43, 159 },
    { 44, 144, 59, 159 },
    { 60, 144, 75, 159 },
    { 76, 144, 91, 159 },
    { 100, 144, 115, 159 },
    { 116, 144, 131, 159 },
    { 132, 144, 147, 159 },
    { 148, 144, 163, 159 },
    { 164, 144, 179, 159 },
    { 188, 168, 235, 183 }
};
Ent g_arm9_0211F620[12] = {
    { 12, 112, 27, 127 },
    { 28, 112, 43, 127 },
    { 44, 112, 59, 127 },
    { 60, 112, 75, 127 },
    { 76, 112, 91, 127 },
    { 100, 112, 115, 127 },
    { 116, 112, 131, 127 },
    { 132, 112, 147, 127 },
    { 148, 112, 163, 127 },
    { 164, 112, 179, 127 },
    { 196, 128, 211, 143 },
    { 212, 128, 227, 143 }
};
Ent g_arm9_0211F680[13] = {
    { 12, 48, 27, 63 },
    { 28, 48, 43, 63 },
    { 44, 48, 59, 63 },
    { 60, 48, 75, 63 },
    { 76, 48, 91, 63 },
    { 100, 48, 115, 63 },
    { 116, 48, 131, 63 },
    { 132, 48, 147, 63 },
    { 148, 48, 163, 63 },
    { 164, 48, 179, 63 },
    { 188, 48, 203, 63 },
    { 204, 48, 219, 63 },
    { 220, 48, 235, 63 }
};
Ent g_arm9_0211F750[13] = {
    { 12, 80, 27, 95 },
    { 28, 80, 43, 95 },
    { 44, 80, 59, 95 },
    { 60, 80, 75, 95 },
    { 76, 80, 91, 95 },
    { 100, 80, 115, 95 },
    { 116, 80, 131, 95 },
    { 132, 80, 147, 95 },
    { 148, 80, 163, 95 },
    { 164, 80, 179, 95 },
    { 188, 80, 203, 95 },
    { 204, 80, 219, 95 },
    { 220, 80, 235, 95 }
};
Ent g_arm9_0211F7B8[13] = {
    { 12, 96, 27, 111 },
    { 28, 96, 43, 111 },
    { 44, 96, 59, 111 },
    { 60, 96, 75, 111 },
    { 76, 96, 91, 111 },
    { 100, 96, 115, 111 },
    { 116, 96, 131, 111 },
    { 132, 96, 147, 111 },
    { 148, 96, 163, 111 },
    { 164, 96, 179, 111 },
    { 188, 96, 203, 111 },
    { 204, 96, 219, 111 },
    { 220, 96, 235, 111 }
};
Ent g_arm9_0211F6E8[13] = {
    { 12, 64, 27, 79 },
    { 28, 64, 43, 79 },
    { 44, 64, 59, 79 },
    { 60, 64, 75, 79 },
    { 76, 64, 91, 79 },
    { 100, 64, 115, 79 },
    { 116, 64, 131, 79 },
    { 132, 64, 147, 79 },
    { 148, 64, 163, 79 },
    { 164, 64, 179, 79 },
    { 188, 64, 203, 79 },
    { 204, 64, 219, 79 },
    { 220, 64, 235, 79 }
};
u16 g_arm9_0211F820[78] = {
    0x20, 0x21, 0x22, 0x23, 0x24, 0x0, 0x25, 0x26, 0x27, 0x28, 0x29,
    0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x0, 0x2f, 0x30, 0x31, 0x32, 0x33,
    0x34, 0x35, 0x36, 0x37, 0x38, 0x0, 0x39, 0x0, 0x0, 0x0, 0x0,
    0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x0, 0x3f, 0x40, 0x41, 0x42, 0x43,
    0x44, 0x45, 0x46, 0x47, 0x48, 0x0, 0x49, 0x4a, 0x4b, 0x4c, 0x4d,
    0x4e, 0x4f, 0x50, 0x51, 0x52, 0x0, 0x53, 0x0, 0x0, 0x0, 0x0,
    0x12, 0x11, 0x10, 0xe, 0xf, 0x0, 0x18, 0xb, 0x13, 0x14, 0x68,
    0x0
};
Ent020571A0 g_arm9_0211F8BC[17] = {
    { 0, 525, 16, 48, 0, 0, 2, 1, 1 },
    { 1, 360, 196, 128, 1, 0, 0, 1, 1 },
    { 2, 360, 212, 128, 1, 0, 2, 1, 1 },
    { 3, 523, 192, 148, 2, 0, 0, 1, 1 },
    { 4, 523, 192, 168, 2, 0, 2, 1, 1 },
    { 8, 525, 136, 16, 0, 0, 0, 1, 0 },
    { 9, 525, 144, 16, 0, 0, 1, 1, 0 },
    { 10, 525, 152, 16, 0, 0, 1, 1, 0 },
    { 11, 525, 160, 16, 0, 0, 1, 1, 0 },
    { 12, 525, 168, 16, 0, 0, 1, 1, 0 },
    { 13, 525, 176, 16, 0, 0, 1, 1, 0 },
    { 14, 525, 184, 16, 0, 0, 1, 1, 0 },
    { 15, 525, 192, 16, 0, 0, 1, 1, 0 },
    { 16, 525, 200, 16, 0, 0, 1, 1, 0 },
    { 17, 525, 208, 16, 0, 0, 1, 1, 0 },
    { 18, 525, 216, 16, 0, 0, 1, 1, 0 },
    { 19, 525, 224, 16, 0, 0, 1, 1, 0 }
};

/* .bss */
State0216CF5C data_0216CF5C;

/* 0x02056C7C */
void func_arm9_02056C7C(void)
{
    NameEntry *o;
    u16 *p;
    s32 i;

    o = sub_02082320(func_arm9_02056E24, 0x118);
    o->len = 0;
    o->mode = func_arm9_02058868();
    { s32 t = func_arm9_02058830(); if (t == 0) { o->f1c = 0; } else { o->f1c = 1; } }
    o->x22 = func_arm9_020588B4();
    o->x23 = func_arm9_020588C4();
    o->max = func_arm9_02058878();
    p = func_arm9_02058888();
    o->buf = p;
    if (p == 0) {
        o->buf = o->a5c;
        o->a5c[0] = 0xffff;
    } else if (o->mode <= 3) {
        for (i = 0; i < o->max; i++) {
            o->a5c[i] = p[i];
            p = o->buf;
            if (p[i] == 0xffff) {
                break;
            }
        }
        o->len = i;
    }
    if (o->mode <= 4) {
        for (i = 0; i < o->max; i++) {
            if (o->buf[i] == 0xffff) {
                break;
            }
        }
        o->len = i;
    }
    p = o->buf;
    i = 0;
    while (p[i] != 0xffff) {
        i++;
    }
    if (i < o->max) {
        do {
            o->buf[i] = 0xffff;
            i++;
        } while (i < o->max);
    }
    o->state = 0;
    o->f29 = 2;
    o->cur = 0;
    o->row = 0;
    o->col = 0;
    i = 0;
    do {
        o->a30[i] = 0xff;
        i++;
    } while (i < 0x14);
    sub_02058b74();
}

/* 0x02056E24 */
void func_arm9_02056E24(void)
{
    NameEntry *p = sub_0208245c();
    switch (p->state) {
    case 0:
        func_arm9_020571A0(p);
        break;
    case 1:
        func_arm9_020574CC(p);
        break;
    case 2:
        func_arm9_020575AC(p);
        break;
    case 3:
        func_arm9_0205855C(p);
        break;
    case 4:
        func_arm9_020585F8(p);
        break;
    case 5:
        func_arm9_0205861C(p);
        break;
    case 6:
        break;
    }
    sub_02058908();
}

/* 0x02056E8C */
void func_arm9_02056E8C(NameEntry *o)
{
    u16 *r = sub_0203bfac(o->mode + 0x34);
    sub_02051a04(o->b25, 1, 0, 0x10, 2, r, 0, o->x22, 4, 0, 0);
}

/* 0x02056EF0 */
void func_arm9_02056EF0(NameEntry *obj)
{
    u16 text[13];
    s32 i;

    for (i = 0; i < 13; i++) {
        text[i] = obj->buf[i];
    }
    if (obj->mode == 3) {
        for (i = 0; i < obj->max; i++) {
            /* The same test twice is on purpose, don't simplify it. The ROM works i * 2 out again for the store (fn+0x54,
               0x60), which the compiler only does when the store can be reached from two tests; it then merges the two
               compares into one. A different second value would leave a second compare. The same studio's Digimon World DS
               has such doubled tests, visible in its ROM (link_screen.c, training_menu.c, cmd_farm.c). Perhaps a slip in
               the original. */
            if (text[i] == 0xffff || text[i] == 0xffff) {
                text[i] = 0;
            }
        }
        text[obj->max] = 0;
        text[obj->max + 1] = 0x5e;
        text[obj->max + 2] = 0xffff;
    }
    sub_02051a04(obj->b25, 0x11, 1, 0xc, 2, text, 0x20, obj->x22 + 2, 3, 2, 0x82);
}

/* 0x02056FF8 */
void func_arm9_02056FF8(NameEntry *p)
{
    u16 buf[22];
    s32 i;
    s32 j;
    u8 n;
    u8 c;
    u16 *t;

    t = g_arm9_0211F820;
    if (p->mode <= 3) {
        c = p->x22 + 1;
    } else {
        c = p->x22 + 2;
    }
    for (i = 0; i < 7; i++) {
        n = 0;
        for (j = 0; j < 11; j++) {
            buf[n++] = *t;
            if (j != 5) {
                buf[n++] = 0;
            }
            t++;
        }
        buf[n] = 0xffff;
        sub_02051a04(p->b26, 1, i * 2 + 1, 0x14, 2, buf, i * 0x2a, c, 3, 2, 2);
    }
    if (p->f29 == 2) {
        t = g_arm9_0211F540;
    } else {
        t = g_arm9_0211F558;
    }
    for (i = 0; i < 4; i++) {
        n = 0;
        for (j = 0; j < 3; j++) {
            buf[n++] = *t++;
            buf[n++] = 0;
        }
        buf[n] = 0xffff;
        sub_02051a04(p->b26, 0x17, i * 2 + 1, 5, 2, buf, i * 10 + 0x126, p->x22 + 1, 3, 2, 2);
    }
}

/* 0x020571A0 */
void func_arm9_020571A0(NameEntry *o)
{
    Cfg020571A0 c;
    u32 i;
    Ent020571A0 *t;
    s32 col;

    t = g_arm9_0211F8BC;
    if (o->f1c & 1) {
        col = 0xfe;
    } else {
        col = 0xff;
    }
    for (i = 0; i < 0x11; i++) {
        if (o->mode >= 4 && t->idx >= 5 && t->idx <= 7) {
            t++;
            continue;
        }
        {
            o->a30[t->idx] = sub_02058b9c(t->a, t->b, t->c, o->x23 + t->d, t->e, col);
            if (t->f != 0) {
                sub_020590f4(o->a30[t->idx], t->f);
            }
            if (t->g != 0) {
                sub_0205904c(o->a30[t->idx], t->g);
            }
            if (t->h == 1) {
                sub_02058ee4(o->a30[t->idx]);
            }
        }
        t++;
    }
    for (i = 0; (s32)i < o->max; i++) {
        sub_02058ee4(o->a30[8 + i]);
        if (o->cur == i) {
            sub_02059094(o->a30[8 + i], 0);
        } else {
            sub_02059094(o->a30[8 + i], 1);
        }
    }
    if (o->f1c & 1) {
        sub_0204b64c(0, 0, 0);
        sub_0204b64c(1, 0, 0);
        o->b27 = sub_0204ef08(2, -1, o->x22 + 3);
        o->b28 = sub_0204ef08(0, -1, o->x22 + 4);
        sub_0204e848(0, 1);
        o->b24 = sub_0204e95c(0xad, -1, o->x22);
        c.f0 = 1;
        } else {
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        o->b27 = sub_0204edbc(2, -1, o->x22 + 3);
        o->b28 = sub_0204edbc(0, -1, o->x22 + 4);
        sub_0204e82c(0, 1);
        o->b24 = sub_0204e8d4(0xad, -1, o->x22);
        c.f0 = 0;
    }
    c.f4 = 0;
    c.f8 = 1;
    c.fc = o->b24;
    c.f10 = 0;
    c.f14 = 1;
    c.f18 = 0x20;
    c.f1c = 4;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0xffff;
    c.f26 = 0x3a;
    c.f28 = 0xffff;
    c.f2c = 0;
    o->b25 = sub_0204f510(&c);
    c.f4 = 1;
    c.f8 = 5;
    c.fc = o->b24;
    c.f10 = 1;
    if (o->mode <= 3) {
        c.f14 = 5;
    } else {
        c.f14 = 0x16;
    }
    c.f18 = 0x1d;
    c.f1c = 0x11;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0xffff;
    c.f26 = 0x13e;
    c.f28 = 0xffff;
    c.f2c = 0;
    o->b26 = sub_0204f510(&c);
    o->state = 1;
    o->step = 0;
}

/* 0x020574CC */
void func_arm9_020574CC(NameEntry *p)
{
    s32 i;

    switch (p->step) {
    case 0:
        p->wait = 0x1e;
        p->step = p->step + 1;
        return;
    case 1:
        p->wait = p->wait - 1;
        if (p->wait == 0x1d) {
            i = 0;
            do {
                if (p->a30[i] != 0xff) {
                    p->a30[i] = ((Rec02058EA4 *)sub_02058ea4(p->a30[i]))->unkC;
                }
                i++;
            } while (i < 0x14);
            func_arm9_02056FF8(p);
            sub_020590cc(p->a30[5], 10);
            func_arm9_02056E8C(p);
            func_arm9_02056EF0(p);
            if (p->mode >= 4) {
                sub_02058f3c(p->a30[0], 0xc0, 0x30);
                p->col = 10;
                p->row = 0;
            }
        }
        if (p->wait <= 0) {
            p->state = 2;
        }
        break;
    }
}

/* 0x020575AC */
void func_arm9_020575AC(NameEntry *o)
{
    s32 act;
    u8 old2d;
    u8 old2e;
    u8 old2b;
    s32 sel;
    s32 touched;
    u16 r;
    s32 hi;
    s32 lo;
    s32 i;

    old2d = o->col;
    old2e = o->row;
    act = 0;
    old2b = o->cur;
    sel = 0;
    touched = 0;

    r = sub_02055d70(g_arm9_0211F680, 13);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            act = 1;
            o->col = hi;
            o->row = 0;
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 0;
                touched = 1;
            }
        }
    }

    r = sub_02055d70(g_arm9_0211F6E8, 13);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            act = 1;
            o->col = hi;
            o->row = 1;
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 1;
                touched = 1;
            }
        }
    }

    r = sub_02055d70(g_arm9_0211F750, 13);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            act = 1;
            o->col = hi;
            o->row = 2;
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 2;
                touched = 1;
            }
        }
    }

    r = sub_02055d70(g_arm9_0211F7B8, 13);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            act = 1;
            o->col = hi;
            o->row = 3;
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 3;
                touched = 1;
            }
        }
    }

    r = sub_02055d70(g_arm9_0211F620, 12);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            o->col = hi;
            o->row = 4;
            if (o->col == 10) {
                sel = 1;
            } else if (o->col == 11) {
                sel = 2;
            } else {
                act = 1;
            }
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 4;
                touched = 1;
            }
        }
    }

    r = sub_02055d70(g_arm9_0211F570, 11);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            o->col = hi;
            o->row = 5;
            if (o->col == 10) {
                act = 2;
            } else {
                act = 1;
            }
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 5;
                touched = 1;
            }
        }
    }

    r = sub_02055d70(g_arm9_0211F5C8, 11);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3) {
            if (o->mode <= 3 || hi >= 10) {
                o->col = hi;
                o->row = 6;
                if (o->col == 10) {
                    old2d = 10;
                    o->col = 10;
                    o->row = 6;
                }
            }
            old2e = 5;
            sub_020590cc(o->a30[3], 0);
            sub_020590cc(o->a30[4], 2);
            act = 1;
            touched = 1;
        } else {
            if (o->mode > 3) {
                old2d = 10;
                o->col = 10;
                o->row = 6;
                old2e = 5;
                sub_020590cc(o->a30[3], 0);
                sub_020590cc(o->a30[4], 2);
                act = 1;
                touched = 1;
            } else {
                if (o->mode <= 3 || (r & 0xff) >= 10) {
                    o->col = r;
                    o->row = 6;
                    touched = 1;
                    if (o->col == 10) {
                        old2d = 10;
                        o->col = 10;
                        o->row = 6;
                        old2e = 5;
                        sub_020590cc(o->a30[3], 0);
                        sub_020590cc(o->a30[4], 2);
                        act = touched;
                    }
                }
            }
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3) {
                if (o->mode <= 3 || lo >= 10) {
                    o->col = lo;
                    o->row = 6;
                }
                if (hi == 10) {
                    o->col = 10;
                    o->row = 6;
                }
                touched = 1;
            } else {
                if (o->mode <= 3 || lo >= 10) {
                    o->col = lo;
                    o->row = 6;
                }
                if (hi == 10) {
                    o->col = 10;
                    o->row = 6;
                }
                touched = 1;
            }
        }
    }

    if (touched) {
        if (!(o->col == 10 && o->row == 4)) {
            sub_020590cc(o->a30[1], 0);
        }
        if (!(o->col == 11 && o->row == 4)) {
            sub_020590cc(o->a30[2], 2);
        }
    }

    if (act == 0 && o->col == old2d && o->row == old2e) {
        if (sub_02080abc() & 1) {
            if (o->col == 10 && o->row == 5) {
                act = 2;
            } else if (o->col == 10 && o->row == 4) {
                sel = 1;
            } else if (o->col == 11 && o->row == 4) {
                sel = 2;
            } else {
                act = 1;
            }
        } else if (sub_02080abc() & 2) {
            act = 2;
        } else if (sub_02080aec() & 0x40) {
            if (o->row != 0) {
                o->row--;
            }
        } else if (sub_02080aec() & 0x80) {
            if (o->row < 6) {
                if (o->row == 4) {
                    if (o->col == 11) {
                        o->col = 10;
                    }
                } else if (o->row == 3 && o->col == 12) {
                    o->col = 11;
                }
                o->row++;
            }
        } else if (sub_02080aec() & 0x20) {
            if (o->mode <= 3) {
                if (o->col != 0) {
                    o->col--;
                }
            } else if (o->row < 7) {
                if (o->col > 10) {
                    o->col--;
                }
            }
        } else if (sub_02080aec() & 0x10) {
            if (o->mode <= 3) {
                if (o->row <= 3) {
                    if (o->col < 12) {
                        o->col++;
                    }
                } else if (o->row == 4) {
                    if (o->col < 11) {
                        o->col++;
                    }
                } else if (o->row >= 5) {
                    if (o->col < 10) {
                        o->col++;
                    }
                }
            } else {
                if (o->row == 4) {
                    if (o->col == 10) {
                        o->col++;
                    }
                } else if (o->row < 4) {
                    if (o->col < 12) {
                        o->col++;
                    }
                }
            }
        }

        if ((sub_02080abc() & 0x200) || sel == 1) {
            if (o->cur != 0) {
                o->cur--;
            }
        }
        if ((sub_02080abc() & 0x100) || sel == 2) {
            if (o->cur < o->max - 1 && o->cur < o->len) {
                o->cur++;
            }
        }
        if (sub_02080abc() & 8) {
            old2d = 10;
            o->col = 10;
            o->row = 6;
            old2e = 5;
            if (o->f29 == 0) {
                sub_020590cc(o->a30[5], 10);
            } else {
                sub_020590cc(o->a30[5], 4);
            }
            if (o->f29 == 1) {
                sub_020590cc(o->a30[6], 11);
            } else {
                sub_020590cc(o->a30[6], 6);
            }
            if (o->f29 == 2) {
                sub_020590cc(o->a30[7], 12);
            } else {
                sub_020590cc(o->a30[7], 8);
            }
            sub_020590cc(o->a30[1], 0);
            sub_020590cc(o->a30[2], 2);
        }
    }

    if (act == 1) {
        if (o->row == 6 && o->col == 10) {
            u16 flag;
            u8 cnt;
            s32 len;
            s32 msg;

            if (o->f1c & 1) {
                flag = 0;
            } else {
                flag = 4;
            }
            cnt = 0;
            len = o->len;
            for (i = 0; i < len; i++) {
                if (o->buf[i] == 0) {
                    cnt++;
                }
            }
            if (len != 0 && cnt != len && o->mode <= 3) {
                sub_0203db5c();
                sub_0203db84(0, o->buf);
                msg = 0xffff;
                switch (o->mode) {
                case 0:
                    msg = 0xc1;
                    break;
                case 1:
                    sub_0203db84(1, sub_0203d720(((DigimonData *)sub_02032ae4(func_arm9_020588E8()))->species));
                    msg = 0xc2;
                    break;
                case 2:
                    break;
                case 3:
                    msg = 0xc3;
                    break;
                }
                if (msg != 0xffff) {
                    sub_0202c1a8(msg, 1, -1, o->x22 + 5, o->x23 + 3, flag);
                    o->state = 3;
                    sub_0204bfa4(1);
                } else {
                    o->state = 5;
                    sub_0204bfa4(1);
                }
            } else if (o->mode == 4) {
                sub_0204bfa4(1);
                o->state = 5;
            } else if (o->mode == 5) {
                s32 idx = -1;
                if (len == o->max && cnt != len) {
                    idx = func_arm9_020584DC(o);
                }
                if (idx >= 0) {
                    s32 id = idx + 0xe61;
                    if (sub_0202eafc(id) == 0) {
                        sub_0204bfa4(0x8c);
                        sub_0202ea00(id);
                        msg = 0xc8;
                    } else {
                        msg = 0xc9;
                        sub_0204bfa4(4);
                    }
                } else {
                    msg = 0xca;
                    sub_0204bfa4(4);
                }
                sub_0202c1a8(msg, 1, -1, o->x22 + 5, o->x23 + 3, flag | 2);
                o->state = 4;
            } else {
                sub_0204bfa4(4);
            }
        } else {
            if (o->col <= 9) {
                u8 c;
                u16 *tbl = g_arm9_0211F820;
                o->f29 = 2;
                c = o->col;
                if (c >= 5) {
                    c++;
                }
                o->buf[o->cur] = tbl[o->row * 11 + c];
            } else {
                o->f29 = 2;
                o->buf[o->cur] = g_arm9_0211F540[(o->col - 10) + o->row * 3];
            }
            o->cur++;
            if (o->max <= o->cur) {
                o->cur = o->max - 1;
            }
            for (i = 0; i < o->max; i++) {
                /* The same test twice is on purpose, don't simplify it: the ROM works index and literal out again for the
                   store (fn+0xa84, 0xa9c). Reason and evidence: see 0x02056EF0. */
                if (o->buf[i] == 0xffff || o->buf[i] == 0xffff) {
                    o->len = i;
                    o->buf[i] = 0xffff;
                    break;
                }
            }
            if (i == o->max) {
                o->len = o->max;
                o->buf[o->len] = 0xffff;
            }
            func_arm9_02056EF0(o);
            for (i = 0; i < o->max; i++) {
                if (i == o->cur) {
                    sub_020590cc(o->a30[8 + i], 0);
                    sub_02059074(o->a30[8 + i], 0);
                } else {
                    sub_020590cc(o->a30[8 + i], 1);
                    sub_02059074(o->a30[8 + i], 1);
                }
            }
            sub_0204bfa4(1);
        }
    } else if (act == 2) {
        if (o->buf[o->cur] == 0xffff || o->buf[o->cur] == 0xffff) { /* twice on purpose, as above (fn+0xb74, 0xb90) */
            if (o->cur != 0) {
                o->buf[o->cur] = 0xffff;
                o->cur--;
                o->buf[o->cur] = 0xffff;
            }
        } else {
            for (i = o->cur; i < o->max; i++) {
                o->buf[i] = o->buf[i + 1];
            }
            if (o->buf[i] != 0xffff) {
                o->buf[i] = 0xffff;
            }
        }
        func_arm9_02056EF0(o);
        for (i = 0; i < o->max; i++) {
            if (i == o->cur) {
                sub_020590cc(o->a30[8 + i], 0);
                sub_02059074(o->a30[8 + i], 0);
            } else {
                sub_020590cc(o->a30[8 + i], 1);
                sub_02059074(o->a30[8 + i], 1);
            }
        }
        if (o->len != 0) {
            o->len--;
        }
        sub_0204bfa4(3);
    }

    if (o->col != old2d || o->row != old2e) {
        s16 x;
        s16 y;

        x = y = -1;
        sub_020590cc(o->a30[3], 0);
        sub_020590cc(o->a30[4], 2);
        if (o->row == 5 && o->col == 10) {
            sub_020590cc(o->a30[3], 1);
        } else if (o->row == 6 && o->col == 10) {
            sub_020590cc(o->a30[4], 3);
        }
        if (o->col <= 4) {
            if (o->row <= 6) {
                x = o->col * 16 + 0x10;
                y = o->row * 16 + 0x30;
            }
        } else if (o->col <= 9) {
            if (o->row <= 6) {
                x = (o->col - 5) * 16 + 0x68;
                y = o->row * 16 + 0x30;
            }
        } else if (o->row <= 3) {
            x = (o->col - 10) * 16 + 0xc0;
            y = o->row * 16 + 0x30;
        } else if (o->row == 4) {
            if (o->col == 10) {
                sub_020590cc(o->a30[1], 1);
            } else {
                sub_020590cc(o->a30[2], 3);
            }
        }
        if (old2e == 4) {
            if (old2d == 10) {
                sub_020590cc(o->a30[1], 0);
            } else if (old2d == 11) {
                sub_020590cc(o->a30[2], 2);
            }
        }
        if (act == 0) {
            sub_0204bfa4(0);
        }
        if (x != -1 && y != -1) {
            sub_02058f3c(o->a30[0], x, y);
            sub_02058eb8(o->a30[0]);
            return;
        } else {
            sub_02058f10(o->a30[0]);
            return;
        }
    }
    if (o->cur == old2b) {
        return;
    }
    for (i = 0; i < o->max; i++) {
        if (i == o->cur) {
            sub_020590cc(o->a30[8 + i], 0);
            sub_02059074(o->a30[8 + i], 0);
        } else {
            sub_020590cc(o->a30[8 + i], 1);
            sub_02059074(o->a30[8 + i], 1);
        }
    }
    if (act != 0) {
        return;
    }
    sub_0204bfa4(0);
}

/* 0x020584DC */
s32 func_arm9_020584DC(NameEntry *p)
{
    s32 i;
    u32 sum;
    u32 m;
    u16 *h;
    s32 n;
    u32 j;
    sum = 0;
    i = 0;
    n = p->max;
    m = 10000000;
    if (n > 0) {
        h = p->buf;
        do {
            sum += m * (h[i] - 1);
            m = m / 10;
            i++;
        } while (i < n);
    }
    for (j = 0; j < 4; j++) {
        if (sum == g_arm9_0211F530[j])
            return j;
    }
    return -1;
}

/* 0x0205855C */
void func_arm9_0205855C(NameEntry *p) {
    switch (sub_0202cbc4()) {
    case 0:
        sub_0204bfa4(1);
        sub_0202cb34();
        p->state = 5;
        break;
    case 1:
    case 0x270f:
        sub_0202cb34();
        if (p->f29 == 0) {
            sub_020590cc(p->a30[5], 10);
        } else if (p->f29 == 1) {
            sub_020590cc(p->a30[6], 11);
        } else if (p->f29 == 2) {
            sub_020590cc(p->a30[7], 12);
        }
        p->state = 2;
        break;
    }
}

/* 0x020585F8 */
void func_arm9_020585F8(NameEntry *p) {
    s32 r = sub_0202cbc4();
    if (r != 0) {
        return;
    }
    sub_0202cb34();
    p->state = 5;
}

/* 0x0205861C */
void func_arm9_0205861C(NameEntry *p)
{
    s32 i;

    switch (p->step) {
    case 0:
        p->wait = 0x1e;
        p->step += 1;
        break;
    case 1:
        p->wait -= 1;
        if (p->wait > 0) {
            return;
        }
        sub_0204f384(p->b24);
        sub_0204f99c(p->b25);
        sub_0204f99c(p->b26);
        i = 0xff;
        do {
            sub_02058dcc(i);
        } while (--i >= 0);
        if (p->f1c & 1) {
            sub_0204f2bc(p->b27);
            sub_0204f2bc(p->b28);
        } else {
            sub_0204f2b0(p->b27);
            sub_0204f2b0(p->b28);
        }
        func_arm9_02058820(1);
        sub_020823d8(sub_0208245c());
        p->state = 6;
        break;
    }
}

/* 0x020586DC */
void func_arm9_020586DC(void) {
    Task0205871C *p = sub_02082320(func_arm9_0205871C, 0x118);
    p->step = 0;
    p->wait = 0;
}

/* 0x02058700 */
s32 func_arm9_02058700(void)
{
    return data_0216CF5C.unk3 == 2;
}

/* 0x0205871C */
void func_arm9_0205871C(void)
{
    Task0205871C *o = sub_0208245c();
    s32 w = o->wait;

    if (w > 0) {
        o->wait = w - 1;
        return;
    }
    switch (o->step) {
    case 0:
        func_arm9_02058820(0);
        o->wait = 0x20;
        o->step = o->step + 1;
        return;
    case 1:
        o->step = o->step + 1;
        return;
    case 2:
        func_arm9_02056C7C();
        o->step = o->step + 1;
        return;
    case 3:
        if (data_0216CF5C.unk2 != 0) {
            o->step = o->step + 1;
        }
        return;
    case 4:
        if (data_0216CF5C.unk3 == 0) {
            sub_0203e8ec(-0x7fee, 1);
            if (func_arm9_02058868() == 3) {
                Obj0203E4F4 *q = sub_0203e4f4();
                sub_020cd26c(sub_020cd158(sub_0203e908(-0x7fdf)), q->name);
            }
        }
        data_0216CF5C.unk3 = 2;
        sub_020823d8(o);
        return;
    }
}

/* 0x02058820 */
void func_arm9_02058820(u8 v)
{
    data_0216CF5C.unk2 = v;
}

/* 0x02058830 */
u8 func_arm9_02058830(void)
{
    return data_0216CF5C.unk4;
}

/* 0x02058840 */
void func_arm9_02058840(void)
{
    data_0216CF5C.unk4 = 0;
}

/* 0x02058854 */
void func_arm9_02058854(void) {
    data_0216CF5C.unk4 = 1;
}

/* 0x02058868 */
u8 func_arm9_02058868(void)
{
    return data_0216CF5C.unk1;
}

/* 0x02058878 */
u8 func_arm9_02058878(void)
{
    return data_0216CF5C.unk0;
}

/* 0x02058888 */
u16 *func_arm9_02058888(void)
{
    return data_0216CF5C.unk8;
}

/* 0x02058898 */
void func_arm9_02058898(u8 p0, u8 p1, u8 p2, u16 *p3)
{
    data_0216CF5C.unk1 = p0;
    data_0216CF5C.unk3 = p1;
    data_0216CF5C.unk0 = p2;
    data_0216CF5C.unk8 = p3;
}

/* 0x020588B4 */
u8 func_arm9_020588B4(void)
{
    return data_0216CF5C.unk5;
}

/* 0x020588C4 */
u8 func_arm9_020588C4(void)
{
    return data_0216CF5C.unk6;
}

/* 0x020588D4 */
void func_arm9_020588D4(u8 a, u8 b) {
    data_0216CF5C.unk5 = a;
    data_0216CF5C.unk6 = b;
}

/* 0x020588E8 */
u32 func_arm9_020588E8(void)
{
    return data_0216CF5C.unkC;
}

/* 0x020588F8 */
void func_arm9_020588F8(u32 v)
{
    data_0216CF5C.unkC = v;
}
