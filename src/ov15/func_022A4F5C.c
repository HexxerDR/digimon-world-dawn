#include "types.h"

typedef struct Ov15Ctl {
    u8 pad00[0x1c];
    s32 f1c;
    u8 pad20[4];
    s16 f24;
    s16 f26;
    s16 f28;
    s16 f2a;
    u16 h2c;
    u16 h2e;
    u8 pad30[2];
    u8 b32;
    u8 pad33;
    u8 b34;
    u8 b35;
    s8 b36;
    s8 pad37;
    s32 f38;
    s8 b3c;
    s8 pad3d;
    s16 h3e;
    s16 h40;
    s16 h42;
    s16 h44;
} Ov15Ctl;

typedef struct Ov15Ent {
    u8 pad0[2];
    s8 a2;
    s8 a3;
    s8 a4;
    s8 a5;
    s8 a6;
    s8 a7;
    s8 a8;
    s8 a9;
    u8 a10;
    u8 pad0b;
    s16 h0c;
    s16 h0e;
} Ov15Ent;

typedef struct Ov15R {
    u8 pad0[0xe];
    s16 x0e;
    s16 x10;
    s16 x12;
    s16 x14;
} Ov15R;

typedef struct Ov15Pk {
    s16 w24;
    u8 pad26[2];
    s32 w28;
    s32 w2c;
    u8 b30;
    u8 pad31[3];
    s32 w34;
    s32 w38;
    s32 w3c;
    s32 w40;
    u16 h44;
    u16 h46;
    u16 h48;
    u16 h4a;
    u16 h4c;
    u8 pad4e[2];
    s32 w50;
} Ov15Pk;

typedef struct Ov15Q4 {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} Ov15Q4;

extern s8 data_022A5740[];
extern s8 data_022A5638[];
extern s8 data_022A5540[];

void *sub_0208245c(void);
void sub_0204e848(s32, s32);
void sub_0204ef08(s32, s32, s32);
u8 sub_0204e95c(s32, s32, s8);
u8 sub_0204f510(void *);
void sub_0204fc2c(u8, s32, s32, s32, s32);
s32 sub_0204fc64(u8);
void sub_0203ebc4(u8);
Ov15R *sub_0204fbdc(u8);
void sub_0204ff5c(u8, u8, Ov15Q4, s32, s32);
s32 sub_0203d354(s32, s32);
s32 sub_0203d40c(s32);
void sub_0203d3dc(void);
s32 sub_0203bfac(s16);
void sub_0203d43c(void);
s32 sub_0203d440(s16);
void sub_0203d524(void);
s32 sub_0203db14(s32);
void func_02051A04_a(u8, s32, s16, s32, s16, s32, s32, u8, s32, s32, u16);
s32 sub_0202e4f8(s32, s32, s32, u16, s32, s32, s32, s16);
s32 sub_0202a7c4(s32, s16, s32);
void sub_0202b93c(s32, s32, s32, s32, s32, s32);
void sub_0202b404(s32);
void sub_0207ad14(s32);
void sub_0203e8ec(s32, s16);
void sub_020823d8(void *);

void func_ov15_022A4F5C(void)
{
    Ov15Ctl *o;
    Ov15Ent *e;
    s32 i;
    Ov15R *r8;
    Ov15Pk pk;
    Ov15Q4 q4;
    s32 r4;

    o = (Ov15Ctl *)sub_0208245c();
    e = (Ov15Ent *)(data_022A5740 + ((u16)o->h2c << 4));

    switch (o->f1c) {
    case 0:
        sub_0204e848(1, 0);
        sub_0204ef08(2, -1, 0xf);
        o->b34 = sub_0204e95c(e->h0c, -1, 0xe);
        pk.w24 = 3;
        pk.w28 = o->f28;
        pk.w2c = o->f2a - 0x18;
        pk.b30 = o->b34;
        pk.w34 = e->a2;
        pk.w38 = e->a3;
        pk.w3c = e->a4;
        pk.w40 = e->a5;
        pk.h44 = 0;
        pk.h46 = 0;
        pk.h48 = 0xffff;
        pk.h4a = e->a4 * e->a5;
        pk.h4c = 0xffff;
        pk.w50 = 0;
        o->b35 = sub_0204f510(&pk);
        sub_0204fc2c(o->b35, o->f28, o->f2a, 0, 3);
        o->f1c++;
        return;

    case 1:
        if (sub_0204fc64(o->b35) != 0) return;
        sub_0203ebc4(o->b32);
        o->f1c = 0x12c;
        return;

    case 0x1f4:
        r8 = sub_0204fbdc(o->b35);
        q4.a = e->a2;
        q4.b = e->a3;
        q4.c = e->a4;
        q4.d = e->a5;
        sub_0204ff5c(o->b35, o->b34, q4, 0, 0);
        if (e->h0e != -1) {
            sub_0203d354(e->h0e, -1);
            r4 = sub_0203d40c(o->f24);
            sub_0203d3dc();
        } else {
            if (o->f24 < 0x2710) {
                r4 = sub_0203bfac(o->f24);
            } else {
                sub_0203d43c();
                r4 = sub_0203d440((s16)(o->f24 - 0x2710));
                sub_0203d524();
            }
        }
        o->b36 = sub_0203db14(r4);
        func_02051A04_a(o->b35, e->a6, e->a7, e->a8, e->a9, r4, 0, 0xe, e->a10, 2, 0);
        if (o->h2e & 5) {
            if (o->h2e & 1) {
                o->h3e = sub_0202e4f8(0x15d, (s16)((r8->x0e + r8->x12 / 2) << 3), (s16)((r8->x10 + r8->x14 - 1) << 3), 0, 0, 0, 0, 1);
                o->h40 = -1;
                o->f38 = sub_0202a7c4(0, o->f26, (s32)data_022A5638);
                sub_0202b93c(r8->x0e << 3, r8->x10 << 3, e->a4 << 3, e->a5 << 3, 0, o->f38);
            }
        } else {
            o->h42 = (s16)((r8->x0e + e->a6) << 3);
            o->h44 = (s16)((o->f26 + (r8->x10 + e->a7)) << 3);
            o->h3e = sub_0202e4f8(0x15f, o->h42, o->h44, 0, 0, 0, 0, 0);
            o->h40 = sub_0202e4f8(0x15f, o->h42 + (r8->x12 << 3) - 14, o->h44, 0, 0, 0, 0, 2);
            o->f38 = sub_0202a7c4(0, o->f26, (s32)data_022A5540);
            for (i = 0; i < o->b36; i++) {
                sub_0202b93c(r8->x0e << 3, (r8->x10 + e->a7 + i * 2) << 3, e->a4 << 3, 0x10, 0, o->f38);
            }
        }
        o->b3c = -1;
        o->f1c = 0x258;
        return;

    case 0x258:
        if (o->b3c == -1) return;
        sub_0203e8ec(0xffff801f, o->b3c);
        sub_0202b404(o->f38);
        if (o->h3e != -1) sub_0207ad14(o->h3e);
        if (o->h40 != -1) sub_0207ad14(o->h40);
        o->f1c = 0x2bc;
        return;

    case 0x12c:
        return;

    case 0x2bc:
        sub_0203ebc4(o->b32);
        o->f1c = 0x12c;
        return;

    case 0x2710:
        sub_0204fc2c(o->b35, o->f28, o->f2a - 0x18, 0, 3);
        o->f1c++;
        return;

    case 0x2711:
        if (sub_0204fc64(o->b35) != 0) return;
        sub_020823d8(o);
        return;

    default:
        return;
    }
}
