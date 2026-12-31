#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 pad0[0x26];
    s16 h26;
    u8 pad28[4];
    s32 w2c;
    s32 w30;
} Q020748E4;

typedef struct {
    s32 w0;
    s32 pad4[2];
    s32 wc;
    s32 w10;
    s32 w14;
    Q020748E4 *p18;
    u8 *w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    s32 w34;
} G020748E4;

extern G020748E4 g_02180F84;
extern u32 g_02125CCC[];
extern u16 g_02125CC0[];
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern u8 g_02126C58[];
extern u8 g_02126C64[];
extern u8 g_02126C70[];
extern u8 g_02180FB0[];
extern u8 g_02180FB4[];
extern u8 g_02180FB8[];
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_0207df58(u8 *, u8 *, s32);
extern s32 sub_02081f10(void *, void *);
extern void sub_02074720(u8 *, u8 *);
extern void sub_02007938(u8 *, u8 *);
extern void sub_020c7a10(u8 *, u8 *);
extern s32 sub_02081fb8(void *, void *);
extern void sub_02007444(u16, s32, s32);

static inline void FreeBlk(u8 *p)
{
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], p);
}

void func_arm9_020748E4(s32 n)
{
    u8 buf[0x40];
    u32 *e;
    u8 *p;
    s32 r;
    Q020748E4 *q;
    u16 *src;
    s32 j;
    s32 k;
    s32 i;
    s32 m;

    q = g_02180F84.p18;
    e = (u32 *)g_02125CCC[n];
    q->w2c = (s32)e;
    q->h26 = g_02125CC0[n];
    p = g_02180F84.w1c;
    if (p != 0) {
        FreeBlk(p);
        g_02180F84.w1c = 0;
    }
    r = sub_020c6d68(g_arm9_0218EA0C[0], 0x19800, 4);
    if (r != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_arm9_0218EA10[0]) {
            v = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = v;
    }
    g_02180F84.w1c = (u8 *)r;
    q->w30 = r + 0x19000;
    g_02180F84.w2c = 0;
    g_02180F84.w30 = 0;
    g_02180F84.w34 = 0;
    g_02180F84.w10 = 0;
    g_02180F84.w0 = 0;
    g_02180F84.w14 = 0;
    sub_0207df58(buf, g_02126C58, e[1]);
    g_02180F84.w20 = sub_02081f10(g_02180FB0, buf);
    sub_0207df58(buf, g_02126C64, e[0]);
    sub_02074720(g_02180F84.w1c + 0xc400, buf);
    sub_02007938(g_02180F84.w1c + 0xc400, g_02180F84.w1c);
    g_02180F84.w24 = (s32)g_02180F84.w1c;
    sub_020c7a10(g_02180F84.w1c, g_02180FB4);
    sub_0207df58(buf, g_02126C70, e[2]);
    g_02180F84.w28 = sub_02081fb8(g_02180FB8, buf);
    g_02180F84.wc = (s32)(g_02180F84.w1c + 0x18800);
    sub_02007444(0x3ff, g_02180F84.wc, 0x800);
    src = (u16 *)(g_02180F84.w34 + 0xc);
    j = 0;
    i = 0;
    m = 0;
    do {
        k = 0;
        do {
            ((u16 *)g_02180F84.wc)[m + k] = src[j];
            j = j + 1;
            k = k + 1;
        } while (k < 0x20);
        i = i + 1;
        m = m + 0x20;
    } while (i < 0x18);
    *(u32 *)REG_BG2OFS_ADDR = 0;
    *(u32 *)REG_BG3OFS_ADDR = 0;
    *(u32 *)REG_BG1OFS_ADDR = 0;
    *(u32 *)REG_BG0OFS_ADDR = 0;
}
