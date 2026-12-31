/* ov07_02283de0, 49 functions 0x02283DE0-0x02288AF4. No extra compiler flag. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/arm9_args.h"
/* shared/ov07.h is not included: its line "void func_ov07_02283DE0(void *o)" contradicts the typed definition here. */

/* ---- types ---- */
typedef struct {                /* list state, 14 bytes; four blocks of Work (+0x2C .. +0x38) */
    s16 h0, h2, h4, h6, h8, ha, hc;
} Menu;
typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
    u8 pad16[0x12];
} Win;
typedef struct {                /* DWDS struct BgGraphics */
    void *paletteFile;
    void *charFile;
    void *screenFile;
    void *palette;
    void *chars;
    void *screen;
} BgGfx;
typedef struct {                /* 0xA4 bytes */
    BgGfx gfx[4];
    u8 pad60[4];
    Win win;                    /* 0x64 */
    s16 h8c[3];
    s16 h92[3];
    s32 w98[3];
} Res;
typedef struct {                /* work of the screen's task */
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad14[8];
    u16 st;                     /* 0x1c */
    s16 h1e;
    s32 w20;
    SaveData *w24;
    s16 h28;
    s16 h2a;
    Menu *m2c;
    Menu *m30;
    Menu *m34;
    Menu *m38;
    s32 w3c;
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4c;
    s32 w50;
    s32 w54;
    s32 w58;
    s32 w5c;
    s32 w60;
    s32 w64;
    s32 w68;
    s32 w6c;
    s32 w70;
    s32 w74;
    s32 w78;
    s16 *tbl7c;
    s16 *tbl80;
    u8 b84;
    u8 b85;
    u8 b86;
    u8 b87;
    u8 b88;
    s32 w8c;
    s32 w90;
    Res *res;                   /* 0x94 */
    u16 h98;
    s16 h9a;
} Work;
typedef struct {
    u32 pad : 24;
    u32 a : 1;
    u32 b : 1;
    u32 c : 1;
    u32 d : 1;
    u32 e : 1;
} Bits;
typedef struct {                /* record of sub_02032d88 */
    u8 pad0[6];
    s16 h6;
    u16 h8;
    u8 b0a;
    u8 pad0b[5];
    Bits w10;
} Mon;
typedef struct {                /* entry of sub_0205f498 */
    u8 pad0[6];
    s16 h6;
} Rec;
typedef struct {                /* task data with a repeat timer */
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
} TaskRep;
typedef struct {                /* task data with a step byte */
    u8 pad0[0x50];
    u8 b50;
} TaskWait;
typedef struct {                /* task data of the trait list */
    u8 pad0[0x22];
    u16 h22;
    u8 pad24[0x50 - 0x24];
    Mon *p50;
    Rec *p54;
    u8 b58;
    u8 b59;
    s16 h5a;
    u8 b5c;
} TaskTrait;
typedef struct {
    u8 id;
    u8 pad;
    s16 b2;
    s16 b4;
    s16 b6;
} ReqA;
typedef struct {
    u8 id;
    u8 v;
} ReqB;
/* DWDS struct VramCopy */
typedef struct {
    u16 flags;
    void *src;
    void *dest;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 size;
} VCopy;
/* DWDS struct ScreenCopy */
typedef struct {
    u8 bg;
    s16 unk2;
    s16 unk4;
    s16 x;
    s16 y;
    s16 srcX;
    s16 srcY;
    s16 width;
    s16 height;
    u16 *src;
    s16 srcWidth;
    s16 srcHeight;
} SCopy;
typedef struct {
    u8 pad0[0xc];
    void *raw;
} PalData;
typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} CharData;
typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} ScreenData;
typedef struct {                /* 02287F24 reads the character data and then the palette data through one variable */
    u8 pad0[0xc];
    void *raw;                  /* palette: raw data */
    u32 size;                   /* characters: size */
    void *data;                 /* characters: data */
} GfxData;
typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    s16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
} Desc02285C54;
typedef struct {
    u8 f00;
    u8 pad01;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0a;
    s16 f0c;
    s16 f0e;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1a;
    s16 f1c;
    s16 f1e;
} Desc02285CF4;
typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    s16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
} Desc02285DC8;
typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
} Desc02285E6C;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u8 pad0e[2];
    s32 f10;
    s16 f14;
    s16 f16;
} DescList;
typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
} Pos;
typedef struct {
    u8 b14;
    u8 pad15;
    u16 h16;
    u16 h18;
    u16 pad1a;
    void *w1c;
    u16 h20;
    u16 h22;
    u16 h24;
    u16 h26;
    u16 h28;
    u16 h2a;
} Desc02286FF4;
typedef struct {
    u8 pad0[0x3c];
    s32 w3c;
    u8 pad40[4];
    s16 h44;
} Pd022872A0;
typedef struct {
    s32 f00;
    void *f04;
    void *f08;
    s32 f0c;
    s32 f10;
    u16 f14;
    u16 f16;
} Desc02287F24;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    void *w14;
    u16 h18;
    u16 h1a;
} Desc02287FC4;

/* ---- functions of this file ---- */
void func_ov07_02283DE0(Work *o);
u8 func_ov07_02283EBC(void);
void func_ov07_02283EDC(void);
void func_ov07_02284308(void);
void func_ov07_022843D0(void);
void func_ov07_022853F0(Work *o);
void func_ov07_0228554C(Work *o);
void func_ov07_022857DC(Work *o);
void func_ov07_02285ADC(void);
void func_ov07_02285B84(void);
void func_ov07_02285C0C(void);
void func_ov07_02285C54(Work *o);
void func_ov07_02285CDC(void);
void func_ov07_02285CF4(Work *o);
void func_ov07_02285DB0(void);
void func_ov07_02285DC8(Work *o);
void func_ov07_02285E54(void);
void func_ov07_02285E6C(Work *o);
void func_ov07_02285EFC(void);
void func_ov07_02285F14(Work *o);
void func_ov07_02285FA0(Work *o);
void func_ov07_02285FC8(s32 a, s32 b, void *c);
void func_ov07_022860CC(Work *o);
void func_ov07_02286280(Work *o);
void func_ov07_02286378(Work *o);
void func_ov07_022863A8(Work *o);
void func_ov07_022863D8(s32 a0, s32 a1, void *a2);
void func_ov07_022867E8(Work *o);
void func_ov07_022868E4(Work *o);
void func_ov07_02286928(s32 p, s32 unused, TaskRep *o);
void func_ov07_02286AC8(Work *o);
void func_ov07_02286BA8(Work *o);
void func_ov07_02286BDC(s32 p, s32 unused, void *q);
void func_ov07_02286D78(Work *o);
void func_ov07_02286E3C(Work *o);
void func_ov07_02286E70(s32 p, s32 unused, TaskWait *o);
void func_ov07_02286FF4(Work *o);
void func_ov07_022871FC(Work *o);
void func_ov07_022872A0(s32 p, s32 unused, TaskTrait *o);
void func_ov07_02287F24(void);
void func_ov07_02287FC4(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f);
void func_ov07_02288138(Work *o);
void func_ov07_022882EC(Work *o);
void func_ov07_022883C4(Work *o);
void func_ov07_022883F4(Work *o);
void func_ov07_02288424(s32 a, s32 b, void *c);
void func_ov07_02288814(Work *o);
void func_ov07_02288910(Work *o);
void func_ov07_02288954(s32 p, s32 unused, TaskRep *o);

/* ---- functions of other overlays ---- */
void func_021FAC14(void);
void sub_021FABA0(void);
void sub_021fc26c(s16, s32);
void sub_021ff07c(u16);
s32 sub_021ffa6c(void);
void sub_0222928c(void);
void sub_02229298(void);
void sub_022292a4(void);
void sub_022292B0(void);
void func_022292BC(void);

/* ---- data of this file (rectangles x, y, w, h; 022A431C: x, y pairs) ---- */
const s16 g_022A42E4[8] = { 120, 32, 16, 16, 120, 136, 16, 16 };
const s16 g_022A42D4[8] = { 8, 8, 80, 16, 112, 8, 80, 16 };
const s16 g_022A42F4[8] = { 120, 32, 16, 16, 120, 136, 16, 16 };
const s16 g_022A42C4[8] = { 128, 80, 64, 32, 64, 80, 64, 32 };
const s16 g_022A4304[12] = { 8, 8, 64, 16, 8, 24, 64, 16, 8, 40, 64, 16 };
const s16 g_022A431C[16] = { 1, 6, 7, 6, 13, 6, 19, 6, 25, 6, 13, 12, 19, 12, 25, 12 };
const s16 g_022A433C[24] = { 16, 48, 208, 16, 16, 64, 208, 16, 16, 80, 208, 16, 16, 96, 208, 16,
                             16, 112, 208, 16, 16, 128, 208, 16 };
const s16 g_022A436C[24] = { 16, 48, 208, 16, 16, 64, 208, 16, 16, 80, 208, 16, 16, 96, 208, 16,
                             16, 112, 208, 16, 16, 128, 208, 16 };
const s16 g_022A439C[32] = { 8, 64, 48, 48, 56, 64, 48, 48, 104, 64, 48, 48, 152, 64, 48, 48,
                             200, 64, 48, 48, 104, 112, 48, 48, 152, 112, 48, 48, 200, 112, 48, 48 };
Work *g_022A4780;

/* 0x02283DE0 */
void func_ov07_02283DE0(Work *o) {
    Res *q = o->res;
    if (q->win.h12 != 0 && q->win.h14 != 0) {
        sub_02051bc4(&q->win);
        sub_0201a154(&o->res->win, 0, 0x28);
    }
    func_ov07_02285C0C();
    sub_0207ac0c();
    sub_0207ac30();
    func_ov07_0228554C(o);
    func_ov07_02285ADC();
    if (o->b84 != 0xff) {
        sub_0204f99c(o->b84);
        o->b84 = 0xff;
    }
    if (o->b85 != 0xff) {
        sub_0204f99c(o->b85);
        o->b85 = 0xff;
    }
    if (o->b86 != 0xff) {
        sub_0204f99c(o->b86);
        o->b86 = 0xff;
    }
    if (o->b87 != 0xff) {
        sub_0204f99c(o->b87);
        o->b87 = 0xff;
    }
    if (o->b88 != 0xff) {
        sub_0204f99c(o->b88);
        o->b88 = 0xff;
    }
    sub_02068770();
    sub_020687a0();
    func_021FAC14();
}

/* 0x02283EBC */
u8 func_ov07_02283EBC(void)
{
    return g_022A4780 == 0;
}

/* 0x02283EDC */
void func_ov07_02283EDC(void) {
    Work *o;
    u8 *p;
    u32 v;

    sub_0202a610(0);
    sub_0202a610(2);
    sub_0202eb88(10);
    o = sub_02082320(func_ov07_022843D0, 0x11d);
    g_022A4780 = o;
    o->f10 = func_ov07_02284308;
    o->w24 = &g_021357C8;

    /* block A: 0x2C, size 0x0E */
    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    o->m2c = (Menu *)p;
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0;
    p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0;

    /* block B: 0x30, size 0x0E */
    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    o->m30 = (Menu *)p;
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0;
    p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0;

    /* block C: 0x34, size 0x0E */
    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    o->m34 = (Menu *)p;
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0;
    p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0;

    /* block D: 0x38, size 0x0E */
    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    o->m38 = (Menu *)p;
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0;
    p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0;

    /* block E: 0x94, size 0xA4, cleared by call */
    p = sub_020c6d68(g_0218EA0C, 0xa4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    o->res = (Res *)p;
    sub_0201a154(p, 0, 0xa4);

    o->st = 0;
    o->w20 = 0;
    o->h28 = 0;
    o->h2a = 0;
    o->w3c = 0xffffffff;
    o->w40 = 0xffffffff;
    o->w44 = 0xffffffff;
    o->w48 = 0xffffffff;
    o->w4c = 0xffffffff;
    o->w50 = 0xffffffff;
    o->w54 = 0xffffffff;
    o->b84 = 0xff;
    o->b85 = 0xff;
    o->b86 = 0xff;
    o->b87 = 0xff;
    o->b88 = 0xff;
    o->h98 = 0xffff;

    func_ov07_022853F0(o);
    func_ov07_022857DC(o);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    func_ov07_02285B84();
    sub_020686c8(1, 2);
    sub_0206871c(0, 2);
    o->b84 = sub_020687d0(0xa, 1, 0, 0);

    o->w5c = sub_0207aaa8(0x1e6, 0, 0, 0xf, 0);
    v = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
    o->w58 = v;
    sub_0207c034(v, 1, -1);
    o->w60 = sub_0207a944(0x184, 0xa4, 0xb0, 0xe, 0);

    sub_022292B0();
    sub_02229298();
    sub_021FABA0();
    sub_0202e000(0, 0, 4);
    sub_0202e088(0, 0, 4);
}

/* 0x02284308 */
void func_ov07_02284308(void)
{
    Work *p = sub_0208245c();
    void *v;

    func_022292BC();
    v = p->res;
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, v);
    v = p->m2c;
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, v);
    v = p->m30;
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, v);
    v = p->m34;
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, v);
    v = p->m38;
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, v);
    g_022A4780 = 0;
}

/* 0x022843D0 */
void func_ov07_022843D0(void)
{
    Work *o;
    s32 a;
    s32 b;
    u16 *name;

    o = sub_0208245c();
    switch (o->st) {
    case 0:
        o->b85 = sub_020687d0(1, 1, 0x20, 8);
        o->b86 = sub_020687d0(5, 0, -0x1f, 4);
        sub_0207a6a4(0x184, 0xa4, 0xb0, 0xe, 0, o->w60);
        o->st++;
        break;
    case 1: {
        ReqA s;
        s.id = o->b85; s.b2 = 0x10; s.b4 = 8; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b86; s.b2 = 1; s.b4 = 4; s.b6 = 2;
        sub_02067cc0(&s);
        o->st++;
        break;
    }
    case 2:
        a = sub_02067db4(o->b85);
        b = sub_02067db4(o->b86);
        if (a == 0 || b == 0) {
            break;
        }
        o->st++;
        o->w68 = sub_0207a944(0x1fd, -0x18, 0, 0xb, 0);
        break;
    case 3:
        sub_020672a4(0x11, &o->res->win, 2, 0, 2, 1);
        sub_02067588(&o->st, 0x2332, 2, 0, 0);
        sub_0207c034(o->w58, 1, -1);
        func_ov07_02285F14(o);
        o->st = 0xa;
        break;
    case 0x3f2:
        func_ov07_02285FA0(o);
        sub_020677e0();
        o->st++;
        break;
    case 0x3f3:
        func_ov07_022860CC(o);
        func_ov07_02286378(o);
        o->st++;
        break;
    case 0x3f4:
        func_ov07_02285CF4(o);
        func_ov07_02285C54(o);
        o->st++;
        break;
    case 0x3f5:
        sub_020672a4(0x12, &o->res->win, 2, 0, 2, 1);
        sub_02067588(&o->st, 0x233c, 2, 0, 0);
        func_ov07_022863A8(o);
        o->st = 0x14;
        break;
    case 0x7da:
        func_ov07_02285FA0(o);
        sub_020677e0();
        sub_0207c034(o->w58, 2, -1);
        o->st++;
        break;
    case 0x7db:
        func_ov07_02288138(o);
        func_ov07_022883C4(o);
        o->st++;
        break;
    case 0x7dc:
        func_ov07_02285E6C(o);
        func_ov07_02285DC8(o);
        o->st++;
        break;
    case 0x7dd:
        sub_020672a4(0x12, &o->res->win, 2, 0, 2, 1);
        sub_02067588(&o->st, 0x2346, 2, 0, 0);
        func_ov07_022883F4(o);
        o->st = 0x1e;
        break;
    case 0x3fc:
        func_ov07_02286378(o);
        sub_020677e0();
        o->st++;
        break;
    case 0x3fd:
        sub_02067588(&o->st, 0x235a, 2, 0, 0);
        func_ov07_02286AC8(o);
        sub_020672a4(0x13, &o->res->win, 2, 0, 2, 1);
        o->st = 0x32;
        break;
    case 0x233c:
        sub_0204bfa4(3);
        func_ov07_02285CDC();
        func_ov07_02285DB0();
        func_ov07_02286280(o);
        o->st++;
        break;
    case 0x2346:
        sub_0204bfa4(3);
        func_ov07_02285E54();
        func_ov07_02285EFC();
        func_ov07_022882EC(o);
        o->st++;
        break;
    case 0x2347:
        o->st = 3;
        break;
    case 0x41a: {
        ReqB t;
        func_ov07_02286BA8(o);
        func_ov07_02286280(o);
        sub_020677e0();
        func_ov07_02285DB0();
        func_ov07_02285CDC();
        sub_0207ac54(o->w68);
        t.id = o->b86; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->b85; t.v = 2;
        sub_02067fa8(&t);
        o->st++;
        break;
    }
    case 0x41b:
        a = sub_02068024(o->b86);
        b = sub_02068024(o->b85);
        if (a == 0 || b == 0) {
            break;
        }
        o->st++;
        break;
    case 0x41c:
        if (o->b86 != 0xff) {
            sub_0204f99c(o->b86);
            o->b86 = 0xff;
        }
        if (o->b85 != 0xff) {
            sub_0204f99c(o->b85);
            o->b85 = 0xff;
        }
        o->st++;
        break;
    case 0x41d:
        o->st = 0x64;
        break;
    case 0x802:
        func_ov07_02286BA8(o);
        o->st++;
        break;
    case 0x803:
        func_ov07_02286D78(o);
        sub_02067588(&o->st, 0xfd2, 2, 0, 0);
        o->st = 0xbea;
        break;
    case 0xfd2:
        sub_020677e0();
        func_ov07_02286E3C(o);
        o->st++;
        break;
    case 0xfd3:
        sub_02067588(&o->st, 0x233c, 2, 0, 0);
        func_ov07_022863A8(o);
        o->st = 0x14;
        break;
    case 0x13ba:
        func_ov07_02285CDC();
        func_ov07_02285DB0();
        func_ov07_02286280(o);
        sub_020677e0();
        func_ov07_02286E3C(o);
        o->st++;
        break;
    case 0x13bb:
        func_ov07_022860CC(o);
        func_ov07_02286378(o);
        o->st++;
        break;
    case 0x13bc:
        func_ov07_02285CF4(o);
        func_ov07_02285C54(o);
        o->st++;
        break;
    case 0x13bd:
        o->st++;
        break;
    case 0x13be:
        sub_020672a4(0x12, &o->res->win, 2, 0, 2, 1);
        sub_02067588(&o->st, 0x233c, 2, 0, 0);
        func_ov07_022863A8(o);
        o->st = 0x14;
        break;
    case 0x235a:
        sub_0204bfa4(3);
        func_ov07_02286BA8(o);
        sub_020677e0();
        o->st++;
        break;
    case 0x235b:
        sub_020672a4(0x12, &o->res->win, 2, 0, 2, 1);
        sub_02067588(&o->st, 0x233c, 2, 0, 0);
        func_ov07_022863A8(o);
        o->st = 0x14;
        break;
    case 0x64:
        if (((Mon *)sub_02032d88(o->h98))->b0a == 0xc) {
            sub_0205f300(o->h98, -1);
            sub_0202ea00(0xbc1);
            o->st = 0x384;
            break;
        }
        o->b87 = sub_020687d0(0xd, 1, -0x1f, 0xa);
        o->b88 = sub_020687d0(0xc, 0, 2, -5);
        name = sub_0203d528(o->h98);
        sub_02072f30(o->b88, 2, 1, 0, 0, 0x201, 0xc, name, ((Rec *)sub_0205f498(o->h98))->h6);
        o->st++;
        break;
    case 0x65: {
        ReqA s;
        s.id = o->b87; s.b2 = 1; s.b4 = 0xa; s.b6 = 2;
        sub_02067cc0(&s);
        s.id = o->b88; s.b2 = 2; s.b4 = 1; s.b6 = 1;
        sub_02067cc0(&s);
        o->st++;
        break;
    }
    case 0x66:
        a = sub_02067db4(o->b87);
        b = sub_02067db4(o->b88);
        if (a == 0 || b == 0) {
            break;
        }
        sub_02073c64(0x100, 0, 0xb);
        o->st++;
        o->h1e = 0;
        break;
    case 0x67:
        sub_022292a4();
        sub_0222928c();
        if (o->h1e++ < 8) {
            break;
        }
        sub_020741e0(0, 0);
        sub_02067588(&o->st, 0x2396, 2, 0, 0);
        func_ov07_02286FF4(o);
        sub_020672a4(0x14, &o->res->win, 2, 0, 2, 1);
        o->st = 0x6e;
        o->h1e = 0;
        break;
    case 0x6e:
        sub_022292a4();
        sub_0222928c();
        break;
    case 0x2396: {
        ReqB t;
        sub_0204bfa4(3);
        t.id = o->b87; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->b88; t.v = 2;
        sub_02067fa8(&t);
        sub_02074040();
        func_ov07_022871FC(o);
        o->st++;
        break;
    }
    case 0x2397:
        a = sub_02068024(o->b87);
        b = sub_02068024(o->b88);
        if (a == 0 || b == 0) {
            break;
        }
        o->st++;
        break;
    case 0x2398:
        if (o->b87 != 0xff) {
            sub_0204f99c(o->b87);
            o->b87 = 0xff;
        }
        if (o->b88 != 0xff) {
            sub_0204f99c(o->b88);
            o->b88 = 0xff;
        }
        o->st++;
        break;
    case 0x78:
        o->b85 = sub_020687d0(1, 1, 0x20, 8);
        o->b86 = sub_020687d0(5, 0, -0x1f, 4);
        func_ov07_022860CC(o);
        func_ov07_02286378(o);
        o->st++;
        break;
    case 0x79:
        func_ov07_02285CF4(o);
        func_ov07_02285C54(o);
        o->st++;
        break;
    case 0x7a: {
        ReqA s;
        s.id = o->b85; s.b2 = 0x10; s.b4 = 8; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b86; s.b2 = 1; s.b4 = 4; s.b6 = 2;
        sub_02067cc0(&s);
        o->st++;
        break;
    }
    case 0x7b:
        a = sub_02067db4(o->b85);
        b = sub_02067db4(o->b86);
        if (a == 0 || b == 0) {
            break;
        }
        o->st++;
        o->w68 = sub_0207a944(0x1fd, -0x18, 0, 0xb, 0);
        sub_0207c034(o->w68, o->h28 + 1, -1);
        break;
    case 0x7c:
        o->st++;
        break;
    case 0x7d:
        sub_020672a4(0x12, &o->res->win, 2, 0, 2, 1);
        func_ov07_022863A8(o);
        sub_02067588(&o->st, 0x233c, 2, 0, 0);
        o->st = 0x14;
        break;
    case 0x2332:
        sub_0204bfa4(3);
        func_ov07_02285FA0(o);
        o->st = 0x384;
        break;
    case 0x384:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->st++;
        break;
    case 0x385:
        if (sub_0204cf78(-1) != 0) {
            break;
        }
        if (sub_0204cf8c(-1) != 0) {
            break;
        }
        func_ov07_02283DE0(o);
        o->st++;
        break;
    case 0x386:
        sub_020823d8(o);
        break;
    case 0x233d:
        o->st = 3;
        break;
    case 0x2399:
        o->st = 0x78;
        break;
    case 10:
    case 0x14:
    case 0x1e:
    case 0x32:
    case 0xbea:
        break;
    }
}

/* 0x022853F0 */
void func_ov07_022853F0(Work *o)
{
    char *const *s;
    s = sub_0205adf0(0x59);
    o->res->gfx[0].paletteFile = sub_02081f10(&o->res->gfx[0].palette, s[0]);
    o->res->gfx[0].charFile = sub_02081e68(&o->res->gfx[0].chars, s[1]);
    o->res->gfx[0].screenFile = sub_02081fb8(&o->res->gfx[0].screen, s[2]);
    s = sub_0205adf0(0x59);
    o->res->gfx[1].paletteFile = sub_02081f10(&o->res->gfx[1].palette, s[0]);
    o->res->gfx[1].charFile = sub_02081e68(&o->res->gfx[1].chars, s[1]);
    o->res->gfx[1].screenFile = sub_02081fb8(&o->res->gfx[1].screen, s[2]);
    s = sub_0205adf0(0x60);
    o->res->gfx[2].paletteFile = sub_02081f10(&o->res->gfx[2].palette, s[0]);
    o->res->gfx[2].charFile = sub_02081e68(&o->res->gfx[2].chars, s[1]);
    o->res->gfx[2].screenFile = sub_02081fb8(&o->res->gfx[2].screen, s[2]);
    s = sub_0205adf0(2);
    o->res->gfx[3].paletteFile = sub_02081f10(&o->res->gfx[3].palette, s[0]);
    o->res->gfx[3].charFile = sub_02081e68(&o->res->gfx[3].chars, s[1]);
    o->res->gfx[3].screenFile = sub_02081fb8(&o->res->gfx[3].screen, s[2]);
}

/* 0x0228554C */
void func_ov07_0228554C(Work *o)
{
    void *h;

    sub_0204d444(o->w8c);
    sub_0204d430(o->w90);
    h = o->res->gfx[0].paletteFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[0].paletteFile = 0;
    }
    h = o->res->gfx[0].charFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[0].charFile = 0;
    }
    h = o->res->gfx[0].screenFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[0].screenFile = 0;
    }
    h = o->res->gfx[1].paletteFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[1].paletteFile = 0;
    }
    h = o->res->gfx[1].charFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[1].charFile = 0;
    }
    h = o->res->gfx[1].screenFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[1].screenFile = 0;
    }
    h = o->res->gfx[2].paletteFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[2].paletteFile = 0;
    }
    h = o->res->gfx[2].charFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[2].charFile = 0;
    }
    h = o->res->gfx[2].screenFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[2].screenFile = 0;
    }
    h = o->res->gfx[3].paletteFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[3].paletteFile = 0;
    }
    h = o->res->gfx[3].charFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[3].charFile = 0;
    }
    h = o->res->gfx[3].screenFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->res->gfx[3].screenFile = 0;
    }
}

/* 0x022857DC */
void func_ov07_022857DC(Work *o)
{
    VCopy d = {0};
    SCopy x = {0};
    CharData *chars;
    PalData *pal;
    ScreenData *scr;
    u32 palSize;

    chars = o->res->gfx[0].chars;
    d.src = chars->data;
    d.dest = sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->res->gfx[0].palette;
    palSize = sub_0207e2e4(o->res->gfx[0].paletteFile, pal) >> 1;
    sub_0204cbb4(0, (u16)palSize, pal->raw);
    o->w8c = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    scr = o->res->gfx[0].screen;
    x.bg = 0;
    x.unk2 = 0;
    x.unk4 = 0;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3d0(&x);

    chars = o->res->gfx[1].chars;
    d.src = chars->data;
    d.dest = sub_0200238c();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->res->gfx[1].palette;
    palSize = sub_0207e2e4(o->res->gfx[1].paletteFile, pal) >> 1;
    sub_0204cba0(0, (u16)palSize, pal->raw);
    o->w90 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    scr = o->res->gfx[1].screen;
    x.bg = 3;
    x.unk2 = 0;
    x.unk4 = 0;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3a4(&x);

    chars = o->res->gfx[2].chars;
    d.src = chars->data;
    d.dest = (u8 *)sub_02002434() + 0x7000;
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->res->gfx[2].palette;
    palSize = sub_0207e2e4(o->res->gfx[2].paletteFile, pal) >> 1;
    sub_0204cba0(0x50, (u16)palSize, pal->raw);
    scr = o->res->gfx[2].screen;
    x.bg = 2;
    x.unk2 = 0x380;
    x.unk4 = 5;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3a4(&x);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}

/* 0x02285ADC */
void func_ov07_02285ADC(void)
{
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    *(u16 *)0x4000050 = 0;
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    *(u16 *)0x4001050 = 0;
}

/* 0x02285B84 */
void func_ov07_02285B84(void)
{
    sub_0204edbc(1, 3, 0xf);
    sub_0204edbc(2, 5, 0xf);
    sub_0204edbc(4, 10, 0x10);
    sub_0204edbc(5, 0xb, 0x10);
    sub_0204ef08(1, 2, 0xf);
    sub_0204ef08(2, 4, 0xf);
    sub_0204ef08(4, 6, 0xf);
    sub_0204ef08(5, 8, 0xf);
}

/* 0x02285C0C */
void func_ov07_02285C0C(void)
{
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(4);
    sub_0204f25c(5);
}

/* 0x02285C54 */
void func_ov07_02285C54(Work *o)
{
    Desc02285C54 d;

    d.f00 = o->b85;
    d.f02 = 1;
    d.f04 = 7;
    d.f08 = 1;
    d.f06 = 3;
    d.f0a = o->tbl7c[o->m2c->h2 + o->m2c->h8] + 0x56;
    d.f0e = 0;
    d.f10 = 1;
    d.f0c = 2;
    d.f12 = 2;
    d.f14 = 0x51;
    d.f16 = 2;
    d.f18 = 1;
    sub_020700d8(0, &d);
}

/* 0x02285CDC */
void func_ov07_02285CDC(void)
{
    sub_020704e8(0);
    sub_0207045c(0);
}

/* 0x02285CF4 */
void func_ov07_02285CF4(Work *o)
{
    Desc02285CF4 d;

    d.f00 = o->b86;
    d.f02 = 0;
    d.f04 = 0;
    d.f06 = 2;
    d.f08 = 3;
    d.f0a = 4;
    d.f0c = 5;
    d.f0e = 6;
    d.f10 = 7;
    d.f12 = 8;
    d.f14 = 9;
    d.f16 = 2;
    d.f18 = 1;
    d.f1a = 2;
    d.f1c = 0;
    d.f1e = o->m2c->h2;
    sub_02070a90(0, &d);
    o->tbl7c = sub_020711bc(0);
    o->h98 = o->tbl7c[o->m2c->h2 + o->m2c->h8] + 0x56;
}

/* 0x02285DB0 */
void func_ov07_02285DB0(void)
{
    sub_02071050(0);
    sub_0207100c(0);
}

/* 0x02285DC8 */
void func_ov07_02285DC8(Work *o)
{
    Desc02285DC8 d;

    if (o->m30->h0 == 0) {
        return;
    }
    d.f00 = o->b85;
    d.f02 = 0;
    d.f04 = 0;
    d.f06 = o->tbl80[o->m30->h2 + o->m30->h8] + 0x121;
    d.f08 = 0;
    d.f0a = 2;
    d.f0c = 0x51;
    d.f0e = 2;
    d.f10 = 1;
    sub_02071724(0, &d);
}

/* 0x02285E54 */
void func_ov07_02285E54(void)
{
    sub_0207199c(0);
    sub_02071910(0);
}

/* 0x02285E6C */
void func_ov07_02285E6C(Work *o)
{
    Desc02285E6C d;
    s16 *t;

    d.f00 = o->b86;
    d.f02 = 0;
    d.f04 = 0;
    d.f06 = 2;
    d.f08 = 3;
    d.f0a = 2;
    d.f0c = 1;
    d.f0e = 2;
    d.f10 = 0;
    d.f12 = o->m30->h2;
    sub_02071ca4(0, &d);
    t = sub_02072158(0);
    o->tbl80 = t;
    o->h9a = t[o->m2c->h2 + o->m2c->h8] + 0x121;
}

/* 0x02285EFC */
void func_ov07_02285EFC(void)
{
    sub_02072070(0);
    sub_02072030(0);
}

/* 0x02285F14 */
void func_ov07_02285F14(Work *o)
{
    s32 i;
    s32 k;

    o->w40 = sub_0202a7c4(0x30, o->h28, func_ov07_02285FC8);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(g_022A42D4[k], g_022A42D4[k + 1], g_022A42D4[k + 2], g_022A42D4[k + 3], 0, o->w40);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    sub_0207c034(o->w68, o->h28 + 1, -1);
}

/* 0x02285FA0 */
void func_ov07_02285FA0(Work *o)
{
    if (o->w40 == -1) {
        return;
    }
    sub_0202b404(o->w40);
    o->w40 = -1;
}

/* 0x02285FC8 */
void func_ov07_02285FC8(s32 a, s32 b, void *c)
{
    s32 r;
    s32 f;
    Work *o;

    o = g_022A4780;
    r = sub_020824b8(c);
    f = 0;
    sub_0208118c();
    sub_0208119c();
    switch (a) {
    case 0:
        if (o->h28 != a) {
            o->h2a = o->h28;
            o->h28 = a;
            f = 1;
        }
        break;
    case 1:
        if (o->h28 != a) {
            o->h2a = o->h28;
            o->h28 = a;
            f = 1;
        }
        break;
    }
    if ((sub_02080abc() & 1) != 0 || sub_0202b828(r) != 0 || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(1);
        switch (o->h28) {
        case 0:
            f = 1;
            o->st = 0x3f2;
            break;
        case 1:
            f = 1;
            o->st = 0x7da;
            break;
        }
    }
    if (f != 1) {
        return;
    }
    sub_0207c034(o->w68, o->h28 + 1, -1);
}

/* 0x022860CC */
void func_ov07_022860CC(Work *o)
{
    DescList d;
    Menu *p;
    s32 i;
    s32 k;

    o->m2c->h0 = sub_0205f5a0();
    o->m2c->hc = o->m2c->h0;
    o->m2c->h6 = 0;
    if (o->m2c->h0 > 6) {
        o->m2c->hc = 6;
        p = o->m2c;
        p->h6 = p->h0 - 6;
        o->w64 = sub_0207a944(0x15c, 0, 0, 0xc, 0);
        func_ov07_022867E8(o);
        d.f00 = o->m2c->h2;
        d.f02 = 6;
        d.f04 = o->m2c->h0;
        d.f06 = 0xe8;
        d.f08 = 0x28;
        d.f0a = 0x10;
        d.f0c = 0x60;
        d.f10 = o->w64;
        d.f14 = 0;
        d.f16 = -8;
        o->w3c = sub_020774a4(0, &d);
    }
    p = o->m2c;
    if (p->h8 >= p->h0) {
        p->h8 = p->h0 - 1;
    }
    p = o->m2c;
    if (p->h2 > p->h6) {
        p->h2 = p->h6;
    }
    o->w44 = sub_0202a7c4(0x30, o->m2c->h8, func_ov07_022863D8);
    i = 0;
    if (o->m2c->hc > 0) {
        k = 0;
        do {
            sub_0202b93c(g_022A436C[k], g_022A436C[k + 1], g_022A436C[k + 2], g_022A436C[k + 3], 0, o->w44);
            i++;
            k += 4;
        } while (i < o->m2c->hc);
    }
    if (o->m2c->h0 > 0) {
        sub_0204c8ac(o->m2c->h8 + 0x31, 1, 8);
    }
}

/* 0x02286280 */
void func_ov07_02286280(Work *o)
{
    Pos *p;

    if (o->w3c != -1) {
        sub_0207765c(o->w3c);
        o->w3c = -1;
        sub_0207ac54(o->w64);
        o->w64 = -1;
        func_ov07_022868E4(o);
    }
    sub_0204c8ac(0x31, 6, 0);
    p = sub_0204fbdc(o->b86);
    sub_0204fe74(o->b86, 0, 0, p->h12, p->h14, 0);
    sub_0204ff40(o->b86);
    sub_0204fe74(o->b85, 3, 1, 9, 2, 0);
    sub_0204fe74(o->b85, 1, 7, 0xd, 8, 0);
    sub_0204ff40(o->b85);
    if (o->w44 != -1) {
        sub_0202b404(o->w44);
        o->w44 = -1;
    }
}

/* 0x02286378 */
void func_ov07_02286378(Work *o)
{
    sub_0202b7b8(o->w44);
    if (o->w3c == -1) {
        return;
    }
    sub_02077854(o->w3c);
    sub_0202b7b8(o->w48);
}

/* 0x022863A8 */
void func_ov07_022863A8(Work *o)
{
    sub_0202b7d4(o->w44);
    if (o->w3c == -1) {
        return;
    }
    sub_02077880(o->w3c);
    sub_0202b7d4(o->w48);
}

#define OV07_CASE_BODY()                                  \
    {                                                     \
        if (o->m2c->h8 != a0) {                          \
            o->m2c->ha = o->m2c->h8;                    \
            r5 = 1;                                       \
            o->m2c->h8 = (s16)a0;                        \
        }                                                 \
    }
/* 0x022863D8 */
void func_ov07_022863D8(s32 a0, s32 a1, void *a2)
{
    s32 r4;
    s32 r5;
    Work *o;

    o = g_022A4780;
    r4 = sub_020824b8(a2);
    r5 = 0;
    sub_0208118c();
    sub_0208119c();
    if (o->w3c != -1) {
        o->m2c->h2 = (s16)sub_020778ac(o->w3c);
        switch (o->m2c->h8) {
        case 0:
            if (o->m2c->h2 > 0) {
                if (sub_02080aec() & 0x40) {
                    if (sub_02073428(g_022A436C, o->m2c->hc) != 1) {
                        o->m2c->h2 = (s16)(o->m2c->h2 - 1);
                        sub_0204bfa4(r5);
                        sub_020778c4(o->w3c, o->m2c->h2);
                        r5 = 1;
                    }
                }
            }
            break;
        case 5:
            if (o->m2c->h2 < o->m2c->h6) {
                if (sub_02080aec() & 0x80) {
                    if (sub_02073428(g_022A436C, o->m2c->hc) != 1) {
                        o->m2c->h2 = (s16)(o->m2c->h2 + 1);
                        sub_0204bfa4(r5);
                        sub_020778c4(o->w3c, o->m2c->h2);
                        r5 = 1;
                    }
                }
            }
            break;
        default:
            break;
        }
        if (sub_02080aec() & 0x20) {
            if (o->m2c->h2 > 0) {
                o->m2c->h2 = (s16)(o->m2c->h2 - 5);
                if (o->m2c->h2 <= 0) {
                    o->m2c->h2 = 0;
                }
                sub_0204bfa4(0);
                sub_020778c4(o->w3c, o->m2c->h2);
                r5 = 1;
            }
        } else if (sub_02080aec() & 0x10) {
            if (o->m2c->h2 < o->m2c->h6) {
                o->m2c->h2 = (s16)(o->m2c->h2 + 5);
                if (o->m2c->h2 >= o->m2c->h6) {
                    o->m2c->h2 = o->m2c->h6;
                }
                sub_0204bfa4(0);
                sub_020778c4(o->w3c, o->m2c->h2);
                r5 = 1;
            }
        }
        if (o->m2c->h2 <= 0) {
            sub_0207c21c(o->w6c, 0x10);
        } else {
            sub_0207c284(o->w6c, 0x10);
        }
        if (o->m2c->h2 >= o->m2c->h6) {
            sub_0207c21c(o->w70, 0x10);
        } else {
            sub_0207c284(o->w70, 0x10);
        }
    }
    switch (a0) {
    case 0:
        OV07_CASE_BODY();
        break;
    case 1:
        OV07_CASE_BODY();
        break;
    case 2:
        OV07_CASE_BODY();
        break;
    case 3:
        OV07_CASE_BODY();
        break;
    case 4:
        OV07_CASE_BODY();
        break;
    case 5:
        OV07_CASE_BODY();
        break;
    default:
        break;
    }
    if (o->m2c->h4 != o->m2c->h2) {
        sub_020710d0(0, 0, o->m2c->h2);
        o->m2c->h4 = o->m2c->h2;
        r5 = 1;
    }
    if (r5 == 1) {
        sub_02070548(0, (u16)(o->tbl7c[o->m2c->h2 + o->m2c->h8] + 0x56));
        o->h98 = (s16)(o->tbl7c[o->m2c->h2 + o->m2c->h8] + 0x56);
        sub_0204c8ac(0x31, 6, 0);
        sub_0204c8ac(o->m2c->h8 + 0x31, 1, 8);
    }
    if ((sub_02080abc() & 1) == 0) {
        if (sub_0202b828(r4) == 0) {
            return;
        }
    }
    if (o->m2c->h0 <= 0) {
        return;
    }
    sub_0204bfa4(1);
    o->st =0x3fc;
}

/* 0x022867E8 */
void func_ov07_022867E8(Work *o)
{
    s32 i;
    s32 k;
    TaskRep *r;

    o->w6c = sub_0207a944(0x161, 0x78, 0x20, 0xd, 0);
    sub_0207c21c(o->w6c, 0x10);
    sub_0207d320(o->w6c, 0x3f);
    o->w70 = sub_0207a944(0x162, 0x78, 0x88, 0xd, 0);
    sub_0207c21c(o->w70, 0x10);
    sub_0207d320(o->w70, 0x3f);
    o->w48 = sub_0202a7c4(0x30, 0, func_ov07_02286928);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(g_022A42F4[k], g_022A42F4[k + 1], g_022A42F4[k + 2], g_022A42F4[k + 3], 0, o->w48);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    r = sub_02082478(o->w48);
    r->h50 = 0x20;
    r->h52 = 0x20;
}

/* 0x022868E4 */
void func_ov07_022868E4(Work *o)
{
    sub_0207ac54(o->w6c);
    o->w6c = -1;
    sub_0207ac54(o->w70);
    o->w70 = -1;
    if (o->w48 == -1) {
        return;
    }
    sub_0202b404(o->w48);
    o->w48 = -1;
}

/* 0x02286928 */
void func_ov07_02286928(s32 p, s32 unused, TaskRep *o)
{
    Work *g;

    g = g_022A4780;
    if (sub_02073428(g_022A42F4, 2) == 0) {
        return;
    }
    sub_020824b8(o);
    sub_0208118c();
    sub_0208119c();
    if (p == -1) {
        o->h50 = 0x20;
        o->h52 = 0x20;
    }
    switch (p) {
    case 0:
        if (g->m2c->h2 > 0) {
            o->h50 = o->h50 + 1;
            if (o->h50 >= o->h52) {
                g->m2c->h2 = g->m2c->h2 - 1;
                sub_020778c4(g->w3c, g->m2c->h2);
                o->h50 = 0;
                o->h52 = o->h52 - 8;
                if (o->h52 < 4) {
                    o->h52 = 4;
                }
            }
        }
        break;
    case 1:
        if (g->m2c->h2 < g->m2c->h6) {
            o->h50 = o->h50 + 1;
            if (o->h50 >= o->h52) {
                g->m2c->h2 = g->m2c->h2 + 1;
                sub_020778c4(g->w3c, g->m2c->h2);
                o->h50 = 0;
                o->h52 = o->h52 - 8;
                if (o->h52 < 4) {
                    o->h52 = 4;
                }
            }
        }
        break;
    }
    if (g->m2c->h2 <= 0) {
        sub_0207c21c(g->w6c, 0x10);
    } else {
        sub_0207c284(g->w6c, 0x10);
    }
    if (g->m2c->h2 >= g->m2c->h6) {
        sub_0207c21c(g->w70, 0x10);
    } else {
        sub_0207c284(g->w70, 0x10);
    }
}

/* 0x02286AC8 */
void func_ov07_02286AC8(Work *o)
{
    s32 i;
    s32 k;

    o->w74 = sub_0207a944(0x204, 0x30, (o->m2c->h8 * 2 + 5) * 8, 10, 0);
    sub_0207d320(o->w74, 0x3f);
    o->m34->ha = 0;
    o->m34->h8 = o->m34->ha;
    o->w4c = sub_0202a7c4(0x10, 0, func_ov07_02286BDC);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(g_022A4304[k] + 0x30, g_022A4304[k + 1] + (o->m2c->h8 * 2 + 5) * 8 + 0x10, g_022A4304[k + 2], g_022A4304[k + 3], 0, o->w4c);
        i = i + 1;
        k = k + 4;
    } while (i < 3);
}

/* 0x02286BA8 */
void func_ov07_02286BA8(Work *o)
{
    sub_0207ac54(o->w74);
    o->w74 = -1;
    if (o->w4c == -1) {
        return;
    }
    sub_0202b404(o->w4c);
    o->w4c = -1;
}

/* 0x02286BDC */
void func_ov07_02286BDC(s32 p, s32 unused, void *q)
{
    s32 changed;
    s32 h;
    Work *g;
    Mon *x;

    g = g_022A4780;
    changed = 0;
    h = sub_020824b8(q);
    sub_0208118c();
    sub_0208119c();
    switch (p) {
    case 0:
        if (g->m34->h8 != p) {
            g->m34->ha = g->m34->h8;
            changed = 1;
            g->m34->h8 = p;
        }
        break;
    case 1:
        if (g->m34->h8 != p) {
            g->m34->ha = g->m34->h8;
            changed = 1;
            g->m34->h8 = p;
        }
        break;
    case 2:
        if (g->m34->h8 != p) {
            g->m34->ha = g->m34->h8;
            changed = 1;
            g->m34->h8 = p;
        }
        break;
    }
    if (changed == 1) {
        sub_0207c034(g->w74, g->m34->h8, -1);
    }
    if ((sub_02080abc() & 1) == 0 && sub_0202b828(h) == 0) {
        return;
    }
    switch (g->m34->h8) {
    case 0:
        x = sub_02032d88(g->h98);
        if (x != 0 && x->h6 != 2) {
            if (x->b0a == 0xe || (x->b0a == 0xc && sub_0202eafc(0xbce) != 0)) {
                sub_0204bfa4(4);
                return;
            }
            sub_0204bfa4(1);
            g->st = 0x41a;
            return;
        }
        sub_0204bfa4(4);
        return;
    case 1:
        sub_0204bfa4(1);
        g->st = 0x802;
        return;
    case 2:
        g->st = 0x235a;
        return;
    }
}

/* 0x02286D78 */
void func_ov07_02286D78(Work *o)
{
    s32 i;
    s32 k;

    o->w78 = sub_0207a944(0x207, 0, 0, 10, 0);
    sub_0207d320(o->w78, 0x3f);
    o->m34->ha = 0;
    o->m34->h8 = o->m34->ha;
    o->w4c = sub_0202a7c4(0x10, 0, func_ov07_02286E70);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(g_022A42C4[k], g_022A42C4[k + 1], g_022A42C4[k + 2], g_022A42C4[k + 3], 0, o->w4c);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    ((TaskWait *)sub_02082478(o->w4c))->b50 = 0;
}

/* 0x02286E3C */
void func_ov07_02286E3C(Work *o)
{
    sub_0207ac54(o->w78);
    o->w78 = -1;
    if (o->w4c == -1) {
        return;
    }
    sub_0202b404(o->w4c);
    o->w4c = -1;
}

/* 0x02286E70 */
void func_ov07_02286E70(s32 p, s32 unused, TaskWait *o)
{
    s32 changed;
    s32 h;
    Work *g;

    g = g_022A4780;
    changed = 0;
    h = sub_020824b8(o);
    sub_0208118c();
    sub_0208119c();
    switch (o->b50) {
    case 0:
        switch (p) {
        case 0:
            if (g->m34->h8 != p) {
                g->m34->ha = g->m34->h8;
                changed = 1;
                g->m34->h8 = p;
            }
            break;
        case 1:
            if (g->m34->h8 != p) {
                g->m34->ha = g->m34->h8;
                changed = 1;
                g->m34->h8 = p;
            }
            break;
        }
        if (changed == 1) {
            sub_0207c034(g->w78, g->m34->h8, -1);
        }
        if ((sub_02080abc() & 1) == 0 && sub_0202b828(h) == 0) {
            return;
        }
        sub_0204bfa4(1);
        switch (g->m34->h8) {
        case 0:
            g->st = 0xfd2;
            return;
        case 1:
            sub_0205f300(g->h98, -99);
            sub_020677e0();
            o->b50 = 10;
            return;
        }
        return;
    case 10:
        sub_0207c034(g->w78, 2, -1);
        o->b50 = o->b50 + 1;
        return;
    case 11:
        if ((sub_02080abc() & 1) == 0 && sub_0202b828(h) == 0) {
            return;
        }
        sub_0204bfa4(1);
        g->st = 0x13ba;
        return;
    }
}

/* 0x02286FF4 */
void func_ov07_02286FF4(Work *o)
{
    Desc02286FF4 x;
    s32 arr[3];
    TaskTrait *r;
    s32 i;
    s32 k;

    func_ov07_02287F24();
    o->m38->ha = 2;
    o->m38->h8 = o->m38->ha;
    o->w50 = sub_0202a7c4(0x30, o->m38->h8, func_ov07_022872A0);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(g_022A439C[k], g_022A439C[k + 1], g_022A439C[k + 2], g_022A439C[k + 3], 0, o->w50);
        i = i + 1;
        k = k + 4;
    } while (i < 8);
    r = sub_02082478(o->w50);
    r->b59 = 0;
    r->h5a = 0;
    r->p50 = sub_02032d88(o->h98);
    r->p54 = sub_0205f498(o->h98);
    r->b58 = (r->p50->w10.e << 4) | (r->p50->w10.d << 3) | (r->p50->w10.c << 2) | (r->p50->w10.b << 1) | r->p50->w10.a;
    sub_02002860(0x4000050, 1, 0x1e, 10, 12);
    func_ov07_02287FC4(r->b58 & 0x10, r->b58 & 8, r->b58 & 4, r->b58 & 2, r->b58 & 1, 0);
    x.b14 = o->b87;
    x.h18 = 1;
    x.h20 = 1;
    x.h26 = 2;
    x.h22 = 2;
    x.h24 = 7;
    x.h2a = 1;
    sub_020742d0(arr, r->b58, 0);
    x.w1c = sub_02032ae4(arr[0]);
    x.h16 = 1;
    x.h28 = 0x50;
    sub_02072428(0, &x);
    x.w1c = sub_02032ae4(arr[1]);
    x.h16 = 0xb;
    x.h28 = 0x7c;
    sub_02072428(1, &x);
    x.w1c = sub_02032ae4(arr[2]);
    x.h16 = 0x15;
    x.h28 = 0xa8;
    sub_02072428(2, &x);
}

/* 0x022871FC */
void func_ov07_022871FC(Work *o)
{
    func_ov07_02287FC4(0, 0, 0, 0, 0, 0);
    func_ov07_02287FC4(0, 0, 0, 0, 0, 1);
    sub_020728c0(0);
    sub_020728c0(1);
    sub_020728c0(2);
    sub_02072808(0);
    sub_02072808(1);
    sub_02072808(2);
    sub_0207332c();
    if (o->w50 == -1) {
        return;
    }
    sub_0202b404(o->w50);
    o->w50 = -1;
}

#define BITS022872A0(o) \
    ((o)->p50->w10.e << 4) | ((o)->p50->w10.d << 3) | ((o)->p50->w10.c << 2) | ((o)->p50->w10.b << 1) | (o)->p50->w10.a
/* 0x022872A0 */
void func_ov07_022872A0(s32 p, s32 unused, TaskTrait *o)
{
    s32 arr[3];
    Work *g;
    s32 changed;
    s32 h;
    s32 i;
    u16 *t;
    Pd022872A0 *pd;

    g = g_022A4780;
    if (g->st == 0x2396) {
        return;
    }
    changed = 0;
    sub_02073f5c(0, 1);
    sub_02073f5c(1, 1);
    sub_02073f5c(2, 1);
    sub_02073f5c(3, 1);
    sub_02073f5c(4, 1);
    sub_02073f5c(5, 1);
    h = sub_020824b8(o);
    sub_0208118c();
    sub_0208119c();
    switch (o->b59) {
    case 0:
        switch (p) {
        case 0:
            if (g->m38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 2; i++) {
                if (o->b58 & 0x10) {
                    break;
                }
                o->b58 <<= 1;
            }
            if (i == 2) {
                g->m38->ha = g->m38->h8;
                g->m38->h8 = p;
            } else if (i == 1) {
                sub_0202b7fc(1, h);
                g->m38->ha = g->m38->h8;
                g->m38->h8 = 1;
            } else {
                sub_0202b7fc(2, h);
                g->m38->ha = g->m38->h8;
                g->m38->h8 = 2;
            }
            changed = 1;
            break;
        case 1:
            if (g->m38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 1; i++) {
                if (o->b58 & 0x10) {
                    break;
                }
                o->b58 <<= 1;
            }
            if (i == 1) {
                g->m38->ha = g->m38->h8;
                g->m38->h8 = p;
            } else {
                sub_0202b7fc(2, h);
                g->m38->ha = g->m38->h8;
                g->m38->h8 = 2;
            }
            changed = 1;
            break;
        case 2:
            if (g->m38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            g->m38->ha = g->m38->h8;
            g->m38->h8 = p;
            changed = 1;
            break;
        case 3:
            if (g->m38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 1; i++) {
                if (o->b58 & 1) {
                    break;
                }
                o->b58 >>= 1;
            }
            if (i == 1) {
                g->m38->ha = g->m38->h8;
                g->m38->h8 = p;
            } else {
                sub_0202b7fc(2, h);
                g->m38->ha = g->m38->h8;
                g->m38->h8 = 2;
            }
            changed = 1;
            break;
        case 4:
            if (g->m38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 2; i++) {
                if (o->b58 & 1) {
                    break;
                }
                o->b58 >>= 1;
            }
            if (i == 2) {
                g->m38->ha = g->m38->h8;
                g->m38->h8 = p;
            } else if (i == 1) {
                sub_0202b7fc(3, h);
                g->m38->ha = g->m38->h8;
                g->m38->h8 = 3;
            } else {
                sub_0202b7fc(2, h);
                g->m38->ha = g->m38->h8;
                g->m38->h8 = 2;
            }
            changed = 1;
            break;
        case 5:
            if (g->m38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 1; i++) {
                if (o->b58 & 8) {
                    break;
                }
                o->b58 <<= 1;
            }
            if (i == 1) {
                g->m38->ha = g->m38->h8;
                g->m38->h8 = p;
            } else {
                sub_0202b7fc(6, h);
                g->m38->ha = g->m38->h8;
                g->m38->h8 = 6;
            }
            changed = 1;
            break;
        case 6:
            if (g->m38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            g->m38->ha = g->m38->h8;
            g->m38->h8 = p;
            changed = 1;
            break;
        case 7:
            if (g->m38->h8 == p) {
                break;
            }
            o->b58 = BITS022872A0(o);
            for (i = 0; i < 1; i++) {
                if (o->b58 & 2) {
                    break;
                }
                o->b58 >>= 1;
            }
            if (i == 1) {
                g->m38->ha = g->m38->h8;
                g->m38->h8 = p;
            } else {
                sub_0202b7fc(6, h);
                g->m38->ha = g->m38->h8;
                g->m38->h8 = 6;
            }
            changed = 1;
            break;
        }
        if (changed == 1) {
            sub_02002860(0x4000050, 1, 0x1e, 10, 12);
            if (g->m38->h8 < 5) {
                func_ov07_02287FC4(0, 0, 0, 0, 0, 1);
                func_ov07_02287FC4(o->b58 & 0x10, o->b58 & 8, o->b58 & 4, o->b58 & 2, o->b58 & 1, 0);
                sub_020742d0(g->res->w98, o->b58, 0);
                sub_02072910(0, sub_02032ae4(g->res->w98[0]));
                sub_02072910(1, sub_02032ae4(g->res->w98[1]));
                sub_02072910(2, sub_02032ae4(g->res->w98[2]));
            } else {
                func_ov07_02287FC4(0, 0, 0, 0, 0, 0);
                func_ov07_02287FC4(o->b58 & 0x10, o->b58 & 8, o->b58 & 4, o->b58 & 2, o->b58 & 1, 1);
                sub_020742d0(g->res->w98, o->b58, 1);
                sub_02072910(0, sub_02032ae4(g->res->w98[0]));
                sub_02072910(1, sub_02032ae4(g->res->w98[1]));
                sub_02072910(2, sub_02032ae4(g->res->w98[2]));
            }
            sub_0207c034(g->w74, g->m38->h8, -1);
        }
        if ((sub_02080abc() & 1) == 0 && sub_0202b828(h) == 0) {
            return;
        }
        if (o->p54->h6 <= 0) {
            return;
        }
        if (g->m38->h8 < 5) {
            sub_020742d0(g->res->w98, o->b58, 0);
            for (i = 0; i < 3; i++) {
                arr[i] = 0;
                g->res->h8c[i] = -1;
                g->res->h92[i] = -1;
                if (g->res->w98[i] != 0) {
                    pd = sub_02032ae4(g->res->w98[i]);
                    g->res->h8c[i] = pd->w3c;
                    g->res->h92[i] = pd->h44;
                    arr[i] = sub_02054b04(g->h98, pd);
                }
            }
        } else {
            sub_020742d0(g->res->w98, o->b58, 1);
            for (i = 0; i < 3; i++) {
                arr[i] = 0;
                g->res->h8c[i] = -1;
                g->res->h92[i] = -1;
                if (g->res->w98[i] != 0) {
                    pd = sub_02032ae4(g->res->w98[i]);
                    g->res->h8c[i] = pd->w3c;
                    g->res->h92[i] = pd->h44;
                    arr[i] = sub_02054b04(g->h98, pd);
                }
            }
        }
        if (arr[0] == 0 && arr[1] == 0 && arr[2] == 0) {
            goto none;
        }
        sub_020677e0();
        o->b5c = 1;
        if (sub_0205f300(g->h98, -1) == 0) {
            o->b5c = 0;
        }
        t = sub_0203d528((s16)g->h98);
        if (o->b5c == 1) {
            sub_02073160(t, o->p54->h6);
        } else {
            sub_02073160(t, 0);
        }
        func_ov07_02287FC4(0, 0, 0, 0, 0, 0);
        func_ov07_02287FC4(0, 0, 0, 0, 0, 1);
        if (g->m38->h8 < 5) {
            sub_021fc26c(g->m38->h8 * 6 - 12, -12);
        } else {
            sub_021fc26c((g->m38->h8 - 5) * 6, -6);
        }
        sub_021ff07c(o->p50->h8 * 2 + 1);
        o->h22 |= 8;
        sub_0204bfa4(1);
        o->h5a = 0;
        o->b59++;
        return;
    none:
        sub_0204bfa4(4);
        return;
    case 1:
        if (g->m38->h8 < 5) {
            for (i = 0; i < 3; i++) {
                if (g->res->w98[i] != 0) {
                    sub_02072910(i, sub_02032ae4(g->res->w98[i]));
                    sub_02074120(i, g->res->h8c[i], g->res->h92[i]);
                }
            }
        } else {
            for (i = 0; i < 3; i++) {
                if (g->res->w98[i] != 0) {
                    sub_02072910(i, sub_02032ae4(g->res->w98[i]));
                    sub_02074120(i + 3, g->res->h8c[i], g->res->h92[i]);
                }
            }
        }
        o->b59++;
        return;
    case 2:
        o->h5a++;
        if (o->h5a < 0x3c) {
            return;
        }
        if (sub_021ffa6c() == 0) {
            return;
        }
        o->b59 = 0;
        sub_0202b7fc(g->m38->h8, h);
        sub_02002860(0x4000050, 1, 0x1e, 10, 12);
        if (g->m38->h8 < 5) {
            func_ov07_02287FC4(o->b58 & 0x10, o->b58 & 8, o->b58 & 4, o->b58 & 2, o->b58 & 1, 0);
        } else {
            func_ov07_02287FC4(o->b58 & 0x10, o->b58 & 8, o->b58 & 4, o->b58 & 2, o->b58 & 1, 1);
        }
        if (o->b5c == 0) {
            g->st = 0x2396;
            return;
        }
        o->h22 &= ~8;
        sub_02067588(&g->st, 0x2396, 2, 0, 0);
        return;
    }
}

/* 0x02287F24 */
void func_ov07_02287F24(void)
{
    Work *root;
    GfxData *inf;
    Desc02287F24 d = {0};

    root = g_022A4780;
    inf = root->res->gfx[3].chars;
    d.f04 = inf->data;
    d.f08 = (u8 *)sub_02002500() + 0x3000;
    d.f14 = inf->size;
    if (d.f14 >= 0x1000) {
        d.f14 = 0x1000;
    }
    sub_02049f5c(&d);
    inf = root->res->gfx[3].palette;
    sub_0204cba0(0x60, (u16)(sub_0207e2e4(root->res->gfx[3].paletteFile, inf) >> 1), inf->raw);
}

/* 0x02287FC4 */
void func_ov07_02287FC4(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f)
{
    Desc02287FC4 x;
    u8 arr[5];
    s32 i = 0;
    s32 k;
    u8 *q;
    ScreenData *r;
    Work *o;
    u8 *q2;
    s32 j;

    o = g_022A4780;
    arr[1] = b;
    arr[2] = c;
    arr[3] = d;
    arr[4] = e;
    arr[0] = a;
    __builtin__clear(&x, sizeof(x));
    r = o->res->gfx[3].screen;
    x.b0 = 0;
    x.h2 = 0x180;
    x.h4 = 6;
    x.h18 = 0x20;
    x.h1a = 0x20;
    if (f == 0) {
        q = arr;
        k = 0;
        for (; i < 5; i++) {
            x.h6 = g_022A431C[k];
            x.h8 = g_022A431C[k + 1];
            x.ha = 0;
            x.hc = 0;
            x.he = 6;
            x.h10 = 8;
            if (*q != 0) x.w14 = r->data; else x.w14 = 0;
            sub_0204a3a4(&x);
            k += 2;
            q++;
        }
        return;
    }
    q2 = arr + 1;
    for (j = 1; j < 4; j++) {
        const s16 *u = g_022A431C + (j - 1) * 2;
        x.h6 = u[10];
        x.h8 = u[11];
        x.ha = 0;
        x.hc = 0;
        x.he = 6;
        x.h10 = 8;
        if (*q2 != 0) x.w14 = r->data; else x.w14 = 0;
        sub_0204a3a4(&x);
        q2++;
    }
}

/* 0x02288138 */
void func_ov07_02288138(Work *o)
{
    DescList d;
    Menu *p;
    s32 i;
    s32 k;

    o->m30->h0 = sub_0205f638();
    o->m30->hc = o->m30->h0;
    o->m30->h6 = 0;
    if (o->m30->h0 > 6) {
        o->m30->hc = 6;
        p = o->m30;
        p->h6 = p->h0 - 6;
        o->w64 = sub_0207a944(0x15c, 0, 0, 0xc, 0);
        func_ov07_02288814(o);
        d.f00 = o->m30->h2;
        d.f02 = 6;
        d.f04 = o->m30->h0;
        d.f06 = 0xe8;
        d.f08 = 0x28;
        d.f0a = 0x10;
        d.f0c = 0x60;
        d.f10 = o->w64;
        d.f14 = 0;
        d.f16 = -8;
        o->w3c = sub_020774a4(0, &d);
    }
    p = o->m30;
    if (p->h8 >= p->h0) {
        p->h8 = p->h0 - 1;
    }
    p = o->m30;
    if (p->h2 > p->h6) {
        p->h2 = p->h6;
    }
    o->w54 = sub_0202a7c4(0x30, o->m30->h8, func_ov07_02288424);
    i = 0;
    if (o->m30->hc > 0) {
        k = 0;
        do {
            sub_0202b93c(g_022A433C[k], g_022A433C[k + 1], g_022A433C[k + 2], g_022A433C[k + 3], 0, o->w54);
            i++;
            k += 4;
        } while (i < o->m30->hc);
    }
    if (o->m30->h0 > 0) {
        sub_0204c8ac(o->m30->h8 + 0x31, 1, 8);
    }
}

/* 0x022882EC */
void func_ov07_022882EC(Work *o)
{
    Pos *p;

    if (o->w3c != -1) {
        sub_0207765c(o->w3c);
        o->w3c = -1;
        sub_0207ac54(o->w64);
        o->w64 = -1;
        func_ov07_02288910(o);
    }
    sub_0204c8ac(0x31, 6, 0);
    p = sub_0204fbdc(o->b86);
    sub_0204fe74(o->b86, 0, 0, p->h12, p->h14, 0);
    sub_0204ff40(o->b86);
    p = sub_0204fbdc(o->b85);
    sub_0204fe74(o->b85, 0, 0, p->h12, p->h14, 0);
    sub_0204ff40(o->b85);
    if (o->w54 != -1) {
        sub_0202b404(o->w54);
        o->w54 = -1;
    }
}

/* 0x022883C4 */
void func_ov07_022883C4(Work *o)
{
    sub_0202b7b8(o->w54);
    if (o->w3c == -1) {
        return;
    }
    sub_02077854(o->w3c);
    sub_0202b7b8(o->w48);
}

/* 0x022883F4 */
void func_ov07_022883F4(Work *o)
{
    sub_0202b7d4(o->w54);
    if (o->w3c == -1) {
        return;
    }
    sub_02077880(o->w3c);
    sub_0202b7d4(o->w48);
}

/* 0x02288424 */
void func_ov07_02288424(s32 a, s32 b, void *c)
{
    s32 q;
    s32 f;
    Work *o;

    o = g_022A4780;
    q = sub_020824b8(c);
    f = 0;
    sub_0208118c();
    sub_0208119c();
    if (o->w3c != -1) {
        o->m30->h2 = sub_020778ac(o->w3c);
        switch (o->m30->h8) {
        case 0:
            if (o->m30->h2 > 0 && (sub_02080aec() & 0x40) != 0 && sub_02073428(g_022A433C, o->m30->hc) != 1) {
                o->m30->h2 = o->m30->h2 - 1;
                sub_0204bfa4(0);
                sub_020778c4(o->w3c, o->m30->h2);
                f = 1;
            }
            break;
        case 5:
            if (o->m30->h2 < o->m30->h6 && (sub_02080aec() & 0x80) != 0 && sub_02073428(g_022A433C, o->m30->hc) != 1) {
                o->m30->h2 = o->m30->h2 + 1;
                sub_0204bfa4(0);
                sub_020778c4(o->w3c, o->m30->h2);
                f = 1;
            }
            break;
        }
        if ((sub_02080aec() & 0x20) != 0) {
            if (o->m30->h2 > 0) {
                o->m30->h2 = o->m30->h2 - 5;
                if (o->m30->h2 <= 0) {
                    o->m30->h2 = 0;
                }
                sub_0204bfa4(0);
                sub_020778c4(o->w3c, o->m30->h2);
                f = 1;
            }
        } else if ((sub_02080aec() & 0x10) != 0) {
            if (o->m30->h2 < o->m30->h6) {
                o->m30->h2 = o->m30->h2 + 5;
                if (o->m30->h2 >= o->m30->h6) {
                    o->m30->h2 = o->m30->h6;
                }
                sub_0204bfa4(0);
                sub_020778c4(o->w3c, o->m30->h2);
                f = 1;
            }
        }
        if (o->m30->h2 <= 0) {
            sub_0207c21c(o->w6c, 0x10);
        } else {
            sub_0207c284(o->w6c, 0x10);
        }
        if (o->m30->h2 >= o->m30->h6) {
            sub_0207c21c(o->w70, 0x10);
        } else {
            sub_0207c284(o->w70, 0x10);
        }
    }
    switch (a) {
    case 0:
        if (o->m30->h8 != a) {
            o->m30->ha = o->m30->h8;
            f = 1;
            o->m30->h8 = a;
        }
        break;
    case 1:
        if (o->m30->h8 != a) {
            o->m30->ha = o->m30->h8;
            f = 1;
            o->m30->h8 = a;
        }
        break;
    case 2:
        if (o->m30->h8 != a) {
            o->m30->ha = o->m30->h8;
            f = 1;
            o->m30->h8 = a;
        }
        break;
    case 3:
        if (o->m30->h8 != a) {
            o->m30->ha = o->m30->h8;
            f = 1;
            o->m30->h8 = a;
        }
        break;
    case 4:
        if (o->m30->h8 != a) {
            o->m30->ha = o->m30->h8;
            f = 1;
            o->m30->h8 = a;
        }
        break;
    case 5:
        if (o->m30->h8 != a) {
            o->m30->ha = o->m30->h8;
            f = 1;
            o->m30->h8 = a;
        }
        break;
    }
    if (o->m30->h4 != o->m30->h2) {
        sub_020720dc(0, 0, o->m30->h2);
        f = 1;
        o->m30->h4 = o->m30->h2;
    }
    if (f == 1) {
        sub_020719dc(0, o->tbl80[o->m30->h2 + o->m30->h8] + 0x21 + 0x100);
        o->h9a = o->tbl80[o->m30->h2 + o->m30->h8] + 0x21 + 0x100;
        sub_0204c8ac(0x31, 6, 0);
        sub_0204c8ac(o->m30->h8 + 0x31, 1, 8);
    }
    if ((sub_02080abc() & 1) == 0) {
        sub_0202b828(q);
    }
}

/* 0x02288814 */
void func_ov07_02288814(Work *o)
{
    s32 i;
    s32 k;
    TaskRep *r;

    o->w6c = sub_0207a944(0x161, 0x78, 0x20, 0xd, 0);
    sub_0207c21c(o->w6c, 0x10);
    sub_0207d320(o->w6c, 0x3f);
    o->w70 = sub_0207a944(0x162, 0x78, 0x88, 0xd, 0);
    sub_0207c21c(o->w70, 0x10);
    sub_0207d320(o->w70, 0x3f);
    o->w48 = sub_0202a7c4(0x30, 0, func_ov07_02288954);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(g_022A42E4[k], g_022A42E4[k + 1], g_022A42E4[k + 2], g_022A42E4[k + 3], 0, o->w48);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    r = sub_02082478(o->w48);
    r->h50 = 0x20;
    r->h52 = 0x20;
}

/* 0x02288910 */
void func_ov07_02288910(Work *o)
{
    sub_0207ac54(o->w6c);
    o->w6c = -1;
    sub_0207ac54(o->w70);
    o->w70 = -1;
    if (o->w48 == -1) {
        return;
    }
    sub_0202b404(o->w48);
    o->w48 = -1;
}

/* 0x02288954 */
void func_ov07_02288954(s32 p, s32 unused, TaskRep *o)
{
    Work *g;

    g = g_022A4780;
    if (sub_02073428(g_022A42E4, 2) == 0) {
        return;
    }
    sub_020824b8(o);
    sub_0208118c();
    sub_0208119c();
    if (p == -1) {
        o->h50 = 0x20;
        o->h52 = 0x20;
    }
    switch (p) {
    case 0:
        if (g->m30->h2 > 0) {
            o->h50 = o->h50 + 1;
            if (o->h50 >= o->h52) {
                g->m30->h2 = g->m30->h2 - 1;
                sub_020778c4(g->w3c, g->m30->h2);
                o->h50 = 0;
                o->h52 = o->h52 - 8;
                if (o->h52 < 4) {
                    o->h52 = 4;
                }
            }
        }
        break;
    case 1:
        if (g->m30->h2 < g->m30->h6) {
            o->h50 = o->h50 + 1;
            if (o->h50 >= o->h52) {
                g->m30->h2 = g->m30->h2 + 1;
                sub_020778c4(g->w3c, g->m30->h2);
                o->h50 = 0;
                o->h52 = o->h52 - 8;
                if (o->h52 < 4) {
                    o->h52 = 4;
                }
            }
        }
        break;
    }
    if (g->m30->h2 <= 0) {
        sub_0207c21c(g->w6c, 0x10);
    } else {
        sub_0207c284(g->w6c, 0x10);
    }
    if (g->m30->h2 >= g->m30->h6) {
        sub_0207c21c(g->w70, 0x10);
    } else {
        sub_0207c284(g->w70, 0x10);
    }
}
