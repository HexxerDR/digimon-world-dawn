/* ov00 0x021FA900-0x021FE6C8: the quests: their records, the quest menu (list, info window) and its talk.
 * .rodata 0x022066DC, .bss 0x022141E0. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/arm9_args.h"
#include "shared/ov00.h"

/* A step of a quest's skill list, and a pair of the list at +0x10 (names GUESS) */
typedef struct {
    s16 level;          /* 0x00 */
    s16 name;           /* 0x02 */
    s16 flag;           /* 0x04 */
} Skill021FD6E0;
typedef struct {
    s16 id;
    s16 num;
} QuestPair;
/* The quest records: 0x60 of them, 0x44 bytes each (021FA95C). Names of unused fields by offset */
typedef struct Quest {
    s16 unk0;
    s8 unk2;
    s8 unk3;            /* 0x03: -1 = none */
    s8 unk4;
    s8 rank;            /* 0x05: ROM ldrsb in 021FAA08, 021FBD64, 021FD390; ldrb and unsigned compare in 021FAC98, 021FACDC */
    s8 chance;          /* 0x06 */
    s8 num;             /* 0x07 */
    s16 count;          /* 0x08: steps in list */
    s16 unkA;
    Skill021FD6E0 *list;  /* 0x0C */
    const QuestPair *pairs;     /* 0x10: ends with -1 */
    const s16 *list14;          /* 0x14: ends with -1 */
    const s16 *list18;          /* 0x18: ends with -1 */
    s32 unk1C;
    u16 unk20;
    u16 unk22;
    s32 unk24;
    s16 flag28;         /* 0x28 to 0x30: numbers of flags, 0x5b6 = none */
    s16 flag2A;
    s16 flag2C;
    s16 flag2E;
    s16 flag;           /* 0x30: the quest is done */
    s16 unk32;
    s16 unk34;
    s8 unk36;
    s8 unk37;
    s8 unk38;
    u8 unk39;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    u16 unk40;
    u16 unk42;
} Quest;

void func_ov00_021FAA08(s32 a);
void func_ov00_021FAB4C(void);
void func_ov00_021FAD10(s32 a, s32 b, s32 c, s32 d);
s32 func_ov00_021FBD64(s16 *out, u32 *vals, s32 kind);
s32 func_ov00_021FBE2C(s32 a, s32 *out);
s32 func_ov00_021FBF40(s32 a, DigimonData *p);
s32 func_ov00_021FC034(s32 k);
BOOL func_ov00_021FC0A0(s32 x);
s32 func_ov00_021FC0BC(s32 v, DigimonData *o);
s32 func_ov00_021FC15C(s32 a, s32 b);
s32 func_ov00_021FC20C(u32 a, DigimonData *p);
void func_ov00_021FC2BC(void);
void func_ov00_021FC388(s32 a, s32 b);
void func_ov00_021FC4B8(s32 touched);
void func_ov00_021FC908(u8 a, s32 mode, s32 p3, s32 p4, s16 *p5, s32 p6, u32 *p7);
void func_ov00_021FCC40(u8 a, s32 b, s16 *l, u32 *v);
void func_ov00_021FCE20(void);
s32 func_ov00_021FCE58(void);
void func_ov00_021FCE8C(void);
void func_ov00_021FCF20(s32 a);
void func_ov00_021FCF8C(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_ov00_021FD288(u8 a, s16 b, u16 c, s16 d);
void func_ov00_021FD390(u8 a, s16 b);
void func_ov00_021FD564(u8 a, s32 b);
void func_ov00_021FD6E0(u8 win, s16 id);
void func_ov00_021FDB34(u8 a, s16 b);
s32 func_ov00_021FDDB8(u16 *a);
s32 func_ov00_021FDDE8(u16 *a);
void func_ov00_021FDE30(s32 a, s32 b);
void func_ov00_021FDE88(void);
s32 func_ov00_021FE5F8(s32 a, u16 b);
void func_ov00_021FE660(void);

/* the records; defined in ov00_data_02206790.c, there const (.rodata). Here, in the results of 021FA95C and 021FA988 and in
 * Quest.list without const: with const 021FAA08 loads list14 and list18 again inside the loop and 021FD6E0 gets four words in
 * another order. Allowed by the owner for this file only */
extern Quest D_0220798C[0x60];
/* the task numbers of the three tasks: the list menu (0), the info window (1) and the talk (2). Names GUESS */
s32 D_022141E0[3];
typedef struct {
    u8 pad0[0x1c];
    s16 st;       /* 0x1c */
    s16 cnt;      /* 0x1e */
    u16 h20;
    s16 h22;
    s16 h24;
    s8 c26;
    s8 c27;
    s8 b28;
    u8 b29;
    s16 h2a;
    s16 h2c;
    s16 h2e;
    s16 h30;
    u8 pad32[2];
    s32 w34;
    s16 s38[22];  /* 0x38 */
    u32 w64[21];  /* 0x64 */
    s32 wb8;
    s32 wbc;
    s32 wc0;
    s32 wc4;
    s16 hc8;
    u8 padca[2];
    s32 wcc;
    s32 wd0;
    s32 wd4;
} ObjAD84;
/* Block of 0204F510: a window (fields as in its matched definition) */
typedef struct {
    u16 kind;           /* 0x00 */
    s32 x;              /* 0x04 */
    s32 y;              /* 0x08 */
    s8 font;            /* 0x0c */
    s32 unk10;
    s32 unk14;
    s32 w;              /* 0x18 */
    s32 h;              /* 0x1c */
    u16 unk20;
    u16 unk22;
    u16 tile;           /* 0x24 */
    u16 unk26;
    u16 unk28;
    s32 unk2C;
} WindowParam;
typedef struct { u8 pad0[0x20]; s16 mode; s16 pad22; s16 lim; u8 pad26[3]; u8 id; } Ent2;
typedef struct { u8 pad0[0x24]; s16 lim; u8 pad26[3]; u8 id; } Ent3;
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
    u32 unk64[21];
    s32 barTarget;  /* 0xB8 */
    s32 barY;       /* 0xBC */
    s32 curX;       /* 0xC0 */
    s32 curY;       /* 0xC4 */
    s16 page;       /* 0xC8 */
} ListMenu021FC4B8;
/* task objects of the talk (021FDF48) and of 021FDEFC */
typedef struct { u8 pad[0x1C]; s16 a; s16 b; s16 c; } Ent1C;
typedef struct { u8 pad[0x22]; s16 v; } Ent22;
typedef struct {
    u8 pad0[0x1c]; s16 st; s16 cnt; u16 h20; s8 c22; s8 c23; s16 h24; s16 h26; s8 b28; u8 b29;
} Obj;
/* .rodata 0x022066DC-0x02206790. The rectangles (x, y, w, h in tiles) that the pages fill: the field below (021FDB34 and
 * 021FD6E0), a line of the steps, the frame of the text, the two of the list (021FC908), the whole screen (021FD564 and
 * 021FD390). UNDECIDABLE: the order of these definitions; the ROM's order is the compiler's sort of it, and
 * others give the same */
static const Rect16 D_022066E4 = { 0, 24, 32, 7 };
static const Rect16 D_022066EC = { 0, 24, 32, 7 };
static const Rect16 D_022066DC = { 4, 31, 24, 4 };
static const Rect16 D_02206714 = { 4, 36, 24, 16 };
static const Rect16 D_0220670C = { 32, 0, 32, 6 };
static const Rect16 D_02206704 = { 32, 0, 32, 24 };
static const Rect16 D_022066FC = { 0, 0, 32, 24 };
static const Rect16 D_022066F4 = { 0, 0, 32, 24 };
/* the picture of each quest rank */
const s16 D_0220671C[10] = { 8, 0, 2, 4, 6, 9, 1, 3, 5, 7 };
/* the windows of the info screen and of the list menu */
static const WindowParam D_02206730 = { 0, 0, 0, 0, 0, 0, 32, 24, 0, 0, 0x160, 0xffff, 0xffff, 0 };
static const WindowParam D_02206760 = { 2, 0, 0, 0, 0, 0, 32, 24, 0, 0, 0xffff, 0x170, 0xffff, 0 };
/* one line of the list: normal colour when the entry is cleared, grey otherwise, then its place */
static inline void SetLine021FD6E0(u8 win, const s32 line,s32 cleared, s32 y)
{
    if (cleared != 0) {
        sub_02050368(win, line, 2);
    } else {
        sub_02050368(win, line, 9);
    }
    sub_02050304(win, line, 0x30, y);
}
typedef struct {
    u8 pad0[0x1c];
    s16 state;
    s16 timer;
    s16 h20;
    u8 pad22[4];
    u8 b26;
    u8 b27;
    u8 b28;
    u8 b29;
    u8 pad2a[0xa6];
    s32 slot;
} Ctl;

/* 0x021FA900 */
s32 func_ov00_021FA900(void)
{
    Quest *p;
    p = func_ov00_021FA95C(func_ov00_021FAC88());
    if (p == 0) {
        return sub_02082090(*sub_020ce81c(func_ov00_02204AB8())) + 1;
    }
    if (sub_02082090(100) < p->chance) return 1;
    return sub_02082090(p->num) + 1;
}

/* 0x021FA95C */
Quest *func_ov00_021FA95C(s32 i)
{
    if (i < 0 || i >= 0x60) {
        return NULL;
    }
    return &D_0220798C[i];
}

/* 0x021FA988 */
Quest *func_ov00_021FA988(void)
{
    s32 v = func_ov00_021FAC88();
    if (v == -1) {
        return 0;
    }
    return func_ov00_021FA95C(v);
}

/* 0x021FA9A8 */
void func_ov00_021FA9A8(s32 a, s32 b)
{
    Quest *p = func_ov00_021FA95C(a);
    sub_02033db8(b);
    func_ov00_021FAC64(a);
    sub_020e5bb0(a);
    func_ov00_021FAA08(a);
    if (p->flag28 != 0x5b6) {
        sub_0202ea00(p->flag28);
    }
    sub_02030b64(b, 8);
}

/* 0x021FAA08: the ROM keeps the list pointer from the test in front of the loop (+0xa8, r2) */
void func_ov00_021FAA08(s32 a)
{
    Quest *e;
    s32 i;
    if (a == -1) {
        return;
    }
    e = func_ov00_021FA95C(a);
    if (e->rank != 0 && e->rank != 5) {
        for (i = 0; i < 10; i++) {
            sub_0202ea98(e->flag28 + i);
        }
    }
    if (e->flag28 != 0x5b6) {
        sub_0202ea98(e->flag28);
    }
    if (e->flag2A != 0x5b6) {
        sub_0202ea98(e->flag2A);
    }
    if (e->flag2C != 0x5b6) {
        sub_0202ea98(e->flag2C);
    }
    if (e->flag2E != 0x5b6) {
        sub_0202ea98(e->flag2E);
    }
    if (e->flag != 0x5b6) {
        sub_0202ea98(e->flag);
    }
    if (e->list18 != 0) {
        i = 0;
        if (e->list18[0] != -1) {
            do {
                sub_0205ecc8(e->list18[i], -1);
                i++;
            } while (e->list18[i] != -1);
        }
    }
    if (e->list14 != 0) {
        i = 0;
        if (e->list14[0] != -1) {
            do {
                sub_0202ea98(e->list14[i]);
                i++;
            } while (e->list14[i] != -1);
        }
    }
}

/* 0x021FAB4C */
void func_ov00_021FAB4C(void)
{
    s32 v;
    Quest *p;
    v = func_ov00_021FAC88();
    if (v == -1) return;
    p = func_ov00_021FA95C(v);
    if (p->unk3 != -1) {
        sub_0202ea98(p->unk3 + 0xcb2);
    }
    sub_020e5c14();
    func_ov00_021FAA08(v);
    sub_02030b98(sub_02033ddc(), 8);
    sub_02033dc8();
    func_ov00_021FAC64(-1);
}

/* 0x021FABAC */
void func_ov00_021FABAC(void)
{
    Quest *p;
    if (func_ov00_021FAC88() == -1) return;
    p = func_ov00_021FA95C(func_ov00_021FAC88());
    if (p->unk3 != -1) {
        sub_0202ea00(p->unk3 + 0xcf1);
    }
    sub_0202ea00(p->flag);
    sub_020e5c54();
    sub_020e5c14();
    sub_02030b98(sub_02033ddc(), 8);
    sub_02033dc8();
    func_ov00_021FAC64(-1);
}

/* 0x021FAC14 */
s32 func_ov00_021FAC14(void)
{
    Quest *p;
    if (func_ov00_021FAC88() == -1) return 0;
    p = func_ov00_021FA95C(func_ov00_021FAC88());
    if (sub_0202eafc(p->flag2E) != 0 && sub_0202eafc(p->flag) == 0) return 1;
    return 0;
}

/* 0x021FAC64 */
void func_ov00_021FAC64(s16 x)
{
    g_021357C8.unk4084 = x;
    sub_0203e8ec(0xFFFF8023, x);
}

/* 0x021FAC88 */
s32 func_ov00_021FAC88(void)
{
    return g_021357C8.unk4084;
}

/* 0x021FAC98 */
s32 func_ov00_021FAC98(void)
{
    s32 i;
    s32 n = 0;
    i = 0;
    do {
        Quest *p = func_ov00_021FA95C(i);
        if ((u8)p->rank <= 4 && sub_0202eafc(p->flag) != 0) {
            n++;
        }
        i++;
    } while (i < 0x60);
    return n;
}

/* 0x021FACDC */
s32 func_ov00_021FACDC(void)
{
    s32 i;
    s32 n = 0;
    i = 0;
    do {
        Quest *p = func_ov00_021FA95C(i);
        i++;
        if ((u8)p->rank <= 4) {
            n++;
        }
    } while (i < 0x60);
    return n;
}

/* 0x021FAD10 */
void func_ov00_021FAD10(s32 a, s32 b, s32 c, s32 d)
{
    u8 *e;
    if (sub_020537c8(0x11) != 0) return;
    e = sub_02082320(func_ov00_021FAD84, 0x116);
    D_022141E0[0] = sub_020824b8(e);
    *(s16 *)(e + 0x1c) = 0;
    *(s16 *)(e + 0x1e) = 0;
    *(s16 *)(e + 0x2a) = a;
    *(s16 *)(e + 0x30) = b;
    e[0x26] = c;
    e[0x27] = d;
    sub_020537a0(0x11);
}

/* 0x021FAD84 */
void func_ov00_021FAD84(void)
{
    ObjAD84 *o;
    s32 r;
    u16 *a;
    u16 *b;
    u16 *c;
    s32 i;
    s32 y;

    o =sub_0208245c();
    if (sub_0202de1c() == -1) {
        return;
    }
    if (o->cnt != 0) {
        o->cnt = o->cnt - 1;
        return;
    }
    switch (o->st) {
    case 0:
        o->h2c = 0;
        o->h2e = 0;
        o->h20 = 0;
        sub_0203d43c();
        o->b28 = sub_0204e95c(0x73, -1, o->c26);
        sub_0204ef08(1, -1, o->c26 + 3);
        sub_0204ef08(2, -1, o->c26 + 3);
        sub_0204ef08(0, -1, o->c26 + 4);
        o->w34 = func_ov00_021FBD64(o->s38, o->w64, o->h30);
        o->st = o->st + 1;
        break;
    case 1: {
        WindowParam loc = D_02206760;
        loc.kind = 1;
        loc.font = o->b28;
        o->b29 = sub_0204f510(&loc);
        sub_0205014c(0x25c, 999, 999, o->c27, 0, 0xa, 1, 0, o->b29, 1);
        sub_0205014c(0x25c, 999, 999, o->c27, 0, 0xa, 1, 0, o->b29, 2);
        sub_0205014c(0x16f, 999, 999, (u16)(o->c27 + 3), 0, 0xa, 1, 0, o->b29, 3);
        sub_0205014c(0x16e, 999, 999, (u16)(o->c27 + 3), 0, 0xa, 1, 0, o->b29, 4);
        sub_0205014c(0x175, 999, 999, (u16)(o->c27 + 3), 0, 0xa, 1, 0, o->b29, 5);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 6);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 7);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 8);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 9);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 0xa);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 0xb);
        sub_0205014c(0x160, 999, 999, (u16)(o->c27 + 3), 0, 9, 1, 0, o->b29, 0xc);
        sub_0205014c(0x160, 999, 999, (u16)(o->c27 + 3), 0, 9, 1, 2, o->b29, 0xd);
        sub_0205014c(0x25d, 999, 999, (u16)(o->c27 + 5), 0, 0xa, 1, 0, o->b29, 0);
        sub_0205014c(0x15c, 999, 999, (u16)(o->c27 + 6), 0, 0xa, 1, 0, o->b29, 0xe);
        o->st = o->st + 1;
        break;
    }
    case 2:
        func_ov00_021FC908(o->b29, o->h2a, o->h2c, o->h2e, o->s38, o->h30, o->w64);
        o->st = 0x1f4;
        break;
    case 0x1f4:
        break;
    case 0x258:
        o->h22 = -1;
        o->h24 = -1;
        switch (o->h2a) {
        case 0:
            o->wcc = sub_0202a7c4(0, 0, func_ov00_021FC2BC);
            sub_0202ba14(sub_020502a0(o->b29, 4), 8, o->wcc);
            sub_0202ba14(sub_020502a0(o->b29, 5), 8, o->wcc);
            break;
        case 1:
            o->wcc = sub_0202a7c4(1, 2, func_ov00_021FC388);
            sub_0202ba14(sub_020502a0(o->b29, 3), 8, o->wcc);
            sub_0202ba14(sub_020502a0(o->b29, 4), 8, o->wcc);
            sub_0202ba14(sub_020502a0(o->b29, 1), 0, o->wcc);
            if (func_ov00_021FAC88() != -1) {
                sub_0202ba14(sub_020502a0(o->b29, 2), 0, o->wcc);
            }
            o->h2e = 0;
            break;
        case 2:
            if (o->w34 > 3) {
                o->h20 |= 1;
            } else {
                o->h20 &= ~1;
            }
            sub_0204fbdc(o->b29);
            r = o->h2c * 0x60 / (o->w34 - 3) + 0x30;
            o->wb8 = r;
            o->wbc = r;
            o->wcc = sub_0202a7c4(9, 3, func_ov00_021FC4B8);
            sub_0202ba14(sub_020502a0(o->b29, 3), 8, o->wcc);
            sub_0202ba14(sub_020502a0(o->b29, 4), 8, o->wcc);
            sub_0202ba14(sub_020502a0(o->b29, 5), 8, o->wcc);
            for (i = 0, y = 0x38; i < 3 && o->s38[o->h2c + i] != -1; i++) {
                sub_0202b93c(8, y, 0xe0, 0x20, 0, o->wcc);
                y += 0x20;
            }
            o->hc8 = 1;
            func_ov00_021FDE30(1, o->s38[o->h2c + o->h2e]);
            o->wc0 = 0x10;
            o->wc4 = (o->h2e << 5) + 0x38;
            sub_02050304(o->b29, 0xc, o->wc0, o->wc4);
            sub_02050304(o->b29, 0xd, o->wc0 + 0xd0, o->wc4);
            break;
        }
        o->st = o->st + 1;
        break;
    case 0x259:
        if (o->h24 == -1) {
            break;
        }
        sub_0202b404(o->wcc);
        o->wd4 = 0;
        if (o->h24 == 0x270f) {
            if (o->h2a == 2) {
                func_ov00_021FCF20(1);
                func_ov00_021FDE30(0, func_ov00_021FAC88());
                o->st = 0x258;
                break;
            }
            o->h22 = o->h24;
            o->st = 0x2bc;
            break;
        }
        switch (o->h2a) {
        case 1:
            switch (o->h24) {
            case 0:
                func_ov00_021FCF20(2);
                o->st = 0x258;
                break;
            case 1:
                func_ov00_021FC908(o->b29, 3, 0, 0, 0, 0, 0);
                o->st = 0x384;
                break;
            }
            sub_02050304(o->b29, 1, 999, 999);
            sub_02050304(o->b29, 2, 999, 999);
            break;
        case 2:
            func_ov00_021FC908(o->b29, 3, 0, 0, 0, 0, 0);
            o->st = 0x320;
            break;
        }
        break;
    case 0x2bc:
        break;
    case 0x320:
        r = func_ov00_021FAC88();
        if (r == -1) {
            o->st = 0x32a;
            break;
        }
        if (r == o->s38[o->h24]) {
            o->wd0 = func_ov00_021FE5F8(0x23b2, 0x225);
            o->st = 0x3e8;
            break;
        }
        o->wd0 = func_ov00_021FE5F8(0x23b3, 5);
        o->st = o->st + 1;
        break;
    case 0x321:
        o->wd0 = func_ov00_021FE5F8(0x23b4, 5);
        o->st = o->st + 1;
        break;
    case 0x322:
        r = func_ov00_021FA95C(func_ov00_021FAC88())->rank;
        if (r == 0 || r == 5) {
            o->wd0 = func_ov00_021FE5F8(0x23c5, 0x225);
            o->st = 0x3e8;
            break;
        }
        sub_0203db84(0, sub_0203d4a0(0x15, func_ov00_021FAC88()));
        a = sub_0203d440(0x23aa);
        b = sub_0203d440(0x23ab);
        c = sub_0203d440(0x23ac);
        o->wd0 = sub_0202d068(7, a, b, c, 0xa, 0xf, 7);
        o->st = o->st + 1;
        break;
    case 0x323:
        r = sub_0202de1c();
        if (r != 0) {
            if (r == 1) {
                o->st = 0x3e8;
            }
            break;
        }
        o->wd4 = 1;
        o->st = 0x4b0;
        break;
    case 0x32a:
        a = sub_0203d440(0x23a7);
        b = sub_0203d440(0x23a8);
        c = sub_0203d440(0x23a9);
        o->wd0 = sub_0202d068(7, a, b, c, 0xa, 0xf, 7);
        o->st = o->st + 1;
        break;
    case 0x32b:
        r = sub_0202de1c();
        if (r != 0) {
            if (r == 1) {
                o->st = 0x3e8;
            }
            break;
        }
        o->st = 0x44c;
        break;
    case 0x384:
        r = func_ov00_021FA95C(func_ov00_021FAC88())->rank;
        if (r == 0 || r == 5) {
            o->wd0 = func_ov00_021FE5F8(0x23c5, 0x225);
            sub_0204bfa4(4);
            o->st = 0x3e8;
            break;
        }
        o->wd0 = func_ov00_021FE5F8(0x23b5, 5);
        o->st = o->st + 1;
        break;
    case 0x385:
        sub_0203db84(0, sub_0203d4a0(0x15, func_ov00_021FAC88()));
        a = sub_0203d440(0x23ae);
        b = sub_0203d440(0x23ab);
        c = sub_0203d440(0x23ac);
        o->wd0 = sub_0202d068(7, a, b, c, 0xa, 0xf, 7);
        o->st = o->st + 1;
        break;
    case 0x386:
        r = sub_0202de1c();
        if (r != 0) {
            if (r == 1) {
                o->st = 0x3e8;
            }
            break;
        }
        o->wd4 = 0;
        o->st = 0x4b0;
        break;
    case 0x3e8:
        func_ov00_021FC908(o->b29, o->h2a, o->h2c, o->h2e, o->s38, o->h30, o->w64);
        o->st = 0x258;
        break;
    case 0x44c:
        func_ov00_021FA9A8(o->s38[o->h24], o->w64[o->h24]);
        sub_0202ea00(0xc50);
        sub_0204bfa4(9);
        sub_0203db84(0, sub_0203d4a0(0x15, func_ov00_021FAC88()));
        o->wd0 = func_ov00_021FE5F8(o->wd4 != 0 ? 0x23b1 : 0x23af, 0x25);
        o->st = 0x3e8;
        break;
    case 0x4b0:
        a = sub_0203d440(0x23ad);
        b = sub_0203d440(0x23ab);
        c = sub_0203d440(0x23ac);
        o->wd0 = sub_0202d068(7, a, b, c, 0xa, 0xf, 7);
        o->st = o->st + 1;
        break;
    case 0x4b1:
        r = sub_0202de1c();
        if (r != 0) {
            if (r == 1) {
                o->st = 0x3e8;
            }
            break;
        }
        func_ov00_021FAB4C();
        sub_0202ea98(0xc50);
        sub_0204bfa4(0x82);
        o->wd0 = func_ov00_021FE5F8(0x23b0, 0x25);
        if (o->wd4 != 0) {
            o->st = 0x44c;
        } else {
            o->st = 0x3e8;
        }
        break;
    case 0x2710:
        func_ov00_021FCE8C();
        break;
    }
}

/* 0x021FBD64 */
s32 func_ov00_021FBD64(s16 *out, u32 *vals, s32 kind)
{
    s32 buf[21];
    s32 n;
    s32 i;
    s32 j;
    for (j = 0; j < 0x15; j++) {
        out[j] = -1;
        vals[j] = 0;
    }
    i = n = 0;
    while (i < 0x60 && n < 0x14) {
        Quest *e = func_ov00_021FA95C(i);
        if (e->rank == kind) {
            if (sub_0202eafc(e->flag) != 0) {
                out[n] = i;
                vals[n] = 0;
                n++;
            } else {
                s32 c = func_ov00_021FBE2C(i, buf);
                if (c != 0) {
                    out[n] = i;
                    vals[n] = buf[sub_02082090(c)];
                    n++;
                }
            }
        }
        i++;
    }
    return n;
}

/* 0x021FBE2C */
s32 func_ov00_021FBE2C(s32 a, s32 *out)
{
    Quest *e = func_ov00_021FA95C(a);
    SaveData *g = &g_021357C8;
    s32 n = 0;
    s32 i;
    if (e->unk32 >= 0x30a && e->unk32 < 0x30a + 0x99) {
        if (sub_0202eafc(e->flag) == 0 &&
            sub_0202eafc(e->unk3A) != 0 &&
            sub_0202eafc(e->unk3C) != 0 &&
            func_ov00_021FC15C(e->unk34, e->unk36) != 0 &&
            g->unk4086 >= e->unk37 &&
            func_ov00_021FC0A0(e->unk38) != 0 &&
            func_ov00_021FC034(e->unk3E) != 0) {
            n++;
            *out = e->unk32 + 0xffff0001u;
        }
    } else {
        for (i = 0; i < 0x28; i++) {
            DigimonData *q = sub_02032b4c(i);
            if (func_ov00_021FBF40(a, q) != 0) {
                out[n] = q->id;
                n++;
            }
        }
    }
    return n;
}

/* 0x021FBF40 */
s32 func_ov00_021FBF40(s32 a, DigimonData *p)
{
    s32 ret = 0;
    SaveData *g = &g_021357C8;
    Quest *e = func_ov00_021FA95C(a);
    if (p == 0 || p->id == 0) {
        return 0;
    }
    {
        if ((p->flags & 0x16) == 0 &&
            sub_020cd7fc(p->id) != 0 &&
            sub_0202eafc(e->flag) == 0 &&
            sub_0202eafc(e->unk3A) != 0 &&
            sub_0202eafc(e->unk3C) != 0 &&
            func_ov00_021FC0BC(e->unk32, p) != 0 &&
            func_ov00_021FC15C(e->unk34, e->unk36) != 0 &&
            g->unk4086 >= e->unk37 &&
            func_ov00_021FC0A0(e->unk38) != 0 &&
            func_ov00_021FC20C(e->unk40, p) != 0 &&
            func_ov00_021FC034(e->unk3E) != 0) {
            ret = 1;
        }
    }
    return ret;
}

/* 0x021FC034 */
s32 func_ov00_021FC034(s32 k)
{
    s32 r = 0;
    switch (k) {
    case 0:
        r = 1;
        break;
    case 1:
        if (sub_0202eafc(0x47) != 0 || sub_0202eafc(0x49) != 0) r = 1;
        break;
    case 2:
        if (sub_0202eafc(0x48) != 0) r = 1;
        break;
    }
    return r;
}

/* 0x021FC0A0 */
BOOL func_ov00_021FC0A0(s32 x)
{
    return func_ov00_021FAC98() >= x;
}

/* 0x021FC0BC */
s32 func_ov00_021FC0BC(s32 v, DigimonData *o)
{
    if (v == 0x270F) return 1;
    if (v < 2000) return o->species == v;
    if (v < 0x836) return o->unk1D == v - 2000;
    if (v < 0x836 + 0x62) return o->unk1A == v - 0x836;
    return o->stage == v - 0x898;
}

/* 0x021FC15C */
s32 func_ov00_021FC15C(s32 a, s32 b)
{
    s32 v;
    if (a == 9999) {
        v = sub_020304f4();
    } else if (a < 2000) {
        v = sub_02030574(a);
    } else if (a < 2102) {
        v = sub_020305b8(a - 2000);
    } else if (a < 2200) {
        v = sub_020305fc(a - 2102);
    } else {
        v = sub_02030640(a - 2200);
    }
    if (b == -1) {
        return v == 0;
    }
    return v >= b;
}

/* 0x021FC20C */
s32 func_ov00_021FC20C(u32 a, DigimonData *p)
{
    if (((a & 1) && p->unk1D == 0) ||
        ((a & 2) && p->unk1D == 1) ||
        ((a & 4) && p->unk1D == 2) ||
        ((a & 8) && p->unk1D == 3) ||
        ((a & 0x10) && p->unk1D == 4) ||
        ((a & 0x20) && p->unk1D == 5) ||
        ((a & 0x40) && p->unk1D == 6) ||
        ((a & 0x80) && p->unk1D == 7)) {
        return 1;
    }
    return 0;
}

/* 0x021FC2BC */
void func_ov00_021FC2BC(void)
{
    Ent2 *a = sub_02082478(D_022141E0[0]);
    Ent2 *b = sub_02082478(D_022141E0[1]);
    u32 fl;
    s32 m;
    sub_0204fbdc(a->id);
    sub_02080aec();
    fl = sub_02080abc();
    m = b->mode;
    if ((fl & 2) != 0 || sub_0202bf7c(sub_020502a0(a->id, 4)) != 0) {
        sub_0204bfa4(3);
        a->lim = 9999;
    } else {
        if ((fl & 0x800) != 0 || sub_0202bf7c(sub_020502a0(a->id, 5)) != 0) {
            if (m == 1) {
                m = 2;
            } else {
                m = 1;
            }
            sub_0204bfa4(0xd);
        }
    }
    if (m != b->mode) {
        func_ov00_021FDE30(m, func_ov00_021FAC88());
    }
}

/* 0x021FC388 */
void func_ov00_021FC388(s32 a, s32 b)
{
    Ent3 *e;
    u32 fl;
    sub_02080aec();
    fl = sub_02080abc();
    e = sub_02082478(D_022141E0[0]);
    if (e->lim != -1) {
        return;
    }
    if ((fl & 1) != 0 || sub_0202bf7c(sub_020502a0(e->id, 3)) != 0 ||
        (sub_0208117c() != 0 && a > 1)) {
        sub_0204bfa4(1);
        e->lim = b - 2;
    } else if ((fl & 2) != 0 || sub_0202bf7c(sub_020502a0(e->id, 4)) != 0) {
        sub_0204bfa4(3);
        e->lim = 9999;
    }
    sub_02050368(e->id, 1, 0);
    if (func_ov00_021FAC88() != -1) {
        sub_02050368(e->id, 2, 2);
    } else {
        sub_02050368(e->id, 2, 4);
    }
    switch (b) {
    case 2:
        sub_02050368(e->id, 1, 1);
        break;
    case 3:
        sub_02050368(e->id, 2, 3);
        break;
    }
}

/* 0x021FC4B8 */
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

    m = sub_02082478(D_022141E0[0]);
    top = m->top;
    row = m->row;
    page = m->page;
    repeat = sub_02080aec();
    trigger = sub_02080abc();
    sub_0204fbdc(m->win);

    if ((trigger & 1) || sub_0202bf7c(sub_020502a0(m->win, 3)) || (sub_0208117c() && touched > 2)) {
        if (sub_0202eafc(func_ov00_021FA95C(m->list[top + row])->flag)) {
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
        func_ov00_021FC908(m->win, 2, m->top, m->row, m->list, m->unk30, m->unk64);
        func_ov00_021FDE30(m->page, m->list[top + row]);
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

/* 0x021FC908 */
void func_ov00_021FC908(u8 a, s32 mode, s32 p3, s32 p4, s16 *p5, s32 p6, u32 *p7)
{
    Rect16 u1 = D_0220670C;
    Rect16 u0 = D_02206704;
    s16 sel;
    s32 i;
    sel = func_ov00_021FAC88();
    sub_0204fbdc(a);
    sub_0204fe74(a, -1, -1, -1, -1, 0xffff);
    sub_0204fda8(a, -1, -1, -1, -1, 0xffff);
    for (i = 0; i < 0xf; i++) {
        sub_02050304(a, i, 999, 999);
    }
    switch (mode) {
    case 0:
        func_ov00_021FD390(a, sel);
        sub_02050304(a, 4, 0x10, 0xc0);
        sub_02050304(a, 5, 0xb2, 0xa0);
        return;
    case 1:
        sub_0204ff5c(a, -1, u1, 0, 1);
        sub_02051724(a, 1, 3, 0x1e, 2, sub_0203d440(0x23b6), 0, 2, 0x84);
        sub_02050304(a, 3, 0x38, 0xc0);
        sub_02050304(a, 4, 0x10, 0xc0);
        sub_02050304(a, 1, 0x80, 0x48);
        sub_02050368(a, 1, 1);
        sub_02050304(a, 2, 0x80, 0x66);
        if (sel != -1) {
            sub_02050368(a, 2, 2);
        } else {
            sub_02050368(a, 2, 4);
        }
        return;
    case 2:
        sub_0204ff5c(a, -1, u0, 0, 0);
        sub_02051724(a, 1, 1, 0x1e, 4, sub_0203d440(0x23c6), 0, 2, 0x84);
        sub_02050304(a, 3, 0x38, 0xc0);
        sub_02050304(a, 4, 0x10, 0xc0);
        sub_02050304(a, 5, 0xb2, 0xa0);
        func_ov00_021FCC40(a, p3, p5, p7);
        return;
    case 3:
        sub_0204ff40(a);
    default:
        return;
    }
}

/* 0x021FCC40 */
void func_ov00_021FCC40(u8 a, s32 b, s16 *l, u32 *v)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        Quest *e;
        s32 *p;
        u16 *r;
        if (l[b + i] == ((s32)0xffff0001 >> 16)) {
            return;
        }
        e = func_ov00_021FA95C(l[b + i]);
        if (v[b + i] < 0xffff0001) {
            p = sub_02032ae4(v[b + i]);
            if (p == 0) {
                r = sub_0203d720(e->unk32);
            } else {
                r = sub_0203d720((s16)p[1]);
            }
        } else {
            r = sub_0203d720((s16)(v[b + i] + 0xffff));
        }
        sub_02051724(a, 2, 7 + i * 4, 8, 2, r, 0x80 + i * 0x10, 1, 0);
        sub_02051724(a, 0xb, 7 + i * 4, 0x10, 4, sub_0203d4a0(0x15, l[b + i]), 0xb0 + i * 0x40, 2, 0x80);
        if (sub_0202eafc(e->flag) != 0) {
            sub_02050304(a, i + 6, 0xd8, 0x48 + i * 0x20);
            sub_02050368(a, i + 6, 1);
        } else if (l[b + i] == func_ov00_021FAC88()) {
            sub_02050304(a, i + 6, 0xd8, 0x48 + i * 0x20);
            sub_02050368(a, i + 6, 0);
        }
        sub_02050304(a, i + 9, 0x16, 0x50 + i * 0x20);
        sub_02050368(a, i + 9, e->unk4 + 2);
    }
}

/* 0x021FCE20 */
void func_ov00_021FCE20(void)
{
    if (sub_020537c8(0x11) != 0) {
        Ent1C *p = sub_02082478(D_022141E0[0]);
        if (p->a == 500) {
            p->a = 600;
        }
    }
}

/* 0x021FCE58 */
s32 func_ov00_021FCE58(void)
{
    if (sub_020537c8(0x11) == 0) {
        return 0x270F;
    }
    return ((Ent22 *)sub_02082478(D_022141E0[0]))->v;
}

/* 0x021FCE8C */
void func_ov00_021FCE8C(void)
{
    u8 *e;
    s16 m;
    if (sub_020537c8(0x11) == 0) return;
    e = sub_02082478(D_022141E0[0]);
    m = *(s16 *)(e + 0x2a);
    if (m != 0 && m != 1 && m == 2) {
        sub_0202b404(*(s32 *)(e + 0xcc));
    }
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(0);
    sub_0204f99c(e[0x29]);
    sub_0204f384(*(s8 *)(e + 0x28));
    sub_020823d8(e);
    sub_0203d524();
    D_022141E0[0] = 0;
    sub_020537b4(0x11);
}

/* 0x021FCF20 */
void func_ov00_021FCF20(s32 a)
{
    u8 *e;
    if (sub_020537c8(0x11) == 0) return;
    e = sub_02082478(D_022141E0[0]);
    *(s16 *)(e + 0x2a) = a;
    func_ov00_021FC908(e[0x29], *(s16 *)(e + 0x2a), *(s16 *)(e + 0x2c), *(s16 *)(e + 0x2e), (s16 *)(e + 0x38), *(s16 *)(e + 0x30), (u32 *)(e + 0x64));
}

/* 0x021FCF8C */
void func_ov00_021FCF8C(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    u8 *o;
    if (sub_020537c8(0x12) != 0) {
        func_ov00_021FDE30(a, b);
        return;
    }
    o = sub_02082320(func_ov00_021FD018, 0x116);
    D_022141E0[1] = sub_020824b8(o);
    *(s16 *)(o + 0x1c) = 0;
    *(s16 *)(o + 0x1e) = 0;
    *(s16 *)(o + 0x20) = a;
    *(s16 *)(o + 0x24) = b;
    o[0x22] = c;
    o[0x23] = d;
    *(s16 *)(o + 0x26) = e;
    sub_020537a0(0x12);
}

/* 0x021FD018 */
void func_ov00_021FD018(void)
{
    Obj *o = sub_0208245c();
    s32 st;
    if (o->cnt != 0) {
        o->cnt = o->cnt - 1;
        return;
    }
    st = o->st;
    switch (st) {
    case 0:
        sub_0203d43c();
        o->b28 = sub_0204e8d4(0x73, -1, o->c22);
        sub_0204edbc(1, -1, (s8)(o->c22 + 3));
        sub_0204edbc(2, -1, (s8)(o->c22 + 3));
        sub_0204edbc(0, -1, (s8)(o->c22 + 4));
        o->st = o->st + 1;
        break;
    case 1: {
        WindowParam loc = D_02206730;
        s32 i;
        loc.font = o->b28;
        o->b29 = sub_0204f510(&loc);
        sub_0205014c(0x25d, 999, 999, o->c23, 0, 0, 0, 0, o->b29, 0);
        sub_0205014c(0x1e7, 999, 999, (u16)(o->c23 + 1), 0, 0, 0, 0, o->b29, 1);
        for (i = 0; i < 4; i++) {
            sub_0205014c(0x25e, 999, 999, (u16)(o->c23 + 2), 0, 0, 0, 0, o->b29, (s8)(i + 2));
        }
        o->st = o->st + 1;
        break;
    }
    case 2:
        func_ov00_021FD288(o->b29, o->h24, o->h20, o->h26);
        o->st = 500;
        break;
    case 500:
        break;
    case 10000:
        func_ov00_021FDE88();
        break;
    }
}

/* 0x021FD288 */
void func_ov00_021FD288(u8 a, s16 b, u16 c, s16 d)
{
    s32 i;
    sub_0204fbdc(a);
    sub_0204fe74(a, -1, -1, -1, -1, 0xffff);
    sub_0204fda8(a, -1, -1, -1, -1, 0xffff);
    sub_02050304(a, 0, 999, 999);
    sub_02050304(a, 1, 999, 999);
    for (i = 0; i < 4; i++) {
        sub_02050304(a, i + 2, 999, 999);
    }
    switch (c) {
    case 0:
        func_ov00_021FD564(a, d);
        break;
    case 1:
        func_ov00_021FD6E0(a, b);
        break;
    case 2:
        func_ov00_021FDB34(a, b);
        break;
    }
    sub_0204ff40(a);
}

/* 0x021FD390 */
void func_ov00_021FD390(u8 a, s16 b)
{
    u16 buf[0x10];
    Quest *e;
    sub_0204fe74(a, -1, -1, -1, -1, 0xffff);
    e = func_ov00_021FA95C(b);
    sub_0204ff5c(a, -1, D_022066F4, 0, 0);
    if (b != -1) {
        sub_02051724(a, 8, 7, 0x14, 2, sub_0203d4a0(0x15, b), 0, 0, 0x84);
        sub_02050304(a, 0, 0x30, 0x40);
        sub_02050368(a, 0, D_0220671C[e->rank]);
    } else {
        sub_02051724(a, 6, 6, 0x14, 4, sub_0203d440(0x23a6), 0, 0, 0x84);
    }
    func_ov00_021FDDE8(buf);
    sub_02051724(a, 0x16, 0xe, 6, 2, buf, 0x58, 0, 0x8a);
    func_ov00_021FDDB8(buf);
    sub_02051724(a, 0x13, 0x11, 8, 2, buf, 0x64, 0, 0x8a);
}

/* 0x021FD564 */
void func_ov00_021FD564(u8 a, s32 b)
{
    u16 buf[0x20];
    sub_0204fe74(a, -1, -1, -1, -1, 0xffff);
    sub_0204ff5c(a, -1, D_022066FC, 0, 0);
    sub_02051724(a, 8, 7, 0x14, 2, sub_0203d440(b + 0x23bb), 0, 0, 0x84);
    sub_02050304(a, 0, 0x30, 0x40);
    sub_02050368(a, 0, D_0220671C[b]);
    func_ov00_021FDDE8(buf);
    sub_02051724(a, 0x16, 0xe, 6, 2, buf, 0x4c, 0, 0x8a);
    func_ov00_021FDDB8(buf);
    sub_02051724(a, 0x13, 0x11, 8, 2, buf, 0x58, 0, 0x8a);
}

/* 0x021FD6E0 */
void func_ov00_021FD6E0(u8 win, s16 id)
{
    u16 blank[0x100];
    Rect16 all = D_022066EC;
    Rect16 row = D_022066DC;
    Quest *quest;
    Skill021FD6E0 *list;
    s16 n;
    s32 level;
    s32 i;
    s16 y;

    for (i = 0; i < 20; i++) {
        blank[i] = 0x18;
    }
    blank[i] = 0xffff;

    sub_0204ff5c(win, -1, all, 0, 0);
    sub_02050304(win, 1, 0, 0);
    if (id != -1) {
        quest = func_ov00_021FA95C(id);
        list = quest->list;
        for (n = 0; n < quest->count; n++) {
            if (sub_0202eafc(list[n].flag) == 0) {
                break;
            }
        }
        if (n < quest->count) {
            level = list[n].level;
        } else {
            level = list[n - 1].level;
        }
        for (n = quest->count - 1; list[n].level > level; n--) {
        }
        for (i = 3; i >= 0; i--) {
            if (i <= n) {
                y = i * 4 + 7;
                sub_0204ff5c(win, -1, row, 4, y);
                sub_02051724(win, 8, y, 0x13, 4, sub_0203d440(list[n].name), (u16)(i * 0x4c + 0x50), 2, 0x80);
                SetLine021FD6E0(win, i + 2, sub_0202eafc(list[n].flag), (i * 4 + 9) * 8);
                n--;
            }
        }
        sub_02050304(win, 0, 0x27, 0x29);
        sub_02050368(win, 0, D_0220671C[quest->rank]);
        sub_02051724(win, 9, 1, 0x14, 4, sub_0203d4a0(0x16, id), 0, 2, 0x80);
    } else {
        sub_02051724(win, 9, 2, 0x14, 2, blank, 0, 2, 0x80);
        for (i = 0; i < 4; i++) {
            sub_0204ff5c(win, -1, row, 4, i * 4 + 7);
            sub_02051724(win, 8, i * 4 + 8, 0x10, 2, blank, i * 0x40 + 0x50, 2, 0x80);
        }
    }
}

/* 0x021FDB34 */
void func_ov00_021FDB34(u8 a, s16 b)
{
    u16 buf[0x100];
    s32 i;
    sub_02050304(a, 1, 0, 0);
    sub_0204ff5c(a, -1, D_022066E4, 0, 0);
    sub_0204ff5c(a, -1, D_02206714, 4, 7);
    sub_02051724(a, 5, 6, 0x16, 2, sub_0203d440(0x23b9), 0, 0, 0x84);
    if (b != -1) {
        sub_02051724(a, 9, 1, 0x14, 4, sub_0203d4a0(0x16, b), 0x2c, 2, 0x80);
        sub_02051724(a, 6, 9, 0x14, 0xc, sub_0203d4a0(0x17, b), 0x7c, 0, 0x80);
        sub_02050304(a, 0, 0x27, 0x29);
        sub_02050368(a, 0, D_0220671C[D_0220798C[b].rank]);
    } else {
        for (i = 0; i < 0x28; i++) {
            buf[i] = 0x18;
        }
        buf[i] = 0xffff;
        sub_02051724(a, 9, 2, 0x14, 2, buf, 0x2c, 2, 0x80);
        for (i = 0; i < 6; i++) {
            sub_02051724(a, 6, 9 + i * 2, 0x14, 2, buf, 0x54, 2, 0x80);
        }
    }
}

/* 0x021FDDB8 */
s32 func_ov00_021FDDB8(u16 *a)
{
    s32 r = sub_02033908();
    if (a != 0) {
        sub_0203d86c(r, 6, a, 0);
    }
    return r;
}

/* 0x021FDDE8 */
s32 func_ov00_021FDDE8(u16 *a)
{
    s32 x = func_ov00_021FAC98();
    s32 r = x * 100 / func_ov00_021FACDC();
    if (a != 0) {
        sub_0203d86c(r, 3, a, 2);
    }
    return r;
}

/* 0x021FDE30 */
void func_ov00_021FDE30(s32 a, s32 b)
{
    u8 *e;
    if (sub_020537c8(0x12) == 0) return;
    e = sub_02082478(D_022141E0[1]);
    *(s16 *)(e + 0x20) = a;
    *(s16 *)(e + 0x24) = b;
    func_ov00_021FD288(e[0x29], b, a, *(s16 *)(e + 0x26));
}

/* 0x021FDE88 */
void func_ov00_021FDE88(void)
{
    u8 *e;
    if (sub_020537c8(0x12) == 0) return;
    e = sub_02082478(D_022141E0[1]);
    sub_0204f99c(e[0x29]);
    sub_0204f384(*(s8 *)(e + 0x28));
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f208(0);
    sub_0203d524();
    sub_020823d8(e);
    D_022141E0[1] = 0;
    sub_020537b4(0x12);
}

/* 0x021FDEFC */
void func_ov00_021FDEFC(s16 x)
{
    Ent1C *e = sub_02082320(func_ov00_021FDF48, 0x115);
    D_022141E0[2] = sub_020824b8(e);
    e->a = 0;
    e->b = 0;
    e->c = x;
    sub_020537a0(0x10);
}

/* 0x021FDF48 */
void func_ov00_021FDF48(void)
{
    Ctl *c;
    Quest *e;
    s32 buf[6];
    s32 a;
    s32 r5;
    s32 h;
    s32 id;

    c = (Ctl *)sub_0208245c();
    if (sub_0202de1c() == -1) {
        return;
    }
    if (c->timer != 0) {
        c->timer--;
        return;
    }
    switch (c->state) {
    case 0:
        sub_0202de40();
        sub_0202de5c();
        sub_0204c19c();
        sub_0204c1b4();
        sub_0202eb88(0xf);
        sub_0204e82c(0, 1);
        sub_0204e848(0, 1);
        sub_0204a3fc(0x75, buf);
        c->b26 = sub_0204b184(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
        c->b27 = sub_0204b20c(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
        c->b28 = sub_0204d180(10, 6, 6, 1, 10000);
        c->b29 = sub_0204d1b0(10, 6, 6, 1, 10000);
        if (c->h20 == 10) {
            c->state = 500;
        } else {
            c->state = 900;
        }
        break;
    case 500:
        a = func_ov00_021FAC88();
        h = c->h20;
        func_ov00_021FCF8C(1, a, 2, 0, h);
        func_ov00_021FAD10(0, 0, 2, 0);
        c->state++;
        break;
    case 501:
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        c->state++;
        break;
    case 502:
        if (sub_0204cf78(-1) != 0) {
            return;
        }
        if (sub_0204cf8c(-1) != 0) {
            return;
        }
        func_ov00_021FCE20();
        c->state = 0x258;
        break;
    case 600:
        if (func_ov00_021FCE58() != -1) {
            c->state = 0x2710;
        }
        break;
    case 900:
        sub_0202ea98(0xc50);
        a = func_ov00_021FAC88();
        h = c->h20;
        func_ov00_021FCF8C(0, a, 2, 0, h);
        if (func_ov00_021FAC14() == 1) {
            func_ov00_021FAD10(3, 0, 2, 0);
        } else {
            func_ov00_021FAD10(1, c->h20, 2, 0);
        }
        c->state++;
        break;
    case 901:
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        c->state++;
        break;
    case 902:
        if (sub_0204cf78(-1) != 0) {
            return;
        }
        if (sub_0204cf8c(-1) != 0) {
            return;
        }
        if (func_ov00_021FAC14() == 1) {
            func_ov00_021FCF20(3);
            sub_0204bf38();
            c->state = 0x44c;
        } else {
            func_ov00_021FCE20();
            c->state = 0x3e8;
        }
        break;
    case 1000:
        if (func_ov00_021FCE58() == 0x270f) {
            c->state = 0x2710;
        }
        break;
    case 1100:
        c->slot = func_ov00_021FE5F8(0x23ca, 0x25);
        sub_0204bfa4(0xa1);
        c->state++;
        break;
    case 1101:
        a = func_ov00_021FAC88();
        e = func_ov00_021FA95C(a);
        sub_020338c4(e->unk24);
        sub_0203dc1c(0, e->unk24, 5, 0);
        c->slot = func_ov00_021FE5F8(0x23c7, 0x25);
        sub_0204bfa4(0x8a);
        c->state++;
        break;
    case 1102:
        a = func_ov00_021FAC88();
        e = func_ov00_021FA95C(a);
        sub_02033918(e->unk1C);
        sub_0203dc1c(2, e->unk1C, 5, 8);
        c->slot = func_ov00_021FE5F8(0x23c9, 0x25);
        sub_0204bfa4(0x8a);
        c->state++;
        break;
    case 1103:
        a = func_ov00_021FAC88();
        e = func_ov00_021FA95C(a);
        r5 = sub_0205ecc8(e->unk20, 1);
        sub_0203db84(1, sub_0203d528(e->unk20));
        c->slot = func_ov00_021FE5F8(0x23c8, 0x25);
        sub_0204bfa4(0x8a);
        if (r5 != 0) {
            sub_0203ec28(e->unk20);
        }
        c->state++;
        break;
    case 1104:
        func_ov00_021FABAC();
        r5 = func_ov00_021FAC98();
        if (r5 == func_ov00_021FACDC()) {
            sub_0202ea00(0xd57);
            sub_0204bfa4(0x9f);
            id = 0x23cc;
        } else {
            sub_0204bfa4(0x85);
            id = 0x23cb;
        }
        c->slot = func_ov00_021FE5F8(id, 0x25);
        c->state++;
        break;
    case 1105:
        sub_0204bf60();
        c->state = 0x2710;
        break;
    case 10000:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        c->state++;
        break;
    case 10001:
        if (sub_0204cf78(-1) != 0) {
            return;
        }
        if (sub_0204cf8c(-1) != 0) {
            return;
        }
        func_ov00_021FDE88();
        func_ov00_021FCE8C();
        func_ov00_021FE660();
        break;
    default:
        break;
    }
}

/* 0x021FE5F8 */
s32 func_ov00_021FE5F8(s32 a, u16 b)
{
    u16 *v = sub_0203d440(a);
    return sub_0202d068(b, v, 0, 0, 10, 15, 7);
}

/* 0x021FE644 */
BOOL func_ov00_021FE644(void)
{
    return sub_020537c8(0x10) != 0;
}

/* 0x021FE660 */
void func_ov00_021FE660(void)
{
    u8 *e = sub_02082478(D_022141E0[2]);
    sub_0204d030(e[0x28]);
    sub_0204d044(e[0x29]);
    sub_0204b934(3, e[0x26]);
    sub_0204b99c(3, e[0x27]);
    sub_020823d8(e);
    sub_0202de40();
    sub_0202de5c();
    D_022141E0[2] = 0;
    sub_020537b4(0x10);
}
