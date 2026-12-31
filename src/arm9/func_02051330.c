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
} Obj02051330;

typedef struct {
    u8 pad0[0xa];
    s16 hA;
    s16 hC;
    u16 hE;
} Src02051330;

extern Src02051330 *sub_0204f324(s32);
extern Src02051330 *sub_0204f2c8(s32);
extern u16 sub_0204b90c(u8, s32);
extern u16 sub_0204b8e4(u8, s32);
extern u16 sub_0204baa0(u8, s32);
extern u16 sub_0204ba28(u8, s32);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern s32 sub_0204a05c(u32);
extern void sub_02007444(u16, s32, s32);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];

void func_arm9_02051330(Obj02051330 *o)
{
    Src02051330 *e;
    u32 n;
    u32 m;
    s32 r;
    u32 u;
    s32 i;

    if ((o->w0 & 1) != 0) {
        e = sub_0204f324(o->hC);
    } else {
        e = sub_0204f2c8(o->hC);
    }
    o->h16 = 0;
    o->h18 = 0;
    if ((o->w0 & 0x1000) == 0) {
        o->h6 = e->hA;
    }
    if ((o->w0 & 0x2000) == 0) {
        o->h8 = 0;
    }
    o->hE = e->hC;
    o->h10 = e->hE;
    if (o->hA == 0xffff) {
        if (o->h4 < 4) {
            if ((o->w0 & 1) != 0) {
                o->hA = sub_0204b90c(o->h4, o->h14 * o->h12);
            } else {
                o->hA = sub_0204b8e4(o->h4, o->h14 * o->h12);
            }
        } else {
            if ((o->w0 & 1) != 0) {
                o->hA = sub_0204baa0(o->h4, ((o->h14 + 1) / 2 * (o->h12 + 1)) / 2);
            } else {
                o->hA = sub_0204ba28(o->h4, ((o->h14 + 1) / 2 * (o->h12 + 1)) / 2);
            }
        }
        o->w0 = o->w0 | 0x20000000;
    }
    if (o->h4 < 4) {
        n = (o->h12 * o->h14) << 5;
    } else {
        n = ((o->h12 + 1) / 2) << 7;
    }
    if (o->w1C == 0) {
        r = sub_020c6d68(g_arm9_0218EA0C[0], n, 4);
        if (r != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            u = sub_020807f4();
            if (u <= g_arm9_0218EA10[0]) {
                u = g_arm9_0218EA10[0];
            }
            g_arm9_0218EA10[0] = u;
        }
        o->w1C = r;
        o->w0 = o->w0 | 0x80000000;
    } else if (o->w1C == -1) {
        o->w1C = sub_0204a05c(n);
    }
    if (o->h4 < 4) {
        m = (o->h12 * o->h14) << 1;
    } else {
        m = ((o->h12 + 1) / 2) << 3;
    }
    if (o->w20 == 0) {
        r = sub_020c6d68(g_arm9_0218EA0C[0], m, 4);
        if (r != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            u = sub_020807f4();
            if (u <= g_arm9_0218EA10[0]) {
                u = g_arm9_0218EA10[0];
            }
            g_arm9_0218EA10[0] = u;
        }
        o->w20 = (u16 *)r;
        o->w0 = o->w0 | 0x40000000;
    } else if ((s32)o->w20 == -1) {
        o->w20 = (u16 *)sub_0204a05c(m);
        o->w0 = o->w0 | 0x10000000;
    }
    sub_02007444(o->h8 | (o->h8 << 4) | (o->h8 << 8) | (o->h8 << 12), o->w1C, n);
    if (o->h4 >= 4) {
        return;
    }
    for (i = 0; i < o->h12 * o->h14; i++) {
        o->w20[i] = (o->hA + i) | (o->h6 << 12);
    }
}
