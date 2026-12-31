#include "types.h"

typedef struct BigEntB {
    u8 kind;
    u8 p1;
    s16 f02;
    s16 f04;
    void *f08;
    s16 f0c;
    s16 f0e;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} BigEntB;

typedef struct BigEntA {
    u8 kind;
    u8 p1;
    s16 f02;
    s16 f04;
    void *f08;
    s16 f0c;
    s16 f0e;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1a;
} BigEntA;

typedef struct BigSub {
    u32 f00;
    s16 f04;
    u8 pad06[4];
    s16 f0a;
    s16 f0c;
    u8 pad0e[4];
    s16 f12;
    s16 f14;
    u8 pad16[6];
    void *f1c;
    void *f20;
    u8 pad24[4];
} BigSub;

typedef struct BigHolder {
    u8 pad0[0x7c];
    BigSub s1;
    u8 pad1[0x28];
    BigSub s2;
} BigHolder;

typedef struct BigCtx {
    u8 pad0[0x1c];
    BigHolder *h;
    u8 pad1[8];
    u8 kind;
} BigCtx;

void sub_02032EAC(s16);
void *sub_02032AE4(void);
void sub_02032EFC(s16);
void sub_0203AC78(s32, void *);
void sub_0203B7F0(s32, void *);
void sub_020529AC(void);
void sub_020529C4(void);
void sub_0204FE74(u8, s16, s16, s32, s32, s32);
void sub_02051BC4(u8 *);
void sub_0201A154(u8 *, s32, s32);
void *sub_0204A05C(u32);
void sub_0203D86C(u32, u32, u8 *, s32);
void sub_02051330(void *);
s32 sub_02052A0C(void *, s32, u16, s32);
void sub_020525B0(void *, s32, s32, u8);
u8 *sub_0203441C(s32);

/* The save data, 0x7B2C bytes. */
typedef struct {
    u8 pad0[0x244];
    u32 w244;           /* 0x244 */
    u8 pad248[0x5458 - 0x248];
    u16 map;            /* 0x5458 */
    u8 pad545a[0x7b2c - 0x545a];
} SaveData;

extern SaveData g_arm9_021357C8;

void func_arm9_0203A6B8(BigCtx *ctx)
{
    BigEntA a;
    BigEntB b;
    void *p;
    void *t;
    BigHolder *h;
    u8 *q;
    BigSub *s;

    a.kind = ctx->kind;
    a.f12 = 0xe;
    a.f16 = 2;
    a.f1a = 1;
    a.f14 = 2;
    sub_02032EAC(0);
    p = sub_02032AE4();
    if (p != 0) {
        a.f08 = p;
        a.f02 = 1;
        a.f04 = 3;
        a.f0c = 0;
        a.f0e = 1;
        a.f10 = 2;
        a.f18 = 0;
        sub_0203AC78(0, &a);
    }

    sub_02032EAC(1);
    p = sub_02032AE4();
    if (p != 0) {
        a.f08 = p;
        a.f02 = 1;
        a.f04 = 8;
        a.f0c = 3;
        a.f0e = 4;
        a.f10 = 5;
        a.f18 = 0x29;
        sub_0203AC78(1, &a);
    }

    sub_02032EAC(2);
    p = sub_02032AE4();
    if (p != 0) {
        a.f08 = p;
        a.f02 = 1;
        a.f04 = 0xd;
        a.f0c = 6;
        a.f0e = 7;
        a.f10 = 8;
        a.f18 = 0x52;
        sub_0203AC78(2, &a);
    }

    b.kind = ctx->kind;
    b.f0e = 0xe;
    b.f12 = 2;
    b.f16 = 1;
    b.f10 = 2;
    sub_02032EFC(0);
    p = sub_02032AE4();
    if (p != 0) {
        b.f08 = p;
        b.f02 = 0x15;
        b.f04 = 6;
        b.f0c = 0;
        b.f14 = 0x7b;
        sub_0203B7F0(0, &b);
    }

    sub_02032EFC(1);
    p = sub_02032AE4();
    if (p != 0) {
        b.f08 = p;
        b.f02 = 0x15;
        b.f04 = 9;
        b.f0c = 3;
        b.f14 = 0x92;
        sub_0203B7F0(1, &b);
    }

    sub_02032EFC(2);
    p = sub_02032AE4();
    if (p != 0) {
        b.f08 = p;
        b.f02 = 0x15;
        b.f04 = 0xc;
        b.f0c = 6;
        b.f14 = 0xa9;
        sub_0203B7F0(2, &b);
    }

    sub_020529AC();
    sub_0204FE74(ctx->kind, 4, 0x13, 7, 2, 0);

    if (ctx->h->s1.f12 != 0 && ctx->h->s1.f14 != 0) {
        sub_02051BC4((u8 *)&ctx->h->s1);
        sub_0201A154((u8 *)&ctx->h->s1, 0, 0x28);
    }

    t = sub_0204A05C(0x10);
    sub_0203D86C(g_arm9_021357C8.w244, 7, (u8 *)t, 0);

    h = ctx->h;
    h->s1.f04 = 2;
    h->s1.f0a = 0xc1;
    h->s1.f0c = 2;
    h->s1.f12 = 7;
    h->s1.f14 = 2;
    h->s1.f1c = sub_0204A05C(0x1c0);
    h->s1.f20 = sub_0204A05C(0x1c);
    h->s1.f00 = 0xb;
    sub_02051330(&h->s1);
    sub_02052A0C(&h->s1, (s32)t, 0, 0x270f);
    sub_020525B0(&h->s1, 4, 0x13, ctx->kind);

    sub_0204FE74(ctx->kind, 0x16, 0x15, 9, 2, 0);

    if (ctx->h->s2.f12 != 0 && ctx->h->s2.f14 != 0) {
        sub_02051BC4((u8 *)&ctx->h->s2);
        sub_0201A154((u8 *)&ctx->h->s2, 0, 0x28);
    }

    q = sub_0203441C(g_arm9_021357C8.map);

    s = &ctx->h->s2;
    s->f04 = 2;
    s->f0a = 0xe1;
    s->f0c = 2;
    s->f12 = 9;
    s->f14 = 2;
    s->f1c = sub_0204A05C((s->f12 * s->f14) << 5);
    s->f20 = sub_0204A05C((s->f12 * s->f14) << 1);
    s->f00 = 1;
    sub_02051330(s);
    sub_02052A0C(s, (s32)q, 0, 0x270f);
    sub_020525B0(s, 0x16, 0x15, ctx->kind);

    sub_020529C4();
}
