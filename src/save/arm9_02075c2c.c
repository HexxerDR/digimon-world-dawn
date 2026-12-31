/* arm9 0x02075C2C-0x02077480, 24 functions: the save screen.
 * Written by hand from src\arm9\func_<ADDR>.c; functions are in ROM order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/overlays.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"

/* the text window at the end of the panel block */
typedef struct {
    u32 f0;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    u32 w18;
    s32 w1c;
    s32 w20;
    u32 w24;
} TextWin;

typedef struct {
    u8 gfx0[0x18];
    u8 gfx18[0x18];
    u8 gfx30[0x18];
    u8 gfx48[0x18];
    TextWin text;           /* 0x60 */
} Panels;

/* the task of the menu */
typedef struct {
    u8 pad0[0x10];
    void (*end)(void);
    u8 pad14[8];
    u16 h1c;                /* state */
    u8 pad1e[2];
    Panels *p20;
    s16 *p24;               /* choice */
    s32 w28;
    s32 w2c;
    u8 pad30[4];
    s32 w34;
    s16 h38;
    s16 h3a;
    s16 h3c;
    s16 h3e;
    s16 h40;
    s16 h42;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 w50;
    s32 w54;
    s32 w58;
} MenuTask;

/* the task that only saves */
typedef struct {
    u8 pad0[0x10];
    void (*end)(void);
    u8 pad14[8];
    u16 h1c;
} SaveTask;

typedef struct { u16 h[6]; } Tab6U;
typedef struct { s16 h[6]; } Tab6S;

void func_arm9_02075C2C(void);
void func_arm9_02075DD0(void);
void func_arm9_02075DF8(MenuTask *o);
u8 func_arm9_02075EC0(void);
void func_arm9_02075EE0(void);
void func_arm9_02076550(MenuTask *o);
void func_arm9_0207676C(MenuTask *o);
s32 func_arm9_02076A5C(s32 *a, s32 *b, s32 *c);
void func_arm9_02076B14(MenuTask *o);
void func_arm9_02076CB0(MenuTask *o);
void func_arm9_02076D98(void);
void func_arm9_02076DB4(MenuTask *o);
void func_arm9_02076E38(s32 a, s32 b, void *c);
void func_arm9_02076FC4(MenuTask *s);
void func_arm9_02076FFC(void);
void func_arm9_020770A4(void);
void func_arm9_020770CC(void);
void func_arm9_020770E4(void);
void func_arm9_02077138(MenuTask *o, s32 idx);
void func_arm9_0207728C(void *thread);
void func_arm9_020772D0(void);
void func_arm9_020772F0(void);
u8 func_arm9_020772F4(void);
void func_arm9_02077334(void);

/* start values of the two local tables of 02077138 at +0xc and +0x18; the first six are read by nothing seen */
static const u16 data_021192A8[18] = {4, 12, 12, 4, 10, 3, 38, 40, 41, 42, 39, 43, 2, 2, 2, 1, 2, 1};
static s16 data_02126C88[8] = {24, 128, 96, 32, 120, 128, 96, 32};
static struct {
    s32 result;             /* of the saving */
    SaveTask *saveTask;
    MenuTask *menuTask;
    s32 menuId;
} data_02181C08;

/* 0x02075C2C */
void func_arm9_02075C2C(void)
{
    MenuTask *o;
    u8 *m;
    u32 v;

    sub_02049a70();
    sub_0202eb88(9);
    o = sub_02082320(func_arm9_02075EE0, 0x11d);
    data_02181C08.menuId = sub_020824b8(o);
    data_02181C08.menuTask = o;
    o->end = func_arm9_02075DD0;
    m = sub_020c6d68(g_0218EA0C, 0x88, 4);
    if (m != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    o->p20 = (Panels *)m;
    sub_0201a154(m, 0, 0x88);
    m = sub_020c6d68(g_0218EA0C, 4, 4);
    if (m != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    o->p24 = (s16 *)m;
    m[0] = 0;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    o->h1c = 0;
    o->w28 = -1;
    o->h38 = sub_0204b8e4(2, 0x80);
    o->h3a = sub_0204b8e4(2, 10);
    o->h3c = sub_0204b8e4(2, 0xe4);
    o->h3e = sub_0204b8e4(2, 0x12);
    o->h40 = sub_0204b8e4(2, 0x80);
    o->h42 = sub_0204b8e4(2, 0x80);
    o->f44 = 0;
    o->f48 = 0;
    o->f4c = 0;
    sub_0204e848(2, 1);
    sub_0204e82c(2, 1);
}

/* 0x02075DD0 */
void func_arm9_02075DD0(void)
{
    sub_0208245c();
    data_02181C08.menuId = -1;
    data_02181C08.menuTask = 0;
    sub_02049a58();
}

/* 0x02075DF8 */
void func_arm9_02075DF8(MenuTask *o)
{
    Panels *q;
    s16 *b;
    sub_0204d444(o->w50);
    sub_0204d430(o->w54);
    sub_0207ac30();
    sub_0207ac0c();
    if (o->w28 != -1) {
        sub_0202b404(o->w28);
        o->w28 = -1;
    }
    func_arm9_02076FC4(o);
    if (o->p20->text.h12 != 0 && o->p20->text.h14 != 0) {
        sub_02051bc4(&o->p20->text);
        sub_0201a154(&o->p20->text, 0, 0x28);
    }
    func_arm9_020770CC();
    q = o->p20;
    HeapFree(q);
    b = o->p24;
    HeapFree(b);
    func_arm9_02076FFC();
}

/* 0x02075EC0 */
u8 func_arm9_02075EC0(void) {
    return data_02181C08.menuTask == 0;
}

/* 0x02075EE0 */
void func_arm9_02075EE0(void)
{
    MenuTask *p;
    s32 v;

    p = sub_0208245c();
    v = sub_0205a928();
    p->w58 = v;
    if ((u32)(v + 1) <= 1 && p->h1c == 0x3f3) {
        sub_02049acc();
        sub_02049a70();
        sub_02007478(0, &D_02134BF0, 8);
        D_02134BF0.unk4 = 0xffff;
        p->h1c = 0x270f;
    }

    switch (p->h1c) {
    case 0:
        func_arm9_020770A4();
        p->w2c = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
        sub_0207c034(p->w2c, 1, -1);
        p->w34 = sub_0207a944(0x188, 0xa4, 0xb0, 0xe, 0);
        func_arm9_02076550(p);
        func_arm9_0207676C(p);
        func_arm9_02076B14(p);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xa00, 0x7fd, 0, 0, 4);
        p->h1c++;
        break;
    case 1:
        if (sub_0204cf78(-1) != 1) {
            p->h1c++;
        }
        break;
    case 2:
        func_arm9_02076DB4(p);
        func_arm9_02076CB0(p);
        p->h1c = 0xa;
        break;
    case 0xa:
        break;
    case 0x3f2:
        sub_0204bfa4(1);
        sub_020677e0();
        sub_0205a74c();
        D_02134BF0.unk0 = g_021357C8.unk24C;
        D_02134BF0.unk4 = g_021357C8.map.unk0;
        D_02134BF0.unk6 = g_021357C8.unk3A28;
        p->h1c++;
        break;
    case 0x3f3:
        if (sub_0205a7a4() != 0) {
            p->h1c++;
        }
        break;
    case 0x3f4:
        func_arm9_0207676C(p);
        func_arm9_02076B14(p);
        sub_0204bfa4(0x8a);
        func_arm9_02077138(p, 2);
        p->h1c++;
        break;
    case 0x3f5:
        if (sub_02080abc() & 1) {
            sub_020677e0();
            p->h1c = 0x2332;
            return;
        }
        if (!(sub_02080abc() & 2)) {
            if (sub_020801a8(0, 0xa8, 0x38, 0x10) == 0) {
                return;
            }
        }
        p->h1c = 0x2332;
        return;
    case 0x2332:
        sub_0204bfa4(3);
        p->h1c = 0x384;
        break;
    case 0x270f:
        if (p->w58 == 0) {
            sub_02049ab4();
            sub_02049a58();
            func_arm9_02077138(p, 3);
            p->h1c++;
        } else if (p->w58 == -1) {
            sub_02049acc();
            sub_02049a70();
            func_arm9_02077138(p, 5);
            p->h1c = 0x2719;
        }
        break;
    case 0x2710:
        if (sub_02080abc() & 1) {
            sub_020677e0();
            p->h1c = 0x2332;
            return;
        }
        if (!(sub_02080abc() & 2)) {
            if (sub_020801a8(0, 0xa8, 0x38, 0x10) == 0) {
                return;
            }
        }
        p->h1c = 0x2332;
        return;
    case 0x2719:
        sub_0204d030(-1);
        sub_0204d044(-1);
        sub_0204bf00();
        sub_02049acc();
        sub_02049a70();
        p->h1c = 0x271a;
        break;
    case 0x271a:
        break;
    case 0x384:
        if (p->w28 != -1) {
            sub_0202b404(p->w28);
            p->w28 = -1;
        }
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        p->h1c++;
        break;
    case 0x385:
        if (sub_0204cf78(-1) != 1) {
            p->h1c++;
        }
        break;
    case 0x386:
        func_arm9_02075DF8(p);
        p->h1c++;
        break;
    case 0x387:
        sub_020823d8(p);
        data_02181C08.menuTask = 0;
        break;
    default:
        break;
    }
}

/* 0x02076550 */
void func_arm9_02076550(MenuTask *o)
{
    sub_0207f194(o->p20, 0x59, 0, 0);
    sub_0207f5d4(o->p20, 0, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    o->w50 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    o->w54 = sub_0204d180(0xe2, 0xe, 6, 1, 0x2710);
    sub_0207f1d0(o->p20->gfx30, 0x79, 1, 6, 0, 0, 0x20, 0, 0x20, 0x18, 0x40, 0x40);
    sub_0207f478(o->p20->gfx48, 0xa8, 2, 3, 3, 0x10, 1, 0xb, 0x1a, 4, 0x40, 0x20, (s16)(o->h42 + 1));
    sub_0207f158(o->p20->gfx18, 0x60, 2, 2);
    if (D_02134BF0.unk4 == 0xffff) {
        func_arm9_02077138(o, 0);
    } else {
        func_arm9_02077138(o, 4);
    }
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}

/* 0x0207676C */
void func_arm9_0207676C(MenuTask *o)
{
    TextWin qa;
    u16 *t;
    u16 *v;

    sub_020529ac();
    if (D_02134BF0.unk4 != 0xffff) {
        qa.h4 = 2;
        qa.ha = o->h3a;
        qa.hc = 2;
        qa.h12 = 5;
        qa.h14 = 2;
        qa.w1c = (s32)sub_0204a05c(0x140);
        qa.w20 = (s32)sub_0204a05c(0x14);
        qa.f0 = 0;
        sub_02051330(&qa);
        sub_02052a0c(&qa, (u16 *)g_021357C8.name, 0, 0x270f);
        sub_02052474(0x17, 7, &qa);
        if (qa.h12 != 0 && qa.h14 != 0) {
            sub_02051bc4(&qa);
            __clear(&qa, 0x28);
        }
        sub_0203db84(0, sub_0203de28(D_02134BF0.unk6));
        sub_0203db84(1, sub_0203441c(D_02134BF0.unk4));
    } else {
        t = sub_0204a05c(0x12);
        t[0] = t[1] = t[2] = t[3] = t[4] = 0x18;
        t[5] = 0xffff;
        qa.h4 = 2;
        qa.ha = o->h3a;
        qa.hc = 2;
        qa.h12 = 5;
        qa.h14 = 2;
        qa.w1c = (s32)sub_0204a05c(0x140);
        qa.w20 = (s32)sub_0204a05c(0x14);
        qa.f0 = 0;
        sub_02051330(&qa);
        sub_02052a0c(&qa, t, 0, 0x270f);
        sub_02052474(0x17, 7, &qa);
        if (qa.h12 != 0 && qa.h14 != 0) {
            sub_02051bc4(&qa);
            __clear(&qa, 0x28);
        }
        t[0] = t[1] = t[2] = t[3] = t[4] = t[5] = t[6] = t[7] = 0x18;
        t[8] = 0xffff;
        sub_0203db84(0, t);
        sub_0203db84(1, t);
    }
    v = sub_0203c5e8(sub_0203df2c(0x4b));
    qa.h4 = 2;
    qa.ha = o->h3c;
    qa.hc = 2;
    qa.h12 = 0x13;
    qa.h14 = 6;
    qa.w1c = (s32)sub_0204a05c(0xe40);
    qa.w20 = (s32)sub_0204a05c(0xe4);
    qa.f0 = 0;
    sub_02051330(&qa);
    sub_02052a0c(&qa, v, 0, 0x270f);
    sub_02052474(10, 10, &qa);
    if (qa.h12 != 0 && qa.h14 != 0) {
        sub_02051bc4(&qa);
        __clear(&qa, 0x28);
    }
    sub_020529c4();
}

/* 0x02076A5C */
s32 func_arm9_02076A5C(s32 *a, s32 *b, s32 *c)
{
    s32 t = D_02134BF0.unk0;
    if (c != 0) {
        *c = (t % 0xf00) / 64;
    }
    if (b != 0) {
        *b = (t % 0x38400) / 0xf00;
    }
    if (a != 0) {
        *a = t / 0x38400;
    }
    return t;
}

/* 0x02076B14 */
void func_arm9_02076B14(MenuTask *o)
{
    s32 a;
    s32 b;
    s32 c;
    TextWin qa;
    u16 *t;
    u16 *v;

    func_arm9_02076A5C(&a, &b, &c);
    if (o->f44 == a && o->f48 == b && o->f4c == c) {
        return;
    }
    o->f44 = a;
    o->f48 = b;
    o->f4c = c;
    sub_020529ac();
    t = sub_0204a05c(8);
    sub_0203d86c(a, 3, t, 0);
    sub_0203db84(0, t);
    t = sub_0204a05c(6);
    sub_0203d86c(b, 2, t, 1);
    sub_0203db84(1, t);
    t = sub_0204a05c(6);
    sub_0203d86c(c, 2, t, 1);
    sub_0203db84(2, t);
    v = sub_0203c5e8(sub_0203df2c(0x4c));
    qa.h4 = 2;
    qa.ha = o->h3e;
    qa.hc = 2;
    qa.h12 = 9;
    qa.h14 = 2;
    qa.w1c = -1;
    qa.w20 = -1;
    qa.f0 = 2;
    sub_02051330(&qa);
    sub_02052a0c(&qa, v, 0, 0x270f);
    sub_02052474(0x15, 0xe, &qa);
    if (qa.h12 != 0 && qa.h14 != 0) {
        sub_02051bc4(&qa);
        __clear(&qa, 0x28);
    }
    sub_020529c4();
}

/* 0x02076CB0 */
void func_arm9_02076CB0(MenuTask *o)
{
    if (o->p24[0] == 0) {
        sub_0207f84c(o->p20->gfx48, 2, 3, 3, 0x10, 1, 0xb, 0x1a, 4, 0x40, 0x20, o->h42 + 1);
    } else {
        sub_0207f84c(o->p20->gfx48, 2, 3, 3, 0x10, 1, 0x10, 0x1a, 4, 0x40, 0x20, o->h42 + 1);
    }
}

/* 0x02076D98 */
void func_arm9_02076D98(void)
{
    sub_0207ee84(3, 0x10, 0x1A, 4);
}

/* 0x02076DB4 */
void func_arm9_02076DB4(MenuTask *o)
{
    s32 i;
    s32 j;
    s32 k;

    *o->p24 = 1;
    o->w28 = sub_0202a7c4(1, *o->p24, func_arm9_02076E38);
    for (i = 0, j = 0; i < 2; i++, j += 4) {
        k = 0;
        sub_0202b93c(data_02126C88[j], data_02126C88[j + 1], data_02126C88[j + 2], data_02126C88[j + 3], k, o->w28);
    }
}

/* 0x02076E38 */
void func_arm9_02076E38(s32 a, s32 b, void *c)
{
    MenuTask *o;
    s32 r;
    s32 f;
    s16 *p;

    o = sub_02082478(data_02181C08.menuId);
    r = sub_020824b8(c);
    f = 0;
    if (a != -1) {
        p = o->p24;
        if (*p != a) {
            *p = a;
            f = 1;
        }
    }
    if (f == 1) {
        func_arm9_02076CB0(o);
    }
    if (((sub_02080abc() & 1) != 0 && sub_0208113c() == 0) || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
        sub_020677e0();
        if (o->w28 != -1) {
            sub_0202b404(o->w28);
            o->w28 = -1;
        }
        func_arm9_02076D98();
        if (*o->p24 != 0) {
            o->h1c = 0x2332;
            return;
        }
        sub_02049ae4();
        func_arm9_02077138(o, 1);
        o->h1c = 0x3f2;
        return;
    }
    if (sub_0202b828(r) != 0) {
        sub_020677e0();
        if (o->w28 != -1) {
            sub_0202b404(o->w28);
            o->w28 = -1;
        }
        func_arm9_02076D98();
        if (*o->p24 != 0) {
            o->h1c = 0x2332;
            return;
        }
        sub_02049ae4();
        func_arm9_02077138(o, 1);
        o->h1c = 0x3f2;
        return;
    }
    if ((sub_02080abc() & 2) == 0 && sub_020801a8(0, 0xa8, 0x38, 0x10) == 0) {
        return;
    }
    o->h1c = 0x2332;
}

/* 0x02076FC4 */
void func_arm9_02076FC4(MenuTask *s)
{
    sub_0207f990(s->p20->gfx0);
    sub_0207f990(s->p20->gfx30);
    sub_0207f990(s->p20->gfx18);
    sub_0207f990(s->p20->gfx48);
}

/* 0x02076FFC */
void func_arm9_02076FFC(void)
{
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x020770A4 */
void func_arm9_020770A4(void)
{
    sub_0204edbc(0, 3, 1);
    sub_0204edbc(2, 2, 0);
}

/* 0x020770CC */
void func_arm9_020770CC(void)
{
    sub_0204f208(0);
    sub_0204f208(2);
}

/* request of 0204A3A4 */
typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    u8 pad12[2];
    s32 w14;
    s16 h18;
    s16 h1a;
} Cfg_020770E4;

/* 0x020770E4 */
void func_arm9_020770E4(void)
{
    Cfg_020770E4 c;
    c.b0 = 2;
    c.h2 = 0;
    c.h4 = 0;
    c.h6 = 0;
    c.h8 = 2;
    c.ha = 0;
    c.hc = 0;
    c.he = 0x20;
    c.h10 = 2;
    c.w14 = 0;
    c.h18 = 0x20;
    c.h1a = 0x20;
    sub_0204a3a4(&c);
}

/* 0x02077138 */
void func_arm9_02077138(MenuTask *o, s32 idx)
{
    Tab6U a;
    Tab6S b;
    s32 id;
    s32 x;
    TextWin *q;
    u16 *v;

    a = *(const Tab6U *)(data_021192A8 + 6);
    b = *(const Tab6S *)(data_021192A8 + 12);
    func_arm9_020770E4();
    id = a.h[idx];
    v = sub_0203df2c(id);
    sub_020743d4(v);
    id = a.h[idx];
    if (o->p20->text.h12 != 0 && o->p20->text.h14 != 0) {
        sub_02051bc4(&o->p20->text);
        sub_0201a154(&o->p20->text, 0, 0x28);
    }
    q = &o->p20->text;
    q->h4 = 2;
    q->ha = o->h40;
    q->hc = 0;
    q->h12 = 0x1e;
    x = 2;
    switch (id) {
    case 0x2a:
    case 0x2b:
        x = 4;
        break;
    }
    q->h14 = x;
    q->w1c = -1;
    q->w20 = -1;
    q->f0 = 4;
    sub_02051330(q);
    sub_02052a0c(q, v, 0, 0x270f);
    sub_02052474(1, b.h[idx], q);
}

/* 0x0207728C: its only caller 0203F480 hands over the script thread, which it does not read */
void func_arm9_0207728C(void *thread)
{
    SaveTask *p;

    sub_02049a70();
    p = sub_02082320(func_arm9_02077334, 0x126);
    data_02181C08.saveTask = p;
    p->end = func_arm9_020772D0;
    p->h1c = 0;
    data_02181C08.result = 0;
}

/* 0x020772D0 */
void func_arm9_020772D0(void) {
    sub_0208245c();
    data_02181C08.saveTask = 0;
    sub_02049a58();
}

/* 0x020772F0 */
void func_arm9_020772F0(void)
{
}

/* 0x020772F4 */
u8 func_arm9_020772F4(void)
{
    if (data_02181C08.result == 1) {
        return 2;
    }
    if (data_02181C08.result == -1) {
        return 3;
    }
    if (data_02181C08.saveTask == 0) {
        return 1;
    }
    return 0;
}

/* 0x02077334 */
void func_arm9_02077334(void)
{
    SaveTask *p;
    s32 r;

    p = sub_0208245c();
    switch (p->h1c) {
    case 0:
        p->h1c = 10;
        break;
    case 10:
        sub_0205a928();
        sub_0205a784();
        p->h1c = p->h1c + 1;
        break;
    case 11:
        r = sub_0205a928();
        if (r != 1) {
            if (r == 0) {
                data_02181C08.result = 1;
            } else if (r == -1) {
                data_02181C08.result = -1;
            }
            sub_02007478(0, &D_02134BF0, 8);
            D_02134BF0.unk4 = 0xffff;
            p->h1c = 900;
            break;
        }
        if (sub_0205a7a4() != 0) {
            D_02134BF0.unk0 = g_021357C8.unk24C;
            D_02134BF0.unk4 = g_021357C8.map.unk0;
            D_02134BF0.unk6 = g_021357C8.unk3A28;
            p->h1c = 900;
        }
        break;
    case 900:
        func_arm9_020772F0();
        p->h1c = p->h1c + 1;
        break;
    case 901:
        sub_020823d8(p);
        break;
    }
}
