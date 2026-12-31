/* Merged source file (ms7, queue S7): ov07 0x02292078-0x022935E4, 14 functions, with the file's own data.
 * From src/ov07/func_<ADDR>.c; functions are in ROM order.
 *   .rodata 0x022A4478-0x022A4490
 *   .bss    0x022A4790-0x022A4828
 * Needs -ipa file: 022920EC writes 022A47C8 and 022A47F8 through the address of 022A4790. */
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
#include "shared/ov00.h"
#include "shared/ov07.h"

/* The task object of this screen (func_ov07_0229224C); every function below gets the same one. */
typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[8];
    u16 state;              /* 0x1c */
    u8 pad1e[2];
    s32 unk20;
    s32 unk24;
    s32 sprite28;           /* 0x28 */
    s32 sprite2c;           /* 0x2c */
    s32 unk30;
    s16 unk34;
    u8 pad36[2];
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    u16 unk4a;
    u16 unk4c;
    u8 pad4e[2];
    s32 hours;              /* 0x50 */
    s32 minutes;
    s32 seconds;
    s16 unk5c;
} Ov07Task;

/* 0x18 bytes, set up by 0207F158 / 0207F194, freed by 0207F990 */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Ov07Gfx;

/* the text block of 02051330 */
typedef struct {
    s32 f00;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    s16 f12;
    s16 f14;
    u16 f16;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
} Obj02293420;

/* the same block, with addresses at 0x1c and 0x20 (02293420 stores -1 there) */
typedef struct {
    s32 f00;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    s16 f12;
    s16 f14;
    u16 f16;
    s32 f18;
    void *f1c;
    void *f20;
    s32 f24;
} Obj022926F8;

typedef struct {
    Ov07Task *task;
    s32 handle;
} Ov07TaskRef;

const s16 data_022A4478[] = {
    72, 40, 32, 64,
    112, 40, 32, 64,
    152, 40, 32, 64,
};

/* one size: the later definition lies lower */
Ov07Gfx data_022A4810;
Ov07Gfx data_022A47F8;
Ov07Gfx data_022A4798;
Ov07Gfx data_022A47B0;
Ov07Gfx data_022A47C8;
Ov07Gfx data_022A47E0;
Ov07TaskRef data_022A4790;

void func_ov07_02292078(Ov07Task *o);
u8 func_ov07_022920CC(void);
void func_ov07_0229224C(void);
void func_ov07_022926F8(Ov07Task *s);
void func_ov07_02292A4C(Ov07Task *p);
void func_ov07_02292AB0(void);
void func_ov07_02292AC0(Ov07Task *o);
void func_ov07_02292C28(Ov07Task *p);
void func_ov07_02292C68(s32 a, s32 b, void *c);
void func_ov07_02292DD8(Ov07Task *p);
void func_ov07_022933D8(void);
void func_ov07_02293420(Ov07Task *s);
s32 func_ov07_022935C8(void);

/* 0x02292078 */
void func_ov07_02292078(Ov07Task *o)
{
    sub_0207ac54(o->sprite28);
    sub_0207ac54(o->sprite2c);
    func_ov07_02292C28(o);
    sub_0204b934(2, o->unk4a);
    sub_0204b99c(2, o->unk4c);
    o->unk5c = -1;
    sub_0204f208(2);
    sub_0204f25c(2);
}

/* 0x022920CC */
u8 func_ov07_022920CC(void)
{
    return data_022A4790.task == 0;
}

/* 0x022920EC */
void func_ov07_022920EC(void)
{
    Ov07Task *t;
    sub_0202eb88(9);
    data_022A47C8.unk0 = 0;
    data_022A47C8.unk4 = 0;
    data_022A47C8.unk8 = 0;
    data_022A47F8.unk0 = 0;
    data_022A47F8.unk4 = 0;
    data_022A47F8.unk8 = 0;
    data_022A47C8.unk0 = 0;
    data_022A47C8.unk4 = 0;
    data_022A47C8.unk8 = 0;
    data_022A47F8.unk0 = 0;
    data_022A47F8.unk4 = 0;
    data_022A47F8.unk8 = 0;
    t = sub_02082320(func_ov07_0229224C, 0x11d);
    data_022A4790.handle = sub_020824b8(t);
    data_022A4790.task = t;
    t->unk10 = 0;
    t->state = 0;
    t->unk30 = -1;
    t->unk34 = 0;
    t->unk38 = (sub_02033064() * 1000) / 397;
    t->unk3c = (func_ov00_021FAC98() * 1000) / func_ov00_021FACDC();
    t->unk40 = sub_02033b1c();
    sub_02033d10();
    t->unk44 = sub_02033d64();
    t->unk46 = sub_02033c64(0);
    t->unk48 = func_ov07_022935C8();
    sub_0204b8e4(2, 0x80);
    t->unk4a = sub_0204b8e4(2, 1);
    t->unk4c = sub_0204b90c(2, 1);
    t->hours = 0;
    t->minutes = 0;
    t->seconds = 0;
    t->unk5c = -1;
    sub_0204edbc(2, 0, 0xf);
    sub_0204ef08(2, 1, 0xf);
    func_ov07_022926F8(t);
}

/* 0x0229224C */
void func_ov07_0229224C(void) {
    Ov07Task *st;
    s32 state;
    s32 v;

    st = sub_0208245c();
    state = st->state;
    switch (state) {
    case 0:
        func_ov07_02292AC0(st);
        st->state = st->state + 1;
        break;
    case 1:
        st->sprite28 = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
        st->sprite2c = sub_0207a944(0x17f, 0xa4, 0xb0, 0xe, 0);
        sub_02067588(&st->state, 0x384, 2, 0x708, 1);
        sub_0207c034(st->sprite28, 1, -1);
        st->state = 0xa;
        break;
    case 0xa:
        break;
    case 0x2bc:
        sub_0202eb88(9);
        sub_0204b8e4(2, 0x80);
        st->unk4a = sub_0204b8e4(2, 1);
        st->unk4c = sub_0204b90c(2, 1);
        sub_0204edbc(2, 0, 0xf);
        sub_0204ef08(2, 1, 0xf);
        func_ov07_022926F8(st);
        func_ov07_02292AC0(st);
        st->state = st->state + 1;
        break;
    case 0x2bd:
        st->sprite28 = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
        st->sprite2c = sub_0207a944(0x17f, 0xa4, 0xb0, 0xe, 0);
        sub_02067588(&st->state, 0x384, 2, 0x708, 1);
        sub_0207c034(st->sprite28, 1, -1);
        st->state = 0xa;
        break;
    case 0x708:
        sub_020677e0();
        sub_0204bfa4(1);
        switch (st->unk34) {
        case 0:
            st->state = 0xed9;
            break;
        case 1:
            st->state = 0x12c1;
            break;
        case 2:
            st->state = 0xaf1;
            break;
        }
        break;
    case 0xed9:
        func_ov07_02292C28(st);
        func_ov07_02292DD8(st);
        sub_02067588(&st->state, 0xedb, 2, 0, 0);
        sub_0207c034(st->sprite28, 2, -1);
        st->state = st->state + 1;
        break;
    case 0xeda:
        break;
    case 0xedb:
        sub_0204bfa4(3);
        func_ov07_02292AC0(st);
        func_ov07_022933D8();
        sub_02067588(&st->state, 0x384, 2, 0x708, 1);
        sub_0207c034(st->sprite28, 1, -1);
        st->state = 0xa;
        break;
    case 0x12c1:
        func_ov07_02292078(st);
        func_ov07_02292A4C(st);
        func_ov07_02292AB0();
        st->state = st->state + 1;
        break;
    case 0x12c2:
        st->state = state + 1;
        sub_02035a2c();
        break;
    case 0x12c3:
        if (sub_02035e48() == 0) {
            st->state = 0x2bc;
        }
        break;
    case 0xaf1:
        func_ov07_02292078(st);
        func_ov07_02292A4C(st);
        func_ov07_02292AB0();
        st->state = st->state + 1;
        break;
    case 0xaf2:
        func_ov07_0229DE7C();
        st->state = st->state + 1;
        break;
    case 0xaf3:
        if (func_ov07_0229DC28() == 1) {
            st->state = 0x2bc;
        }
        break;
    case 0x384:
        sub_0204bfa4(3);
        st->state = st->state + 1;
        break;
    case 0x385:
        func_ov07_02292078(st);
        func_ov07_02292A4C(st);
        func_ov07_02292AB0();
        st->state = st->state + 1;
        break;
    case 0x386:
        sub_020823d8(st);
        data_022A4790.task = 0;
        data_022A4790.handle = -1;
        return;
    default:
        break;
    }
    func_ov07_02293420(st);
}

/* 0x022926F8 */
void func_ov07_022926F8(Ov07Task *s)
{
    Obj022926F8 o;
    u16 *t;
    u16 *r;

    sub_0207f194(&data_022A4798, 0x59, 0, 0);
    sub_0207f158(&data_022A4810, 0x59, 0, 0);
    s->unk20 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    s->unk24 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    sub_0207f194(&data_022A47B0, 0x86, 1, 2);
    sub_0207f158(&data_022A47C8, 0x88, 1, 2);
    sub_0207f158(&data_022A47F8, 0x8a, 2, 2);
    sub_0204b99c(2, s->unk4c);
    s->unk4c = sub_0204b90c(2, 1);
    sub_020529ac();
    o.f04 = 2;
    o.f0a = sub_0204b90c(2, 0xa);
    o.f0c = 2;
    o.f12 = 5;
    o.f14 = 2;
    o.f1c = sub_0204a05c(0x140);
    o.f20 = sub_0204a05c(0x14);
    o.f00 = 1;
    sub_02051330(&o);
    sub_02052e08(&o, (u16 *)g_021357C8.name);
    sub_02052474(0x17, 7, &o);
    if (o.f12 != 0 && o.f14 != 0) {
        sub_02051bc4(&o);
        __builtin__clear(&o, sizeof(o));
    }
    t = sub_0203de28(g_021357C8.unk3A28);
    sub_0203db84(0, t);
    t = sub_0203441c(g_021357C8.map.unk0);
    sub_0203db84(1, t);
    r = sub_0204a05c(0xe);
    sub_0203d86c(g_021357C8.unk3A2C, 6, r, 0);
    sub_0203db84(2, r);
    t = sub_0203c5e8(sub_0203df2c(0x4b));
    o.f04 = 2;
    o.f0a = sub_0204b90c(2, 0x130);
    o.f0c = 2;
    o.f12 = 0x13;
    o.f14 = 8;
    o.f1c = sub_0204a05c(0x1300);
    o.f20 = sub_0204a05c(0x130);
    o.f00 = 1;
    sub_02051330(&o);
    sub_02052e08(&o, t);
    sub_02052474(0xa, 0xa, &o);
    if (o.f12 != 0 && o.f14 != 0) {
        sub_02051bc4(&o);
        __builtin__clear(&o, sizeof(o));
    }
    sub_020529c4();
    s->unk5c = sub_0204b90c(2, 0x12);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}

/* 0x02292A4C */
void func_ov07_02292A4C(Ov07Task *p)
{
    sub_0204d444(p->unk20);
    sub_0204d430(p->unk24);
    sub_0207f990(&data_022A4798);
    sub_0207f990(&data_022A4810);
    sub_0207f990(&data_022A47B0);
    sub_0207f990(&data_022A47C8);
    sub_0207f990(&data_022A47E0);
    sub_0207f990(&data_022A47F8);
}

/* 0x02292AB0 */
void func_ov07_02292AB0(void)
{
    sub_0202de40();
    sub_0202de5c();
}

/* 0x02292AC0 */
void func_ov07_02292AC0(Ov07Task *o)
{
    s32 i;
    s32 j;
    o->unk30 = sub_0202a7c4(0x20, o->unk34, func_ov07_02292C68);
    i = 0;
    j = 0;
    do {
        sub_0202b93c(data_022A4478[j], data_022A4478[j + 1], data_022A4478[j + 2], data_022A4478[j + 3], 0, o->unk30);
        i++;
        j += 4;
    } while (i < 3);
    sub_0207a6a4(0x1fb, 0x20, 0x38, 0, 0, 0);
    sub_0207c034(0, 0, -1);
    sub_0207a6a4(0x1fb, 0x70, 0x20, 0, 0, 1);
    sub_0207c034(1, 2, -1);
    sub_0207a6a4(0x1fb, 0xa0, 0x38, 0, 0, 2);
    sub_0207c034(2, 4, -1);
    switch (o->unk34) {
    case 0:
        sub_0207c034(0, 1, -1);
        break;
    case 1:
        sub_0207c034(1, 3, -1);
        break;
    case 2:
        sub_0207c034(2, 5, -1);
        break;
    }
}

/* 0x02292C28 */
void func_ov07_02292C28(Ov07Task *p)
{
    if (p->unk30 != -1) {
        sub_0202b404(p->unk30);
        p->unk30 = -1;
    }
    sub_0207ac54(0);
    sub_0207ac54(1);
    sub_0207ac54(2);
}

/* 0x02292C68 */
void func_ov07_02292C68(s32 a, s32 b, void *c)
{
    s32 ch;
    Ov07Task *r;
    s32 h;
    r = sub_02082478(data_022A4790.handle);
    h = sub_020824b8(c);
    ch = 0;
    if ((sub_02080abc() & 1) != 0 && sub_0208113c() == 0) {
        r->state = 0x708;
    } else if (sub_0202b828(h) != 0) {
        r->state = 0x708;
    }
    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        sub_0208118c();
        sub_0208119c();
    }
    switch (a) {
    case 0:
        if (r->unk34 != a) {
            r->unk34 = a;
            ch = 1;
        }
        break;
    case 1:
        if (r->unk34 != a) {
            r->unk34 = a;
            ch = 1;
        }
        break;
    case 2:
        if (r->unk34 != a) {
            r->unk34 = a;
            ch = 1;
        }
        break;
    }
    if (ch != 1) return;
    sub_0207c034(0, 0, -1);
    sub_0207c034(1, 2, -1);
    sub_0207c034(2, 4, -1);
    switch (r->unk34) {
    case 0:
        sub_0207c034(0, 1, -1);
        break;
    case 1:
        sub_0207c034(1, 3, -1);
        break;
    case 2:
        sub_0207c034(2, 5, -1);
        break;
    }
}

/* 0x02292DD8 */
void func_ov07_02292DD8(Ov07Task *p)
{
    s32 st[10];
    u16 *r4;

    sub_0207f990(&data_022A47C8);
    sub_0207f990(&data_022A47F8);
    sub_0207f158(&data_022A47C8, 0x8c, 1, 5);
    sub_0204b934(2, p->unk4a);
    p->unk4a = sub_0204b8e4(2, 1);
    sub_020529ac();
    r4 = sub_0204a05c(0xe);
    sub_0203d86c(p->unk38 / 10, 3, r4, 1);
    r4[3] = 0x12;
    sub_0203d86c(p->unk38 % 10, 1, r4 + 4, 3);
    *(s16 *)((u8 *)st + 4) = 2;
    *(s16 *)((u8 *)st + 0xa) = sub_0204b8e4(2, 0xc);
    *(s16 *)((u8 *)st + 0xc) = 2;
    *(s16 *)((u8 *)st + 0x14) = 2;
    *(s16 *)((u8 *)st + 0x12) = 6;
    *(u32 *)((u8 *)st + 0x1c) = (u32)sub_0204a05c(0x180);
    *(u32 *)((u8 *)st + 0x20) = (u32)sub_0204a05c(0x18);
    *(u32 *)st = 0xa;
    sub_02051330((u8 *)st);
    sub_02052a0c((u8 *)st, r4, 0, 0x270f);
    sub_02052474(0x18, 2, st);
    if (*(s16 *)((u8 *)st + 0x12) != 0 && *(s16 *)((u8 *)st + 0x14) != 0) {
        sub_02051bc4((u8 *)st);
        __builtin__clear(st, 0x28);
    }

    r4 = sub_0204a05c(0xe);
    sub_0203d86c(p->unk3c / 10, 3, r4, 1);
    r4[3] = 0x12;
    sub_0203d86c(p->unk3c % 10, 1, r4 + 4, 3);
    *(s16 *)((u8 *)st + 4) = 2;
    *(s16 *)((u8 *)st + 0xa) = sub_0204b8e4(2, 0xc);
    *(s16 *)((u8 *)st + 0xc) = 2;
    *(s16 *)((u8 *)st + 0x14) = 2;
    *(s16 *)((u8 *)st + 0x12) = 6;
    *(u32 *)((u8 *)st + 0x1c) = (u32)sub_0204a05c(0x180);
    *(u32 *)((u8 *)st + 0x20) = (u32)sub_0204a05c(0x18);
    *(u32 *)st = 0xa;
    sub_02051330((u8 *)st);
    sub_02052a0c((u8 *)st, r4, 0, 0x270f);
    sub_02052474(0x18, 5, (u8 *)st);
    if (*(s16 *)((u8 *)st + 0x12) != 0 && *(s16 *)((u8 *)st + 0x14) != 0) {
        sub_02051bc4((u8 *)st);
        __builtin__clear(st, 0x28);
    }

    r4 = sub_0204a05c(0xe);
    sub_0203d86c(p->unk40, 5, r4, 0);
    r4[5] = 0xffff;
    *(s16 *)((u8 *)st + 4) = 2;
    *(s16 *)((u8 *)st + 0xa) = sub_0204b8e4(2, 0xc);
    *(s16 *)((u8 *)st + 0xc) = 2;
    *(s16 *)((u8 *)st + 0x14) = 2;
    *(s16 *)((u8 *)st + 0x12) = 6;
    *(u32 *)((u8 *)st + 0x1c) = (u32)sub_0204a05c(0x180);
    *(u32 *)((u8 *)st + 0x20) = (u32)sub_0204a05c(0x18);
    *(u32 *)st = 0xa;
    sub_02051330((u8 *)st);
    sub_02052a0c((u8 *)st, r4, 0, 0x270f);
    sub_02052474(0x18, 8, (u8 *)st);
    if (*(s16 *)((u8 *)st + 0x12) != 0 && *(s16 *)((u8 *)st + 0x14) != 0) {
        sub_02051bc4((u8 *)st);
        __builtin__clear(st, 0x28);
    }

    r4 = sub_0204a05c(0xa);
    sub_0203d86c(p->unk46, 4, r4, 0);
    *(s16 *)((u8 *)st + 4) = 2;
    *(s16 *)((u8 *)st + 0xa) = sub_0204b8e4(2, 8);
    *(s16 *)((u8 *)st + 0xc) = 2;
    *(s16 *)((u8 *)st + 0x14) = 2;
    *(s16 *)((u8 *)st + 0x12) = 4;
    *(u32 *)((u8 *)st + 0x1c) = (u32)sub_0204a05c(0x100);
    *(u32 *)((u8 *)st + 0x20) = (u32)sub_0204a05c(0x10);
    *(u32 *)st = 0xa;
    sub_02051330((u8 *)st);
    sub_02052a0c((u8 *)st, r4, 0, 0x270f);
    sub_02052474(0x1a, 0xb, (u8 *)st);
    if (*(s16 *)((u8 *)st + 0x12) != 0 && *(s16 *)((u8 *)st + 0x14) != 0) {
        sub_02051bc4((u8 *)st);
        __builtin__clear(st, 0x28);
    }

    r4 = sub_0204a05c(0xa);
    r4[0] = 0x2b;
    r4[1] = 0x35;
    sub_0203d86c(p->unk44, 2, r4 + 2, 0);
    *(s16 *)((u8 *)st + 4) = 2;
    *(s16 *)((u8 *)st + 0xa) = sub_0204b8e4(2, 8);
    *(s16 *)((u8 *)st + 0xc) = 2;
    *(s16 *)((u8 *)st + 0x14) = 2;
    *(s16 *)((u8 *)st + 0x12) = 4;
    *(u32 *)((u8 *)st + 0x1c) = (u32)sub_0204a05c(0x100);
    *(u32 *)((u8 *)st + 0x20) = (u32)sub_0204a05c(0x10);
    *(u32 *)st = 0xa;
    sub_02051330((u8 *)st);
    sub_02052a0c((u8 *)st, r4, 0, 0x270f);
    sub_02052474(0x1a, 0xe, (u8 *)st);
    if (*(s16 *)((u8 *)st + 0x12) != 0 && *(s16 *)((u8 *)st + 0x14) != 0) {
        sub_02051bc4((u8 *)st);
        __builtin__clear(st, 0x28);
    }

    r4 = sub_0204a05c(8);
    sub_0203d86c(p->unk48, 2, r4, 0);
    r4[2] = 0xffff;
    *(s16 *)((u8 *)st + 4) = 2;
    *(s16 *)((u8 *)st + 0xa) = sub_0204b8e4(2, 6);
    *(s16 *)((u8 *)st + 0xc) = 2;
    *(s16 *)((u8 *)st + 0x14) = 2;
    *(s16 *)((u8 *)st + 0x12) = 3;
    *(u32 *)((u8 *)st + 0x1c) = (u32)sub_0204a05c(0xc0);
    *(u32 *)((u8 *)st + 0x20) = (u32)sub_0204a05c(0xc);
    *(u32 *)st = 8;
    sub_02051330((u8 *)st);
    sub_02052a0c((u8 *)st, r4, 0, 0x270f);
    sub_02052474(0x1b, 0x11, (u8 *)st);
    if (*(s16 *)((u8 *)st + 0x12) != 0 && *(s16 *)((u8 *)st + 0x14) != 0) {
        sub_02051bc4((u8 *)st);
        __builtin__clear(st, 0x28);
    }
    sub_020529c4();
}

/* 0x022933D8 */
void func_ov07_022933D8(void)
{
    sub_0207f990(&data_022A47C8);
    sub_0207f990(&data_022A47F8);
    sub_0207f158(&data_022A47C8, 0x88, 1, 2);
    sub_0207f158(&data_022A47F8, 0x8a, 2, 2);
}

/* 0x02293420 */
void func_ov07_02293420(Ov07Task *s)
{
    Obj02293420 o;
    s32 a;
    s32 b;
    s32 c;
    u16 *t;
    s32 r;

    if (s->unk5c == -1) {
        return;
    }
    sub_02033f00(&a, &b, &c);
    if (s->hours == a && s->minutes == b && s->seconds == c) {
        return;
    }
    s->hours = a;
    s->minutes = b;
    s->seconds = c;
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
    t = sub_0203c5e8(sub_0203df2c(0x4c));
    o.f04 = 2;
    o.f0a = s->unk5c;
    o.f12 = 9;
    o.f1c = -1;
    o.f20 = -1;
    o.f00 = 3;
    o.f0c = 2;
    o.f14 = 2;
    sub_02051330(&o);
    sub_02052e94(&o, t);
    sub_02052474(0x15, 0xe, &o);
    if (o.f12 != 0 && o.f14 != 0) {
        sub_02051bc4(&o);
        __builtin__clear(&o, sizeof(o));
    }
    sub_020529c4();
}

/* 0x022935C8 */
s32 func_ov07_022935C8(void)
{
    s32 r = sub_020dca74(g_021357C8.unk20);
    return (s16)r;
}
