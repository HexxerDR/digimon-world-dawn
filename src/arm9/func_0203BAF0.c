#include "types.h"
#include "arm9_d.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 hA;
    u16 hC;
    s16 hE;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
    u16 h18;
    u8 pad1A[2];
    s32 w1C;
    u16 *w20;
    u8 pad24[4]; /* cleared with the rest: size 0x28 */
} S0203BAF0;

typedef struct {
    u8 pad0[8];
    u16 name[(0x76 - 8) / 2]; /* 0x08 text; real length unknown */
    s16 h76;
} P0203BAF0;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    P0203BAF0 *w8;
    s32 wC;
    u8 pad10[6];
    s16 h16;
    s16 h18;
    u16 h1A;
    u8 pad1C[0x2c];
    S0203BAF0 s48;
    u8 pad70[0x114 - 0x70];
} E0203BAF0;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} T0203BAF0;

typedef struct {
    u8 pad0[0xe];
    s16 h0E;
    s16 h10;
} Pal0203BAF0;

extern E0203BAF0 g_0213D91C[];
extern void sub_0207c250(s32, s32);
extern void sub_0207c21c(s32, s32);
extern void sub_0207c2bc(s32, s32);
extern void sub_0207c284(s32, s32);
extern T0203BAF0 *sub_0207c338(s32);
extern T0203BAF0 *sub_0207c2f4(s32);
extern Pal0203BAF0 *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_020533b4(void *, s32, s32, u8);
extern void sub_02051BC4(void *);
extern void sub_0201A154(void *, s32, s32);
extern s32 sub_0204a05c(u32);
extern void sub_0203d86c(s32, u32, s32, s32);
extern void sub_02051330(void *);
extern s32 sub_02052a0c(void *, s32, u16, s32);
extern void sub_020525b0(void *, s32, s32, u8);

void func_arm9_0203BAF0(void)
{
    s32 x;
    s32 i;
    E0203BAF0 *e;
    T0203BAF0 *t;
    Pal0203BAF0 *pal;
    u16 *name;

    e =g_0213D91C;
    for (i = 0; i < 3; i++) {
        if ((e->b1 & 1) != 0) {
            if (e->w8 == 0) {
                if ((e->h1A & 1) != 0) {
                    sub_0207c250(e->wC, 0x10);
                } else {
                    sub_0207c21c(e->wC, 0x10);
                }
            } else {
                if ((e->h1A & 1) != 0) {
                    sub_0207c2bc(e->wC, 0x10);
                } else {
                    sub_0207c284(e->wC, 0x10);
                }
            }
            if (e->b0 == 0xff) {
                if ((e->h1A & 1) != 0) {
                    t = sub_0207c338(e->wC);
                } else {
                    t = sub_0207c2f4(e->wC);
                }
                if (t != 0) {
                    t->h2 = e->h2 << 3;
                    t->h6 = (e->h4 - 1) << 3;
                }
            } else {
                pal = sub_0204fbdc(e->b0);
                if ((e->h1A & 1) != 0) {
                    t = sub_0207c338(e->wC);
                } else {
                    t = sub_0207c2f4(e->wC);
                }
                if (t != 0) {
                    t->h2 = (pal->h0E + e->h2) << 3;
                    t->h6 = (pal->h10 + (e->h4 - 1)) << 3;
                }
            }
            if ((e->b1 & 2) != 0) {
                e->b1 = e->b1 & ~2;
                sub_0204fe74(e->b0, e->h2, e->h4, 10, 4, 0);
                if (e->w8 == 0) {
                    sub_0204ff40(e->b0);
                    return;
                }
                sub_020533b4((u8 *)e + 0x70, e->h2 + 2, e->h4 + 2, e->b0);
                if (e->s48.h12 != 0 && e->s48.h14 != 0) {
                    sub_02051BC4(&e->s48);
                    sub_0201A154(&e->s48, 0, 0x28);
                }
                x = sub_0204a05c(6);
                sub_0203d86c(e->w8->h76, 2, x, 0);
                e->s48.h4 = (u8)e->h16;
                e->s48.hA = e->h18 + 1;
                e->s48.hC = 5;
                e->s48.h12 = 3;
                e->s48.h14 = 1;
                e->s48.w1C = sub_0204a05c(0x60);
                e->s48.w20 = (u16 *)sub_0204a05c(6);
                e->s48.w0 = e->h1A;
                sub_02051330(&e->s48);
                sub_02052a0c(&e->s48, x, 0, 0x270f);
                sub_020525b0(&e->s48, e->h2 + 8, e->h4 + 2, e->b0);
                if (e->s48.h12 != 0 && e->s48.h14 != 0) {
                    sub_02051BC4(&e->s48);
                    sub_0201A154(&e->s48, 0, 0x28);
                }
                name = e->w8->name;
                e->s48.h4 = (u8)e->h16;
                e->s48.hA = e->h18 + 4;
                e->s48.hC = 1;
                e->s48.h12 = 8;
                e->s48.h14 = 2;
                e->s48.w1C = sub_0204a05c(0x200);
                e->s48.w20 = (u16 *)sub_0204a05c(0x20);
                e->s48.w0 = e->h1A;
                sub_02051330(&e->s48);
                sub_02052a0c(&e->s48, (s32)name, 0, 0x270f);
                sub_020525b0(&e->s48, e->h2, e->h4, e->b0);
            }
        }
        e++;
    }
}



