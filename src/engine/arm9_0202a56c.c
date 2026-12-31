/* Merged source file: arm9 0x0202A56C-0x0202E748, 92 functions.
 * Overlay switching, the touch/key cursor over spots, the dialog window and the window with up to three texts,
 * screen blending and clearing, and helpers over the farm records.
 * .rodata 0x02100A28-0x02100F08, .data 0x0211D970-0x0211DA08, .bss 0x02134A40-0x02134BE0. Flag: -ipa file */
#include "types.h"
#include "nitro_hwreg.h"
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
#include "shared/ov00.h"
#include "shared/globals.h"
#include "shared/heap.h"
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

/* not in the shared headers */
void func_arm9_02049B38(void *fn, void *arg);

/* ---- types ---- */

/* a place the cursor can stand on */
typedef struct {
    u16 flags;          /* 1 rectangle, 2 sprite, 4, 8 silent, 0x10 map object, 0x20 off, 0x40 */
    u16 id;             /* of the sprite or map object */
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} CursorSpot;

typedef struct CursorTask CursorTask;
typedef void (*CursorFn)(s32 result, s16 cursor, CursorTask *task);
struct CursorTask {
    u8 pad0[0x14];
    s32 id;             /* 0x14 */
    u8 pad18[4];
    s16 state;          /* 0x1c */
    s16 wait;           /* 0x1e */
    u8 pad20[2];
    u16 flags;          /* 0x22: 1 no wrap, 2 same row only, 4 same column only, 8 silent */
    s16 count;          /* 0x24 */
    s16 result;         /* 0x26 */
    s16 cursor;         /* 0x28 */
    s16 repeat;         /* 0x2a */
    u8 spots[32];       /* 0x2c: index into data_02134A58, 0xff = none */
    CursorFn fn;        /* 0x4c */
    u16 h50[8];         /* 0x50 */
    s32 w60;            /* 0x60 */
};

typedef struct {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} OamRec;

typedef struct {
    u16 num;
    u16 pad2;
    OamRec *recs;
} CellRec;

typedef struct {
    u8 pad0[0x2c];
    CellRec *cell;
} AnimState;

typedef struct {
    u8 pad0[2];
    s16 x;              /* 0x02 */
    u8 pad4[2];
    s16 y;              /* 0x06 */
    u8 pad8[0x40];
    CellRec **cells;    /* 0x48 */
    AnimState *anim;    /* 0x4c */
} Sprite;

typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
    u8 pad8[0x8c];
    u8 *w94;            /* 0x94 */
} MapObj;

typedef struct {
    s16 x;
    s16 y;
} Point;

typedef struct {
    s32 dx;
    s32 dy;
    s32 dist2;
    s32 valid;
} NearSpot;

typedef struct {
    s16 count;
    s16 xy[64];         /* x0, y0, x1, y1, ... */
} SpotPoints;

/* a value moving along a parabola */
typedef struct {
    s16 a;
    s16 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s16 x;
    s16 y;
    s16 x0;
    s16 y0;
} Tween;

/* result of 0x0204FBDC */
typedef struct {
    u8 pad0[4];
    u16 h4;
    u8 pad6[8];
    s16 x;              /* 0x0e */
    s16 y;              /* 0x10 */
    s16 w;              /* 0x12 */
    s16 h;              /* 0x14 */
} WindowRec;

typedef struct {
    u8 pad0[0x1c];
    s16 state;          /* 0x1c */
    s16 wait;           /* 0x1e */
    s32 w20;
    s32 w24;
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
    u16 *text;          /* 0x4c */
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
} DialogTask;

/* the task of the window with up to three texts */
typedef struct {
    u8 pad0[0x1c];
    s32 step;           /* 0x1c */
    s32 wait;           /* 0x20 */
    u16 flags;          /* 0x24 */
    u8 pad26[2];
    s32 touch;          /* 0x28 */
    u8 pad2c[4];
    u16 *text0;         /* 0x30 */
    u16 *text1;         /* 0x34 */
    u16 *text2;         /* 0x38 */
    u8 pad3c[2];
    u8 b3e;
    s8 b3f;
    u8 pad40;
    u8 win[3];          /* 0x41 */
    s16 h44;
    s16 cursor;         /* 0x46 */
    s16 answer;         /* 0x48 */
    s16 h4a;
    s16 h4c;
    u16 h4e;
} TextTask;

/* ---- own functions ---- */
void func_arm9_0202A610(s32 a);
void func_arm9_0202A7A0(void);
s32 func_arm9_0202A7C4(s16 a, s32 b, void *fn);
void func_arm9_0202A85C(void);
void func_arm9_0202A8F0(CursorTask *o);
void func_arm9_0202AC48(CursorTask *p);
void func_arm9_0202AD38(CursorTask *menu);
SpotPoints *func_arm9_0202B2A4(CursorTask *obj);
void func_arm9_0202B404(s32 p);
Rect16 func_arm9_0202B438(s32 x);
Rect16 func_arm9_0202B484(s32 x);
Rect16 func_arm9_0202B4D0(Sprite *o);
Rect16 func_arm9_0202B618(s32 id);
Rect16 func_arm9_0202B6E8(s32 id);
s32 func_arm9_0202B828(s32 id);
s32 func_arm9_0202B8A0(s32 id);
s32 func_arm9_0202B8B0(CursorTask *p);
s32 func_arm9_0202B93C(s32 a, s32 b, s32 c, s32 d, u16 e, s32 obj);
s32 func_arm9_0202BBEC(s32 idx, s32 id);
s32 func_arm9_0202BEE8(Tween *p);
s32 func_arm9_0202C044(u16 p0, s16 p1, s16 p2);
s32 func_arm9_0202C064(u16 p0, s16 p1, s16 p2);
s32 func_arm9_0202C084(Sprite *sprite, s32 px, s32 py);
void func_arm9_0202C1A8(s32 a, s32 b, s32 c, s32 d, s32 e, u16 f);
void func_arm9_0202C1EC(u16 *a, s16 b, s8 c, s8 d, u16 e);
void func_arm9_0202C294(void);
void func_arm9_0202CA54(s32 unused, s16 v, CursorTask *s);
void func_arm9_0202CB34(void);
void func_arm9_0202CC4C(u16 *a, s32 b, u32 c);
s32 func_arm9_0202D068(u16 p1, u16 *p2, u16 *p3, u16 *p4, s16 p5, s16 p6, s16 p7);
void func_arm9_0202D24C(void);
void func_arm9_0202DB0C(TextTask *o);
void func_arm9_0202DC5C(s32 a, s32 b, CursorTask *c);
s32 func_arm9_0202DE1C(void);
void func_arm9_0202DE78(void);
void func_arm9_0202DE90(void);
void func_arm9_0202DEAC(void);
void func_arm9_0202DF54(void);
void func_arm9_0202E268(u32 a, s32 b);
void func_arm9_0202E298(u32 a, s32 b);
void func_arm9_0202E2E8(s32 a, u16 b, s32 c, s16 d);
void func_arm9_0202E370(s32 a, u16 b, s32 c, s16 d);
void func_arm9_0202E3F8(s16 *param_1);
void func_arm9_0202E424(s16 *param_1);
void func_arm9_0202E450(void);
void func_arm9_0202E464(void);
void func_arm9_0202E478(void);
void func_arm9_0202E48C(void);
void func_arm9_0202E550(u8 *p);
u16 *func_arm9_0202E574(s16 p0);
void *func_arm9_0202E58C(s32 a);

/* ---- data of this file ---- */
/* Flag -ipa file: every section is one list sorted by size, reached from its first variable; what this file does not use
 * itself stands behind it. The state is six variables and not a struct: as one struct of 0x18 bytes it would stand behind
 * the two task numbers. The order of definition of variables of the same size is one of several that give the ROM's (UNDECIDABLE
 * which one the original had). */
static s16 data_02134A40;   /* answer of the text window of 0x0202D068 */
/* which overlay is loaded in each slot, 0x12 = none */
static s32 data_02134A48;   /* slot 2 */
static s32 data_02134A44;   /* slot 1 */
static s32 data_02134A4C;   /* slot 3 */
static s32 data_02134A54;   /* slot 5 */
static s32 data_02134A50;   /* task of the dialog */
static CursorSpot data_02134A58[32];
/* The two task numbers of ov06's windows (written and read by ov06_02283de0, 02134BDC also read by 020E98FC). This file
 * does not use them. They stand behind 02134A58 and in front of the next file, whose .bss starts with halfwords (lo,
 * ). */
s32 D_02134BD8;
s32 D_02134BDC;

/* sizes of the sprite shapes in pixels, [shape][size] */
const u16 D_02100A28[3][4] = { { 8, 16, 32, 64 }, { 8, 8, 16, 32 }, { 16, 32, 32, 64 } };   /* heights */
const u16 D_02100A40[3][4] = { { 8, 16, 32, 64 }, { 16, 32, 32, 64 }, { 8, 8, 16, 32 } };   /* widths */
/* one bit each */
const u16 D_02100A58[16] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};
/* Cosine and sine, 256 steps, 256 = 1. Other files use them, this one does not; the sister game has them right behind
 * 02100A40, 02100A28 and 02100A58 too (021271F4 to 02127643), so they are this file's (lo). */
const s16 data_02100B08[256] = {
    256, 255, 255, 255, 254, 254, 253, 252, 251, 249, 248, 246, 244, 243, 241, 238,
    236, 234, 231, 228, 225, 222, 219, 216, 212, 209, 205, 201, 197, 193, 189, 185,
    181, 176, 171, 167, 162, 157, 152, 147, 142, 136, 131, 126, 120, 115, 109, 103,
    97, 92, 86, 80, 74, 68, 62, 56, 49, 43, 37, 31, 25, 18, 12, 6,
    0, -6, -12, -18, -25, -31, -37, -43, -49, -56, -62, -68, -74, -80, -86, -92,
    -97, -103, -109, -115, -120, -126, -131, -136, -142, -147, -152, -157, -162, -167, -171, -176,
    -181, -185, -189, -193, -197, -201, -205, -209, -212, -216, -219, -222, -225, -228, -231, -234,
    -236, -238, -241, -243, -244, -246, -248, -249, -251, -252, -253, -254, -254, -255, -255, -255,
    -256, -255, -255, -255, -254, -254, -253, -252, -251, -249, -248, -246, -244, -243, -241, -238,
    -236, -234, -231, -228, -225, -222, -219, -216, -212, -209, -205, -201, -197, -193, -189, -185,
    -181, -176, -171, -167, -162, -157, -152, -147, -142, -136, -131, -126, -120, -115, -109, -103,
    -97, -92, -86, -80, -74, -68, -62, -56, -49, -43, -37, -31, -25, -18, -12, -6,
    0, 6, 12, 18, 25, 31, 37, 43, 49, 56, 62, 68, 74, 80, 86, 92,
    97, 103, 109, 115, 120, 126, 131, 136, 142, 147, 152, 157, 162, 167, 171, 176,
    181, 185, 189, 193, 197, 201, 205, 209, 212, 216, 219, 222, 225, 228, 231, 234,
    236, 238, 241, 243, 244, 246, 248, 249, 251, 252, 253, 254, 254, 255, 255, 255,
};
const s16 data_02100D08[256] = {
    0, 6, 12, 18, 25, 31, 37, 43, 49, 56, 62, 68, 74, 80, 86, 92,
    97, 103, 109, 115, 120, 126, 131, 136, 142, 147, 152, 157, 162, 167, 171, 176,
    181, 185, 189, 193, 197, 201, 205, 209, 212, 216, 219, 222, 225, 228, 231, 234,
    236, 238, 241, 243, 244, 246, 248, 249, 251, 252, 253, 254, 254, 255, 255, 255,
    256, 255, 255, 255, 254, 254, 253, 252, 251, 249, 248, 246, 244, 243, 241, 238,
    236, 234, 231, 228, 225, 222, 219, 216, 212, 209, 205, 201, 197, 193, 189, 185,
    181, 176, 171, 167, 162, 157, 152, 147, 142, 136, 131, 126, 120, 115, 109, 103,
    97, 92, 86, 80, 74, 68, 62, 56, 49, 43, 37, 31, 25, 18, 12, 6,
    0, -6, -12, -18, -25, -31, -37, -43, -49, -56, -62, -68, -74, -80, -86, -92,
    -97, -103, -109, -115, -120, -126, -131, -136, -142, -147, -152, -157, -162, -167, -171, -176,
    -181, -185, -189, -193, -197, -201, -205, -209, -212, -216, -219, -222, -225, -228, -231, -234,
    -236, -238, -241, -243, -244, -246, -248, -249, -251, -252, -253, -254, -254, -255, -255, -255,
    -256, -255, -255, -255, -254, -254, -253, -252, -251, -249, -248, -246, -244, -243, -241, -238,
    -236, -234, -231, -228, -225, -222, -219, -216, -212, -209, -205, -201, -197, -193, -189, -185,
    -181, -176, -171, -167, -162, -157, -152, -147, -142, -136, -131, -126, -120, -115, -109, -103,
    -97, -92, -86, -80, -74, -68, -62, -56, -49, -43, -37, -31, -25, -18, -12, -6,
};
/* overlay number per index, 0202A610 */
s32 D_0211D970[18] = { 2, 0, 1, 6, 7, 3, 8, 9, 10, 11, 12, 13, 14, 17, 16, 15, 4, 5 };
/* Places of the choice lists, one entry per number of rows and kind. NOBODY READS IT IN THIS GAME. The sister game has the
 * same table (02137814, only the last byte differs) right behind its overlay table too, and its choice list reads it there
 * (020AD254, 020AD750, 020AD7B4: bytes 4 and 5 are a place, 6 the visible rows, 7 the number of a window or text); the
 * meaning of the first four bytes is UNDECIDABLE: neither game reads them (lo). */
typedef struct {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
    u8 unk4;
    u8 unk5;
    u8 rows;
    u8 unk7;
} ChoicePlace;
ChoicePlace D_0211D9B8[10] = {
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 4, 0x1e },
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 4, 0x22 },
    { 0x13, 0xf, 0xb, 8, 0x11, 7, 3, 0x23 },
    { 0x13, 0x10, 0xb, 6, 0x11, 7, 2, 0x25 },
    { 0x13, 2, 0xd, 0xa, 0x12, 0xd, 4, 0xbe },
    { 0x13, 2, 0xd, 0xa, 0x12, 0xd, 3, 0xbf },
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 3, 0x24 },
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 4, 0x20 },
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 4, 0x1f },
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 4, 0x21 },
};

/* 0x0202A56C */
void func_arm9_0202A56C(void)
{
    sub_0202e8d8(&g_021357C8);
    func_arm9_0202A7A0();
    sub_0204e458(0, 1);
    sub_0203bfa8();
    sub_02033dec();
    func_ov00_021FE6C8();
    sub_020540a4();
}

/* 0x0202A5A0 */
unsigned long long func_arm9_0202A5A0(void)
{
    return ((unsigned long long)0x1a << 32) | 0x21a278beULL;
}

/* 0x0202A5B0 */
void func_arm9_0202A5B0(void)
{
    data_02134A44 = 0x12;
    data_02134A4C = 0x12;
    data_02134A48 = 0x12;
    data_02134A54 = 0x12;
    func_arm9_0202A610(1);
    func_arm9_0202A610(0x13);
    func_arm9_0202A610(3);
    func_arm9_0202A610(0xd);
}

/* 0x0202A5F4 */
s32 func_arm9_0202A5F4(void)
{
    return data_02134A44 == 1;
}

/* 0x0202A610 */
void func_arm9_0202A610(s32 a)
{
    s32 cur;

    switch (a) {
    case 1:
    case 2:
        cur = data_02134A44;
        if (cur == a) {
            return;
        }
        if (cur != 0x12) {
            sub_0200b178(0, D_0211D970[cur]);
        }
        sub_0200b1cc(0, D_0211D970[a]);
        data_02134A44 = a;
        if (a == 1) {
            func_ov00_021FEC98();
        }
        return;
    case 0:
    case 5:
    case 0x13:
        cur = data_02134A4C;
        if (a == 0x13) {
            a = 0x10;
        }
        if (cur == a) {
            return;
        }
        if (cur != 0x12) {
            sub_0200b178(0, D_0211D970[cur]);
        }
        sub_0200b1cc(0, D_0211D970[a]);
        data_02134A4C = a;
        return;
    case 3:
    case 4:
    case 6:
    case 7:
        cur = data_02134A48;
        if (cur == a) {
            return;
        }
        if (cur != 0x12) {
            sub_0200b178(0, D_0211D970[cur]);
        }
        sub_0200b1cc(0, D_0211D970[a]);
        data_02134A48 = a;
        return;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        cur = data_02134A54;
        if (cur == a) {
            return;
        }
        if (cur != 0x12) {
            sub_0200b178(0, D_0211D970[cur]);
        }
        sub_0200b1cc(0, D_0211D970[a]);
        data_02134A54 = a;
        return;
    }
}

/* 0x0202A7A0 */
void func_arm9_0202A7A0(void) {
    s32 i = 0;
    CursorSpot *p = data_02134A58;
    do {
        i = i + 1;
        p->flags = 0;
        p++;
    } while (i < 0x20);
}

/* 0x0202A7C4 */
s32 func_arm9_0202A7C4(s16 a, s32 b, void *fn)
{
    CursorTask *q;
    s32 i;
    q = sub_02082320(func_arm9_0202A85C, 0x11b);
    q->state = 0;
    q->wait = 0;
    q->flags = a;
    q->count = 0;
    q->result = -1;
    q->cursor = b;
    q->repeat = 0;
    q->fn = fn;
    for (i = 0; i < 0x20; i++) {
        q->spots[i] = 0xff;
    }
    for (i = 0; i < 8; i++) {
        q->h50[i] = 0;
    }
    q->w60 = 0;
    sub_02081110();
    return sub_020824b8(q);
}

/* 0x0202A85C */
void func_arm9_0202A85C(void)
{
    CursorTask *o;
    CursorFn f;

    o = sub_0208245c();
    if (o->wait > 0) {
        o->wait = o->wait - 1;
        return;
    }
    if ((o->flags & 0x80) != 0) {
        return;
    }
    switch (o->state) {
    case 0:
        if (sub_02080abc() != 0) {
            return;
        }
        if (sub_0208114c() != 0) {
            return;
        }
        o->state = 0x1f4;
    case 0x1f4:
        func_arm9_0202AC48(o);
        f = o->fn;
        if (f != 0) {
            f(o->result, o->cursor, o);
        }
        func_arm9_0202A8F0(o);
        break;
    }
}

/* 0x0202A8F0 */
void func_arm9_0202A8F0(CursorTask *o)
{
    s32 i;
    s16 found;
    s32 swap;
    s32 mx;
    s32 my;
    u32 idx;
    CursorSpot *e;
    Sprite *r;
    CellRec *l;
    s32 k;
    u16 fl;

    swap = (reg_GX_POWCNT & 0x8000) >> 15;
    found = -1;
    if (sub_0208113c() != 0) {
        mx = sub_0208118c();
        my = sub_0208119c();
        i = 0;
        do {
            idx = o->spots[i];
            if (idx != 0xff) {
                e = &data_02134A58[idx];
                fl = e->flags;
                if ((fl & 0x20) == 0) {
                    if ((fl & 1) != 0) {
                        if (mx >= e->x && my >= e->y) {
                            if (mx < e->x + e->w && my < e->y + e->h) {
                                found = (s16)i;
                                break;
                            }
                        }
                    } else if ((fl & 2) != 0) {
                        if (swap == 1) {
                            r = sub_0207c338(e->id);
                        } else {
                            r = sub_0207c2f4(e->id);
                        }
                        l = r->anim->cell;
                        for (k = 0; k < l->num; k++) {
                            u16 a0;
                            u16 a1;
                            s32 x;
                            s32 y;
                            s32 left;
                            s32 top;
                            s32 sh;
                            s32 sz;
                            s32 w;
                            s32 h;

                            a0 = l->recs[k].attr0;
                            a1 = l->recs[k].attr1;
                            y = a0 & 0xff;
                            if (y & 0xff80) {
                                y |= ~0x7f;
                            }
                            x = a1 & 0x1ff;
                            top = y + r->y;
                            if (x & 0xff00) {
                                x |= ~0xff;
                            }
                            left = x + r->x;
                            sh = a0 >> 14;
                            sz = a1 >> 14;
                            w = D_02100A40[sh][sz];
                            h = D_02100A28[sh][sz];
                            if (mx >= left && my >= top && mx < left + w && my < top + h) {
                                found = i;
                            }
                        }
                    } else if ((fl & 4) == 0 && (fl & 0x10) != 0) {
                        if (mx >= e->x && my >= e->y) {
                            if (mx < e->x + e->w && my < e->y + e->h) {
                                found = (s16)i;
                                break;
                            }
                        }
                    }
                    if (found != -1) {
                        break;
                    }
                }
            }
            i++;
        } while (i < 0x20);
        if (o->result != found) {
            if (found != -1 && found != o->cursor && (o->flags & 8) == 0 && (data_02134A58[(s16)o->spots[found]].flags & 8) == 0) {
                sub_0204bfa4(0);
            }
        } else {
            o->repeat = o->repeat + 1;
        }
        o->result = found;
        if (found == -1) {
            return;
        }
        if ((data_02134A58[(s16)o->spots[found]].flags & 8) != 0) {
            return;
        }
        o->cursor = found;
    } else {
        o->result = -1;
        o->repeat = 0;
        func_arm9_0202AD38(o);
    }
}

/* 0x0202AC48 */
void func_arm9_0202AC48(CursorTask *p)
{
    Rect16 buf;
    s32 i;
    CursorSpot *e;
    s32 m;

    m = (reg_GX_POWCNT & 0x8000) >> 15;

    for (i = 0; i < 0x20; i++) {
        s32 id = p->spots[i];
        if (id == 0xff) continue;
        e = &data_02134A58[id];
        if (e->flags & 2) {
            if (m == 1) buf = func_arm9_0202B484(e->id);
            else buf = func_arm9_0202B438(e->id);
            e->x = buf.x;
            e->y = buf.y;
            e->w = buf.w;
            e->h = buf.h;
        } else if (e->flags & 0x10) {
            if (m == 1) buf = func_arm9_0202B6E8(e->id);
            else buf = func_arm9_0202B618(e->id);
            e->x = buf.x;
            e->y = buf.y;
            e->w = buf.w;
            e->h = buf.h;
        }
    }
}

/* 0x0202AD38 */
void func_arm9_0202AD38(CursorTask *menu)
{
    NearSpot list[32];
    SpotPoints *pos;
    s32 cx;
    s32 cy;
    s32 count;
    s16 best = -1;
    s32 i;
    s32 limit;          /* nearest so far, then farthest so far when wrapping round */

    pos = func_arm9_0202B2A4(menu);
    count = pos->count;
    if (count == 0) {
        menu->cursor = 0;
        menu->result = -1;
        return;
    }
    cx = pos->xy[menu->cursor * 2];
    cy = pos->xy[menu->cursor * 2 + 1];
    for (i = 0; i < count; i++) {
        if (pos->xy[i * 2] == -1) {
            list[i].valid = 0;
        } else {
            list[i].dx = pos->xy[i * 2] - cx;
            list[i].dy = pos->xy[i * 2 + 1] - cy;
            list[i].dist2 = list[i].dx * list[i].dx + list[i].dy * list[i].dy;
            list[i].valid = 1;
        }
    }

    if (sub_02080aec() & 0x10) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dx > 0 && (!(menu->flags & 2) || cy == pos->xy[i * 2 + 1])) {
                if (list[i].dist2 < limit) {
                    limit = list[i].dist2;
                    best = i;
                }
            }
        }
        if (best == -1 && !(menu->flags & 0x11)) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dx < 0 && (!(menu->flags & 2) || cy == pos->xy[i * 2 + 1])) {
                    if (list[i].dist2 > limit) {
                        limit = list[i].dist2;
                        best = i;
                    }
                }
            }
        }
    } else if (sub_02080aec() & 0x20) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dx < 0 && (!(menu->flags & 2) || cy == pos->xy[i * 2 + 1])) {
                if (list[i].dist2 < limit) {
                    limit = list[i].dist2;
                    best = i;
                }
            }
        }
        if (best == -1 && !(menu->flags & 0x11)) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dx > 0 && (!(menu->flags & 2) || cy == pos->xy[i * 2 + 1])) {
                    if (list[i].dist2 > limit) {
                        limit = list[i].dist2;
                        best = i;
                    }
                }
            }
        }
    } else if (sub_02080aec() & 0x80) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dy > 0) {
                s32 off = cx - pos->xy[i * 2];

                if (!(menu->flags & 4) || off == 0) {
                    if (list[i].dist2 < limit) {
                        limit = list[i].dist2;
                        best = i;
                    }
                }
            }
        }
        if (best == -1 && !(menu->flags & 0x21)) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dy < 0) {
                    s32 off = pos->xy[i * 2] - cx;

                    if (!(menu->flags & 4) || off == 0) {
                        if (list[i].dist2 > limit) {
                            limit = list[i].dist2;
                            best = i;
                        }
                    }
                }
            }
        }
    } else if (sub_02080aec() & 0x40) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dy < 0) {
                s32 off = pos->xy[i * 2] - cx;

                if (!(menu->flags & 4) || off == 0) {
                    if (list[i].dist2 < limit) {
                        limit = list[i].dist2;
                        best = i;
                    }
                }
            }
        }
        if (best == -1 && !(menu->flags & 0x21)) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dy > 0) {
                    s32 off = cx - pos->xy[i * 2];

                    if (!(menu->flags & 4) || off == 0) {
                        if (list[i].dist2 > limit) {
                            limit = list[i].dist2;
                            best = i;
                        }
                    }
                }
            }
        }
    }

    if (best == -1) {
        return;
    }
    if (menu->cursor != best && !(menu->flags & 8)) {
        sub_0204bfa4(0);
    }
    menu->cursor = best;
    menu->result = best;
}

/* 0x0202B2A4 */
SpotPoints *func_arm9_0202B2A4(CursorTask *obj)
{
    SpotPoints *res;
    s32 k;
    s32 i;
    CursorSpot *e;
    MapObj *q;
    s16 b[2];
    s16 a[2];

    res = sub_0204a05c(0x81);
    i = 0;
    res->count = 0;
    k = i;
    for (; i < 0x20 && obj->spots[i] != 0xff; i++) {
        res->xy[k] = -1;
        res->xy[k + 1] = -1;
        e = &data_02134A58[(s16)obj->spots[i]];
        if (e->flags != 0 && (e->flags & 0x28) == 0) {
            res->count = i + 1;
            if ((e->flags & 0x10) != 0 && (e->flags & 0x40) != 0) {
                if (((reg_GX_POWCNT & 0x8000) >> 15) == 1) {
                    q = sub_02062370(e->id);
                } else {
                    q = sub_02062338(e->id);
                }
                sub_0207edac(b, a, 0, 0);
                res->xy[k] = q->x - b[1];
                res->xy[k + 1] = q->y - a[1];
            } else {
                res->xy[k] = e->x;
                res->xy[k + 1] = e->y;
                if ((obj->flags & 0x40) != 0) {
                    res->xy[k] = res->xy[k] + e->w / 2;
                    res->xy[k + 1] = res->xy[k + 1] + e->h / 2;
                }
            }
        }
        k += 2;
    }
    return res;
}

/* 0x0202B404 */
void func_arm9_0202B404(s32 p)
{
    s32 i;
    for (i = 0; i < 0x20; i++) {
        func_arm9_0202BBEC((s16)i, p);
    }
    sub_020823e8(p);
}

/* 0x0202B438 */
Rect16 func_arm9_0202B438(s32 x)
{
    return func_arm9_0202B4D0(sub_0207c2f4(x));
}

/* 0x0202B484 */
Rect16 func_arm9_0202B484(s32 x)
{
    return func_arm9_0202B4D0(sub_0207c338(x));
}

/* 0x0202B4D0 */
Rect16 func_arm9_0202B4D0(Sprite *o)
{
    Rect16 r;
    CellRec *b;
    s32 minx;
    s32 i;
    s32 miny;
    s32 maxx;
    s32 maxy;

    b = o->cells[1];
    minx = 9999;
    miny = 9999;
    maxx = 0;
    maxy = 0;
    for (i = 0; i < b->num; i++) {
        s32 a0;
        s32 a1;
        long x; /* changed in place, as in 0202C084 */
        long y;
        s32 sh;
        s32 sz;
        s32 w;
        s32 h;

        a0 = b->recs[i].attr0;
        a1 = b->recs[i].attr1;
        y = a0 & 0xff;
        if (y & 0xff80) {
            y |= ~0x7f;
        }
        y += o->y;
        x = a1 & 0x1ff;
        if (x & 0xff00) {
            x |= ~0xff;
        }
        x += o->x;
        sh = a0 >> 14;
        sz = a1 >> 14;
        w = D_02100A40[sh][sz];
        h = D_02100A28[sh][sz];
        if (x < minx) {
            minx = x;
        }
        if (y < miny) {
            miny = y;
        }
        if (x + w > minx + maxx) {
            maxx = x + w;
        }
        if (y + h > miny + maxy) {
            maxy = y + h;
        }
    }
    r.x = minx;
    r.y = miny;
    r.w = maxx - minx;
    r.h = maxy - miny;
    return r;
}

/* 0x0202B618 */
Rect16 func_arm9_0202B618(s32 id)
{
    Rect16 r;
    Point p1;
    Point p0;
    MapObj *o;

    o = sub_02062338(id);
    if (o == 0) {
        r.x = 0x78;
        r.y = 0x58;
        r.w = 0x10;
        r.h = 0x10;
    } else {
        sub_0207ed64(&p1, &p0, 0, 0);
        r.w = *(s16 *)(o->w94 + 4) * 2;
        r.h = *(s16 *)(o->w94 + 6);
        if (r.h < 1) {
            r.h = 0x40;
        }
        r.x = (o->x - p1.y) - r.w / 2;
        r.y = (o->y - p0.y) - r.h;
    }
    return r;
}

/* 0x0202B6E8 */
Rect16 func_arm9_0202B6E8(s32 id)
{
    Rect16 r;
    Point p1;
    Point p0;
    MapObj *o;

    o = sub_02062370(id);
    if (o == 0) {
        r.x = 0x78;
        r.y = 0x58;
        r.w = 0x10;
        r.h = 0x10;
    } else {
        sub_0207edac(&p1, &p0, 0, 0);
        r.w = *(s16 *)(o->w94 + 4) * 2;
        r.h = *(s16 *)(o->w94 + 6);
        if (r.h < 1) {
            r.h = 0x40;
        }
        r.x = (o->x - p1.y) - r.w / 2;
        r.y = (o->y - p0.y) - r.h;
    }
    return r;
}

/* 0x0202B7B8 */
void func_arm9_0202B7B8(s32 id)
{
    CursorTask *r = sub_02082478(id);
    if (r != 0) {
        r->flags = r->flags | 0x80;
    }
}

/* 0x0202B7D4 */
void func_arm9_0202B7D4(s32 id) {
    CursorTask *p = sub_02082478(id);
    if (p == NULL) {
        return;
    }
    p->wait = 1;
    p->flags = p->flags & ~0x80;
}

/* 0x0202B7FC */
void func_arm9_0202B7FC(s32 param_1, s32 param_2)
{
    CursorTask *iVar1;

    iVar1 = sub_02082478(param_2);
    if (iVar1 == NULL) {
        return;
    }
    iVar1->result = (s16)param_1;
    iVar1->cursor = (s16)param_1;
}

/* 0x0202B828 */
s32 func_arm9_0202B828(s32 id)
{
    CursorTask *p;
    s32 r;
    p = sub_02082478(id);
    r = 0;
    if (p != 0) {
        if (sub_0208117c() == 1) {
            if (p->result != -1) {
                sub_02081110();
                r = 1;
            }
        }
    }
    return r;
}

/* 0x0202B868 */
s32 func_arm9_0202B868(s32 id)
{
    CursorTask *p;
    s32 r;
    p = sub_02082478(id);
    r = 0;
    if (p != 0) {
        if (sub_0208117c() == 1) {
            if (p->result != -1) {
                r = 1;
            }
        }
    }
    return r;
}

/* 0x0202B8A0 */
s32 func_arm9_0202B8A0(s32 id)
{
    return func_arm9_0202B8B0(sub_02082478(id));
}

/* 0x0202B8B0 */
s32 func_arm9_0202B8B0(CursorTask *p)
{
    s32 r = -1;
    if (p != 0) {
        if (sub_02080abc() & 1) {
            r = p->cursor;
        } else if (sub_0208117c() == 1 && p->result != -1) {
            sub_02081110();
            r = p->result;
        }
    }
    return r;
}

/* 0x0202B8FC */
void *func_arm9_0202B8FC(s32 a, s32 b)
{
    CursorTask *p;
    u32 v;
    p = sub_02082478(b);
    if (p == 0) {
        return 0;
    }
    v = p->spots[a];
    if (v == 0xff) {
        return 0;
    }
    return &data_02134A58[v];
}

/* 0x0202B93C */
s32 func_arm9_0202B93C(s32 a, s32 b, s32 c, s32 d, u16 e, s32 obj)
{
    CursorTask *o;
    s32 i;
    s32 j;

    o = sub_02082478(obj);
    if (o == 0) {
        return 0;
    }
    i = 0;
    while (i < 0x20 && data_02134A58[i].flags != 0) {
        i++;
    }
    for (j = 0; j < 0x20; j++) {
        if (o->spots[j] == 0xff) {
            o->spots[j] = i;
            data_02134A58[i].flags = e | 1;
            data_02134A58[i].x = a;
            data_02134A58[i].y = b;
            data_02134A58[i].w = c;
            data_02134A58[i].h = d;
            o->count = o->count + 1;
            break;
        }
    }
    return j;
}

/* 0x0202BA14 */
s32 func_arm9_0202BA14(s16 a, u16 b, s32 c)
{
    s32 mode;
    s32 i;
    s32 j;
    CursorTask *obj;
    CursorSpot *p;
    Rect16 tmp;

    mode = (s32)(reg_GX_POWCNT & 0x8000) >> 15;
    obj = sub_02082478(c);
    if (obj == 0) {
        return 0;
    }
    i = 0;
    p = data_02134A58;
    for (; i < 0x20 && p->flags != 0; i++) {
        p++;
    }
    if (i == 0x20) {
        sub_02006fdc();
    }
    j = 0;
    do {
        if (obj->spots[j] == 0xff) {
            obj->spots[j] = i;
            data_02134A58[i].flags = b | 2;
            data_02134A58[i].id = a;
            if (mode == 1) {
                tmp = func_arm9_0202B484(a);
            } else {
                tmp = func_arm9_0202B438(a);
            }
            data_02134A58[i].x = tmp.x;
            data_02134A58[i].y = tmp.y;
            data_02134A58[i].w = tmp.w;
            data_02134A58[i].h = tmp.h;
            obj->count = obj->count + 1;
            break;
        }
        j++;
    } while (j < 0x20);
    return j;
}

/* 0x0202BB44 */
s32 func_arm9_0202BB44(s16 a, s32 b, s32 h) {
    CursorTask *o = sub_02082478(h);
    s32 i;
    s32 j;
    CursorSpot *p;
    if (o == 0) {
        return 0;
    }
    for (i = 0, p = data_02134A58; i < 0x20 && p->flags != 0; p++, i++) {
    }
    for (j = 0; j < 0x20; j++) {
        if (o->spots[j] == 0xff) {
            o->spots[j] = i;
            data_02134A58[i].flags = b | 0x10;
            data_02134A58[i].id = a;
            o->count++;
            break;
        }
    }
    return j;
}

/* 0x0202BBEC */
s32 func_arm9_0202BBEC(s32 idx, s32 id)
{
    CursorTask *o = sub_02082478(id);
    s32 i;

    if (o == 0) {
        return 0;
    }
    if (idx == -1) {
        for (i = 0; i < 0x20; i++) {
            u8 t = o->spots[i];

            if (t == 0xff) {
                continue;
            }
            data_02134A58[t].flags = 0;
            o->spots[i] = 0xff;
            o->count -= 1;
        }
    } else {
        u8 t = o->spots[idx];

        if (t != 0xff) {
            data_02134A58[t].flags = 0;
            o->spots[idx] = 0xff;
            o->count -= 1;
        }
    }
    return o->count;
}

/* 0x0202BCA4 */
void func_arm9_0202BCA4(s32 a, s32 b)
{
    CursorTask *p = sub_02082478(b);
    u32 i;
    if (p != NULL && (i = p->spots[a]) != 0xff) {
        data_02134A58[i].flags |= 0x20;
    }
}

/* 0x0202BCE8 */
void func_arm9_0202BCE8(s32 a, s32 b)
{
    CursorTask *p = sub_02082478(b);
    u32 i;
    if (p != NULL && (i = p->spots[a]) != 0xff) {
        data_02134A58[i].flags &= ~0x20;
    }
}

/* 0x0202BD2C */
void func_arm9_0202BD2C(s32 x, u16 *dst)
{
    u16 *d;
    d = &dst[x / 16];
    *d = *d | D_02100A58[x % 16];
}

/* 0x0202BD68 */
void func_arm9_0202BD68(s32 n, u16 *bits)
{
    bits[n / 16] &= (D_02100A58[n % 16] ^ -1);
}

/* 0x0202BDAC */
s32 func_arm9_0202BDAC(s32 x, u16 *p)
{
    u16 a;
    u16 b;
    a = p[x / 16];
    b = D_02100A58[x % 16];
    return (a & b) != 0;
}

/* 0x0202BDEC */
void func_arm9_0202BDEC(s16 t, s16 *p, Tween *o)
{
    s32 c = p[2];
    s32 d = p[3];
    s32 e = p[4];
    s32 a = p[0];
    s32 b = p[1];
    s32 f = p[5];
    s32 b12;
    s32 c12;
    s32 d12;
    s32 tt = t * t;

    o->x = a;
    o->y = p[1];
    o->x0 = p[4];
    o->y0 = p[5];
    c12 = c << 12;
    o->c = a << 12;
    b12 = b << 12;
    d12 = d << 12;
    o->g = (-2 * c12 + (a << 12) + (e << 12)) / tt;
    o->e = (c12 - (a << 12)) / (t / 2) - o->g;
    o->d = b12;
    o->h = (-2 * d12 + b12 + (f << 12)) / tt;
    o->f = (d12 - b12) / (t / 2) - o->h;
    o->a = 0;
    o->b = t;
    func_arm9_0202BEE8(o);
}

/* 0x0202BEE8 */
s32 func_arm9_0202BEE8(Tween *p)
{
    if (p->a >= p->b) {
        p->x = p->x0;
        p->y = p->y0;
        return 0;
    }
    p->e += p->g;
    p->x = (p->e * p->a + p->c) / 4096;
    p->f += p->h;
    p->y = (p->f * p->a + p->d) / 4096;
    p->a++;
    return 1;
}

/* 0x0202BF7C */
s32 func_arm9_0202BF7C(u16 a)
{
    s32 f = (reg_GX_POWCNT & 0x8000) >> 15;
    s16 x;
    s16 y;
    if (sub_0208117c() == 0) {
        return 0;
    }
    x = sub_0208118c();
    y = sub_0208119c();
    if (f == 1) {
        return func_arm9_0202C064(a, x, y);
    }
    return func_arm9_0202C044(a, x, y);
}

/* 0x0202BFE0 */
s32 func_arm9_0202BFE0(u16 a)
{
    s32 f = (reg_GX_POWCNT & 0x8000) >> 15;
    s16 x;
    s16 y;
    if (sub_0208116c() == 0) {
        return 0;
    }
    x = sub_0208118c();
    y = sub_0208119c();
    if (f == 1) {
        return func_arm9_0202C064(a, x, y);
    }
    return func_arm9_0202C044(a, x, y);
}

/* 0x0202C044 */
s32 func_arm9_0202C044(u16 p0, s16 p1, s16 p2)
{
    return func_arm9_0202C084(sub_0207c2f4(p0), p1, p2);
}

/* 0x0202C064 */
s32 func_arm9_0202C064(u16 p0, s16 p1, s16 p2)
{
    return func_arm9_0202C084(sub_0207c338(p0), p1, p2);
}

/* 0x0202C084 */
s32 func_arm9_0202C084(Sprite *sprite, s32 px, s32 py)
{
    OamRec *oam;
    CellRec *cell;
    u16 attr0;
    long x; /* changed in place, fn+0x5c..0x8c: r6 is x and left, r7 is y and top */
    long y;
    u16 attr1;
    s32 shape;
    s32 size;
    u16 width;
    u16 height;
    s32 i;

    if (sprite == NULL) {
        return 0;
    }
    cell = sprite->anim->cell;
    for (i = 0; i < cell->num; i++) {
        oam = &cell->recs[i];
        attr0 = oam->attr0;
        attr1 = oam->attr1;
        y = attr0 & 0xFF;
        if (y & 0xFF80) {
            y |= ~0x7F;
        }
        y += sprite->y;
        x = attr1 & 0x1FF;
        if (x & 0xFF00) {
            x |= ~0xFF;
        }
        x += sprite->x;
        shape = attr0 >> 14;
        size = attr1 >> 14;
        width = D_02100A40[shape][size];
        height = D_02100A28[shape][size];
        if (px >= x && py >= y && px < x + width && py < y + height) {
            break;
        }
    }
    return i != cell->num;
}

/* 0x0202C174 */
void func_arm9_0202C174(s32 a, s32 b, s32 c, u32 d)
{
    func_arm9_0202C1A8(a, 0, 0, b, c, (u16)(d | 0x100));
}

/* 0x0202C1A8 */
void func_arm9_0202C1A8(s32 a, s32 b, s32 c, s32 d, s32 e, u16 f)
{
    func_arm9_0202C1EC(func_arm9_0202E574(a), (s16)b, (s8)d, (s8)e, f);
}

/* 0x0202C1EC */
void func_arm9_0202C1EC(u16 *a, s16 b, s8 c, s8 d, u16 e) {
    DialogTask *o;
    if (sub_020537c8(1) != 0) {
        func_arm9_0202CC4C(a, b, e);
        return;
    }
    o = sub_02082320(func_arm9_0202C294, 0x10b);
    o->state = 0;
    o->wait = 0;
    o->w20 = 0xffff;
    o->w24 = 0xffff;
    o->text = a;
    o->cursor = b;
    o->bg = c;
    o->b3d = d;
    o->flags = e;
    o->answer = -1;
    o->touch = 0xffff;
    data_02134A50 = sub_020824b8(o);
    sub_020537a0(1);
}

/* 0x0202C294 */
void func_arm9_0202C294(void)
{
    DialogTask *o = sub_0208245c();
    u32 keys = sub_02080abc();

    if (o->wait > 0) {
        o->wait--;
        return;
    }

    switch (o->state) {
    case 0: {
        WindowDesc cfg;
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
            cfg.unk10 = 0x20;
            cfg.unk14 = 1;
            cfg.unk18 = 0x20;
            cfg.unk1C = 0x18;
            cfg.unk24 = 0x1e0;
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
                cfg.unk24 = 0xce;
            } else {
                o->b54 = 3;
                o->b55 = 2;
                o->b56 = 0x14;
                o->b57 = 6;
                cfg.unk24 = 0x86;
            }
            o->b58 = 0x17;
            o->b59 = 8;
            cfg.unk10 = 1;
            cfg.unk14 = 0;
            cfg.unk18 = 0x1a;
            cfg.unk1C = 0x10;
        }
        if (o->flags & 8) {
            bg = -o->bg;
        } else {
            bg = o->bg;
        }
        if (o->flags & 4) {
            o->pal = sub_0204ece4(0xa8, -1, bg);
            cfg.unk0 = 0xc;
        } else {
            o->pal = sub_0204ed50(0xa8, -1, bg);
            cfg.unk0 = 0xd;
        }
        if (o->flags & 0x400) {
            cfg.unk4 = o->x - 0x20;
            cfg.unk8 = o->y;
            cfg.unk1C = 9;
        } else {
            cfg.unk4 = o->x;
            cfg.unk8 = o->y + 0x18;
        }
        cfg.unkC = o->pal;
        cfg.unk20 = 0;
        cfg.unk22 = 0;
        cfg.unk26 = 0xffff;
        cfg.unk28 = 0xffff;
        cfg.unk2C = 0;
        o->win = sub_0204f510(&cfg);
        {
            WindowRec *win = sub_0204fbdc(o->win);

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
        WindowRec *win = sub_0204fbdc(o->win);

        sub_0205014c(0x15a, 999, 999, o->b3d, 0, 0, 0, 0, o->win, 0);
        if (o->flags & 0x400) {
            o->wait = 0x78;
            o->b3e = -1;
            o->state = 800;
            return;
        }
        if (!(o->flags & 2)) {
            Rect16 rect;

            if (o->flags & 0x100) {
                o->choices = 1;
                o->touch = func_arm9_0202A7C4(7, o->cursor, func_arm9_0202CA54);
                o->button0 = func_arm9_0202B93C(win->x * 8 + 0x78, win->y * 8 + 0x60, 0x58, 0x20, 0, o->touch);
                rect.x = 1;
                rect.y = 0x15;
                rect.w = 0x1a;
                rect.h = 5;
                sub_0204ffe4(o->win, o->pal, rect, 0, 0xb);
                sub_0204ff40(o->win);
            } else {
                o->choices = 2;
                o->touch = func_arm9_0202A7C4(7, o->cursor, func_arm9_0202CA54);
                o->button0 = func_arm9_0202B93C((s16)((win->x + o->b50) * 8), (s16)((win->y + o->b51) * 8),
                                          0x60, 0x20, 0, o->touch);
                o->button1 = func_arm9_0202B93C((s16)((win->x + o->b50) * 8 + 0x70), (s16)((win->y + o->b51) * 8),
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
        func_arm9_0202CB34();
        break;
    }
}

/* 0x0202CA54 */
void func_arm9_0202CA54(s32 unused, s16 v, CursorTask *s)
{
    DialogTask *o;
    s32 r;
    Rect16 q;

    o = sub_02082478(data_02134A50);
    if (o == 0) {
        return;
    }
    sub_0204fbdc(o->win);
    r = func_arm9_0202B8A0(s->id);
    if (r >= 0) {
        o->answer = r;
        sub_0204bfa4(1);
    }
    if (o->cursor == v) {
        return;
    }
    o->cursor = v;
    q.x = 1;
    q.y = o->cursor * 5 + 0xb;
    q.w = 0x1a;
    q.h = 5;
    sub_0204ffe4(o->win, o->pal, q, o->b50, o->b51);
    sub_0204ff40(o->win);
}

/* 0x0202CB34 */
void func_arm9_0202CB34(void)
{
    DialogTask *p;

    if (sub_020537c8(1) == 0) {
        return;
    }
    p = sub_02082478(data_02134A50);
    if (p == 0) {
        return;
    }
    if (p->b3e != -1) {
        if ((p->flags & 4) != 0) {
            sub_0204d030(p->b3e);
        } else {
            sub_0204d044(p->b3e);
        }
    }
    if (p->touch != 0xffff) {
        func_arm9_0202B404(p->touch);
    }
    func_arm9_0202E550(&p->win);
    sub_0204f4a4(p->pal);
    sub_020823d8(p);
    sub_020537b4(1);
}

/* 0x0202CBC4 */
s32 func_arm9_0202CBC4(void)
{
    DialogTask *r;
    if (sub_020537c8(1) != 0) {
        r = sub_02082478(data_02134A50);
        return r->answer;
    }
    return 0x270f;
}

/* 0x0202CBF8 */
u32 func_arm9_0202CBF8(void)
{
    DialogTask *r;
    if (sub_020537c8(1) != 0) {
        r = sub_02082478(data_02134A50);
        return sub_0204fc64(r->win);
    }
    return 0;
}

/* 0x0202CC2C */
void func_arm9_0202CC2C(s16 p0, s32 p1, s32 p2)
{
    func_arm9_0202CC4C(func_arm9_0202E574(p0), p1, p2);
}

/* 0x0202CC4C */
void func_arm9_0202CC4C(u16 *a, s32 b, u32 c)
{
    DialogTask *o;
    WindowRec *p;
    Rect16 q;

    if (sub_020537c8(1) == 0) {
        return;
    }
    o = sub_02082478(data_02134A50);
    p = sub_0204fbdc(o->win);
    o->flags = o->flags & ~0xc2;
    o->flags = o->flags | c;
    o->text = a;
    o->answer = -1;
    if (b > -1) {
        o->cursor = b;
    }
    if (o->touch != 0xffff) {
        if ((o->flags & 4) != 0) {
            sub_0204d030(o->b3e);
            sub_0204d7d4(o->bg * 16 + 15, 1);
        } else {
            sub_0204d044(o->b3e);
            sub_0204d7f8(o->bg * 16 + 15, 1);
        }
        func_arm9_0202B404(o->touch);
        o->touch = 0xffff;
        o->b3e = -1;
        sub_0204fe74(o->win, o->b50, o->b51, o->b52, o->b53, p->h4);
    }
    sub_020517e8(o->win, o->b54, o->b55, o->b56, o->b57, o->text, 0, o->bg, 3, 2, 0);
    sub_02050304(o->win, 0, 999, 999);
    if ((c & 2) == 0) {
        o->choices = 2;
        o->touch = func_arm9_0202A7C4(7, o->cursor, func_arm9_0202CA54);
        o->button0 = func_arm9_0202B93C((p->x + o->b50) << 3, (p->y + o->b51) << 3, 0x60, 0x20, 0, o->touch);
        o->button1 = func_arm9_0202B93C(((p->x + o->b50) << 3) + 0x70, (p->y + o->b51) << 3, 0x60, 0x20, 0, o->touch);
        q.x = 1;
        q.y = o->cursor * 5 + 11;
        q.w = 0x1a;
        q.h = 5;
        sub_0204ffe4(o->win, o->pal, q, o->b50, o->b51);
        sub_0204ff40(o->win);
        sub_02050304(o->win, 0, ((p->x + 0x17) << 3) + 0x100, (p->y + 7) << 3);
        o->state = 500;
    } else if ((o->flags & 0x40) != 0) {
        o->state = 700;
    } else {
        sub_02050304(o->win, 0, (p->x + o->b58) << 3, (p->y + o->b59) << 3);
        o->state = 600;
    }
}

/* 0x0202CF5C */
void func_arm9_0202CF5C(u16 *a, u16 *b)
{
    DialogTask *o;

    if (sub_020537c8(1) == 0) {
        return;
    }
    o = sub_02082478(data_02134A50);
    sub_020517e8(o->win, o->b54, o->b55, o->b56,
                 o->b57, a, 0, o->bg, 3, 2, 0);
    sub_020517e8(o->win, 4, 0xd, 7, 2, b, 0x78, o->bg + 1, 5, 2, 2);
}

/* 0x0202D01C */
void func_arm9_0202D01C(u16 a, u16 *b, u16 *c)
{
    func_arm9_0202D068((u16)(a | 4), 0, b, c, 0xe, 0xf, 0xf);
}

/* 0x0202D05C */
s32 func_arm9_0202D05C(void)
{
    return func_arm9_0202DE1C();
}

/* 0x0202D068 */
s32 func_arm9_0202D068(u16 p1, u16 *p2, u16 *p3, u16 *p4, s16 p5, s16 p6, s16 p7)
{
    TextTask *o;
    void *r;
    s32 id;
    u32 u;

    if (D_021699F0 != 0) {
        return 0;
    }
    o = sub_02082320(func_arm9_0202D24C, 0x120);
    o->step = 0;
    o->wait = 0;
    o->flags = p1;
    o->text0 = p2;
    o->text1 = p3;
    o->text2 = p4;
    o->h4a = p5;
    o->h4c = p6;
    o->h4e = p7;
    if (p3 == 0 || p4 == 0) {
        o->flags = o->flags | 8;
    }
    if (p2 == 0) {
        o->flags = o->flags | 0x10;
    }
    if ((o->flags & 0x10) == 0) {
        r = sub_020c6d68(g_0218EA0C, 0x200, 4);
        if (r != 0) {
            sub_020807b4();
        }
        if (func_arm9_0202A5F4() != 0) {
            u = sub_020807f4();
            if (u <= g_0218EA10) {
                u = g_0218EA10;
            }
            g_0218EA10 = u;
        }
        o->text0 = r;
        sub_0203d840(p2, r);
    }
    if ((o->flags & 8) == 0) {
        r = sub_020c6d68(g_0218EA0C, 0x200, 4);
        if (r != 0) {
            sub_020807b4();
        }
        if (func_arm9_0202A5F4() != 0) {
            u = sub_020807f4();
            if (u <= g_0218EA10) {
                u = g_0218EA10;
            }
            g_0218EA10 = u;
        }
        o->text1 = r;
        r = sub_020c6d68(g_0218EA0C, 0x200, 4);
        if (r != 0) {
            sub_020807b4();
        }
        if (func_arm9_0202A5F4() != 0) {
            u = sub_020807f4();
            if (u <= g_0218EA10) {
                u = g_0218EA10;
            }
            g_0218EA10 = u;
        }
        o->text2 = r;
        sub_0203d840(p3, o->text1);
        sub_0203d840(p4, o->text2);
    }
    data_02134A40 = 0;
    id = sub_020824b8(o);
    D_021699F0 = id;
    return id;
}

/* 0x0202D24C */
void func_arm9_0202D24C(void)
{
    WindowDesc tab[3] = { /* 02100A78 */
        { 0xc, 0, 2, 1, 0, { 0, 0, 0 }, 0, 0, 0x1c, 8, 0, 0, 0x138, 0xffff, 0xffff, 0, 0 },
        { 0xc, 0, 3, 0xa, 0, { 0, 0, 0 }, 0, 0xa, 0x1a, 6, 0, 0, 0xc0, 0xffff, 0xffff, 0, 0 },
        { 0xc, 0, 3, 0x10, 0, { 0, 0, 0 }, 0, 0x12, 0x1a, 6, 0, 0, 0xc0, 0xffff, 0xffff, 0, 0 },
    };
    WindowDesc rec0;
    WindowDesc rec1;
    WindowDesc rec2;
    TextTask *obj;
    WindowRec *e;
    MapConfig *p;
    s32 i;
    u16 *q;
    s32 bit;
    s32 x;
    s32 y;

    obj = sub_0208245c();
    if (obj->wait != 0) {
        obj->wait--;
        return;
    }

    switch (obj->step) {
    case 0:
        p = D_0218A86C;
        if (p != 0 && (p->layers[0].blend | p->layers[1].blend | p->layers[2].blend) != 0) {
            obj->flags |= 0x100;
            obj->h44 = 0x65;
        } else {
            obj->h44 = 0;
        }
        obj->win[0] = 0xff;
        obj->win[1] = 0xff;
        obj->win[2] = 0xff;
        obj->b3e = 0xff;
        obj->cursor = (obj->flags & 2) ? 1 : 0;
        obj->answer = -1;

        if (obj->flags & 4) {
            bit = 1;
            sub_0204e848(0, 1);
            obj->b3f = sub_0204ed50(0x10e, -1, obj->h4a);
            sub_0204ef08(1, -1, obj->h4c);
            sub_0204ef08(2, -1, obj->h4c);
        } else {
            bit = 0;
            sub_0204e82c(0, 1);
            obj->b3f = sub_0204ece4(0x10e, -1, obj->h4a);
            sub_0204edbc(1, -1, obj->h4c);
            sub_0204edbc(2, -1, obj->h4c);
        }

        if (!(obj->flags & 0x10)) {
            rec0 = tab[0];
            rec0.unk0 |= bit;
            rec0.unkC = obj->b3f;
            if (obj->flags & 8) {
                rec0.unk4 = 2;
                rec0.unk8 = 8;
            }
            obj->win[0] = sub_0204f510(&rec0);
        }

        if (!(obj->flags & 8)) {
            if (obj->cursor == 0) {
                rec1 = tab[1];
                rec2 = tab[2];
            } else {
                rec1 = tab[2];
                rec2 = tab[1];
            }
            if (obj->flags & 0x10) {
                rec1.unk4 = 3;
                rec1.unk8 = 5;
                rec2.unk4 = 3;
                rec2.unk8 = 0xc;
            } else {
                rec1.unk4 = 3;
                rec1.unk8 = 0xa;
                rec2.unk4 = 3;
                rec2.unk8 = 0x10;
            }
            rec1.unk0 |= bit;
            rec1.unkC = obj->b3f;
            obj->win[1] = sub_0204f510(&rec1);
            rec2.unk0 |= bit;
            rec2.unkC = obj->b3f;
            obj->win[2] = sub_0204f510(&rec2);

            if (obj->flags & 4) {
                obj->b3e = sub_0204d620((obj->h4a << 4) + 0xb, 1, 0x7fff, 0x64, 0, 2, 0x2710);
            } else {
                obj->b3e = sub_0204d5d0((obj->h4a << 4) + 0xb, 1, 0x7fff, 0x64, 0, 2, 0x2710);
            }
        }

        func_arm9_0202DB0C(obj);
        if (!(obj->flags & 0x20)) {
            if (obj->flags & 0x200) {
                sub_0204bfa4(4);
            } else {
                sub_0204bfa4(0x2a);
            }
        }
        obj->step++;
        break;

    case 1:
        if (!(obj->flags & 0x100)) {
            obj->h44 += 0xf;
            if (obj->flags & 4) {
                func_arm9_0202E298(1, obj->h44);
            } else {
                func_arm9_0202E268(1, obj->h44);
            }
        }
        if (obj->h44 > 0x64) {
            if (!(obj->flags & 0x100)) {
                if (obj->flags & 4) {
                    func_arm9_0202E464();
                } else {
                    func_arm9_0202E450();
                }
            }
            obj->step++;
        }
        break;

    case 2:
        obj->touch = func_arm9_0202A7C4(1, obj->cursor, func_arm9_0202DC5C);
        if (obj->flags & 8) {
            e = sub_0204fbdc(obj->win[0]);
            func_arm9_0202B93C(e->x << 3, e->y << 3, e->w << 3, e->h << 3, 0, obj->touch);
            x = (e->x + e->w) << 3;
            y = (e->y + e->h) << 3;
            sub_0205014c(0x15a, x - 0x10, y - 0x10, obj->h4e, 0, 0, 0, 0, obj->win[0], 0);
        } else {
            e = sub_0204fbdc(obj->win[1]);
            func_arm9_0202B93C(e->x << 3, e->y << 3, e->w << 3, e->h << 3, 0, obj->touch);
            e = sub_0204fbdc(obj->win[2]);
            func_arm9_0202B93C(e->x << 3, e->y << 3, e->w << 3, e->h << 3, 0, obj->touch);
        }
        obj->step = 0x1f4;
        break;

    case 0x1f4:
        if (obj->answer != -1) {
            func_arm9_0202B404(obj->touch);
            if (obj->b3e != 0xff) {
                if (obj->flags & 4) {
                    sub_0204d044(obj->b3e);
                    sub_0204d7f8((obj->h4a << 4) + 0xb, 1);
                    obj->b3e = sub_0204d620((obj->h4a << 4) + 0xb, 1, 0x5bff, 0x46, 0, 8, 0x2710);
                } else {
                    sub_0204d030(obj->b3e);
                    sub_0204d7d4((obj->h4a << 4) + 0xb, 1);
                    obj->b3e = sub_0204d5d0((obj->h4a << 4) + 0xb, 1, 0x5bff, 0x46, 0, 8, 0x2710);
                }
            }
            sub_020502c4(obj->win[0], 0);
            obj->wait = 0x1e;
            obj->step = 0x2710;
        }
        break;

    case 0x2710:
        if (obj->flags & 0x100) {
            obj->step = 0x2712;
        } else {
            obj->h44 = 0x64;
            obj->step = 0x2711;
        }
        break;

    case 0x2711:
        obj->h44 -= 0xa;
        if (obj->flags & 4) {
            func_arm9_0202E298(1, obj->h44);
        } else {
            func_arm9_0202E268(1, obj->h44);
        }
        if (obj->h44 < 0) {
            obj->step++;
        }
        break;

    case 0x2712:
        q = obj->text0;
        if (q != 0) {
            HeapFree(q);
        }
        q = obj->text1;
        if (q != 0) {
            HeapFree(q);
        }
        q = obj->text2;
        if (q != 0) {
            HeapFree(q);
        }
        for (i = 0; i < 3; i++) {
            if (obj->win[i] != 0xff) {
                sub_0204f99c(obj->win[i]);
            }
        }
        if (obj->flags & 4) {
            if (obj->b3e != 0xff) {
                sub_0204d044(obj->b3e);
            }
            sub_0204f384(obj->b3f);
            sub_0204f25c(1);
            sub_0204f25c(2);
        } else {
            if (obj->b3e != 0xff) {
                sub_0204d030(obj->b3e);
            }
            sub_0204f384(obj->b3f);
            sub_0204f208(1);
            sub_0204f208(2);
        }
        if (!(obj->flags & 0x100)) {
            if (obj->flags & 4) {
                func_arm9_0202E464();
            } else {
                func_arm9_0202E450();
            }
        }
        obj->step++;
        break;

    case 0x2713:
        data_02134A40 = obj->answer;
        sub_020823d8(obj);
        D_021699F0 = 0;
        break;
    }
}

/* 0x0202DB0C */
void func_arm9_0202DB0C(TextTask *o)
{
    u16 b;
    u16 a;
    u16 *v;
    s32 n;

    a = 0;
    b = 0;
    if ((o->flags & 0x40) == 0) {
        b |= 4;
    }
    if ((o->flags & 0x80) == 0) {
        a |= 4;
    }
    if ((o->flags & 0x10) == 0) {
        v = sub_0203c5e8(o->text0);
        n = sub_0203db14(v);
        sub_020517e8(o->win[0], 1, 4 - n, 0x18, n * 2, v, 0, o->h4a, 3, 2, b);
    }
    if ((o->flags & 8) == 0) {
        v = sub_0203c5e8(o->text1);
        n = sub_0203db14(v);
        sub_020517e8(o->win[1], 1, 3 - n, 0x18, n * 2, v, 0x90, o->h4a, 0xe, 2, a);
        v = sub_0203c5e8(o->text2);
        n = sub_0203db14(v);
        sub_020517e8(o->win[2], 1, 3 - n, 0x18, n * 2, v, 0xf0, o->h4a, 0xe, 2, a);
    }
}

/* 0x0202DC5C */
void func_arm9_0202DC5C(s32 a, s32 b, CursorTask *c)
{
    u32 f;
    TextTask *o;
    Rect16 q;

    f = sub_02080abc();
    o = sub_02082478(D_021699F0);
    sub_0204fbdc(o->win[1]);
    sub_0204fbdc(o->win[2]);
    if (func_arm9_0202B828(sub_020824b8(c)) == 1 || (f & 1) != 0) {
        sub_0204bfa4(1);
        o->answer = b;
    }
    if ((o->flags & 1) == 0 && (f & 2) != 0) {
        sub_0204bfa4(3);
        o->answer = 0x270f;
    }
    if (a != b) {
        return;
    }
    o->cursor = a;
    if ((o->flags & 8) != 0) {
        return;
    }
    if (o->cursor == 0) {
        q.x = 0;
        q.y = 10;
    } else {
        q.x = 0;
        q.y = 0x12;
    }
    q.w = 0x1a;
    q.h = 6;
    sub_0204ffe4(o->win[1], o->b3f, q, 0, 0);
    if (o->cursor == 1) {
        q.x = 0;
        q.y = 10;
    } else {
        q.x = 0;
        q.y = 0x12;
    }
    q.w = 0x1a;
    q.h = 6;
    sub_0204ffe4(o->win[2], o->b3f, q, 0, 0);
    func_arm9_0202DB0C(o);
    sub_0204ff40(o->win[1]);
    sub_0204ff40(o->win[2]);
}

/* 0x0202DE1C */
s32 func_arm9_0202DE1C(void) {
    return D_021699F0 != 0 ? -1 : data_02134A40;
}

/* 0x0202DE40 */
void func_arm9_0202DE40(void)
{
    sub_0204c22c();
    func_arm9_0202DEAC();
    sub_02049b28(func_arm9_0202DE78);
}

/* 0x0202DE5C */
void func_arm9_0202DE5C(void)
{
    sub_0204c244();
    func_arm9_0202DF54();
    sub_02049b28(func_arm9_0202DE90);
}

/* 0x0202DE78 */
void func_arm9_0202DE78(void)
{
    sub_020074a4(0, (void *)0x05000000, 0x400);
}

/* 0x0202DE90 */
void func_arm9_0202DE90(void)
{
    sub_020074a4(0, (void *)0x05000400, 0x400);
}

/* 0x0202DEAC */
void func_arm9_0202DEAC(void) {
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_02049d94(0, 1, 2, 3);
}

/* 0x0202DF54 */
void func_arm9_0202DF54(void) {
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    sub_02049e24(0, 1, 2, 3);
}

/* 0x0202E000 */
void func_arm9_0202E000(u16 a, s32 b, s32 c)
{
    sub_0204cca4(0, 0x100, a, b, c);
    sub_0204cca4(0x900, 0x100, a, b, c);
    sub_0204cca4(0xa00, 0x800, a, b, c);
}

/* 0x0202E088 */
void func_arm9_0202E088(u16 a, s32 b, s32 c)
{
    sub_0204cd00(0, 0x100, a, b, c);
    sub_0204cd00(0x900, 0x100, a, b, c);
    sub_0204cd00(0xa00, 0x800, a, b, c);
}

/* 0x0202E110 */
void func_arm9_0202E110(u16 a, s32 b, s32 c) {
    sub_0204cd5c(0, 0x100, a, b, c);
    sub_0204cd5c(0x100, 0x800, a, b, c);
    sub_0204cd5c(0x900, 0x100, a, b, c);
    sub_0204cd5c(0xa00, 0x800, a, b, c);
}

/* 0x0202E1BC */
void func_arm9_0202E1BC(u16 a, s32 b, s32 c) {
    sub_0204cdb4(0, 0x100, a, b, c);
    sub_0204cdb4(0x100, 0x800, a, b, c);
    sub_0204cdb4(0x900, 0x100, a, b, c);
    sub_0204cdb4(0xa00, 0x800, a, b, c);
}

/* 0x0202E268 */
void func_arm9_0202E268(u32 a, s32 b) {
    if (b < 0) {
        b = 0;
    }
    if (b > 100) {
        b = 100;
    }
    func_arm9_0202E2E8(a, (~a) & 0x3f, b, 100 - b);
}

/* 0x0202E298 */
void func_arm9_0202E298(u32 a, s32 b) {
    if (b < 0) { b = 0; }
    if (b > 100) { b = 100; }
    func_arm9_0202E370(a, (~a) & 0x3f, b, 100 - b);
}

/* 0x0202E2C8 */
void func_arm9_0202E2C8(s32 p0, s32 p1, s16 p2)
{
    func_arm9_0202E370(p0, ~p0 & 0x3F, p1, p2);
}

/* 0x0202E2E8 */
void func_arm9_0202E2E8(s32 a, u16 b, s32 c, s16 d)
{
    s16 *p = sub_0204a05c(8);
    if (c < 0)
        c = 0;
    if (c > 100)
        c = 100;
    if (d < 0)
        d = 0;
    if (d > 100)
        d = 100;
    p[0] = a;
    p[1] = b;
    p[2] = (c << 4) / 100;
    p[3] = (d << 4) / 100;
    func_arm9_02049B38(func_arm9_0202E3F8, p);
}

/* 0x0202E370 */
void func_arm9_0202E370(s32 a, u16 b, s32 c, s16 d)
{
    s16 *p = sub_0204a05c(8);
    if (c < 0)
        c = 0;
    if (c > 100)
        c = 100;
    if (d < 0)
        d = 0;
    if (d > 100)
        d = 100;
    p[0] = a;
    p[1] = b;
    p[2] = (c << 4) / 100;
    p[3] = (d << 4) / 100;
    func_arm9_02049B38(func_arm9_0202E424, p);
}

/* 0x0202E3F8 */
void func_arm9_0202E3F8(s16 *param_1)
{
    sub_02002860(REG_BLDCNT_ADDR, param_1[0], param_1[1], param_1[2], param_1[3]);
}

/* 0x0202E424 */
void func_arm9_0202E424(s16 *param_1)
{
    sub_02002860(REG_DB_BLDCNT_ADDR, param_1[0], param_1[1], param_1[2], param_1[3]);
}

/* 0x0202E450 */
void func_arm9_0202E450(void)
{
    sub_02049b28(func_arm9_0202E478);
}

/* 0x0202E464 */
void func_arm9_0202E464(void)
{
    sub_02049b28(func_arm9_0202E48C);
}

/* 0x0202E478 */
void func_arm9_0202E478(void)
{
    reg_G2_BLDCNT = 0;
}

/* 0x0202E48C */
void func_arm9_0202E48C(void)
{
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x0202E4A0 */
s32 func_arm9_0202E4A0(u16 a, s32 x, s32 y, u16 d, u16 e, s16 f, u16 g, s16 h)
{
    s32 r;
    if (f < 0) {
        f = 0;
    }
    r = sub_0207a944(a, x, y, d, e);
    sub_0207d260(r, g);
    sub_0207d320(r, f);
    sub_0207c034(r, h, -1);
    return r;
}

/* 0x0202E4F8 */
s32 func_arm9_0202E4F8(u16 a, s32 x, s32 y, u16 d, u16 e, s16 f, u16 g, s16 h)
{
    s32 r;
    if (f < 0) {
        f = 0;
    }
    r = sub_0207aaa8(a, x, y, d, e);
    sub_0207d298(r, g);
    sub_0207d358(r, f);
    sub_0207c078(r, h, -1);
    return r;
}

/* 0x0202E550 */
void func_arm9_0202E550(u8 *p) {
    if (*p == 0xFF) {
        return;
    }
    sub_0204f99c(*p);
    *p = 0xFF;
}

/* 0x0202E574 */
u16 *func_arm9_0202E574(s16 p0)
{
    return sub_0203d714(D_0210D5D0, p0);
}

/* 0x0202E58C */
void *func_arm9_0202E58C(s32 a)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (a == g_021357C8.farms[i].id) break;
    }
    if (i == 4) {
        return 0;
    }
    return &g_021357C8.farms[i];
}

/* 0x0202E5D4 */
void func_arm9_0202E5D4(s32 p0, u32 p1)
{
    DigimonData *r = sub_02032ae4(p0);
    r->unk11C = r->unk11C | p1;
}

/* 0x0202E5F0 */
void func_arm9_0202E5F0(s32 p0, u32 p1)
{
    DigimonData *p = sub_02032ae4(p0);
    p->unk11C = p->unk11C & ~p1;
}

/* 0x0202E610 */
s32 func_arm9_0202E610(s32 a, s32 key, u32 mask)
{
    SaveFarm *tbl;
    s32 i;
    s32 n;
    s32 cnt;
    tbl = func_arm9_0202E58C(a);
    n = sub_020cd5f4(tbl);
    i = 0;
    cnt = 0;
    if (n > 0) {
        do {
            DigimonData *o = sub_02032ae4(tbl->members[i]);
            if (o->id != key) {
                cnt++;
                o->unk11C |= mask;
            }
            i++;
        } while (i < n);
    }
    return cnt;
}

/* 0x0202E678 */
void func_arm9_0202E678(s32 a, u32 mask)
{
    SaveFarm *base;
    s32 i;
    s32 n;
    base = func_arm9_0202E58C(a);
    n = sub_020cd5f4(base);
    i = 0;
    if (n <= 0) return;
    do {
        DigimonData *p = sub_02032ae4(base->members[i]);
        i++;
        p->unk11C &= ~mask;
    } while (i < n);
}

/* 0x0202E6C8 */
void func_arm9_0202E6C8(u32 mask)
{
    DigimonData *p;
    s32 i;
    u32 m;
    m = ~mask;
    i = 0;
    do {
        p = sub_02032b4c(i);
        i++;
        if (p->id != 0) {
            p->unk11C = p->unk11C & m;
        }
    } while (i < 0x28);
}

/* 0x0202E700 */
s32 func_arm9_0202E700(u32 mask)
{
    s32 i = 0;
    DigimonData *p;
    while (1) {
        p = sub_02032b4c(i);
        if (p->id != 0 && (mask & sub_02030c20(p)) != 0) {
            return p->id;
        }
        i = i + 1;
        if (i >= 0x28) break;
    }
    return 0;
}
