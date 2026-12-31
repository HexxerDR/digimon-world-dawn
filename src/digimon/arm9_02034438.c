/* arm9 0x02034438-0x02039204, 56 functions (merge of src\arm9\func_<ADDR>.c).
 * UNDECIDABLE from the bytes alone, allowed for this file only: the text table g_arm9_02101110 is aligned(4). 02037658 has
 * the ROM's order only so; the text tables of ov08, ov09 and ov13 have the same setting. */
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

typedef struct { /* record of 02032AE4 */
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x54 - 8];
    u16 ids[4];
} F0203450C;
typedef struct { /* record of 02032BA4 */
    u8 pad0[0x30];
    u16 ids[4];
} E0203450C;

typedef struct { u16 id; u8 name[6]; } IdName; /* at record+0x12c, 6 of 8 bytes */

/* 02101344: one entry of the list, 0x2c bytes */
typedef struct ListEntry {
    u16 h0;
    s8 b2;
    s8 b3;
    s32 w4;
    s8 b8;
    s8 b9;
    u8 pada[2];
    s32 wc;
    s16 mons[4]; /* 0x10 */
    s8 prob[4];  /* 0x18 */
    s8 a[4];     /* 0x1c */
    s32 b[3];    /* 0x20 */
} ListEntry;

/* own data */
extern u8 g_arm9_0213D300[0x28] __attribute__((aligned(32))); /* accepted form from src, there aligned(4) */
extern const ListEntry g_arm9_02101344[64];
extern s32 g_arm9_0213D900[];

void func_arm9_02036330(s32 unused, s32 idx);
void func_arm9_020347BC(void);
void func_arm9_02035A68(void);
void func_arm9_02035F3C(void);
void func_arm9_02036EA4(void);
void func_arm9_02037D2C(void);
void func_arm9_02038564(void);
void func_arm9_02038F5C(s32 unused, s32 idx);
const ListEntry *func_arm9_02034760(s32 a);
s16 func_arm9_020350E4(s16 id);
s32 func_arm9_0203514C(s32 kind, s32 val, u8 *p, u8 *q);
s32 func_arm9_020357C8(s32 p0, u8 *b);
s32 func_arm9_020357E8(s32 a, u8 *b);
s16 func_arm9_02035818(u8 *a, u8 *b);
s32 func_arm9_02035970(s32 a, s32 b, s32 *c, u16 *d, s32 *e, u16 *f);
s32 func_arm9_020358A0(u8 *p);
void func_arm9_02035E64(void);
void func_arm9_0203642C(u8 view, u8 *o, s32 mode);
void func_arm9_02036608(u8 a0, u8 *p, u16 *sb, s32 a3);
void func_arm9_02036C9C(void);
void func_arm9_02036D40(void);
void func_arm9_02036DE8(void);
void func_arm9_02036E40(s8 a, s8 b, u16 c);
void func_arm9_02037334(s32 arg);
void func_arm9_02037560(s8 *out);
void func_arm9_02037658(long a, u8 b, u8 *c, s8 *d, long *e);
void func_arm9_02037B28(s32 sel, u8 *list, s8 arg);
s32 func_arm9_02037BCC(void);
void func_arm9_02037BE8(void);
void func_arm9_02037CB4(s8 a, s8 b, s8 c, u16 d);
void func_arm9_02037F5C(u8 win, s32 sel, s32 *portrait);
void func_arm9_02038444(s8 x);
void func_arm9_02038484(void);
void func_arm9_020384F0(u8 a, u8 b, u8 c, u8 d, u16 e);
void func_arm9_02038DB4(u8 a, s32 idx, s16 *out);
s32 func_arm9_0203913C(void);
void func_arm9_02039158(void);
void func_arm9_020391C4(u8 a, s16 *arr);
typedef struct Mon Mon;
void func_arm9_02034E2C(Mon *o, s32 x, Mon s);
s32 func_arm9_02034AF8(u8 *a, u8 *b);

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    s16 h1e;
    s16 h20;
    u8 pad22[2];
    u16 *w24; /* text: 0203CC88 takes it */
    s32 w28;
    u16 h2c;
    u16 h2e;
} O020347BC;
extern s16 g_arm9_0211DA50[];
struct Mon { /* monster record, 0x164 bytes */
    s32 id;
    u8 pad4[0x1f - 4];
    s8 b1f;
    s16 h20;
    u8 pad22[0x3c - 0x22];
    s32 f3c;
    s32 f40;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4a;
    s16 f4c;
    s16 f4e;
    s16 f50;
    s16 f52;
    u8 pad54[2];
    u16 h56;
    u16 h58;
    u16 h5a;
    u8 pad5c[0x76 - 0x5c];
    s16 h76;
    u8 pad78[0x9c - 0x78];
    s32 w9c;
    u8 pada0[0x164 - 0xa0];
};
typedef struct {
    s32 v[30];
} Tbl30;
extern const Tbl30 g_arm9_02101098;
typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    s16 h1e;
    u8 b20;
    u8 b21;
    u16 h22;
    u16 h24;
} O02035A68;
typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u16 h1e;
    u8 pad20[4];
    u8 *w24;
    u16 h28;
    u8 b2a;
    u8 b2b;
    u8 b2c;
    u8 b2d;
} O_02035ED8;
typedef struct {
    u16 f0;
    u16 pad2;
    s32 f4;
    s32 f8;
    s8 fc;
    u8 padd[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 pad2a;
    s32 f2c;
} Cfg02035F3C;
typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1e[2];
    s16 h20;
    u8 pad22[2];
    u8 *w24;
    u16 h28;
    u8 b2a;
    u8 b2b;
    u8 b2c;
    s8 b2d;
    s8 b2e;
    s8 b2f;
    u8 b30;
    u8 b31;
    u16 h32;
    s32 w34;
    u16 h38[7];
    u16 h46[7];
    u8 b54[8];
    s16 h5c;
} O02035F3C;
typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    u8 pad12[0x1c];
    u8 b2e;
} Rec02035F3C;
typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    u8 pad12[0x1c];
    u8 b2e;
} V0203642C;
typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u16 h1e;
    u8 pad20[7];
    u8 b27;
    u8 b28;
    u8 pad29;
    u16 h2a;
} O_02036E40;
typedef struct BigCfgB {
    u16 a0;
    u16 pad02;
    s32 a4;
    s32 a8;
    s8 a0c;
    u8 pad0d[3];
    s32 a10;
    s32 a14;
    s32 a18;
    s32 a1c;
    u16 a20;
    u16 a22;
    u16 a24;
    u16 a26;
    u16 a28;
    u16 pad2a;
    s32 a2c;
} BigCfgB;
typedef struct BigObj {
    u8 pad00[0x1c];
    s16 f1c;
    s16 f1e;
    s8 f20;
    u8 f21;
    u8 f22[3];
    s8 f25;
    s8 f26;
    u8 f27;
    u8 f28;
    u8 pad29[3];
    s8 f2c[10];
    u8 pad36[2];
    long f38[3][3];
    s32 f5c;
    s16 f60;
    u8 f62;
} BigObj;
typedef struct { s16 a; s16 b; } P37560;
typedef struct {
    u8 pad0[0xe];
    s16 h0e;
    s16 h10;
    u8 pad1[0x1c];
    u8 b2e;
    u8 b2f;
    u8 b30;
} Unit;
typedef struct {
    u8 pad0[0x84];
    u16 h84;
    u16 h86;
} Spr;
/* the file's text table: s32 offsets, then the texts. Aligned like the text tables of ov08, ov09 and ov13: the ROM shows the
 * unoptimised code of its users in 02037658 (loops entered at their test, i * 3 multiplied each time) */
extern const u32 g_arm9_02101110[0x234 / 4] __attribute__((aligned(4)));
typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg02037D2C;
typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    s16 h1e;
    u8 b20;
    u8 b21;
    s8 b22;
    s8 b23;
    u8 pad24[2];
    u8 b26;
    s8 b27;
    s32 w28;
} Obj02037D2C;
/* List screen: shows the details of entry `sel` in window `win` (sel == -1: clears the window). */

typedef struct Win02037F5C {
    u8 unk0[0x2E];
    u8 icons[4]; /* 0x2E */
} Win02037F5C;
typedef struct Sprite02037F5C {
    u8 unk0[0x84];
    s16 unk84;
    s16 unk86;
} Sprite02037F5C;
typedef struct St02038564 {
    u8 pad0[0x1c];
    s16 state;      /* 0x1c */
    s16 timer;      /* 0x1e */
    s8 a20;         /* 0x20 */
    u8 a21;         /* 0x21 */
    s8 a22;         /* 0x22 */
    u8 a23;         /* 0x23 */
    u16 flags24;    /* 0x24 */
    s8 a26;         /* 0x26 */
    s8 a27;         /* 0x27 */
    u8 a28;         /* 0x28 */
    u8 pad29[3];
    s32 a2c;        /* 0x2c */
    s16 a30[16];    /* 0x30 */
    s16 sub50;      /* 0x50 */
} St02038564;
typedef struct Ob02038564 {
    u8 p0[0xe];
    s16 x;          /* 0xe */
    s16 y;          /* 0x10 */
    u8 p12[0x1c];
    u8 b2e;
    u8 b2f;
    u8 b30;
    u8 b31;
    u8 b32;
    u8 b33;
} Ob02038564;
typedef struct Desc02038564 {
    s16 f0;
    s32 f4;
    s32 f8;
    s8 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s16 f20;
    s16 f22;
    s16 f24;
    u16 f26;
    u16 f28;
    s32 f2C;
} Desc02038564;
typedef struct Pt02038564 {
    s16 x;
    s16 y;
} Pt02038564;
extern const Pt02038564 g_arm9_02101058[16];
typedef struct {
    u8 pad0[0x27];
    s8 b27;
    u8 b28;
    u8 pad29[0x27];
    s16 h50;
} O02038F5C;
typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    u8 pad12[0x1c];
    u8 b2e;
    u8 b2f;
    u8 pad30;
    u8 b31;
    u8 b32;
    u8 b33;
} V02038F5C;

/* 0x02034438 */
void func_arm9_02034438(void)
{
    Entry021397C4 *g = g_021357C8.unk3FFC;
    s32 i;
    for (i = 0; i < 8; i++) {
        g[i].unk0 = -1;
        g[i].unk4 = 0;
        g[i].unk8 = 0;
        g[i].unkC = -1;
    }
}

/* 0x02034470 */
void func_arm9_02034470(s32 a, s32 b, s16 c, s8 d)
{
    Entry021397C4 *base;
    s32 i;
    base = g_021357C8.unk3FFC;
    for (i = 0; i < 8; i++) {
        if (base[i].unk4 == 0) {
            base[i].unk0 = a;
            base[i].unk4 = b;
            base[i].unk8 = c;
            base[i].unkC = d;
            return;
        }
    }
}

/* 0x020344B0 */
Entry021397C4 *func_arm9_020344B0(s32 i)
{
    Entry021397C4 *e;
    if (i < 0 || i >= 8) {
        return NULL;
    }
    e = &g_021357C8.unk3FFC[i];
    if (e->unk4 == 0) {
        e = NULL;
    }
    return e;
}

/* 0x020344E4 */
void func_arm9_020344E4(void)
{
    s32 i;
    for (i = 0; i < 0x28; i++) {
        g_arm9_0213D300[i] = 0;
    }
}

/* 0x0203450C */
s32 func_arm9_0203450C(s32 a, s16 b)
{
    s32 idx;
    F0203450C *f;
    E0203450C *e;
    s32 i;
    s32 j;
    u8 *q;
    s32 res;

    res = 0;
    f = sub_02032ae4(a);
    if (f == 0) return res;
    idx = sub_02032aa4(a);
    if (idx < 0 || idx >= 0x28) return 0;
    e = sub_02032ba4(f->w4);
    if (e == 0) return res;
    for (i = 0; i < 4; i++) {
        if (e->ids[i] == 0xffff) continue;
        q = sub_02032e4c(e->ids[i]);
        if (q == 0) return 0;
        if (q[0x18] != b) continue;
        for (j = 0; j < 4; j++) {
            if (f->ids[j] == e->ids[i]) break;
        }
        if (j < 4) continue;
        g_arm9_0213D300[idx] |= 1 << i;
        res = 1;
    }
    return res;
}

/* 0x02034604 */
s32 func_arm9_02034604(s32 id)
{
    s32 i;
    if (id == 0) {
        return 0;
    }
    for (i = 0; i < 0x28; i++) {
        if (id == g_021357C8.digimon[i].id) {
            return g_arm9_0213D300[i] != 0;
        }
    }
    return 0;
}

/* 0x02034664 */
s32 func_arm9_02034664(void)
{
    u8 *p;
    s32 i;
    i = 0;
    p = g_arm9_0213D300;
    goto test;
body:
    if (p[i] != 0) {
        return 1;
    }
    i++;
test:
    if (i < 0x28) goto body;
    return 0;
}

/* 0x02034698 */
u32 func_arm9_02034698(s32 idx) {
    if (idx < 0 || idx >= 0x28) {
        return 0;
    }
    return sub_0201926c(g_arm9_0213D300[idx]);
}

/* 0x020346C8 */
s32 func_arm9_020346C8(s32 a, s32 b)
{
    s32 *p;
    u8 *q;
    u16 v;
    s32 r;
    if (a < 0 || a >= 0x28) {
        return 0xffff;
    }
    if (b < 0 || b >= 4) {
        return 0;
    }
    if ((g_arm9_0213D300[a] & (1 << b)) == 0) {
        return 0xffff;
    }
    p = sub_02032b4c(a);
    if (p == 0) {
        return 0x205;
    }
    q = sub_02032ba4(p[1]);
    if (q == 0) {
        return 0x205;
    }
    v = *(u16 *)(q + 0x30 + b * 2);
    r = 0xffff;
    if (v != 0xffff) {
        r = v;
    }
    return r;
}

/* 0x02034760 */
/* a: s32 because 02037F5C hands over its s32 unextended; only the low halfword is used (smlabb) */
const ListEntry *func_arm9_02034760(s32 a)
{
    return &g_arm9_02101344[(s16)a];
}

/* 0x02034774 */
void func_arm9_02034774(s16 a, u16 *text)
{
    O020347BC *p = sub_02082320(func_arm9_020347BC, 0x114);
    g_arm9_0213D900[1] = sub_020824b8(p);
    p->h1c = 0;
    p->h1e = 0;
    p->h20 = a;
    p->w24 = text;
}

/* 0x020347BC */
void func_arm9_020347BC(void)
{
    O020347BC *o;
    s16 d[16];
    s32 s;
    s32 i;
    s32 h;
    s16 v;

    o = sub_0208245c();
    if (o->h1e != 0) {
        o->h1e = o->h1e - 1;
        return;
    }
    s = o->h1c;
    switch (s) {
    case 0:
        sub_0204ef08(1, -1, 0x1e);
        o->h1e = 0x15a;
        o->h1c = o->h1c + 1;
        return;
    case 1:
        sub_0202ea98(0xc2e);
        sub_0202ea98(0xc2f);
        sub_0203e578(0xeb);
        v = o->h20;
        d[0] = 0xb;
        d[1] = v % 10;
        d[2] = 10;
        v /= 10;
        d[3] = v % 10;
        v /= 10;
        d[4] = v % 10;
        v /= 10;
        v %= 10;
        d[5] = v;
        for (i = 0; i < 6; i++) {
            h = sub_0203e578(0xea);
            sub_0203ebf8(h, 0, g_arm9_0211DA50[i]);
            sub_0203ebf8(h, 1, 0x90);
            sub_0203ebf8(h, 2, d[i]);
            sub_0203ebf8(h, 3, i * 10);
            sub_0203ebf8(h, 5, 0x222);
        }
        o->h1c = 500;
        return;
    case 500:
        if (sub_0202eafc(0xc2f) != 0) {
            o->w28 = sub_0203cc88(o->w24, 0x58, 0x80, 6, 0, 0, 1, 0);
            o->h2c = sub_0202e4f8(0x220, 0x48, 0x80, 7, 0, 1, 0, 1);
            o->h2e = sub_0202e4f8(0x21f, 0x100, 0xc0, 8, 0, 1, 0, 1);
            sub_0204bfa4(9);
            o->h1c = o->h1c + 1;
        }
        return;
    case 501:
        if (sub_0202eafc(0xc2e) != 0) {
            o->h1c = 0x2710;
        }
        return;
    case 10000:
        sub_0204f25c(1);
        sub_0207ad14(o->h2c);
        sub_0207ad14(o->h2e);
        sub_0203d1c0(o->w28);
        sub_020823d8(o);
        return;
    }
}

/* 0x02034AF8 */
s32 func_arm9_02034AF8(u8 *a, u8 *b)
{
    u16 vals[64];
    s16 cand[64];
    u32 i;
    s32 n;
    u32 min;
    const ListEntry *e;
    s32 r;

    for (i = 0; i < 64; i++) {
        vals[i] = 60000;
        e = func_arm9_02034760((s16)i);
        if (func_arm9_0203514C(e->b2, 0, a, b) == 1
            && func_arm9_0203514C(e->b3, e->w4, a, b) == 1
            && func_arm9_0203514C(e->b8, 0, b, a) == 1
            && func_arm9_0203514C(e->b9, e->wc, b, a) == 1) {
            vals[i] = e->h0;
        }
        if (func_arm9_0203514C(e->b2, 0, b, a) == 1
            && func_arm9_0203514C(e->b3, e->w4, b, a) == 1
            && func_arm9_0203514C(e->b8, 0, a, b) == 1
            && func_arm9_0203514C(e->b9, e->wc, a, b) == 1) {
            vals[i] = e->h0;
        }
    }
    min = 60000;
    for (i = 0; i < 64; i++) {
        if (vals[i] < min) {
            min = vals[i];
        }
    }
    n = 0;
    for (i = 0; i < 64; i++) {
        if (min == vals[i]) {
            cand[n] = i;
            n++;
        }
    }
    if (min == 9999 && sub_02082090(10000) < 40) { /* Rand */
        r = 0x2c;
    } else {
        r = sub_02082090(n * 100);
        r = cand[r / 100];
    }
    if (r >= 0 && r < 64) {
        return r;
    }
    return 0;
}

/* 0x02034D00 */
void func_arm9_02034D00(Mon *o)
{
    s32 id;
    const ListEntry *rec;
    u8 *t;
    s32 r;
    Mon a;
    Mon b;

    rec = func_arm9_02034760(o->b1f);
    id = o->b1f;
    t = &g_021357C8.unk5258[id].known;
    r = func_arm9_020350E4(id);
    if (rec->mons[0] == r) {
        *t |= 1;
    } else if (rec->mons[1] == r) {
        *t |= 2;
    } else if (rec->mons[2] == r) {
        *t |= 4;
    } else if (rec->mons[3] == r) {
        *t |= 8;
    }
    sub_020075bc(o, &a, 0x164);
    sub_02030d44(r, o);
    o->h56 = 0xffff;
    o->h58 = 0xffff;
    o->h5a = 0xffff;
    b = a;
    func_arm9_02034E2C(o, o->h20, b);
    o->w9c = sub_02055848(o->id, o->h76);
    sub_02030bb0(o, 0x10);
    sub_020330b8(r);
}

/* 0x02034E2C */
void func_arm9_02034E2C(Mon *o, s32 x, Mon s)
{
    x = (s16)(x / 2 + 0x9c4);
    o->f40 = o->f40 + (s.f40 / 5 + (x * s.f40 * 4) / 100000);
    if (o->f40 > 9999) o->f40 = 9999;
    o->f3c = o->f40;
    o->f46 = o->f46 + (s.f46 / 5 + (x * s.f46 * 4) / 100000);
    if (o->f46 > 9999) o->f46 = 9999;
    o->f44 = o->f46;
    o->f48 = o->f48 + (s.f48 / 5 + (x * s.f48 * 4) / 100000);
    if (o->f48 > 999) o->f48 = 999;
    o->f4a = o->f4a + (s.f4a / 5 + (x * s.f4a * 4) / 100000);
    if (o->f4a > 999) o->f4a = 999;
    o->f4c = o->f4c + (s.f4c / 5 + (x * s.f4c * 4) / 100000);
    if (o->f4c > 999) o->f4e = 999;
    o->f4e = o->f4e + (s.f4e / 5 + (x * s.f4e * 4) / 100000);
    if (o->f4e > 999) o->f4e = 999;
    o->f52 = o->f52 + (s.f52 / 5 + (x * s.f52 * 4) / 100000);
    if (o->f52 > 99) o->f52 = 99;
}

/* 0x02035088 */
s32 func_arm9_02035088(u8 *p)
{
    s32 r;
    s32 i;
    const ListEntry *e;
    e = func_arm9_02034760((s8)p[0x1f]);
    r = 1;
    i = 0;
    do {
        if (func_arm9_0203514C(e->a[i], e->b[i], p, 0) == 0) {
            r = 0;
            break;
        }
        i++;
    } while (i < 3);
    return r;
}

/* 0x020350E4 */
s16 func_arm9_020350E4(s16 id)
{
    s32 r;
    s32 res;
    const ListEntry *e;
    s32 i;
    res = -1;
    r = sub_02082090(0x2710) / 100;
    e = func_arm9_02034760(id);
    i = 0;
    do {
        if (r < e->prob[i]) {
            res = e->mons[i];
            break;
        }
        i++;
    } while (i < 4);
    return res;
}

#define FS32(p, o) (*(s32 *)((p) + (o)))
#define FS16(p, o) (*(s16 *)((p) + (o)))
#define FU8(p, o)  (*(u8 *)((p) + (o)))
/* 0x0203514C */
s32 func_arm9_0203514C(s32 kind, s32 val, u8 *p, u8 *q)
{
    s32 r = 0;
    Tbl30 tbl = g_arm9_02101098;
    s32 i;
    s32 sum;
    u16 *a;
    u16 *b;

    if (p == NULL) {
        return 0;
    }

    switch (kind) {
    case 0:
        r = 1;
        break;
    case 1:
        if (FS16(p, 0x76) >= val) r = 1;
        break;
    case 2:
        if (FS32(p, 0x80) >= val) r = 1;
        break;
    case 3:
        if (FS32(p, 0x84) >= val) r = 1;
        break;
    case 4:
        if (FS32(p, 0x90) >= val) r = 1;
        break;
    case 5:
        if (FS32(p, 0x88) >= val) r = 1;
        break;
    case 6:
        if (FS32(p, 0x94) >= val) r = 1;
        break;
    case 7:
        if (FS32(p, 0x8c) >= val) r = 1;
        break;
    case 8:
        if (FS32(p, 0x7c) >= val) r = 1;
        break;
    case 9:
        if (FS32(p, 0x78) >= val) r = 1;
        break;
    case 10:
        sum = FS32(p, 0x80) + FS32(p, 0x84);
        sum += FS32(p, 0x90);
        sum += FS32(p, 0x88);
        sum += FS32(p, 0x94);
        sum += FS32(p, 0x8c);
        sum += FS32(p, 0x7c);
        sum += FS32(p, 0x78);
        if (sum >= val) r = 1;
        break;
    case 11:
        if (FS32(p, 0x40) >= val) r = 1;
        break;
    case 12:
        if (FS16(p, 0x46) >= val) r = 1;
        break;
    case 13:
        if (FS16(p, 0x48) >= val) r = 1;
        break;
    case 14:
        if (FS16(p, 0x4a) >= val) r = 1;
        break;
    case 15:
        if (FS16(p, 0x4c) >= val) r = 1;
        break;
    case 16:
        if (FS16(p, 0x4e) >= val) r = 1;
        break;
    case 17:
        if (FS16(p, 0x52) >= val) r = 1;
        break;
    case 20:
        if (FS16(p, 0x70) >= val) r = 1;
        break;
    case 21:
        if (FS16(p, 0x70) <= val) r = 1;
        break;
    case 22:
        if (FU8(p, 0x1a) == 2) r = 1;
        break;
    case 23:
        if (FU8(p, 0x1a) == 3) r = 1;
        break;
    case 24:
        if (FU8(p, 0x1a) == 6) r = 1;
        break;
    case 25:
        if (FU8(p, 0x1a) == 4) r = 1;
        break;
    case 26:
        if (FU8(p, 0x1a) == 7) r = 1;
        break;
    case 27:
        if (FU8(p, 0x1a) == 5) r = 1;
        break;
    case 28:
        if (FU8(p, 0x1a) == 1) r = 1;
        break;
    case 29:
        if (FU8(p, 0x1a) == 0) r = 1;
        break;
    case 30:
        if (FU8(p, 0x1d) == 0) r = 1;
        break;
    case 31:
        if (FU8(p, 0x1d) == 1) r = 1;
        break;
    case 32:
        if (FU8(p, 0x1d) == 2) r = 1;
        break;
    case 33:
        if (FU8(p, 0x1d) == 3) r = 1;
        break;
    case 34:
        if (FU8(p, 0x1d) == 4) r = 1;
        break;
    case 35:
        if (FU8(p, 0x1d) == 5) r = 1;
        break;
    case 36:
        if (FU8(p, 0x1d) == 6) r = 1;
        break;
    case 37:
        if (FU8(p, 0x1d) == 7) r = 1;
        break;
    case 38:
        if (q != NULL) {
            a = (u16 *)(p + 8);
            b = (u16 *)(q + 8);
            i = 0;
            if (a[0] != 0xffff) {
                do {
                    if (a[i] != b[i]) {
                        break;
                    }
                    i++;
                } while (a[i] != 0xffff);
            }
            if (a[i] == 0xffff && b[i] == 0xffff) {
                r = 1;
            }
        }
        break;
    case 39:
        if (q != NULL) {
            if (!func_arm9_020357C8(-1, p) && !func_arm9_020357C8(-1, q)) {
                if (func_arm9_020357C8(FS16(p, 0x12c), q) || func_arm9_020357C8(FS16(p, 0x134), q)) {
                    r = 1;
                }
            }
        }
        break;
    case 40:
        if (q != NULL) {
            if (!func_arm9_020357E8(-1, p) && !func_arm9_020357E8(-1, q)) {
                if (func_arm9_020357E8(FS16(p, 0x13c), q) || func_arm9_020357E8(FS16(p, 0x144), q)
                    || func_arm9_020357E8(FS16(p, 0x14c), q) || func_arm9_020357E8(FS16(p, 0x154), q)) {
                    r = 1;
                }
            }
        }
        break;
    case 41:
        if (q != NULL) {
            if (!func_arm9_020357C8(-1, p) && !func_arm9_020357E8(-1, p) && !func_arm9_020357C8(-1, q)
                && !func_arm9_020357E8(-1, q)) {
                if (func_arm9_020357C8(FS16(p, 0x12c), q) || func_arm9_020357C8(FS16(p, 0x134), q)) {
                    if (func_arm9_020357E8(FS16(p, 0x13c), q) || func_arm9_020357E8(FS16(p, 0x144), q)
                        || func_arm9_020357E8(FS16(p, 0x14c), q) || func_arm9_020357E8(FS16(p, 0x154), q)) {
                        r = 1;
                    }
                }
            }
        }
        break;
    case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49:
    case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57:
    case 58: case 59: case 60: case 61: case 62: case 63: case 64: case 65:
    case 66: case 67: case 68: case 69: case 70: case 71:
        if (q != NULL) {
            if (FS32(p, 4) == tbl.v[kind - 42]) {
                r = 1;
            }
        }
        break;
    default:
        break;
    }

    return r;
}

/* 0x020357C8 */
s32 func_arm9_020357C8(s32 p0, u8 *b)
{
    b += 0x100;
    if (p0 == *(s16 *)(b + 0x2c) || p0 == *(s16 *)(b + 0x34)) {
        return 1;
    }
    return 0;
}

/* 0x020357E8 */
s32 func_arm9_020357E8(s32 a, u8 *b)
{
    b += 0x100;
    if (a == *(s16 *)(b + 0x3c) || a == *(s16 *)(b + 0x44) || a == *(s16 *)(b + 0x4c) || a == *(s16 *)(b + 0x54)) {
        return 1;
    }
    return 0;
}

/* 0x02035818 */
s16 func_arm9_02035818(u8 *a, u8 *b)
{
    s32 lv = g_021357C8.unk5248[4];
    s32 s;
    if (lv > 999)
        lv = 999;
    s = func_arm9_020358A0(a) + func_arm9_020358A0(b) + lv / 10;
    return (s * 0xb2 * (sub_02082090(21) + 0x5a)) / 100;
}

/* 0x020358A0 */
s32 func_arm9_020358A0(u8 *p)
{
    s32 s = 0;
    s32 v;

    v = *(s32 *)(p + 0x40);
    if (v >= 0x4b0) {
        s += 3;
    } else if (v >= 0x12c) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x46);
    if (v >= 0x4b0) {
        s += 3;
    } else if (v >= 0x12c) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x48);
    if (v >= 0x12c) {
        s += 3;
    } else if (v >= 0x5a) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x4a);
    if (v >= 0x12c) {
        s += 3;
    } else if (v >= 0x5a) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x4c);
    if (v >= 0x12c) {
        s += 3;
    } else if (v >= 0x5a) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x4e);
    if (v >= 0x12c) {
        s += 3;
    } else if (v >= 0x5a) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x70);
    if (v >= 0x5a) {
        s += 3;
    } else if (v >= 0x3c) {
        s += 2;
    } else {
        s += 1;
    }
    return s;
}

/* 0x02035970 */
s32 func_arm9_02035970(s32 a, s32 b, s32 *c, u16 *d, s32 *e, u16 *f)
{
    u8 *o = sub_02032b4c(sub_02030c64(a));
    State0213AA20 *t;

    if (o == 0) {
        return 0;
    }
    o[0x1f] = a;
    o[0x1e] = 0;
    *(s16 *)(o + 0x20) = b;
    sub_02030b7c(o, 0x10);
    sub_020341f4(o, c, d, e, f);
    t = &g_021357C8.unk5258[a];
    t->rank += 1;
    if (t->rank > 99) {
        t->rank = 99;
    }
    if (t->time < b) {
        t->time = b;
        t->w2 = c[1];
        t->w4 = e[1];
    }
    return *(s32 *)o;
}

/* 0x02035A2C */
void func_arm9_02035A2C(void)
{
    u8 *p;
    p = sub_02082320(func_arm9_02035A68, 0x114);
    *(s16 *)(p + 0x1c) = 0;
    *(s16 *)(p + 0x1e) = 0;
    g_arm9_0213D900[0] = sub_020824b8(p);
    sub_020537a0(0xf);
}

/* 0x02035A68 */
void func_arm9_02035A68(void)
{
    O02035A68 *o;
    u8 buf[0x18];

    o = sub_0208245c();
    if (o->h1e != 0) {
        o->h1e = o->h1e - 1;
        return;
    }
    switch (o->h1c) {
    case 0:
        sub_0204c19c();
        sub_0204c1b4();
        sub_0202de40();
        sub_0202de5c();
        reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
        sub_0202eb88(4);
        sub_0202eb88(2);
        func_arm9_02036D40();
        sub_020603a0();
        sub_020603f0();
        sub_0204e82c(1, 2);
        sub_0204e848(0, 1);
        o->h1c = o->h1c + 1;
        return;
    case 1:
        sub_0204a3fc(0x5c, buf);
        o->h22 = sub_0204b184(buf, 3, 0xffff, 2, 0, 0, 0x20, 0x18, 0, 0);
        o->h24 = sub_0204b20c(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
        o->b20 = sub_0204d180(0x22, 0xe, 6, 1, 0x2710);
        o->b21 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
        o->h1c = o->h1c + 1;
        return;
    case 2:
        func_arm9_020384F0(5, 9, 0, 0, 3);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x300, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xa00, 0x300, 0, 0, 4);
        sub_0204c1cc();
        sub_0204c1e4();
        o->h1c = o->h1c + 1;
        return;
    case 3:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        if (sub_0204cf8c(-1) != 1) {
            o->h1c = 500;
        }
        return;
    case 500:
        if (func_arm9_0203913C() == 0) {
            o->h1c = 10000;
        }
        return;
    case 10000:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x300, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x300, 0, 0, 4);
        o->h1c = o->h1c + 1;
        return;
    case 10001:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        func_arm9_02035E64();
        return;
    }
}

/* 0x02035E48 */
s32 func_arm9_02035E48(void)
{
    s32 r = sub_020537c8(0xF);
    return r != 0;
}

/* 0x02035E64 */
void func_arm9_02035E64(void)
{
    u8 *p = sub_02082478(g_arm9_0213D900[0]);
    func_arm9_02036DE8();
    sub_0204b934(3, *(u16 *)(p + 0x22));
    sub_0204b99c(3, *(u16 *)(p + 0x24));
    sub_0204d030(*(s8 *)(p + 0x20));
    sub_0204d044(*(s8 *)(p + 0x21));
    sub_02061c68();
    sub_02061c88();
    sub_020604e8();
    sub_02060524();
    sub_020823d8(p);
    g_arm9_0213D900[0] = 0;
    sub_020537b4(0xf);
}

/* 0x02035ED8 */
void func_arm9_02035ED8(u8 *a, u8 b, u8 c, u8 d, u8 e, u16 f)
{
    O_02035ED8 *o = sub_02082320(func_arm9_02035F3C, 0x114);
    o->h1c = 0;
    o->h1e = 0;
    o->w24 = a;
    o->b2a = b;
    o->b2b = c;
    o->b2c = d;
    o->b2d = e;
    o->h28 = f;
    g_arm9_0213D900[4] = sub_020824b8(o);
}

/* 0x02035F3C */
void func_arm9_02035F3C(void)
{
    O02035F3C *o;
    Cfg02035F3C c;
    Rec02035F3C *r;
    s32 i;
    s32 k;
    u16 v;

    sub_02082478(g_arm9_0213D900[0]);
    o = sub_0208245c();
    sub_02080abc();
    switch (o->h1c) {
    case 0:
        sub_0204e848(0, 1);
        if ((o->h28 & 1) == 0) {
            func_arm9_02036D40();
        }
        o->b2e = sub_0204e8d4(0xcf, -1, o->b2a);
        o->b2f = sub_0204e95c(0xcf, -1, o->b2b);
        o->h20 = 0;
        o->h5c = -1;
        o->h32 = 0xffff;
        i = 0;
        do {
            o->h38[i] = 0xffff;
            o->h46[i] = 0xffff;
            i = i + 1;
        } while (i < 7);
        o->h1c = o->h1c + 1;
        return;
    case 1:
        c.f0 = 0;
        c.f4 = 0x26;
        c.f8 = 5;
        c.fc = o->b2e;
        c.f10 = 0x20;
        c.f14 = 0;
        c.f18 = 0x14;
        c.f1c = 9;
        c.f20 = 0;
        c.f22 = 0;
        c.f24 = 0x42;
        c.f26 = 0xffff;
        c.f28 = 0xffff;
        c.f2c = 0;
        o->b30 = sub_0204f510(&c);
        r = sub_0204fbdc(o->b30);
        r->b2e = sub_0202e4a0(0x93, (s16)(r->he * 8 + 0x20), (s16)(r->h10 * 8 + 0x40f), o->b2c, 0, 0x40, 1, 0);
        c.f0 = 1;
        c.f4 = -0x20;
        c.f8 = 0;
        c.fc = o->b2f;
        c.f10 = 0;
        c.f14 = 0;
        c.f18 = 0x1f;
        c.f1c = 0x15;
        c.f20 = 0;
        c.f22 = 0;
        c.f24 = 0xffff;
        c.f26 = 0xffff;
        c.f28 = 0xffff;
        c.f2c = 0;
        o->b31 = sub_0204f510(&c);
        o->h1c = o->h1c + 1;
        return;
    case 2:
        if ((o->h28 & 1) != 0) {
            sub_0203e998();
        }
        o->h1c = o->h1c + 1;
        return;
    case 3:
        if ((o->h28 & 1) != 0 && sub_0203ebb4() == 1) {
            return;
        }
        sub_0204fc2c(o->b30, 6, 5, 2, 0);
        sub_0204fc2c(o->b31, 0, 0, 2, 0);
        o->h1c = o->h1c + 1;
        return;
    case 4:
        if (sub_0204fc64(o->b30) != 0) {
            return;
        }
        if (sub_0204fc64(o->b31) != 0) {
            return;
        }
        func_arm9_0203642C(o->b30, o->w24, 0);
        func_arm9_02036608(o->b31, o->w24, o->h38, o->b2d);
        o->w34 = sub_0202a7c4(0x30, 0, func_arm9_02036330);
        i = 0;
        do {
            v = o->h38[i];
            if (v != 0xffff) {
                k = sub_0202bb44(v, 0, o->w34);
                o->b54[k] = i;
            }
            i = i + 1;
        } while (i < 7);
        o->h1c = 500;
        return;
    case 500:
        if (o->h20 != 0) {
            o->h1c = 10000;
        }
        return;
    case 10000:
        if ((o->h28 & 1) != 0) {
            sub_0203eb5c();
        }
        o->h1c = o->h1c + 1;
        return;
    case 10001:
        if ((o->h28 & 1) != 0 && sub_0203ebb4() == 1) {
            return;
        }
        func_arm9_02036C9C();
        return;
    }
}

/* 0x02036330 */
void func_arm9_02036330(s32 unused, s32 idx)
{
    Rect16 b;
    u8 *o;
    u32 fl;
    u8 *w;
    s32 cur;

    o = sub_02082478(g_arm9_0213D900[4]);
    fl = sub_02080abc();
    sub_02080aec();
    w = sub_0204fbdc(o[0x31]);
    cur = *(s16 *)(o + 0x5c);
    if (cur != idx) {
        if (cur != -1) {
            sub_020662a4(*(u16 *)(o + ((s8 *)(o + cur))[0x54] * 2 + 0x38));
        }
        sub_02066194(*(u16 *)(o + ((s8 *)(o + 0x54))[idx] * 2 + 0x38), 0x421);
        func_arm9_0203642C(o[0x30], *(u8 **)(o + 0x24), ((s8 *)(o + 0x54))[idx]);
        b = sub_0202b6e8(*(u16 *)(o + ((s8 *)(o + 0x54))[idx] * 2 + 0x38));
        sub_0207c3c8(w[0x3a], b.x + b.w / 2 + 8, b.y);
        *(s16 *)(o + 0x5c) = idx;
    }
    if ((fl & 2) != 0 || sub_0202bf7c(w[0x39]) != 0) {
        sub_0204bfa4(3);
        *(s16 *)(o + 0x20) = 1;
    }
}

/* 0x0203642C */
void func_arm9_0203642C(u8 view, u8 *o, s32 mode)
{
    V0203642C *v;
    u16 buf[0x10];
    Rect16 q;
    u16 *bp;
    s32 r;
    u16 *text;
    u16 id;
    IdName *p;

    p = 0;
    v = sub_0204fbdc(view);
    switch (mode) {
    case 0:
        sub_02034314(buf, o + 0x15c);
        id = *(u32 *)(o + 4);
        break;
    case 1:
        p = (IdName *)(o + 0x12c);
        break;
    case 2:
        p = (IdName *)(o + 0x134);
        break;
    case 3:
        p = (IdName *)(o + 0x13c);
        break;
    case 4:
        p = (IdName *)(o + 0x144);
        break;
    case 5:
        p = (IdName *)(o + 0x14c);
        break;
    case 6:
        p = (IdName *)(o + 0x154);
        break;
    }
    if (mode != 0) {
        sub_02034314(buf, p->name);
        id = p->id;
    }
    bp = buf;
    text = sub_0203d720(id);
    q.x = 0x20;
    if (mode < 1) {
        q.y = 0;
    } else if (mode < 3) {
        q.y = 9;
    } else {
        q.y = 0xc;
    }
    q.w = 0x14;
    q.h = 2;
    sub_0204ff5c(view, -1, q, 0, 0);
    sub_02051724(view, 10, 3, 5, 2, bp, 0, 2, 0x80);
    sub_02051724(view, 7, 5, 8, 2, text, 10, 1, 0);
    sub_0207c37c(v->b2e, v->he * 8 + 0x20, v->h10 * 8 + 0x38);
    r = sub_02030850(id);
    sub_0207c034(v->b2e, r, -1);
}

#define B8(p, o) (*(u8 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define U16(p, o) (*(u16 *)((p) + (o)))
/* 0x02036608 */
void func_arm9_02036608(u8 a0, u8 *p, u16 *sb, s32 a3)
{
    s16 A[2];
    s16 B[2];
    u8 *r4;
    s32 x5;
    s32 x6;
    u16 r7;
    s32 i;
    u8 *ptr;

    sub_0207edac(A, B, 0, 0);
    r4 = sub_0204fbdc(a0);
    x6 = (s16)(A[1] + (S16(r4, 0xe) << 3));
    x5 = (s16)(B[1] + (S16(r4, 0x10) << 3));
    sb[0] = sub_02060a74(sub_02030698(S32(p, 4)), x6 + 0xe7, x5 + 0x68, 0x20);

    r7 = a3;
    B8(r4, 0x2e) = sub_0202e4f8(0x93, (s16)((S16(r4, 0xe) << 3) + 0xcf), (s16)((S16(r4, 0x10) << 3) + 0x6c), r7, 0, 0x40, 1, B8(p, 0x1a));

    if (S16(p, 0x12c) != -1) {
        sb[1] = sub_02060a74(sub_02030698(S16(p, 0x12c)), x6 + 0xa8, x5 + 0x40, 0x21);
        B8(r4, 0x2f) = sub_0202e4f8(0x93, (s16)((S16(r4, 0xe) << 3) + 0x8f), (s16)((S16(r4, 0x10) << 3) + 0x44), r7, 0, 0x40, 1, sub_02030850(S16(p, 0x12c)));

        sb[2] = sub_02060a74(sub_02030698(S16(p, 0x134)), x6 + 0x88, x5 + 0x90, 0x22);
        B8(r4, 0x30) = sub_0202e4f8(0x93, (s16)((S16(r4, 0xe) << 3) + 0x6f), (s16)((S16(r4, 0x10) << 3) + 0x94), r7, 0, 0x40, 1, sub_02030850(S16(p, 0x134)));

        B8(r4, 0x35) = sub_0202e4f8(0x223, 0xd8, 0x60, (u16)(a3 + 1), 0, 0x42, 1, 1);
    }

    if (S16(p, 0x13c) != -1) {
        sb[3] = sub_02060a74(sub_02030698(S16(p, 0x13c)), x6 + 0x60, x5 + 0x30, 0x23);
        B8(r4, 0x31) = sub_0202e4f8(0x93, (s16)((S16(r4, 0xe) << 3) + 0x47), (s16)((S16(r4, 0x10) << 3) + 0x34), r7, 0, 0x40, 1, sub_02030850(S16(p, 0x13c)));

        sb[4] = sub_02060a74(sub_02030698(S16(p, 0x144)), x6 + 0x40, x5 + 0x50, 0x24);
        B8(r4, 0x32) = sub_0202e4f8(0x93, (s16)((S16(r4, 0xe) << 3) + 0x27), (s16)((S16(r4, 0x10) << 3) + 0x54), r7, 0, 0x40, 1, sub_02030850(S16(p, 0x144)));

        B8(r4, 0x36) = sub_0202e4f8(0x223, 0x98, 0x38, (u16)(a3 + 1), 0, 0x42, 1, 0);
    }

    if (S16(p, 0x14c) != -1) {
        sb[5] = sub_02060a74(sub_02030698(S16(p, 0x14c)), x6 + 0x40, x5 + 0x80, 0x25);
        B8(r4, 0x33) = sub_0202e4f8(0x93, (s16)((S16(r4, 0xe) << 3) + 0x27), (s16)((S16(r4, 0x10) << 3) + 0x84), r7, 0, 0x40, 1, sub_02030850(S16(p, 0x14c)));

        sb[6] = sub_02060a74(sub_02030698(S16(p, 0x154)), x6 + 0x20, x5 + 0xa0, 0x26);
        B8(r4, 0x34) = sub_0202e4f8(0x93, (s16)((S16(r4, 0xe) << 3) + 0x7), (s16)((S16(r4, 0x10) << 3) + 0xa4), r7, 0, 0x40, 1, sub_02030850(S16(p, 0x154)));

        B8(r4, 0x37) = (u8)sub_0202e4f8(0x223, 0x78, 0x88, (u16)(a3 + 1), 0, 0x42, 1, 0);
    }

    for (i = 0; i < 7; i++) {
        if (sb[i] != 0xffff) {
            ptr = sub_02062370(sb[i]);
            U16(ptr, 0x84) = 1;
            U16(ptr, 0x86) = 0x41;
        }
    }

    B8(r4, 0x38) = (u8)sub_0202e4f8(0x224, 0xa0, 8, (u16)(a3 + 2), 0, 0x42, 1, 0);
    B8(r4, 0x39) = (u8)sub_0202e4f8(0x16e, 0xd0, 0xc0, (u16)(a3 + 3), 0, 0, 0, 0);
    B8(r4, 0x3a) = (u8)sub_0202e4f8(0xea, 0x3e7, 0x3e7, (u16)(a3 + 4), 0, 0, 0, 0);
}

/* 0x02036C80 */
s32 func_arm9_02036C80(void)
{
    return g_arm9_0213D900[4] != 0;
}

/* 0x02036C9C */
void func_arm9_02036C9C(void) {
    u8 *p = sub_02082478(g_arm9_0213D900[4]);
    s32 i;
    sub_0202b404(*(s32 *)(p + 0x34));
    for (i = 0; i < 7; i++) {
        u16 h = ((u16 *)(p + 0x38))[i];
        if (h != 0xffff) {
            sub_02061d5c(h);
        }
    }
    sub_020662a4(((u16 *)(p + 0x38))[*(s16 *)(p + 0x5c)]);
    sub_0204f99c(p[0x30]);
    sub_0204f99c(p[0x31]);
    sub_0204f384(*(s8 *)(p + 0x2e));
    sub_0204f384(*(s8 *)(p + 0x2f));
    if ((*(u16 *)(p + 0x28) & 1) == 0) {
        func_arm9_02036DE8();
    }
    sub_020823d8(p);
    g_arm9_0213D900[4] = 0;
}

/* 0x02036D40 */
void func_arm9_02036D40(void) {
    sub_0204edbc(4, -1, 0x1f);
    sub_0204edbc(5, -1, 0xf);
    sub_0204edbc(0, -1, 0xf);
    sub_0204edbc(1, -1, 0xf);
    sub_0204edbc(2, -1, 0xf);
    sub_0204ef08(4, -1, 0x1f);
    sub_0204ef08(5, -1, 0xf);
    sub_0204ef08(0, -1, 0xf);
    sub_0204ef08(1, -1, 0xf);
    sub_0204ef08(2, -1, 0xf);
}

/* 0x02036DE8 */
void func_arm9_02036DE8(void)
{
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f208(0);
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f25c(4);
    sub_0204f25c(5);
    sub_0204f25c(0);
    sub_0204f25c(1);
    sub_0204f25c(2);
}

/* 0x02036E40 */
void func_arm9_02036E40(s8 a, s8 b, u16 c)
{
    O_02036E40 *o;
    if (sub_020537c8(0xd) == 1) {
        return;
    }
    o = sub_02082320(func_arm9_02036EA4, 0x114);
    o->h1c = 0;
    o->h1e = 0;
    o->b27 = a;
    o->b28 = b;
    o->h2a = c;
    g_arm9_0213D900[2] = sub_020824b8(o);
    sub_020537a0(0xd);
}

/* 0x02036EA4 */
void func_arm9_02036EA4(void)
{
    BigObj *o;
    BigCfgB c;
    s32 i;
    s32 j;
    u8 *q;

    o = sub_0208245c();
    if (o->f1e != 0) {
        o->f1e = o->f1e - 1;
        return;
    }
    switch (o->f1c) {
    case 0:
        o->f25 = 0;
        o->f26 = 0;
        o->f60 = 0;
        o->f20 = (s8)sub_0204e95c(0xcc, -1, o->f27);
        sub_0204ef08(6, -1, 0xe);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                o->f38[i][j] = -1;
            }
        }

        c.a0 = 1;
        c.a4 = 4;
        c.a8 = 0;
        c.a0c = o->f20;
        c.a10 = 4;
        c.a14 = 0x18;
        c.a18 = 0x19;
        c.a1c = 3;
        c.a20 = 0;
        c.a22 = 0;
        c.a24 = -1;
        c.a26 = -1;
        c.a28 = -1;
        c.a2c = 0;
        o->f21 = (u8)sub_0204f510(&c);
        q = sub_0204fbdc(o->f21);

        q[0x2e] = (u8)sub_0202e4f8(0x15d, 0x78, 0x3ff, (u16)(o->f28 + 2), 0, 0, 0, 0);
        q[0x2f] = (u8)sub_0202e4f8(0x15d, 0x78, 0x477, (u16)(o->f28 + 2), 0, 0, 0, 1);
        q[0x30] = (u8)sub_0202e4f8(0x16e, 0, 0xc0, (u16)(o->f28 + 3), 0, 0, 0, 0);

        for (i = 0; i < 3; i++) {
            c.a0 = 1;
            c.a4 = 0;
            c.a8 = (i * 0x28 + 0x20) / 8;
            c.a0c = o->f20;
            c.a10 = 0;
            c.a14 = 0x21;
            c.a18 = 0x20;
            c.a1c = 5;
            c.a20 = 0;
            c.a22 = 0;
            c.a24 = 0x10;
            c.a26 = -1;
            c.a28 = -1;
            c.a2c = 0;
            o->f22[i] = sub_0204f510(&c);
            q = sub_0204fbdc(o->f22[i]);
            q[0x2e] = (u8)sub_0202e4f8(0x253, 0x3e7, 0x3e7, o->f28, 0, 0, 0, 0);
            q[0x2f] = (u8)sub_0202e4f8(0x93, 0x3e7, 0x3e7, (u16)(o->f28 + 1), 0, 0, 0, 0);
            q[0x30] = (u8)sub_0202e4f8(0x93, 0x3e7, 0x3e7, (u16)(o->f28 + 1), 0, 0, 0, 0);
        }

        func_arm9_02037560(o->f2c);
        func_arm9_02037658(o->f25, o->f21, o->f22, o->f2c, o->f38[0]);
        func_arm9_02037B28(o->f26, o->f22, o->f20);
        o->f62 = (u8)sub_0204d1b0((s16)(o->f27 * 16 + 9), 4, 8, 1, 0x2710);
        o->f1c = o->f1c + 1;

        break;
    case 1:
        o->f5c = sub_0202a7c4(0x38, 0, func_arm9_02037334);
        sub_0202b93c(0, 0x20, 0x100, 0x28, 0, o->f5c);
        sub_0202b93c(0, 0x48, 0x100, 0x28, 0, o->f5c);
        sub_0202b93c(0, 0x70, 0x100, 0x28, 0, o->f5c);
        func_arm9_02037CB4(o->f2c[0], 5, 0, 0);
        o->f1c = 0x1f4;
        break;
    case 0x1f4:
        if (o->f60 == -4) {
            o->f1c = 0x2710;
        }
        break;
    case 0x2710:
        func_arm9_02038484();
        func_arm9_02037BE8();
        break;
    }
}

/* 0x02037334 */
void func_arm9_02037334(s32 arg)
{
    u32 flags;
    u32 pad;
    BigObj *o;
    u8 *rec;
    s32 a;
    s32 b;

    flags = sub_02080abc();
    pad = sub_02080aec();
    sub_02080aac();
    o = sub_02082478(g_arm9_0213D900[2]);
    rec = sub_0204fbdc(o->f21);
    a = o->f25;
    b = o->f26;
    if ((flags & 2) != 0 || sub_0202bf7c(rec[0x30]) != 0) {
        sub_0204bfa4(3);
        o->f60 = -4;
        return;
    }
    if (pad & 0x40) {
        o->f26 = o->f26 - 1;
        if (o->f26 < 0) {
            o->f26 = 0;
            o->f25 = o->f25 - 1;
            if (o->f25 < 0) {
                o->f25 = 0;
            }
        }
    } else if (pad & 0x20) {
        o->f25 = o->f25 - 2;
        if (o->f25 < 0) {
            o->f25 = 0;
        }
    } else if (pad & 0x80) {
        o->f26 = o->f26 + 1;
        if (o->f26 > 2) {
            o->f26 = 2;
            o->f25 = o->f25 + 1;
            if (o->f25 > 7) {
                o->f25 = 7;
            }
        }
    } else if (pad & 0x10) {
        o->f25 = o->f25 + 2;
        if (o->f25 > 7) {
            o->f25 = 7;
        }
    } else if (sub_0202bf7c(rec[0x2e]) != 0) {
        o->f25 = o->f25 - 1;
        if (o->f25 < 0) {
            o->f25 = 0;
        }
    } else if (sub_0202bf7c(rec[0x2f]) != 0) {
        o->f25 = o->f25 + 1;
        if (o->f25 > 7) {
            o->f25 = 7;
        }
    } else if (arg != -1) {
        o->f26 = arg;
    }
    if (o->f25 != a) {
        func_arm9_02037658(o->f25, o->f21, o->f22, o->f2c, o->f38[0]);
    }
    if (o->f26 != b) {
        func_arm9_02037B28(o->f26, o->f22, o->f20);
    }
    if (o->f25 == a && o->f26 == b) {
        return;
    }
    sub_0204bfa4(0);
    func_arm9_02038444((((s8 *)o) + (o->f25 + o->f26))[0x2c]);
}

/* 0x02037560 */
void func_arm9_02037560(s8 *out)
{
    P37560 buf[64];
    P37560 *bp;
    s32 i;
    State0213AA20 *t;
    s32 i2;
    s32 j;
    s32 k;

    t = g_021357C8.unk5258;
    bp = buf;
    for (i = 0; i < 64; i++) {
        buf[i].a = i;
        if (t[i].rank != 0) {
            buf[i].b = t[i].time;
        } else {
            buf[i].b = 0;
        }
    }
    for (i2 = 0; i2 < 0x3e; i2++) {
        for (j = 0x3f; j > i2; j--) {
            if (buf[j].b > buf[j - 1].b) {
                s16 t = buf[j - 1].a;
                buf[j - 1].a = buf[j].a;
                buf[j].a = t;
                t = buf[j - 1].b;
                buf[j - 1].b = buf[j].b;
                buf[j].b = t;
            }
        }
    }
    for (k = 0; k < 10; k++) {
        if (buf[k].b != 0) {
            out[k] = buf[k].a;
        } else {
            out[k] = -1;
        }
    }
}

/* 0x02037658 */
void func_arm9_02037658(long a, u8 b, u8 *c, s8 *d, long *e)
{
    long i;
    long k;
    Unit *u;
    State0213AA20 *ent;
    Spr *spr;
    s16 v2[2];
    s16 v1[2];
    u16 buf[16];

    sub_0204fe74(c[0], -1, -1, -1, -1, 0xFFFF);
    sub_0204fe74(c[1], -1, -1, -1, -1, 0xFFFF);
    sub_0204fe74(c[2], -1, -1, -1, -1, 0xFFFF);
    u = sub_0204fbdc(b);
    sub_0207edac(v2, v1, 0, 0);
    if (a < 1) {
        sub_0207c3c8(u->b2e, 0x78, 0x3ff);
    } else {
        sub_0207c3c8(u->b2e, 0x78, 0x18);
    }
    if (a > 6) {
        sub_0207c3c8(u->b2f, 0x78, 0x477);
    } else {
        sub_0207c3c8(u->b2f, 0x78, 0x90);
    }

    for (i = 0; i < 3; i++) {
        for (k = 0; k < 3; k++) {
            if (e[i * 3 + k] != -1) {
                sub_02061d5c(e[i * 3 + k]);
                e[i * 3 + k] = -1;
            }
        }
    }

    for (i = 0; i < 3; i++) {
        u = sub_0204fbdc(c[i]);
        ent = &g_021357C8.unk5258[d[a + i]];
        sub_0207c3c8(u->b2e, u->h0e * 8 + 8, u->h10 * 8);
        sub_0207c078(u->b2e, a + i + 1, -1);
        if (ent->rank != 0) {
            e[i * 3] = sub_02060a74(d[a + i] + 0x256, v2[1] + (u->h0e * 8 + 0x30), v1[1] + (u->h10 * 8 + 0x20), i * 3 + 0x10);
            spr = sub_02062370(e[i * 3]);
            spr->h86 = 0x41;
            spr->h84 = 1;

            e[i * 3 + 1] = sub_02060a74(sub_02030698(ent->w2), v2[1] + (u->h0e * 8 + 0xb8), v1[1] + (u->h10 * 8 + 0x24), i * 3 + 0x11);
            spr = sub_02062370(e[i * 3 + 1]);
            spr->h86 = 0x41;
            spr->h84 = 1;
            sub_0207c3c8(u->b2f, u->h0e * 8 + 0xa0, u->h10 * 8 + 0x24);
            sub_0207c078(u->b2f, sub_02030850(ent->w2), -1);

            e[i * 3 + 2] = sub_02060a74(sub_02030698(ent->w4), v2[1] + (u->h0e * 8 + 0xe8), v1[1] + (u->h10 * 8 + 0x24), i * 3 + 0x12);
            spr = sub_02062370(e[i * 3 + 2]);
            spr->h86 = 0x41;
            spr->h84 = 1;
            sub_0207c3c8(u->b30, u->h0e * 8 + 0xd0, u->h10 * 8 + 0x24);
            sub_0207c078(u->b30, sub_02030850(ent->w4), -1);

            sub_0203d86c(ent->time, 4, buf, 0);
            sub_02051724(c[i], 8, 1, 8, 2, buf, 0, 6, 2);
        } else {
            e[i * 3] = sub_02060a74(0x257, 0x3e7, 0x3e7, i * 3 + 0x10);
            e[i * 3 + 1] = sub_02060a74(0x73, 0x3e7, 0x3e7, i * 3 + 0x11);
            e[i * 3 + 2] = sub_02060a74(0x93, 0x3e7, 0x3e7, i * 3 + 0x12);
            sub_02051724(c[i], 8, 1, 8, 2, sub_0203d714(g_arm9_02101110, 7), 0, 6, 0);
            sub_0207c3c8(u->b2f, 0x3e7, 0x3e7);
            sub_0207c3c8(u->b30, 0x3e7, 0x3e7);
        }
    }
}

/* 0x02037B28 */
void func_arm9_02037B28(s32 sel, u8 *list, s8 arg) {
    s32 i;
    for (i = 0; i < 3; i++) {
        Rect16 q;
        sub_0204fbdc(list[i]);
        if (sel == i) {
            q.y = 0x1c;
        } else {
            q.y = 0x21;
        }
        q.x = 0;
        q.w = 0x20;
        q.h = 5;
        sub_0204ff5c(list[i], arg, q, 0, 0);
        sub_0204ff40(list[i]);
    }
}

/* 0x02037BCC */
s32 func_arm9_02037BCC(void)
{
    s32 r = sub_020537c8(0xD);
    return r != 0;
}

/* 0x02037BE8 */
void func_arm9_02037BE8(void)
{
    u8 *p;
    s32 i;
    s32 j;
    u8 *q;

    if (sub_020537c8(0xd) == 0) {
        return;
    }
    p = sub_02082478(g_arm9_0213D900[2]);
    sub_0202b404(*(s32 *)(p + 0x5c));
    q = p;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (((s32 *)(q + 0x38))[j] != -1) {
                sub_02061d5c(((s32 *)(q + 0x38))[j]);
            }
        }
        q += 0xc;
    }
    sub_0204f99c(p[0x21]);
    sub_0204f99c(p[0x22]);
    sub_0204f99c(p[0x23]);
    sub_0204f99c(p[0x24]);
    sub_0204f384(*(s8 *)(p + 0x20));
    sub_0204f25c(6);
    sub_0204d044(*(s8 *)(p + 0x62));
    sub_020823d8(p);
    g_arm9_0213D900[2] = 0;
    sub_020537b4(0xd);
}

/* 0x02037CB4 */
void func_arm9_02037CB4(s8 a, s8 b, s8 c, u16 d)
{
    u8 *p;
    if (sub_020537c8(0xc) != 0) {
        func_arm9_02038444(a);
        return;
    }
    p = sub_02082320(func_arm9_02037D2C, 0x114);
    *(u16 *)(p + 0x1c) = 0;
    *(u16 *)(p + 0x1e) = 0;
    p[0x20] = b;
    p[0x21] = c;
    p[0x22] = a;
    *(u16 *)(p + 0x24) = d;
    g_arm9_0213D900[1] = sub_020824b8(p);
    sub_020537a0(0xc);
}

/* 0x02037D2C */
void func_arm9_02037D2C(void)
{
    Obj02037D2C *o;
    Cfg02037D2C c;
    u8 *r;
    s32 id;
    s32 s;

    o = sub_0208245c();
    if (o->h1e != 0) {
        o->h1e = o->h1e - 1;
        return;
    }
    s = o->h1c;
    switch (s) {
    case 0:
        o->b27 = sub_0204e8d4(0xcc, -1, o->b20);
        c.f0 = 0;
        c.f4 = 0;
        c.f8 = 0;
        c.fc = o->b27;
        c.f10 = 0;
        c.f14 = 0;
        c.f18 = 0x20;
        c.f1c = 0x18;
        c.f20 = 0;
        c.f22 = 0;
        c.f24 = 0x120;
        c.f26 = 0xffff;
        c.f28 = 0xffff;
        c.f2c = 0;
        o->b26 = sub_0204f510(&c);
        r = sub_0204fbdc((u8)o->b26);
        r[0x2e] = sub_0202e4a0(0x93, 999, 999, o->b21, 0, 0, 0, 0);
        r[0x2f] = sub_0202e4a0(0x93, 999, 999, o->b21, 0, 0, 0, 0);
        r[0x30] = sub_0202e4a0(0x93, 999, 999, o->b21, 0, 0, 0, 0);
        r[0x31] = sub_0202e4a0(0x93, 999, 999, o->b21, 0, 0, 0, 0);
        r[0x32] = sub_0202e4a0(0x93, 999, 999, o->b21, 0, 0, 0, 0);
        o->w28 = -1;
        func_arm9_02037F5C(o->b26, o->b22, &o->w28);
        o->h1c = 500;
        return;
    case 500:
        return;
    case 600:
        func_arm9_02037F5C(o->b26, o->b23, &o->w28);
        o->b22 = o->b23;
        o->h1c = 500;
        return;
    case 10000:
        func_arm9_02038484();
        return;
    }
}

/* 0x02037F5C */
void func_arm9_02037F5C(u8 win, s32 sel, s32 *portrait)
{
    Win02037F5C *w;
    State0213AA20 *state;
    const ListEntry *def;
    u16 *str;

    sub_0204fe74(win, -1, -1, -1, -1, 0xffff);
    if (*portrait != -1) {
        sub_02061ca8(*portrait);
        *portrait = -1;
    }
    w = sub_0204fbdc(win);
    if (sel > -1) {
        sub_0204fbf8(win, 0, 0);
        state = &g_021357C8.unk5258[sel];
        def = func_arm9_02034760(sel);
        sub_0203dc1c(0, sel + 1, 2, 1);
        sub_02051724(win, 0, 1, 5, 2, sub_0203d714(g_arm9_02101110, 4), 0, 2, 0x88);
        sub_0203dbac(0, state->rank, 3);
        sub_02051724(win, 4, 0xf, 4, 2, sub_0203d714(g_arm9_02101110, 5), 0x1a, 2, 8);
        sub_0203dbac(0, state->time / 10, 3);
        sub_0203dbac(1, state->time % 10, 1);
        sub_02051724(win, 2, 0x13, 7, 2, sub_0203d714(g_arm9_02101110, 6), 0x22, 2, 8);
        if ((state->known & 1) && def->mons[0] != -1) {
            sub_02051724(win, 0x12, 0xf, 8, 2, sub_0203d720(def->mons[0]), 0xd0, 2, 0x80);
            sub_0207c37c(w->icons[0], 0x78, 0x88);
            sub_0207c034(w->icons[0], sub_02030850(def->mons[0]), -1);
        } else {
            sub_0207c37c(w->icons[0], 0x3e7, 0x3e7);
        }
        if ((state->known & 2) && def->mons[1] != -1) {
            sub_02051724(win, 0x12, 0x11, 8, 2, sub_0203d720(def->mons[1]), 0xe0, 2, 0x80);
            sub_0207c37c(w->icons[1], 0x78, 0x98);
            sub_0207c034(w->icons[1], sub_02030850(def->mons[1]), -1);
        } else {
            sub_0207c37c(w->icons[1], 0x3e7, 0x3e7);
        }
        if ((state->known & 4) && def->mons[2] != -1) {
            sub_02051724(win, 0x12, 0x13, 8, 2, sub_0203d720(def->mons[2]), 0xf0, 2, 0x80);
            sub_0207c37c(w->icons[2], 0x78, 0xa8);
            sub_0207c034(w->icons[2], sub_02030850(def->mons[2]), -1);
        } else {
            sub_0207c37c(w->icons[2], 0x3e7, 0x3e7);
        }
        if ((state->known & 8) && def->mons[3] != -1) {
            sub_02051724(win, 0x12, 0x15, 8, 2, sub_0203d720(def->mons[3]), 0x100, 2, 0x80);
            sub_0207c37c(w->icons[3], 0x78, 0xb8);
            sub_0207c034(w->icons[3], sub_02030850(def->mons[3]), -1);
        } else {
            sub_0207c37c(w->icons[3], 0x3e7, 0x3e7);
        }
        if (state->rank != 0) {
            Sprite02037F5C *spr;

            sub_02051724(win, 2, 3, 8, 2, sub_0203d720(sel), 0xa, 2, 0x80);
            *portrait = sub_02060560(sel + 0x256, 0x30, 0x58, 1);
            spr = sub_02062338(*portrait);
            spr->unk86 = 1;
            spr->unk84 = 0;
            sub_0203d354(0xf);
            str = sub_0203d40c(sel);
        } else {
            sub_0203d354(0xe);
            str = sub_0203d40c(sel);
        }
        sub_02051724(win, 0xd, 3, 0x10, 0xa, str, 0x30, 2, 0x84);
        sub_0203d3dc();
    } else {
        sub_0204fbf8(win, 0, 0x18);
    }
}

/* 0x02038444 */
void func_arm9_02038444(s8 x)
{
    u8 *q;
    if (sub_020537c8(0xc) == 0) {
        return;
    }
    q = sub_02082478(g_arm9_0213D900[1]);
    if (*(s8 *)(q + 0x22) != x) {
        *(s16 *)(q + 0x1c) = 0x258;
        *(u8 *)(q + 0x23) = x;
    }
}

/* 0x02038484 */
void func_arm9_02038484(void)
{
    u8 *p;
    if (sub_020537c8(0xc) == 0) {
        return;
    }
    p = sub_02082478(g_arm9_0213D900[1]);
    if (*(s32 *)(p + 0x28) != -1) {
        sub_02061ca8(*(s32 *)(p + 0x28));
    }
    sub_0204f99c(p[0x26]);
    sub_0204f384(*(s8 *)(p + 0x27));
    sub_020823d8(p);
    g_arm9_0213D900[1] = 0;
    sub_020537b4(0xc);
}

/* 0x020384F0 */
void func_arm9_020384F0(u8 a, u8 b, u8 c, u8 d, u16 e)
{
    u8 *p;
    if (sub_020537c8(0xe) != 0) {
        return;
    }
    p = sub_02082320(func_arm9_02038564, 0x114);
    *(u16 *)(p + 0x1c) = 0;
    *(u16 *)(p + 0x1e) = 0;
    p[0x20] = a;
    p[0x21] = b;
    p[0x22] = c;
    p[0x23] = d;
    *(u16 *)(p + 0x24) = e;
    g_arm9_0213D900[4] = sub_020824b8(p);
    sub_020537a0(0xe);
}

/* 0x02038564 */
void func_arm9_02038564(void)
{
    St02038564 *st;
    Ob02038564 *ob;
    Desc02038564 d;
    s32 i;
    u16 *src;

    st = sub_0208245c();
    if (st->timer != 0) {
        st->timer--;
        return;
    }

    switch (st->state) {
    case 0:
        st->a27 = 0;
        st->sub50 = 0;
        if (!(st->flags24 & 2)) {
            sub_0203e998();
            st->timer = 0x20;
        }
        st->state = 0xc8;
        break;
    case 0xc8:
        sub_0204e848(0, 1);
        st->a26 = sub_0204e95c(0xce, -1, st->a21);
        d.f0 = 1;
        d.f4 = 2;
        d.f8 = 4;
        d.fC = st->a26;
        d.f10 = 0;
        d.f14 = 0;
        d.f18 = 0x1c;
        d.f1C = 0x11;
        d.f20 = 0;
        d.f22 = 0;
        d.f24 = 0x20;
        d.f26 = 0xffff;
        d.f28 = 0xffff;
        d.f2C = 0;
        st->a28 = sub_0204f510(&d);
        ob = sub_0204fbdc(st->a28);
        ob->b2e = sub_0202e4f8(0x164, (s16)((ob->x << 3) - 4), (s16)((ob->y << 3) + 0x34), st->a23, 0, 0, 0, 0);
        ob->b2f = sub_0202e4f8(0x164, (s16)((ob->x << 3) + 0xd4), (s16)((ob->y << 3) + 0x34), st->a23, 0, 0, 0, 1);
        ob->b30 = sub_0202e4f8(0x1ea, 0, 0, st->a23 + 1, 0, 0x40, 1, 0);
        ob->b31 = sub_0202e4f8(0x254, 0xb8, 0x10, st->a23 + 2, 0, 0x40, 1, 0);
        ob->b32 = sub_0202e4f8(0x16e, 0, 0xc0, st->a23 + 2, 0, 0x40, 1, 0);
        ob->b33 = sub_0202e4f8(0xea, 0x3e7, 0x3e7, st->a23 + 3, 0, 0x40, 1, 0);
        st->state++;
        break;
    case 0xc9:
        func_arm9_02038DB4(st->a28, st->a27, st->a30);
        st->state++;
        break;
    case 0xca:
        if (st->flags24 & 1) {
            func_arm9_02037CB4(0, st->a20, st->a22, 0);
        }
        st->state++;
        break;
    case 0xcb:
        ob = sub_0204fbdc(st->a28);
        st->a2c = sub_0202a7c4(2, 0, func_arm9_02038F5C);
        for (i = 0; i < 16; i++) {
            sub_0202b93c(g_arm9_02101058[i].x + (ob->x << 3), g_arm9_02101058[i].y + (ob->y << 3), 0x20, 0x28, 0, st->a2c);
        }
        sub_0202ba14(ob->b2e, 8, st->a2c);
        sub_0202ba14(ob->b2f, 8, st->a2c);
        sub_0202ba14(ob->b31, 8, st->a2c);
        sub_0202ba14(ob->b32, 8, st->a2c);
        st->state = 0x1f4;
        break;
    case 0x1f4:
        switch (st->sub50) {
        case -1:
            sub_0204fc2c(st->a28, 0x20, 4, 3, 0);
            st->a27--;
            if (st->a27 < 0) {
                st->a27 = 3;
            }
            sub_0204bfa4(0xd);
            st->state = 0x258;
            break;
        case -2:
            sub_0204fc2c(st->a28, -0x20, 4, 3, 0);
            st->a27++;
            if (st->a27 > 3) {
                st->a27 = 0;
            }
            sub_0204bfa4(0xd);
            st->state = 0x2bc;
            break;
        case -3:
            sub_0204bfa4(0xe);
            st->state = 0x320;
            break;
        case -4:
            sub_0204bfa4(3);
            st->state = 0x2710;
            break;
        }
        break;
    case 0x258:
        if (sub_0204fc64(st->a28) != 0) {
            return;
        }
        func_arm9_020391C4(st->a28, st->a30);
        sub_0204fbf8(st->a28, -0x20, 0);
        st->state++;
        break;
    case 0x259:
        func_arm9_02038DB4(st->a28, st->a27, st->a30);
        src = sub_0204d82c(st->a21 << 4);
        sub_0201a0e8(src, sub_0204d86c((st->a21 + st->a27) << 4), 0x20);
        sub_0204c25c();
        sub_0204fc2c(st->a28, 2, 4, 3, 0);
        st->state++;
        break;
    case 0x25a:
        if (sub_0204fc64(st->a28) != 0) {
            return;
        }
        st->sub50 = 0;
        st->state = 0x1f4;
        break;
    case 0x2bc:
        if (sub_0204fc64(st->a28) != 0) {
            return;
        }
        func_arm9_020391C4(st->a28, st->a30);
        sub_0204fbf8(st->a28, 0x20, 0);
        st->state++;
        break;
    case 0x2bd:
        func_arm9_02038DB4(st->a28, st->a27, st->a30);
        src = sub_0204d82c(st->a21 << 4);
        sub_0201a0e8(src, sub_0204d86c((st->a21 + st->a27) << 4), 0x20);
        sub_0204c25c();
        sub_0204fc2c(st->a28, 2, 4, 3, 0);
        st->state++;
        break;
    case 0x2be:
        if (sub_0204fc64(st->a28) != 0) {
            return;
        }
        st->sub50 = 0;
        st->state = 0x1f4;
        break;
    case 0x320:
        func_arm9_020391C4(st->a28, st->a30);
        sub_0202b404(st->a2c);
        sub_0204f99c(st->a28);
        sub_0204f384(st->a26);
        func_arm9_02038484();
        st->state++;
        break;
    case 0x321:
        func_arm9_02036E40((s8)st->a21, (s8)st->a23, 0);
        st->state++;
        break;
    case 0x322:
        if (func_arm9_02037BCC() == 0) {
            st->state = 0x383;
        }
        break;
    case 0x383:
        st->sub50 = 0;
        st->state = 0xc8;
        break;
    case 0x2710:
        func_arm9_02038484();
        func_arm9_02039158();
        if (st->flags24 & 2) {
            return;
        }
        sub_0203eb5c();
        break;
    }
}

/* 0x02038DB4 */
/* idx = page of 16 slots */
void func_arm9_02038DB4(u8 a, s32 idx, s16 *out)
{
    s16 v1[2];
    s16 v2[2];
    s16 *q;
    s32 i;
    u8 *e;
    State0213AA20 *table = g_021357C8.unk5258; /* loaded before the first call, fn+0x14 */
    s32 no;    /* running slot number (r7) */
    s32 pos;   /* running tile position (r8) */
    s32 first; /* first slot number of the page (sp+0x18) */
    u16 buf[16];

    q = sub_0204fbdc(a);
    sub_0204fe74(a, -1, -1, -1, -1, 0xffff);
    sub_0207edac(v1, v2, 0, 0);
    no = idx * 0x10;
    for (i = 0, pos = 0, first = no; i < 16; i++) {
        if (table[first + i].rank == 0) {
            out[i] = -1;
        } else {
            out[i] = sub_02060a74(i + 0x256 + first,
                                  v1[1] + q[7] * 8 + g_arm9_02101058[i].x + 0x10,
                                  v2[1] + q[8] * 8 + g_arm9_02101058[i].y + 0x20,
                                  i + 0x10);
            e = sub_02062370(out[i]);
            *(u16 *)(e + 0x86) = 0x41;
            *(u16 *)(e + 0x84) = 1;
        }
        sub_0203d86c(no + 1, 2, buf, 1);
        sub_02051724(a, g_arm9_02101058[i].x / 8, g_arm9_02101058[i].y / 8 + 4, 2, 1, buf, pos, 5, 2);
        no++;
        pos += 2;
    }
}

/* 0x02038F5C */
void func_arm9_02038F5C(s32 unused, s32 idx)
{
    s16 v1[2];
    s16 v2[2];
    u32 keys;
    O02038F5C *o;
    s32 i;
    V02038F5C *v;
    u8 *e;
    s32 k;

    keys = sub_02080abc();
    o = sub_02082478(g_arm9_0213D900[4]);
    v = sub_0204fbdc(o->b28);
    sub_0207edac(v1, v2, 0, 0);
    if (o->h50 >= 0) {
        if (o->h50 != idx) {
            func_arm9_02038444(idx + o->b27 * 16);
            o->h50 = idx;
        } else if ((keys & 0x200) != 0 || sub_0202bf7c(v->b2e) != 0) {
            o->h50 = -1;
        } else if ((keys & 0x100) != 0 || sub_0202bf7c(v->b2f) != 0) {
            o->h50 = -2;
        } else if ((keys & 0x400) != 0 || sub_0202bf7c(v->b31) != 0) {
            o->h50 = -3;
        } else if ((keys & 2) != 0 || sub_0202bf7c(v->b32) != 0) {
            o->h50 = -4;
        }
        func_arm9_02038444(idx + o->b27 * 16);
        sub_0207c3c8(v->b33, v->he * 8 + g_arm9_02101058[idx].x + 0x10, v->h10 * 8 + g_arm9_02101058[idx].y + 0x10);
    } else {
        sub_0207c3c8(v->b33, 0x3e7, 0x3e7);
    }
    for (i = 0; i < 16; i++) {
        if (((s16 *)((u8 *)o + 0x30))[i] != -1) {
            e = sub_02062370(((s16 *)((u8 *)o + 0x30))[i]);
            *(s16 *)(e + 2) = v1[1] + v->he * 8 + g_arm9_02101058[i].x + 0x10;
            *(s16 *)(e + 6) = v2[1] + v->h10 * 8 + g_arm9_02101058[i].y + 0x20;
        }
    }
}

/* 0x0203913C */
s32 func_arm9_0203913C(void)
{
    s32 r = sub_020537c8(0xE);
    return r != 0;
}

/* 0x02039158 */
void func_arm9_02039158(void)
{
    St02038564 *p;
    if (sub_020537c8(0xe) == 0) {
        return;
    }
    p = sub_02082478(g_arm9_0213D900[4]);
    func_arm9_020391C4(p->a28, p->a30);
    sub_0202b404(p->a2c);
    sub_0204f99c(p->a28);
    sub_0204f384(p->a26);
    sub_020823d8(p);
    g_arm9_0213D900[4] = 0;
    sub_020537b4(0xe);
}

/* 0x020391C4 */
void func_arm9_020391C4(u8 a, s16 *arr)
{
    s32 i;
    sub_0204fbdc(a);
    for (i = 0; i < 0x10; i++) {
        if (arr[i] != -1) {
            sub_02061d5c(arr[i]);
            arr[i] = -1;
        }
    }
}

/* own data */
const Pt02038564 g_arm9_02101058[16] = {
    { 32, 8 }, { 64, 8 }, { 96, 8 }, { 128, 8 }, { 160, 8 }, { 16, 48 }, { 48, 48 }, { 80, 48 },
    { 112, 48 }, { 144, 48 }, { 176, 48 }, { 32, 88 }, { 64, 88 }, { 96, 88 }, { 128, 88 }, { 160, 88 },
};
const Tbl30 g_arm9_02101098 = { {
    169, 179, 218, 202, 227, 191, 201, 177, 314, 300,
    483, 420, 459, 192, 193, 486, 487, 317, 302, 327,
    414, 337, 249, 469, 453, 452, 320, 488, 490, 268,
} };
const u32 g_arm9_02101110[0x234 / 4] __attribute__((aligned(4))) = {
    96, 98, 100, 148, 190, 200, 204, 216,
    226, 270, 272, 274, 276, 278, 280, 282,
    312, 322, 324, 326, 328, 330, 332, 438,
    0xffffffff, 0x004d0028, 0x004c000e, 0x00470000, 0x004d0048, 0x004b0000, 0x003a003e, 0x0052003d,
    0x004d0000, 72, 0x003a0041, 0x003c004d, 0xfffe0041, 0x004d0028, 0x004c000e, 0x004b0000,
    0x003a003e, 0x0052003d, 0x004d0000, 72, 0x003a0041, 0x003c004d, 0x00130041, 65534,
    0, 0xfffffff0, 0xfffffff0, 0x0012fff0, 0x003cfff1, 0xffff0046, 0x00180018, 0x00180018,
    0x0034ffff, 0x00440047, 0x00480047, 0x00470050, 0x004a0000, 0x003e004e, 0x004d004c, 0x003d0000,
    0x004d003e, 0x0042003a, 0x004c0045, 0xffffffff, 0xffffffff, 0xffffffff, 0x0018ffff, 0x00180018,
    0x00180018, 0x00180018, 0x00180018, 0x00180018, 0x00180018, 0xffff0018, 0x00140014, 0x00140014,
    0xffffffff, 0xffffffff, 0xffffffff, 0x00410033, 0x004b003e, 62, 0x004c0042, 0x00470000,
    72, 0x003a004c, 0x003e004f, 0x003d0000, 0x004d003a, 0x0012003a, 0x002ffffd, 0x003e0045,
    0x004c003a, 62, 0x004d004c, 0x004b003a, 0xfffd004d, 58, 0x003e0047, 80,
    0x003d003a, 0x003e004f, 0x004d0047, 0x004b004e, 0x0012003e, 0x0018ffff, 0x00220019, 0x00340020,
    0x00280033, 0x002d002e, 0x00180019, 0x0022fffd, 0x003e004b, 0x004d003a, 0x00470042, 64,
    0x003e0047, 80, 0x003a004c, 0x003e004f, 0x003d0000, 0x004d003a, 58, 0x00420050,
    0x00450045, 0x003afffd, 0x004c0045, 72, 0x004b003e, 0x004c003a, 62, 0x00420036,
    0x00250018, 66, 0x003a003d, 0x003a004d, 0xffff0012,
};
const ListEntry g_arm9_02101344[64] = {
    { 9999, 0, 0, 0, 22, 0, { 0, 0 }, 0, { 66, 78, 75, 98 }, { 20, 60, 90, 100 }, { 2, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 23, 0, { 0, 0 }, 0, { 67, 76, 83, 143 }, { 30, 60, 90, 100 }, { 3, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 24, 0, { 0, 0 }, 0, { 68, 109, 131, 146 }, { 60, 75, 90, 100 }, { 4, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 25, 0, { 0, 0 }, 0, { 69, 105, 125, 124 }, { 60, 75, 90, 100 }, { 5, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 26, 0, { 0, 0 }, 0, { 70, 84, 82, 138 }, { 30, 60, 90, 100 }, { 6, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 27, 0, { 0, 0 }, 0, { 72, 142, 148, 108 }, { 60, 75, 90, 100 }, { 7, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 28, 0, { 0, 0 }, 0, { 71, 85, 80, 141 }, { 30, 70, 90, 100 }, { 8, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 29, 0, { 0, 0 }, 0, { 79, 74, 145, 115 }, { 30, 80, 90, 100 }, { 9, 0, 0, 0 }, { 100, 0, 0 } },
    { 8888, 0, 1, 15, 22, 1, { 0, 0 }, 15, { 98, 100, 99, 101 }, { 20, 70, 90, 100 }, { 2, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 23, 1, { 0, 0 }, 15, { 103, 143, 119, 97 }, { 30, 60, 90, 100 }, { 3, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 24, 1, { 0, 0 }, 15, { 132, 102, 130, 128 }, { 30, 60, 90, 100 }, { 4, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 25, 1, { 0, 0 }, 15, { 117, 105, 134, 107 }, { 30, 60, 90, 100 }, { 5, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 26, 1, { 0, 0 }, 15, { 116, 151, 139, 125 }, { 30, 60, 90, 100 }, { 6, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 27, 1, { 0, 0 }, 15, { 108, 113, 140, 146 }, { 30, 60, 90, 100 }, { 7, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 28, 1, { 0, 0 }, 15, { 122, 112, 123, 121 }, { 20, 40, 90, 100 }, { 8, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 29, 1, { 0, 0 }, 15, { 145, 115, 111, 120 }, { 30, 60, 90, 100 }, { 9, 0, 0, 0 }, { 200, 0, 0 } },
    { 7777, 22, 1, 25, 22, 1, { 0, 0 }, 25, { 265, 197, 172, 207 }, { 20, 50, 90, 100 }, { 2, 13, 0, 0 }, { 400, 145, 0 } },
    { 7777, 23, 1, 25, 23, 1, { 0, 0 }, 25, { 209, 234, 236, 204 }, { 30, 50, 90, 100 }, { 3, 16, 0, 0 }, { 400, 115, 0 } },
    { 7777, 24, 1, 25, 24, 1, { 0, 0 }, 25, { 248, 247, 241, 205 }, { 30, 60, 90, 100 }, { 4, 15, 0, 0 }, { 400, 120, 0 } },
    { 7777, 25, 1, 25, 25, 1, { 0, 0 }, 25, { 212, 230, 249, 227 }, { 30, 60, 90, 100 }, { 5, 16, 0, 0 }, { 400, 120, 0 } },
    { 7777, 26, 1, 25, 26, 1, { 0, 0 }, 25, { 190, 184, 175, 212 }, { 30, 60, 90, 100 }, { 6, 14, 0, 0 }, { 400, 125, 0 } },
    { 7777, 27, 1, 25, 27, 1, { 0, 0 }, 25, { 260, 261, 268, 228 }, { 40, 60, 90, 100 }, { 7, 14, 0, 0 }, { 400, 145, 0 } },
    { 7777, 28, 1, 25, 28, 1, { 0, 0 }, 25, { 171, 199, 221, 214 }, { 20, 60, 90, 100 }, { 8, 13, 0, 0 }, { 400, 145, 0 } },
    { 7777, 29, 1, 25, 29, 1, { 0, 0 }, 25, { 177, 188, 210, 189 }, { 20, 60, 90, 100 }, { 9, 15, 0, 0 }, { 400, 125, 0 } },
    { 6666, 42, 0, 0, 22, 1, { 0, 0 }, 25, { 335, 338, 368, -1 }, { 40, 70, 100, 100 }, { 2, 1, 0, 0 }, { 500, 15, 0 } },
    { 6666, 43, 0, 0, 23, 17, { 0, 0 }, 30, { 307, 332, 329, -1 }, { 20, 50, 100, 100 }, { 3, 1, 0, 0 }, { 800, 12, 0 } },
    { 6666, 44, 0, 0, 24, 11, { 0, 0 }, 450, { 377, 336, 374, -1 }, { 30, 60, 100, 100 }, { 4, 11, 0, 0 }, { 800, 300, 0 } },
    { 6666, 45, 0, 0, 25, 16, { 0, 0 }, 140, { 311, 333, 340, -1 }, { 40, 70, 100, 100 }, { 5, 16, 0, 0 }, { 800, 170, 0 } },
    { 6666, 46, 0, 0, 26, 12, { 0, 0 }, 400, { 314, 321, 358, -1 }, { 40, 70, 100, 100 }, { 6, 12, 0, 0 }, { 800, 300, 0 } },
    { 6666, 47, 0, 0, 27, 14, { 0, 0 }, 130, { 379, 380, 348, -1 }, { 30, 60, 100, 100 }, { 7, 14, 0, 0 }, { 800, 180, 0 } },
    { 6666, 48, 0, 0, 28, 15, { 0, 0 }, 150, { 309, 310, 291, -1 }, { 30, 60, 100, 100 }, { 8, 15, 0, 0 }, { 800, 160, 0 } },
    { 6666, 49, 0, 0, 29, 13, { 0, 0 }, 150, { 325, 353, 317, -1 }, { 40, 80, 100, 100 }, { 9, 13, 0, 0 }, { 800, 190, 0 } },
    { 5555, 22, 1, 45, 25, 1, { 0, 0 }, 45, { 437, 463, 417, -1 }, { 30, 70, 100, 100 }, { 2, 5, 0, 0 }, { 1500, 1500, 0 } },
    { 5555, 23, 1, 45, 26, 1, { 0, 0 }, 45, { 413, 468, 404, -1 }, { 30, 70, 100, 100 }, { 3, 6, 0, 0 }, { 1500, 1500, 0 } },
    { 5555, 29, 1, 45, 24, 1, { 0, 0 }, 45, { 434, 445, 465, -1 }, { 40, 70, 100, 100 }, { 4, 9, 0, 0 }, { 1500, 1500, 0 } },
    { 5555, 28, 1, 45, 27, 1, { 0, 0 }, 45, { 420, 422, 436, -1 }, { 30, 70, 100, 100 }, { 8, 7, 0, 0 }, { 1500, 1500, 0 } },
    { 1000, 22, 1, 60, 22, 1, { 0, 0 }, 60, { 412, 418, 419, 466 }, { 20, 60, 80, 100 }, { 11, 2, 0, 0 }, { 600, 5000, 0 } },
    { 1500, 29, 1, 60, 29, 1, { 0, 0 }, 60, { 426, 427, 448, 373 }, { 40, 60, 80, 100 }, { 16, 9, 0, 0 }, { 220, 5000, 0 } },
    { 100, 50, 0, 0, 51, 0, { 0, 0 }, 0, { 402, 468, 386, 107 }, { 60, 75, 90, 100 }, { 14, 6, 0, 0 }, { 230, 3000, 0 } },
    { 1000, 25, 1, 50, 25, 1, { 0, 0 }, 50, { 409, 449, 485, 433 }, { 30, 50, 90, 100 }, { 5, 0, 0, 0 }, { 6000, 0, 0 } },
    { 500, 25, 1, 50, 52, 0, { 0, 0 }, 0, { 483, 65, 297, -1 }, { 50, 70, 100, 100 }, { 9, 5, 0, 0 }, { 2500, 2500, 0 } },
    { 100, 53, 0, 0, 54, 0, { 0, 0 }, 0, { 461, 423, 407, 500 }, { 30, 60, 90, 100 }, { 14, 8, 0, 0 }, { 230, 5000, 0 } },
    { 100, 55, 0, 0, 56, 0, { 0, 0 }, 0, { 318, 319, 192, 193 }, { 50, 80, 90, 100 }, { 2, 6, 0, 0 }, { 300, 300, 0 } },
    { 1000, 29, 1, 90, 29, 1, { 0, 0 }, 90, { 416, 471, 476, 499 }, { 30, 60, 90, 100 }, { 13, 9, 0, 0 }, { 300, 10000, 0 } },
    { 100, 57, 0, 0, 58, 0, { 0, 0 }, 0, { 86, 87, -1, -1 }, { 50, 100, 100, 100 }, { 9, 8, 0, 0 }, { 100, 100, 0 } },
    { 2000, 34, 11, 1200, 27, 1, { 0, 0 }, 40, { 464, 341, 372, -1 }, { 35, 70, 100, 100 }, { 11, 0, 0, 0 }, { 450, 0, 0 } },
    { 100, 59, 1, 50, 60, 1, { 0, 0 }, 50, { 421, 440, 424, -1 }, { 30, 70, 100, 100 }, { 15, 9, 0, 0 }, { 220, 8000, 0 } },
    { 2000, 0, 1, 60, 0, 1, { 0, 0 }, 60, { 477, 478, 411, 480 }, { 25, 50, 75, 100 }, { 1, 0, 0, 0 }, { 30, 0, 0 } },
    { 1000, 24, 1, 50, 24, 1, { 0, 0 }, 50, { 431, 462, 405, 479 }, { 30, 50, 80, 100 }, { 4, 0, 0, 0 }, { 6000, 0, 0 } },
    { 1000, 23, 1, 60, 23, 1, { 0, 0 }, 60, { 452, 403, 467, 413 }, { 30, 60, 80, 100 }, { 3, 0, 0, 0 }, { 6000, 0, 0 } },
    { 1000, 27, 1, 60, 27, 1, { 0, 0 }, 60, { 410, 414, 455, 438 }, { 25, 50, 80, 100 }, { 7, 0, 0, 0 }, { 6000, 0, 0 } },
    { 1000, 28, 1, 75, 28, 1, { 0, 0 }, 75, { 408, 451, 484, 360 }, { 20, 50, 80, 100 }, { 13, 8, 0, 0 }, { 290, 10000, 0 } },
    { 500, 28, 17, 40, 61, 0, { 0, 0 }, 0, { 73, 81, 435, -1 }, { 55, 95, 100, 100 }, { 8, 0, 0, 0 }, { 300, 0, 0 } },
    { 1500, 25, 15, 300, 29, 1, { 0, 0 }, 50, { 470, 392, 331, 357 }, { 25, 50, 75, 100 }, { 15, 10, 0, 0 }, { 270, 8000, 0 } },
    { 1500, 22, 1, 40, 28, 1, { 0, 0 }, 40, { 337, 291, 172, -1 }, { 35, 70, 100, 100 }, { 1, 8, 0, 0 }, { 15, 1200, 0 } },
    { 100, 62, 1, 60, 63, 1, { 0, 0 }, 60, { 473, 474, 458, -1 }, { 60, 85, 100, 100 }, { 15, 8, 0, 0 }, { 250, 8000, 0 } },
    { 2000, 37, 12, 1200, 26, 1, { 0, 0 }, 40, { 492, 429, 498, 313 }, { 30, 50, 70, 100 }, { 12, 0, 0, 0 }, { 500, 0, 0 } },
    { 500, 64, 0, 0, 28, 1, { 0, 0 }, 30, { 460, 249, 258, 211 }, { 10, 40, 70, 100 }, { 1, 0, 0, 0 }, { 15, 0, 0 } },
    { 500, 65, 0, 0, 27, 1, { 0, 0 }, 40, { 384, 439, 469, -1 }, { 40, 70, 100, 100 }, { 1, 9, 0, 0 }, { 25, 7000, 0 } },
    { 100, 66, 0, 0, 67, 0, { 0, 0 }, 0, { 500, 452, 453, 485 }, { 70, 80, 90, 100 }, { 10, 0, 0, 0 }, { 9000, 0, 0 } },
    { 500, 71, 1, 40, 28, 1, { 0, 0 }, 50, { 447, 495, 322, 268 }, { 40, 60, 80, 100 }, { 13, 0, 0, 0 }, { 200, 0, 0 } },
    { 500, 68, 1, 45, 23, 1, { 0, 0 }, 45, { 320, 370, 333, -1 }, { 40, 70, 100, 100 }, { 3, 8, 0, 0 }, { 1500, 1500, 0 } },
    { 1500, 22, 1, 65, 29, 1, { 0, 0 }, 65, { 457, 472, 475, 453 }, { 30, 60, 80, 100 }, { 2, 0, 0, 0 }, { 8000, 0, 0 } },
    { 100, 69, 1, 70, 70, 1, { 0, 0 }, 70, { 488, 490, 496, 491 }, { 25, 50, 75, 100 }, { 1, 0, 0, 0 }, { 40, 0, 0 } },
};
s16 g_arm9_0211DA50[6] = { 144, 128, 120, 104, 88, 72 };
/* .bss, from the highest address down. The two file buffers are used by other files only (020CE81C, 020CE888, 02054304), but they
 * stand between two variables of this file. */
s32 g_arm9_0213D900[5];
Table0213D5AC D_0213D5AC;           /* /dat/ec/e*.bin */
u8 D_0213D328[0x284];               /* /dat/ec/i*.bin: 20 records of 32 bytes, then 4 bytes up to the next variable */
/* aligned(32) allowed, only for this object (before: aligned(4)); UNDECIDABLE: the 32. That it is aligned is shown by the loops of
 * 0x020344E4 and 0x02034604 (entered at the test); 32 explains the 12 unused bytes 0213D2F4-0213D2FF in front of it, which are
 * then filler (the save data of arm9_0202e748 ends at 0213D2F4). 16 to 256 would do the same (lo). */
u8 g_arm9_0213D300[0x28] __attribute__((aligned(32)));
