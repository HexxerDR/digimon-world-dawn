#include "types.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x12];
    u8 b1a;
    u8 pad1b[0x21];
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
    s16 h48;
    s16 h4a;
    s16 h4c;
    s16 h4e;
    u8 pad50[2];
    s16 h52;
    u8 pad54[0x22];
    s16 h76;
} Src0206A208;

typedef struct {
    u32 w0;
    s16 h4;
    u8 pad6[4];
    s16 ha;
    u16 hc;
    u8 pade[4];
    s16 h12;
    s16 h14;
    u8 pad16[6];
    void *w1c;
    void *w20;
    u8 pad24[4];
} Slot0206A208;

typedef struct {
    u8 b0;
    u8 b1;
    s16 x2;
    s16 x4;
    s16 x6;
    s16 x8;
    u8 pada[2];
    Src0206A208 *src;
    s32 w10[4];
    u8 pad20[0xa];
    u16 h2a;
    u16 h2c;
    u16 h2e;
    u16 h30;
    u16 h32;
    s16 h34;
    s16 h36;
    u16 h38;
    u16 h3a;
    u8 pad3c[4];
    u8 m40[0xa4];
    u8 me4[0xa4];
    Slot0206A208 s[9];
    u8 b2f0;
    u8 pad2f1[3];
} P0206A208;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} Obj0206A208;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Pos0206A208;

extern P0206A208 g_arm9_0218099C[];
extern void sub_0207c250(s32, s32);
extern void sub_0207c21c(s32, s32);
extern void sub_0207c2bc(s32, s32);
extern void sub_0207c284(s32, s32);
extern Obj0206A208 *sub_0207c338(s32);
extern Obj0206A208 *sub_0207c2f4(s32);
extern Pos0206A208 *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_020533b4(void *, s32, s32, u8);
extern void sub_02051BC4(void *);
extern void sub_0201A154(void *, s32, s32);
extern void *sub_0204a05c(u32);
extern void sub_0203d86c(u32, u32, u8 *, s32);
extern void sub_02051330(void *);
extern void sub_0205215C(void *, u16);
extern s32 sub_02052A0C(void *, s32, u16, s32);
extern void sub_020525B0(void *, s32, s32, u8);
extern void sub_020334f8(u8, u16);
extern void sub_02033688(s32, u16);
extern void sub_020334cc(u8, u16);
extern void sub_0203365c(s32, u16);
extern s32 sub_020743d4(void *);
extern void sub_02074534(u16);
extern void sub_02074574(u16);

void func_arm9_0206A208(void)
{
    s32 i;
    P0206A208 *p;
    s32 j;
    Obj0206A208 *o;
    Pos0206A208 *q;
    u8 *buf;
    Slot0206A208 *b;
    Src0206A208 *src;
    s32 w;

    p = g_arm9_0218099C;
    for (i = 0; i < 2; i++, p++) {
        if ((p->b1 & 1) == 0) {
            continue;
        }
        if (p->src == 0) {
            if (p->h3a & 1) {
                for (j = 0; j < 4; j++) {
                    sub_0207c250(p->w10[j], 0x10);
                }
            } else {
                for (j = 0; j < 4; j++) {
                    sub_0207c21c(p->w10[j], 0x10);
                }
            }
        } else {
            if (p->h3a & 1) {
                for (j = 0; j < 4; j++) {
                    sub_0207c2bc(p->w10[j], 0x10);
                }
            } else {
                for (j = 0; j < 4; j++) {
                    sub_0207c284(p->w10[j], 0x10);
                }
            }
        }

        if (p->b0 == 0xff) {
            o = (p->h3a & 1) ? sub_0207c338(p->w10[0]) : sub_0207c2f4(p->w10[0]);
            if (o != 0) {
                o->h2 = p->x2 << 3;
                o->h6 = p->x4 << 3;
            }
            o = (p->h3a & 1) ? sub_0207c338(p->w10[1]) : sub_0207c2f4(p->w10[1]);
            if (o != 0) {
                o->h2 = p->x2 << 3;
                o->h6 = (p->x4 - 5) << 3;
            }
            o = (p->h3a & 1) ? sub_0207c338(p->w10[2]) : sub_0207c2f4(p->w10[2]);
            if (o != 0) {
                o->h2 = (p->x2 + 9) << 3;
                o->h6 = (p->x4 - 2) << 3;
            }
            o = (p->h3a & 1) ? sub_0207c338(p->w10[3]) : sub_0207c2f4(p->w10[3]);
            if (o != 0) {
                o->h2 = (p->x2 + 9) << 3;
                o->h6 = (p->x4 - 2) << 3;
            }
        } else {
            q = sub_0204fbdc(p->b0);
            o = (p->h3a & 1) ? sub_0207c338(p->w10[0]) : sub_0207c2f4(p->w10[0]);
            if (o != 0) {
                o->h2 = (q->he + p->x2) << 3;
                o->h6 = (q->h10 + p->x4) << 3;
            }
            o = (p->h3a & 1) ? sub_0207c338(p->w10[1]) : sub_0207c2f4(p->w10[1]);
            if (o != 0) {
                o->h2 = (q->he + p->x2) << 3;
                o->h6 = (q->h10 + (p->x4 - 5)) << 3;
            }
            o = (p->h3a & 1) ? sub_0207c338(p->w10[2]) : sub_0207c2f4(p->w10[2]);
            if (o != 0) {
                o->h2 = (q->he + (p->x2 + 9)) << 3;
                o->h6 = (q->h10 + (p->x4 - 2)) << 3;
            }
            o = (p->h3a & 1) ? sub_0207c338(p->w10[3]) : sub_0207c2f4(p->w10[3]);
            if (o != 0) {
                o->h2 = (q->he + (p->x2 + 9)) << 3;
                o->h6 = (q->h10 + (p->x4 - 2)) << 3;
            }
        }

        if ((p->b1 & 2) == 0) {
            continue;
        }
        p->b1 &= ~2;
        sub_0204fe74(p->b0, p->x6, p->x8, 0xe, 5, 0);
        sub_0204fe74(p->b0, p->x2, p->x4, 0xa, 0xa, 0);
        if (p->src == 0) {
            sub_0204ff40(p->b0);
            continue;
        }
        sub_020533b4(p->m40, p->x2 + 2, p->x4 - 2, p->b0);
        sub_020533b4(p->me4, p->x2 + 9, p->x4 - 2, p->b0);

        if (p->s[6].h12 != 0 && p->s[6].h14 != 0) {
            sub_02051BC4(&p->s[6]);
            sub_0201A154(&p->s[6], 0, 0x28);
        }
        buf = sub_0204a05c(0x14);
        sub_0203d86c(p->src->w3c, 4, buf, 0);
        *(u16 *)(buf + 8) = 0xb;
        sub_0203d86c(p->src->w40, 4, buf + 0xa, 0);
        b = &p->s[6];
        b->h4 = p->h34;
        b->ha = p->h36 + 0x43;
        b->hc = 4;
        b->h12 = 7;
        b->h14 = 1;
        b->w1c = sub_0204a05c(0xe0);
        b->w20 = sub_0204a05c(0xe);
        b->w0 = p->h3a;
        sub_02051330(b);
        sub_0205215C(b, 5);
        sub_02052A0C(b, (s32)buf, 0, 0x270f);
        sub_020525B0(b, p->x2, p->x4 - 1, p->b0);

        if (p->s[7].h12 != 0 && p->s[7].h14 != 0) {
            sub_02051BC4(&p->s[7]);
            sub_0201A154(&p->s[7], 0, 0x28);
        }
        buf = sub_0204a05c(0x14);
        sub_0203d86c(p->src->h44, 4, buf, 0);
        *(u16 *)(buf + 8) = 0xb;
        sub_0203d86c(p->src->h46, 4, buf + 0xa, 0);
        b = &p->s[7];
        b->h4 = p->h34;
        b->ha = p->h36 + 0x4a;
        b->hc = 4;
        b->h12 = 7;
        b->h14 = 1;
        b->w1c = sub_0204a05c(0xe0);
        b->w20 = sub_0204a05c(0xe);
        b->w0 = p->h3a;
        sub_02051330(b);
        sub_0205215C(b, 5);
        sub_02052A0C(b, (s32)buf, 0, 0x270f);
        sub_020525B0(b, p->x2 + 7, p->x4 - 1, p->b0);

        if (p->s[8].h12 != 0 && p->s[8].h14 != 0) {
            sub_02051BC4(&p->s[8]);
            sub_0201A154(&p->s[8], 0, 0x28);
        }
        buf = sub_0204a05c(6);
        sub_0203d86c(p->src->h76, 2, buf, 0);
        b = &p->s[8];
        b->h4 = p->h34;
        b->ha = p->h36 + 0x51;
        b->hc = 5;
        b->h12 = 2;
        b->h14 = 1;
        b->w1c = sub_0204a05c(0x40);
        b->w20 = sub_0204a05c(4);
        b->w0 = p->h3a;
        sub_02051330(b);
        sub_02052A0C(b, (s32)buf, 0, 0x270f);
        sub_020525B0(b, p->x2 + 0xc, p->x4 - 3, p->b0);

        if (p->h3a & 1) {
            sub_020334f8(p->src->b1a, p->w10[2]);
            sub_02033688(p->src->w4, p->w10[3]);
        } else {
            sub_020334cc(p->src->b1a, p->w10[2]);
            sub_0203365c(p->src->w4, p->w10[3]);
        }

        if (p->s[0].h12 != 0 && p->s[0].h14 != 0) {
            sub_02051BC4(&p->s[0]);
            sub_0201A154(&p->s[0], 0, 0x28);
        }
        src = p->src;
        b = &p->s[0];
        b->h4 = p->h34;
        b->ha = p->h36 + 1;
        b->hc = 1;
        b->h12 = 9;
        b->h14 = 2;
        b->w1c = sub_0204a05c(0x240);
        b->w20 = sub_0204a05c(0x24);
        b->w0 = p->h3a;
        sub_02051330(b);
        sub_02052A0C(b, (s32)((u8 *)src + 8), 0, 0x270f);
        sub_020525B0(b, p->x6, p->x8, p->b0);
        sub_02074534(p->h2a);

        if (p->s[1].h12 != 0 && p->s[1].h14 != 0) {
            sub_02051BC4(&p->s[1]);
            sub_0201A154(&p->s[1], 0, 0x28);
        }
        buf = sub_0204a05c(8);
        sub_0203d86c(p->src->h48, 3, buf, 0);
        w = sub_020743d4(buf);
        b = &p->s[1];
        b->h4 = p->h34;
        b->ha = p->h36 + 0x13;
        b->hc = p->h38;
        b->h12 = 4;
        b->h14 = 2;
        b->w1c = sub_0204a05c(0x100);
        b->w20 = sub_0204a05c(0x10);
        b->w0 = p->h3a | 8;
        sub_02051330(b);
        sub_02052A0C(b, (s32)buf, 0, 0x270f);
        sub_020525B0(b, (p->x2 + 5) + (3 - w), p->x4, p->b0);
        sub_02074574(p->h2a);
        sub_02074534(p->h2c);

        if (p->s[2].h12 != 0 && p->s[2].h14 != 0) {
            sub_02051BC4(&p->s[2]);
            sub_0201A154(&p->s[2], 0, 0x28);
        }
        buf = sub_0204a05c(8);
        sub_0203d86c(p->src->h4a, 3, buf, 0);
        w = sub_020743d4(buf);
        b = &p->s[2];
        b->h4 = p->h34;
        b->ha = p->h36 + 0x1b;
        b->hc = p->h38;
        b->h12 = 4;
        b->h14 = 2;
        b->w1c = sub_0204a05c(0x100);
        b->w20 = sub_0204a05c(0x10);
        b->w0 = p->h3a | 8;
        sub_02051330(b);
        sub_02052A0C(b, (s32)buf, 0, 0x270f);
        sub_020525B0(b, (p->x2 + 5) + (3 - w), p->x4 + 2, p->b0);
        sub_02074574(p->h2c);
        sub_02074534(p->h2e);

        if (p->s[3].h12 != 0 && p->s[3].h14 != 0) {
            sub_02051BC4(&p->s[3]);
            sub_0201A154(&p->s[3], 0, 0x28);
        }
        buf = sub_0204a05c(8);
        sub_0203d86c(p->src->h4c, 3, buf, 0);
        w = sub_020743d4(buf);
        b = &p->s[3];
        b->h4 = p->h34;
        b->ha = p->h36 + 0x23;
        b->hc = p->h38;
        b->h12 = 4;
        b->h14 = 2;
        b->w1c = sub_0204a05c(0x100);
        b->w20 = sub_0204a05c(0x10);
        b->w0 = p->h3a | 8;
        sub_02051330(b);
        sub_02052A0C(b, (s32)buf, 0, 0x270f);
        sub_020525B0(b, (p->x2 + 5) + (3 - w), p->x4 + 4, p->b0);
        sub_02074574(p->h2e);
        sub_02074534(p->h30);

        if (p->s[4].h12 != 0 && p->s[4].h14 != 0) {
            sub_02051BC4(&p->s[4]);
            sub_0201A154(&p->s[4], 0, 0x28);
        }
        buf = sub_0204a05c(8);
        sub_0203d86c(p->src->h4e, 3, buf, 0);
        w = sub_020743d4(buf);
        b = &p->s[4];
        b->h4 = p->h34;
        b->ha = p->h36 + 0x2b;
        b->hc = p->h38;
        b->h12 = 4;
        b->h14 = 2;
        b->w1c = sub_0204a05c(0x100);
        b->w20 = sub_0204a05c(0x10);
        b->w0 = p->h3a | 8;
        sub_02051330(b);
        sub_02052A0C(b, (s32)buf, 0, 0x270f);
        sub_020525B0(b, (p->x2 + 5) + (3 - w), p->x4 + 6, p->b0);
        sub_02074574(p->h30);
        sub_02074534(p->h32);

        if (p->s[5].h12 != 0 && p->s[5].h14 != 0) {
            sub_02051BC4(&p->s[5]);
            sub_0201A154(&p->s[5], 0, 0x28);
        }
        buf = sub_0204a05c(8);
        sub_0203d86c(p->src->h52, 3, buf, 0);
        w = sub_020743d4(buf);
        b = &p->s[5];
        b->h4 = p->h34;
        b->ha = p->h36 + 0x33;
        b->hc = p->h38;
        b->h12 = 4;
        b->h14 = 2;
        b->w1c = sub_0204a05c(0x100);
        b->w20 = sub_0204a05c(0x10);
        b->w0 = p->h3a | 8;
        sub_02051330(b);
        sub_02052A0C(b, (s32)buf, 0, 0x270f);
        sub_020525B0(b, (p->x2 + 5) + (3 - w), p->x4 + 8, p->b0);
        sub_02074574(p->h32);
    }
}
