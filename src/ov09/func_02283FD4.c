#include "types.h"

typedef struct {
    u8 pad0[0x78];
    u16 h78;
    u8 pad7a[2];
    u16 h7c;
    u8 pad7e[2];
    u16 h80;
    u16 h82;
    u8 pad84[4];
    u16 h88;
    u16 h8a;
    u8 pad8c[0xa];
    u16 h96;
} Ov09S3FD4;

typedef struct {
    u8 b[0x78];
} Ov09E3FD4;

typedef struct {
    u8 pad0[0x244];
    u32 w244;
    u8 pad248[0x3a34 - 0x248];
    Ov09E3FD4 ents[4];
} Ov09G3FD4;

static const u32 s_price_3fd4[3] = {4000, 6000, 9000};
extern Ov09G3FD4 g_021357C8;
extern u32 D_0228F0A0[];
extern u32 D_0228F0B0[];
extern u32 D_0228F0D4[];
extern u32 D_0228F0F4[];
extern u32 D_0228F118[];
extern u32 D_0228F158[];
extern u8 D_02291380;
extern u16 D_02291398[];
extern u8 D_0228F9E0[] __attribute__((aligned(4)));

extern void sub_020cc7e0(u16, s32);
extern void sub_020cc61c(void);
extern void sub_0204bfa4(s32);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern void sub_0202d068(s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0202de1c(void);
extern void sub_0202cb34(void);
extern void sub_0203db84(s32, u32);
extern u32 sub_0203decc(u16);
extern void sub_0203dc1c(s32, s32, s32, s32);
extern s32 sub_0203d714(void *, s32);
extern void sub_02033918(s32);
extern s32 sub_020cd5dc(void *);
extern s32 sub_020cd310(void *, s32);
extern s32 sub_020cda6c(void *);
extern s32 sub_020cd184(void);
extern void sub_020cd38c(void *, s32);
extern void sub_020cd41c(void *, u32);
extern void sub_020cd480(void *, u32);
extern void sub_020cd26c(void *, u16 *);
extern void sub_02058898(s32, s32, s32, u16 *);
extern void sub_02058840(void);
extern void sub_020588d4(s32, s32);
extern void sub_020586dc(void);
extern s32 sub_02058700(void);
extern u32 sub_022855f4(void);
extern u32 sub_022855b4(void);
extern void sub_0228a050(void *, s32);
extern void sub_0228a4ec(void *, s32);
extern void sub_0228a1d4(void *, s32);
extern void sub_0228a490(void *);
extern void sub_0228a714(void *, s32);
extern void sub_0228a178(void *);
extern void sub_0228a7d0(void *);
extern void sub_0228a97c(void *, u8);
extern void sub_0228a920(void *);
extern void sub_0228b1d0(void *);
extern void sub_0228b260(void *);
extern void sub_0228b7dc(void *);
extern void sub_0228bc04(void *, u8);
extern void sub_0228b838(void *, u8, u8);
extern void sub_0228bfc0(void *);
extern void sub_0228bb80(void *);
extern void sub_0228c54c(void *, u8);
extern void sub_0228c060(void *, u8, u8);
extern void sub_0228c900(void *);
extern void sub_0228c4c8(void *);
extern u8 sub_022888a4(void *);
extern u8 sub_02288ab8(void *);
extern u16 sub_02288cdc(void *);
extern u8 sub_02288eb8(void *);
extern u8 sub_0228929c(void *);

s32 func_ov09_02283FD4(Ov09S3FD4 *o)
{
    u16 tb[6] = {0x6b, 0x1a, 0x69, 0x68, 0x6a, 0xffff};
    s32 st;
    u32 r;
    s32 n;
    u16 k;
    u32 price;
    u32 idx;
    s32 p1;
    s32 p2;
    s32 p3;
    u16 v;
    u16 i;

    st = o->h78;

    if (st == 0) {
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        sub_0228a050(o, 0);
        sub_0228a4ec(o, 0);
        sub_0228a1d4(o, 0);
        o->h7c = 0;
        o->h78 = 1;
        o->h96 = 0x1e;
        goto done;
    }
    if (st == 1) {
        sub_0202e000(0, 0, 2);
        sub_0202e088(0, 0, 2);
        o->h78 = 2;
        goto done;
    }
    if (st == 2) {
        if (o->h96 != 0) {
            o->h96--;
        }
        if (o->h96 != 0) {
            goto done;
        }
        r = sub_022888a4(o);
        if (r == 0) {
            sub_0228a178(o);
            sub_0228a490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h78 = 0x14;
            idx = sub_022855f4();
            if (sub_022855b4() >= 4) {
                o->h78 = 0x1e;
                goto done;
            }
            if (g_021357C8.w244 < D_0228F0A0[idx]) {
                o->h78 = 0x20;
            }
            goto done;
        }
        if (r == 1) {
            if (sub_022855b4() == 0) {
                o->h78 = 0x22;
                goto done;
            }
            sub_0228a490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h80 = 0;
            o->h78 = 0xa;
            goto done;
        }
        if (r == 2) {
            o->h7c = 0;
            o->h78 = 3;
        }
        goto done;
    }
    if (st == 3) {
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->h8a = 0x20;
        o->h78 = 4;
        goto done;
    }
    if (st == 4) {
        v = o->h8a - 1;
        o->h8a = v;
        if (v != 0) {
            goto done;
        }
        sub_0228a714(o, 0);
        sub_0228a490(o);
        sub_0228a178(o);
        return 1;
    }
    if (st == 0xa) {
        sub_0228a7d0(o);
        sub_0228a97c(o, o->h80);
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0xb) {
        r = sub_02288ab8(o);
        if (r < 4) {
            sub_0228a920(o);
            o->h78 = 0xe;
            goto done;
        }
        if (r == 0xfe) {
            sub_0228b1d0(o);
            o->h78 = 0xc;
        }
        goto done;
    }
    if (st == 0xc) {
        sub_0228a920(o);
        o->h78 = 0xd;
        goto done;
    }
    if (st == 0xd) {
        sub_0228a1d4(o, 0);
        sub_0228a050(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0xe) {
        sub_0228b260(o);
        sub_0228a97c(o, o->h80);
        o->h78 = 0xf;
        goto done;
    }
    if (st == 0xf) {
        r = sub_02288cdc(o);
        if (r == 0) {
            sub_0228b1d0(o);
            sub_0228b7dc(o);
            o->h88 = 0;
            o->h82 = 0;
            o->h78 = 0x3c;
            goto done;
        }
        if (r == 1) {
            sub_0228b1d0(o);
            sub_0228b7dc(o);
            o->h88 = 0;
            o->h82 = 0;
            o->h78 = 0x46;
            goto done;
        }
        if (r == 2) {
            Ov09E3FD4 *mon;

            mon = &g_021357C8.ents[o->h80];
            if (sub_020cd5dc(mon) < 8 && sub_020cd310(mon, 0) != 0) {
                o->h78 = 0x28;
            } else {
                o->h78 = 0x2e;
            }
            goto done;
        }
        if (r == 3) {
            Ov09E3FD4 *mon;

            mon = &g_021357C8.ents[o->h80];
            if (sub_020cda6c(mon) < 0x20 && sub_020cd310(mon, 1) != 0) {
                o->h78 = 0x32;
            } else {
                o->h78 = 0x38;
            }
            goto done;
        }
        if (r == 0xfe) {
            sub_0228b7dc(o);
            o->h78 = 0xa;
        }
        goto done;
    }
    if (st == 0x14) {
        o->h78 = 0x15;
        idx = sub_022855f4();
        if (idx != 0xff) {
            sub_0203dc1c(0, D_0228F0A0[idx], 6, 8);
            p1 = sub_0203d714(D_0228F9E0, 0x12);
            p2 = sub_0203d714(D_0228F9E0, 0xc);
            p3 = sub_0203d714(D_0228F9E0, 0xd);
            sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        } else {
            o->h78 = 0x1e;
        }
        goto done;
    }
    if (st == 0x15) {
        r = sub_0202de1c();
        if (r == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r == 0) {
            o->h78 = 0x16;
            idx = sub_022855f4();
            sub_020cd184();
            D_02291380 = idx;
            g_021357C8.w244 -= D_0228F0A0[idx];
            sub_0228a4ec(o, 0);
        } else {
            sub_0228a050(o, 0);
            sub_0228a1d4(o, 0);
            o->h78 = 2;
            sub_0228a4ec(o, 0);
        }
        goto done;
    }
    if (st == 0x16) {
        p1 = sub_0203d714(D_0228F9E0, 0x14);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x17;
        goto done;
    }
    if (st == 0x17) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0x50;
        goto done;
    }
    if (st == 0x1e) {
        p1 = sub_0203d714(D_0228F9E0, 0x11);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x1f;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x1f) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_0228a1d4(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0x20) {
        idx = sub_022855f4();
        if (idx != 0xff) {
            sub_0203dc1c(0, D_0228F0A0[idx], 6, 8);
        }
        p1 = sub_0203d714(D_0228F9E0, 0x16);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x21;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x21) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_0228a1d4(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0x22) {
        p1 = sub_0203d714(D_0228F9E0, 0x15);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x23;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x23) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_0228a1d4(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0x28) {
        n = sub_020cd5dc(&g_021357C8.ents[o->h80]);
        if (n < 4 || n > 8) {
            n = 4;
        }
        if (g_021357C8.w244 > D_0228F0B0[n - 4]) {
            sub_0203dc1c(0, D_0228F0A0[idx], 6, 8);
            p1 = sub_0203d714(D_0228F9E0, 0x2f);
            p2 = sub_0203d714(D_0228F9E0, 0x30);
            p3 = sub_0203d714(D_0228F9E0, 0x31);
            sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
            o->h78 = 0x29;
        } else {
            o->h78 = 0x2c;
        }
        goto done;
    }
    if (st == 0x29) {
        r = sub_0202de1c();
        if (r == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r == 0) {
            Ov09E3FD4 *mon;

            o->h78 = 0x2a;
            mon = &g_021357C8.ents[o->h80];
            n = sub_020cd5dc(mon);
            if (n < 4 || n > 8) {
                n = 4;
            }
            sub_02033918(-D_0228F0B0[n - 4]);
            sub_020cd38c(mon, 0);
            sub_0228a4ec(o, 0);
        } else {
            o->h78 = 0xe;
        }
        goto done;
    }
    if (st == 0x2a) {
        p1 = sub_0203d714(D_0228F9E0, 0x36);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x2b;
        goto done;
    }
    if (st == 0x2b) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x2c) {
        p1 = sub_0203d714(D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x2d;
        goto done;
    }
    if (st == 0x2d) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x2e) {
        p1 = sub_0203d714(D_0228F9E0, 0x34);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x2f;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x2f) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x32) {
        Ov09E3FD4 *mon;

        mon = &g_021357C8.ents[o->h80];
        if (sub_020cd310(mon, 1) == 1) {
            price = 0;
            n = sub_020cda6c(mon);
            if (n == 8) {
                price = s_price_3fd4[0];
            } else if (n == 0x10) {
                price = s_price_3fd4[1];
            } else if (n == 0x18) {
                price = s_price_3fd4[2];
            }
            if (g_021357C8.w244 > price) {
                sub_0203dc1c(0, D_0228F0A0[idx], 6, 8);
                p1 = sub_0203d714(D_0228F9E0, 0x32);
                p2 = sub_0203d714(D_0228F9E0, 0x30);
                p3 = sub_0203d714(D_0228F9E0, 0x31);
                sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
                o->h78 = 0x33;
            } else {
                o->h78 = 0x36;
            }
        }
        goto done;
    }
    if (st == 0x33) {
        r = sub_0202de1c();
        if (r == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r == 0) {
            Ov09E3FD4 *mon;

            mon = &g_021357C8.ents[o->h80];
            n = sub_020cda6c(mon);
            if (n == 8) {
                sub_02033918(-s_price_3fd4[0]);
            } else if (n == 0x10) {
                sub_02033918(-s_price_3fd4[1]);
            } else if (n == 0x18) {
                sub_02033918(-s_price_3fd4[2]);
            }
            o->h78 = 0x34;
            sub_020cd38c(mon, 1);
            sub_0228a4ec(o, 0);
        } else {
            o->h78 = 0xe;
        }
        goto done;
    }
    if (st == 0x34) {
        p1 = sub_0203d714(D_0228F9E0, 0x37);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x35;
        goto done;
    }
    if (st == 0x35) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x36) {
        p1 = sub_0203d714(D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x37;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x37) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x38) {
        p1 = sub_0203d714(D_0228F9E0, 0x35);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x39;
        goto done;
    }
    if (st == 0x39) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x3c) {
        sub_0228bc04(o, o->h80);
        sub_0228b838(o, o->h80, D_0228F0D4[o->h82 + o->h88]);
        o->h78 = 0x3d;
        goto done;
    }
    if (st == 0x3d) {
        r = sub_02288eb8(o);
        if (r < 9) {
            if (g_021357C8.w244 >= D_0228F0F4[D_0228F0D4[r]]) {
                o->h78 = 0x3e;
            } else {
                o->h78 = 0x42;
            }
            goto done;
        }
        if (r == 0xfd) {
            sub_0228bc04(o, o->h80);
            sub_0228b838(o, o->h80, D_0228F0D4[o->h82 + o->h88]);
            goto done;
        }
        if (r == 0xfe) {
            sub_0228bfc0(o);
            sub_0228bb80(o);
            o->h78 = 0xe;
        }
        goto done;
    }
    if (st == 0x3e) {
        sub_0203db84(0, sub_0203decc(D_0228F0D4[o->h82 + o->h88] + 0x11));
        p1 = sub_0203d714(D_0228F9E0, 0x39);
        p2 = sub_0203d714(D_0228F9E0, 0xc);
        p3 = sub_0203d714(D_0228F9E0, 0xd);
        sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        o->h78 = 0x3f;
        goto done;
    }
    if (st == 0x3f) {
        r = sub_0202de1c();
        if (r == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r != 0) {
            o->h78 = 0x3c;
            goto done;
        }
        o->h78 = 0x40;
        g_021357C8.w244 -= D_0228F0F4[D_0228F0D4[o->h82 + o->h88]];
        sub_020cd41c(&g_021357C8.ents[o->h80], D_0228F0D4[o->h82 + o->h88]);
        sub_0228a4ec(o, 0);
        goto done;
    }
    if (st == 0x40) {
        sub_0203db84(0, sub_0203decc(o->h82 + 0x12 + o->h88));
        p1 = sub_0203d714(D_0228F9E0, 0x3b);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x41;
        goto done;
    }
    if (st == 0x41) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0x3c;
        goto done;
    }
    if (st == 0x42) {
        p1 = sub_0203d714(D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x43;
        goto done;
    }
    if (st == 0x43) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0x3c;
        goto done;
    }
    if (st == 0x46) {
        sub_0228c54c(o, o->h80);
        sub_0228c060(o, o->h80, D_0228F118[o->h82 + o->h88]);
        o->h78 = 0x47;
        goto done;
    }
    if (st == 0x47) {
        r = sub_0228929c(o);
        if (r < 0x11) {
            if (g_021357C8.w244 >= D_0228F158[D_0228F118[r]]) {
                o->h78 = 0x48;
            } else {
                o->h78 = 0x4c;
            }
            goto done;
        }
        if (r == 0xfd) {
            sub_0228c54c(o, o->h80);
            sub_0228c060(o, o->h80, D_0228F118[o->h82 + o->h88]);
            goto done;
        }
        if (r == 0xfe) {
            sub_0228c900(o);
            sub_0228c4c8(o);
            o->h78 = 0xe;
        }
        goto done;
    }
    if (st == 0x48) {
        sub_0203db84(0, sub_0203decc(D_0228F118[o->h82 + o->h88]));
        p1 = sub_0203d714(D_0228F9E0, 0x3a);
        p2 = sub_0203d714(D_0228F9E0, 0xc);
        p3 = sub_0203d714(D_0228F9E0, 0xd);
        sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        o->h78 = 0x49;
        goto done;
    }
    if (st == 0x49) {
        r = sub_0202de1c();
        if (r == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r != 0) {
            o->h78 = 0x46;
            goto done;
        }
        o->h78 = 0x4a;
        g_021357C8.w244 -= D_0228F158[D_0228F118[o->h82 + o->h88]];
        sub_020cd480(&g_021357C8.ents[o->h80], D_0228F118[o->h82 + o->h88]);
        sub_0228a4ec(o, 0);
        goto done;
    }
    if (st == 0x4a) {
        sub_0203db84(0, sub_0203decc(D_0228F118[o->h82 + o->h88]));
        p1 = sub_0203d714(D_0228F9E0, 0x3b);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x4b;
        goto done;
    }
    if (st == 0x4b) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0x46;
        goto done;
    }
    if (st == 0x4c) {
        p1 = sub_0203d714(D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x4d;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x4d) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0x46;
        goto done;
    }
    if (st == 0x50) {
        sub_020cc7e0(0, 0);
        sub_020cc7e0(1, 0);
        sub_0228a714(o, 0);
        sub_0228a178(o);
        for (i = 0; i < 0x10; i++) {
            D_02291398[i] = 0xffff;
        }
        sub_02058898(3, 1, 8, D_02291398);
        sub_02058840();
        sub_020588d4(0xa, 0xa);
        sub_020586dc();
        o->h78 = 0x51;
        goto done;
    }
    if (st == 0x51) {
        if (sub_02058700() == 1) {
            o->h78 = 0x52;
        }
        goto done;
    }
    if (st == 0x52) {
        k = (u8)(sub_022855b4() - 1);
        sub_020cd26c(&g_021357C8.ents[k], D_02291398);
        sub_0228a050(o, 0);
        sub_0228a4ec(o, 0);
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_0228a1d4(o, 0);
        o->h78 = 2;
    }

done:
    sub_020cc61c();
    return 0;
}
