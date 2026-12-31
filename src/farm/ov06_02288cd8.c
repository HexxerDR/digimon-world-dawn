/* From src\ov06\func_<ADDR>.c: ov06_02288cd8, 18 functions 0x02288CD8-0x0228A2B0.
 * Bodies are unchanged. Blocks "CLASH n" are switched off: solve them by hand, see the report. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/ov06.h"
#include "shared/ov14.h"

/* One entry of the list (0x11 of them, 0xcc bytes) */
typedef struct {
    s32 id;
    u16 *name;
    u16 h;
    s16 pad;
} Entry02289014;
/* The task object of the list (0x110 bytes, created in 02288CFC) */
typedef struct {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[8];
    s32 state;      /* 0x1c */
    s32 result;     /* 0x20 */
    s32 phase;      /* 0x24 */
    s32 f28;
    void *w2c;      /* 0x2c: the Digimon record */
    u8 f30;
    u8 f31;
    u8 pad32[2];
    s32 mode;       /* 0x34 */
    s8 f38;
    u8 f39;
    u8 pad3a[2];
    s32 sprites;    /* 0x3c handle */
    s16 cursor;     /* 0x40 */
    s16 top;        /* 0x42 */
    s16 row;        /* 0x44 */
    u8 pad46[2];
    Entry02289014 *entries; /* 0x48 */
    s32 count;      /* 0x4c */
} S02289014;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02288E18;
/* A button of 020CF314, the same layout as in ov06_0228bbbc */
typedef struct {
    u16 image;
    s16 x;
    s16 y;
    u8 d;
    u8 e;
    u8 f;
    u8 g;
    s16 h;
    s16 i;
    u16 padE;
} Button;
/* The task object of the screen around the list (created in 02289E34) */
typedef struct {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[8];
    u8 *f1c;        /* the Digimon record */
    s32 f20;        /* mode of the list */
    s32 state;      /* 0x24 */
    s32 f28;
    s32 f2c;
    s32 f30;
} O02289F2C;
/* a Digimon record of 0x78 bytes */
typedef struct { s32 w0; u8 rest[0x74]; } G02298A68;

/* own data */
const Box8 g_02297ddc = { 13, 5, 14, 2 };       /* the six list rows on the touch screen */
const Box8 g_02297de0 = { 4, 5, 12, 2 };        /* first row of text */
const Rect16 g_02297de4 = { 11, 24, 21, 24 };

Button g_02297f18[13] = {
    { 0xf1, 0x80, 0x60, 3, 0, 0, 1, 3, -1, 0 },
    { 0x16e, 0x8, 0xc0, 4, 0, 0, 1, 0, 1, 0 },
    { 0x15f, 0x68, 0x28, 4, 0, 0, 1, 0, -1, 0 },
    { 0x15f, 0xd8, 0x28, 4, 0, 0, 1, 2, -1, 0 },
    { 0x161, 0x9c, 0x20, 4, 0, 0, 1, 0, -1, 0 },
    { 0x161, 0x9c, 0x88, 4, 0, 0, 1, 1, -1, 0 },
    { 0x15c, 0xe8, 0x20, 4, 0, 0, 1, 0, -1, 0 },
    { 0xfb, 0x68, 0x28, 6, 0, 0, 1, 0, 1, 0 },
    { 0xfb, 0x68, 0x38, 6, 0, 0, 1, 0, 1, 0 },
    { 0xfb, 0x68, 0x48, 6, 0, 0, 1, 0, 1, 0 },
    { 0xfb, 0x68, 0x58, 6, 0, 0, 1, 0, 1, 0 },
    { 0xfb, 0x68, 0x68, 6, 0, 0, 1, 0, 1, 0 },
    { 0xfb, 0x68, 0x78, 6, 0, 0, 1, 0, 1, 0 },
};

Button g_02297fe8[13] = {
    { 0xf1, 0x80, 0x60, 3, 0, 0, 1, 2, -1, 0 },
    { 0x16e, 0x8, 0xc0, 4, 0, 0, 1, 0, 1, 0 },
    { 0x15f, 0x68, 0x28, 4, 0, 0, 1, 0, -1, 0 },
    { 0x15f, 0xd8, 0x28, 4, 0, 0, 1, 2, -1, 0 },
    { 0x161, 0x9c, 0x20, 4, 0, 0, 1, 0, -1, 0 },
    { 0x161, 0x9c, 0x88, 4, 0, 0, 1, 1, -1, 0 },
    { 0x15c, 0xe8, 0x20, 4, 0, 0, 1, 0, -1, 0 },
    { 0xfa, 0x68, 0x28, 6, 0, 0, 1, 0, 1, 0 },
    { 0xfa, 0x68, 0x38, 6, 0, 0, 1, 0, 1, 0 },
    { 0xfa, 0x68, 0x48, 6, 0, 0, 1, 0, 1, 0 },
    { 0xfa, 0x68, 0x58, 6, 0, 0, 1, 0, 1, 0 },
    { 0xfa, 0x68, 0x68, 6, 0, 0, 1, 0, 1, 0 },
    { 0xfa, 0x68, 0x78, 6, 0, 0, 1, 0, 1, 0 },
};

/* .bss: 0x02298A64 id of the screen task and, from +4 (0x02298A68), its record: ONE object, because 02289EB4 stores the
   record's first word as literal 02298A64 + 4; 0x02298A60 id of the list task */
struct { s32 task; G02298A68 rec; } g_02298a64;
s32 g_02298a60;

S02289014 *func_ov06_02288CD8(void);
void func_ov06_02288CFC(void *a, s32 b);
void func_ov06_02288D90(void);
s32 func_ov06_02288DB0(void);
s32 func_ov06_02288DCC(void);
s32 func_ov06_02288DDC(void);
void func_ov06_02288E18(S02289014 *o);
void func_ov06_02288F6C(void);
void func_ov06_02289014(void);
void func_ov06_0228998C(S02289014 *o);
void func_ov06_02289BA8(S02289014 *o);
void func_ov06_02289BF8(S02289014 *o);
void *func_ov06_02289E10(void);
void func_ov06_02289EB4(O02289F2C *o);
void func_ov06_02289F10(void);
void func_ov06_02289F2C(void);

/* 0x02288CD8 */
S02289014 *func_ov06_02288CD8(void)
{
    if (g_02298a60 != 0) {
        return sub_02082478(g_02298a60);
    }
    return 0;
}

/* 0x02288CFC */
void func_ov06_02288CFC(void *a, s32 b)
{
    S02289014 *o = sub_02082320(func_ov06_02289014, 0x110);
    o->f10 = func_ov06_02288F6C;
    o->w2c = a;
    o->result = 0;
    o->phase = 1;
    sub_0204e864(&o->f30, &o->f31);
    o->f28 = 0;
    o->f38 = -1;
    o->f39 = 0xFF;
    o->entries = 0;
    o->count = 0;
    o->sprites = -1;
    o->mode = b;
    func_ov06_02288E18(o);
    g_02298a60 = sub_020824b8(o);
}

/* 0x02288D90 */
void func_ov06_02288D90(void)
{
    if (g_02298a60 != 0) {
        sub_020823e8(g_02298a60);
    }
}

/* 0x02288DB0 */
s32 func_ov06_02288DB0(void)
{
    return g_02298a60 == 0;
}

/* 0x02288DCC */
s32 func_ov06_02288DCC(void)
{
    return func_ov06_02288CD8()->result;
}

/* 0x02288DDC */
s32 func_ov06_02288DDC(void)
{
    S02289014 *p = func_ov06_02288CD8();
    if (p->entries == 0) {
        return -1;
    }
    if (p->count == 0) {
        return -1;
    }
    return p->entries[p->cursor].id;
}

/* 0x02288E18 */
void func_ov06_02288E18(S02289014 *o)
{
    Cfg02288E18 c;
    o->state = 0;
    o->cursor = 0;
    o->top = 0;
    o->row = 0;
    o->f38 = sub_0204e95c(0x99, -1, 8);
    c.a = 3;
    c.b = 0xb;
    c.c = 0;
    c.d = o->f38;
    c.e = 0xb;
    c.f = 0x18;
    c.g = 0x15;
    c.h = 0x18;
    c.i = 0;
    c.j = 0;
    c.k = 0xffff;
    c.l = 0x90;
    c.m = 0xffff;
    c.n = 0;
    o->f39 = sub_0204f510(&c);
    if (o->mode == 0) {
        o->sprites = sub_020cf314(g_02297fe8, 0xd, 0, 1);
    } else {
        o->sprites = sub_020cf314(g_02297f18, 0xd, 0, 1);
    }
    func_ov06_0228998C(o);
    func_ov06_02289BF8(o);
    if (o->count == 0) {
        sub_020cfe24(o->sprites, 2, 999, 0);
        sub_020cfe24(o->sprites, 3, 999, 0);
        sub_020cfe24(o->sprites, 4, 999, 0);
        sub_020cfe24(o->sprites, 5, 999, 0);
    }
}

/* 0x02288F6C */
void func_ov06_02288F6C(void)
{
    S02289014 *o = sub_0208245c();
    if (o->sprites >= 0) {
        sub_020cf6bc(o->sprites);
    }
    if (o->f39 != 0xFF) {
        sub_0204f99c(o->f39);
        o->f39 = 0xFF;
    }
    if (o->f38 >= 0) {
        sub_0204f4a4(o->f38);
        o->f38 = -1;
    }
    sub_0204a984(o->f30, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(o->f31, 0, 0, 0x20, 0x18, 0);
    func_ov06_02289BA8(o);
    g_02298a60 = 0;
}

/* 0x02289014 */
void func_ov06_02289014(void)
{
    S02289014 *o = func_ov06_02288CD8();
    u32 act = 0;

    o->result = 0;
    if (o->phase != 1) {
        return;
    }

    if (o->count <= 6) {
        sub_020cfd94(o->sprites, 6);
    } else {
        sub_020cfd04(o->sprites, 6);
    }

    switch (o->state) {
    case 0: {
        s32 oldCursor;
        s32 oldRow;
        s32 oldTop;

        if (o->count == 0) {
            o->state = 7;
            return;
        }
        oldCursor = o->cursor;
        if (sub_0208113c() != 0) {
            u32 x = sub_0208118c();
            u32 y = sub_0208119c();
            s32 hit = sub_020ccd2c(g_02297ddc, 6, x, y);

            if (o->count < 6 && hit >= o->count) {
                hit = -1;
            }
            if (sub_0208114c() != 0) {
                switch (sub_020cfb40(o->sprites, -1, x, y)) {
                case 1:
                    act |= 2;
                    break;
                case 4:
                    if (o->top > 0) {
                        o->top--;
                        act |= 0x200;
                        o->cursor--;
                    }
                    break;
                case 5:
                    if (o->top < o->count - 6) {
                        o->top++;
                        act |= 0x200;
                        o->cursor++;
                    }
                    break;
                case -1:
                    if (o->cursor == o->top + hit) {
                        act |= 1;
                    }
                    break;
                }
            }
            if (act == 0 && hit >= 0) {
                act |= 0x100;
                o->cursor = o->top + hit;
            }
            if (act == 0 && o->count > 6 && x >= 0xe8 && x <= 0xf8 && y >= 0x20 && y <= 0x90) {
                float step = 96.0f / (o->count - 6);
                s16 top = (s32)((s32)(y - 0x28) / step);
                s32 row;

                if (top < 0) {
                    top = 0;
                }
                if (top > o->count - 6) {
                    top = o->count - 6;
                }
                act |= 0x200;
                row = o->cursor - o->top;
                o->top = top;
                o->cursor = top + row;
            }
        } else {
            if (sub_02080abc() & 1) {
                act |= 1;
            } else if (sub_02080abc() & 2) {
                act |= 2;
            } else if (sub_020ccbdc(0x40, o->cursor == 0) != 0) {
                act |= 8;
            } else if (sub_020ccbdc(0x80, o->cursor == o->count - 1) != 0) {
                act |= 0x10;
            } else if (sub_02080aec() & 0x20) {
                act |= 0x20;
            } else if (sub_02080aec() & 0x10) {
                act |= 0x40;
            }
        }

        if (act & 2) {
            sub_0204bfa4(3);
            o->result = 2;
            return;
        }
        if (act & 1) {
            sub_020cfc44(o->sprites, 2, 1, 1);
            sub_020cfc44(o->sprites, 3, 3, 1);
            sub_020cfd94(o->sprites, 1);
            o->state = 1;
            return;
        }
        if (act != 0) {
            oldRow = o->row;
            oldTop = o->top;
            if (act & 8) {
                o->cursor = (o->cursor + o->count - 1) % o->count;
            } else if (act & 0x10) {
                o->cursor = (o->cursor + o->count + 1) % o->count;
            } else if (act & 0x20) {
                if (o->count <= 6) {
                    if (o->cursor != 0) {
                        o->cursor = 0;
                    }
                } else {
                    s32 row = o->cursor - oldTop;

                    if (oldTop == 0) {
                        row = 0;
                    } else {
                        o->top = oldTop - 6;
                        if (o->top < 0) {
                            o->top = 0;
                        }
                    }
                    o->cursor = o->top + row;
                }
            } else if (act & 0x40) {
                if (o->count <= 6) {
                    if (o->cursor != o->count - 1) {
                        o->cursor = o->count - 1;
                    }
                } else {
                    s32 row = o->cursor - oldTop;

                    if (oldTop == o->count - 6) {
                        row = 5;
                    } else {
                        o->top = oldTop + 6;
                        if (o->top >= o->count - 6) {
                            o->top = o->count - 6;
                        }
                    }
                    o->cursor = o->top + row;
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

            if (oldRow != o->row) {
                sub_020cfec4(o->sprites, 2, o->row * 16 + 0x28, 1);
                sub_020cfec4(o->sprites, 3, o->row * 16 + 0x28, 1);
            }
            if (oldTop != o->top || (act & 0x200)) {
                func_ov06_02289BF8(o);
            }
            if (o->count > 6) {
                sub_020cfec4(o->sprites, 6, (s32)(96.0f * o->top / (o->count - 6)) + 0x20, 1);
            }
            if (oldRow != o->row || oldCursor != o->cursor) {
                sub_0204bfa4(0);
            }
        }

        if (o->top == 0) {
            sub_020cfd94(o->sprites, 4);
        } else {
            sub_020cfd04(o->sprites, 4);
        }
        if (o->top >= o->count - 6) {
            sub_020cfd94(o->sprites, 5);
        } else {
            sub_020cfd04(o->sprites, 5);
        }
        break;
    }

    case 1: {
        s32 msg;
        s32 id = o->entries[o->cursor].id;
        u16 *name = o->entries[o->cursor].name;
        u16 flags = 0;

        if (o->mode == 0) {
            if (id == sub_020cd588(o->w2c)) {
                msg = 0x154;
                sub_0204bfa4(4);
                flags |= 2;
            } else {
                msg = 0x159;
                sub_0203db84(flags, name);
                sub_0204bfa4(1);
            }
        } else if (id == 0) {
            msg = 0x157;
            sub_0204bfa4(1);
        } else if (id == sub_020cd50c(o->w2c)) {
            msg = 0x153;
            sub_0204bfa4(4);
            flags |= 2;
        } else {
            msg = 0x155;
            sub_0203db84(flags, name);
            sub_0204bfa4(1);
        }
        sub_0202c1a8(msg, 1, 0, 0xc, 7, flags);
        if (flags & 2) {
            o->state = 3;
        } else {
            o->state = 2;
        }
        break;
    }

    case 2: {
        s32 answer = sub_0202cbc4();

        if (sub_0202cbf8() == 0) {
            if (sub_02080abc() & 2) {
                sub_0204bfa4(3);
                answer = 1;
            }
        }
        if (answer < 0) {
            return;
        }
        sub_0202cb34();
        if (answer != 0) {
            o->state = 4;
            return;
        }
        if (o->mode == 0) {
            sub_0202c1a8(0x15a, 1, 0, 0xc, 7, 2);
        } else {
            sub_020cd4e4(o->w2c, func_ov06_02288DDC());
            sub_0204becc(sub_020d2db4(sub_020cd50c(o->w2c)));
            if (o->entries[o->cursor].id == 0) {
                sub_0202c1a8(0x158, 1, 0, 0xc, 7, 2);
            } else {
                sub_0202c1a8(0x156, 1, 0, 0xc, 7, 2);
            }
        }
        o->state = 5;
        break;
    }

    case 3:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        o->state = 4;
        break;

    case 4:
        sub_020cfc44(o->sprites, 2, 0, -1);
        sub_020cfc44(o->sprites, 3, 2, -1);
        sub_020cfd04(o->sprites, 1);
        o->state = 0;
        break;

    case 5:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        o->result = 1;
        o->state = 9;
        break;

    case 7:
        sub_0204bfa4(4);
        if (o->mode == 0) {
            sub_0202c1a8(0x152, 1, 0, 0xc, 7, 2);
        } else {
            sub_0202c1a8(0x151, 1, 0, 0xc, 7, 2);
        }
        o->state = 8;
        break;

    case 8:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        o->result = 2;
        o->state = 9;
        break;
    }
}

/* 0x0228998C */
void func_ov06_0228998C(S02289014 *o)
{
    Entry02289014 *p;
    s32 i;
    s32 n;
    if (o->entries != 0) {
        func_ov06_02289BA8(o);
    }
    o->count = 0;
    p = sub_020c6d68(g_0218EA0C, 0xcc, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    i = 0;
    o->entries = p;
    do {
        o->entries[i].id = -1;
        i++;
    } while (i < 0x11);
    if (o->mode == 0) {
        u32 mask;
        mask = sub_020cd4cc(o->w2c);
        n = 0;
        i = 0;
        do {
            if (i != 0 && (mask & (1 << i))) {
                o->entries[n].id = i;
                o->entries[n].name = sub_0203decc(o->entries[n].id);
                o->entries[n].h = (o->entries[n].id == sub_020cd588(o->w2c)) ? 2 : 1;
                n++;
            }
            i++;
        } while (i < 0x11);
    } else {
        u32 mask;
        mask = sub_020cd468(o->w2c);
        n = 0;
        if (sub_020cd50c(o->w2c) != 0) {
            o->entries[0].id = n;
            o->entries[0].name = sub_0203decc(o->entries[0].id + 0x11);
            o->entries[0].h = n;
            n++;
        }
        i = 1;
        do {
            if (mask & (1 << i)) {
                o->entries[n].id = i;
                o->entries[n].name = sub_0203decc(o->entries[n].id + 0x11);
                o->entries[n].h = (o->entries[n].id == sub_020cd50c(o->w2c)) ? 2 : 1;
                n++;
            }
            i++;
        } while (i < 9);
    }
    o->count = n;
    o->cursor = 0;
    o->top = 0;
    o->row = 0;
}

/* 0x02289BA8 */
void func_ov06_02289BA8(S02289014 *o)
{
    Entry02289014 *p = o->entries;
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, p);
        o->entries = 0;
    }
    o->count = 0;
    o->cursor = 0;
    o->top = 0;
    o->row = 0;
}

/* 0x02289BF8 */
void func_ov06_02289BF8(S02289014 *o)
{
    Box8 t;
    s32 i;
    u16 sum;
    s32 top;

    sum = 0;
    t = g_02297de0;
    sub_0204ff5c(o->f39, o->f38, g_02297de4, 0, 0);
    if (o->entries == 0) {
        return;
    }
    top = o->top;
    for (i = 0; i < 6 && top + i < o->count; i++) {
        if (o->entries[i + top].id == -1) {
            break;
        }
        sub_02051a04(o->f39, t.x, t.y, t.w, t.h, o->entries[i + top].name, sum, 8, 3, 2, 0);
        sum = t.w * t.h + sum;
        switch (o->entries[i + top].h) {
        case 0:
            sub_020cfe24(o->sprites, i + 7, 999, 0);
            break;
        case 1:
            sub_020cfc44(o->sprites, i + 7, 0, 1);
            sub_020cfe24(o->sprites, i + 7, 0x68, 0);
            break;
        case 2:
            sub_020cfc44(o->sprites, i + 7, 1, 1);
            sub_020cfe24(o->sprites, i + 7, 0x68, 0);
            break;
        }
        t.y += t.h;
    }
    for (; i < 6; i++) {
        sub_020cfe24(o->sprites, i + 7, 999, 0);
    }
}

/* 0x02289E10 */
void *func_ov06_02289E10(void)
{
    if (g_02298a64.task != 0) {
        return sub_02082478(g_02298a64.task);
    }
    return 0;
}

/* 0x02289E34 */
void func_ov06_02289E34(void *a, s32 b)
{
    O02289F2C *o = sub_02082320(func_ov06_02289F2C, 0x110);
    o->f10 = func_ov06_02289F10;
    o->f1c = a;
    o->f20 = b;
    o->state = 0;
    o->f28 = -1;
    o->f2c = 0;
    func_ov06_02289EB4(o);
    g_02298a64.task = sub_020824b8(o);
}

/* 0x02289E98 */
s32 func_ov06_02289E98(void)
{
    return g_02298a64.task == 0;
}

/* 0x02289EB4 */
void func_ov06_02289EB4(O02289F2C *o)
{
    o->state = 0;
    sub_02007528(&g_02298a64.rec, 0, 0x78);
    g_02298a64.rec.w0 = sub_0202e9d0();
    sub_020cd560(&g_02298a64.rec, 0);
    sub_020cd4e4(&g_02298a64.rec, 0);
    o->f28 = -1;
    o->f2c = 0;
}

/* 0x02289F10 */
void func_ov06_02289F10(void)
{
    sub_0208245c();
    g_02298a64.task = 0;
}

/* 0x02289F2C */
void func_ov06_02289F2C(void)
{
    O02289F2C *o = func_ov06_02289E10();
    switch (o->state) {
    case 0:
        func_ov06_02288CFC(o->f1c, o->f20);
        o->state = 5;
        return;
    case 5:
        if (o->f20 == 0) {
            func_ov06_0228A2D4(9, 0, 0);
        } else {
            func_ov06_0228A2D4(5, 0, 0);
        }
        o->state = 10;
        return;
    case 10: {
        s32 n;
        s32 r;
        if ((sub_02080aac() & 0xF0) == 0 && sub_0208113c() == 0) {
            if (o->f2c > 0) {
                o->f2c--;
            }
        } else {
            o->f2c = 10;
        }
        if (o->f2c == 0 && (n = func_ov06_02288DDC(), n != o->f28)) {
            if (o->f20 == 0) {
                sub_020cd560(&g_02298a64.rec, n);
                func_ov06_0228A3CC(2, &g_02298a64.rec, 0, 0);
            } else {
                sub_020cd4e4(&g_02298a64.rec, n);
                func_ov06_0228A3CC(3, &g_02298a64.rec, 0, 0);
            }
            o->f28 = n;
        }
        r = func_ov06_02288DCC();
        if (r == 2) {
            o->state = 100;
            return;
        }
        if (r != 1) {
            return;
        }
        o->f30 = func_ov06_02288DDC();
        func_ov06_02288D90();
        o->state = 0x78;
        return;
    }
    case 100:
        func_ov06_0228A3A0(1, 0);
        func_ov06_02288D90();
        o->state = 0x6E;
        return;
    case 0x6E:
        if (func_ov06_0228A384() == 0) {
            return;
        }
        if (func_ov06_02288DB0() == 0) {
            return;
        }
        sub_020823e8(g_02298a64.task);
        return;
    case 0x78:
        if (func_ov06_02288DB0() == 0) {
            return;
        }
        if (o->f20 == 0) {
            o->state = 300;
            return;
        }
        o->state = 200;
        return;
    case 200:
        o->state = 400;
        return;
    case 300:
        sub_020cca80(0, 0, 4);
        o->state = 0x136;
        return;
    case 0x136:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        func_ov06_0228CEBC();
        func_ov06_0228CE1C();
        func_ov06_0228C860();
        o->state = 0x140;
        return;
    case 0x140:
        if (func_ov06_0228C88C() == 0) {
            return;
        }
        sub_020cd560(o->f1c, o->f30);
        o->state = 0x14A;
        return;
    case 0x14A:
        func_ov06_0228C7E8(sub_020cd588(o->f1c), 1, 0);
        func_ov06_0228CE64(o->f1c + 0x30, g_021357C8.items);
        func_ov06_0228CDA8(o->f1c + 0x50, g_021357C8.digimon, 1);
        sub_0204bfa4(0x8B);
        o->state = 0x154;
    case 0x154:
        sub_020cc960(0, 0, 4);
        func_ov06_0228CB04();
        o->state = 0x15E;
        return;
    case 0x15E:
        if (sub_020ccba0(0) != 1) {
            o->state = 400;
        }
        return;
    case 400:
        func_ov06_02288CFC(o->f1c, o->f20);
        o->state = 10;
        return;
    }
}
