#include "types.h"

typedef struct {
    s32 w0;
    s32 w4;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    s32 w10;
} S020E2988;

typedef struct {
    u8 pad0[4];
    s32 w4;
} R020E2988;

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    s32 w34;
    u8 *w38;
    s32 w3c;
    R020E2988 *w40;
    R020E2988 *w44;
    S020E2988 s48;
    s16 h5c;
    s16 h5e;
    u8 b60;
} O020E2988;

extern u8 g_arm9_02135A50[];
extern u8 g_arm9_021391FC[];
extern u8 g_arm9_021393DC[];
extern u8 g_arm9_02135A00[];
extern s32 g_arm9_021FA8B4[];

extern O020E2988 *sub_0208245c(void);
extern void sub_020e26a8(void);
extern void sub_0204edbc(s32, s32, s8);
extern void sub_0204ef08(s32, s32, s32);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_0228a2d4(s32, s32, s32);
extern void sub_0228bbe0(s32, s32);
extern void sub_0228bc7c(void *, s32, s32);
extern void sub_0228bd78(s32);
extern s32 sub_0228bcdc(void);
extern void sub_0228a3cc(s32, void *, s32, s32);
extern void sub_0228bcc0(s32, s32);
extern s32 sub_0228bd68(void);
extern void sub_0204bfa4(s32);
extern void sub_0228a3a0(s32, s32);
extern void sub_0228bcec(void);
extern s32 sub_0228a384(void);
extern s32 sub_0228bd4c(void);
extern void sub_020cc960(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern void sub_020d3ab4(u16, s32);
extern s32 sub_020d3b28(void);
extern s32 sub_020d3ae4(s32);
extern void sub_020d3b34(void);
extern void sub_020cca80(s32, s32, s32);
extern void sub_020d2f58(void);
extern s32 sub_020d2f78(void);
extern void sub_0204f208(s32);
extern void sub_0204F25C(s32);
extern void sub_020e4558(s32, R020E2988 **, void *, s32, s32);
extern s32 sub_020e4620(void);
extern void sub_020eb360(u8 *, u8 *, u8 *, s32);
extern s32 sub_020eb3ec(void);
extern void sub_02060440(s32);
extern void sub_020e2744(void);
extern void sub_020e8fec(S020E2988, s32, s32, s32);
extern void sub_020e9330(s32);
extern void sub_02285174(s32, s32, s32);
extern s32 sub_020e9320(void);
extern R020E2988 *sub_020e9400(void);
extern u32 sub_02030c20(R020E2988 *);
extern s32 sub_020304ec(R020E2988 *);
extern void sub_0203db84(s32, s32);
extern void sub_02286090(void);
extern void sub_020e92e4(void);
extern void sub_020604e8(void);
extern void sub_020e27cc(void);
extern s32 sub_020e9304(void);
extern void sub_020603f0(void);
extern s32 sub_02034af8(R020E2988 *, R020E2988 *);
extern s32 sub_02035818(R020E2988 *, R020E2988 *);
extern void sub_02035970(s32, s32, R020E2988 *, u8 *, R020E2988 *, s32);
extern s32 sub_0203e578(s32);
extern s32 sub_02030698(s32);
extern void sub_0203ebf8(u8, s32, s16);
extern s32 sub_0203d720(s16);
extern void sub_02034774(s32, s32);
extern s32 sub_0203e924(u8);
extern void sub_02060524(void);
extern void sub_020823e8(s32);

void func_arm9_020E2988(void)
{
    O020E2988 *o;
    s32 r;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        o->w28 = -1;
        o->state = 0x3e8;
        return;
    case 0x3e8:
        if (o->w28 != 1) {
            sub_020e26a8();
            sub_0204edbc(2, -1, 0xf);
            sub_0204ef08(2, -1, 0xf);
            sub_020d2ee8(4, 0, 0);
        }
        sub_0228a2d4(0x11, 2, o->w30);
        sub_0228bbe0(0x2e, 0);
        sub_0228bc7c(o->w38 + o->w20 * 0x78, o->w34, o->w3c);
        sub_0228bd78(0x64);
        if (o->w28 != 1) {
            sub_020cc960(1, 0, 4);
            sub_020cc960(0, 0, 4);
        }
        o->state = 0x3f2;
        return;
    case 0x3f2:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_0228bd78(0x65);
        o->w28 = -1;
        o->state = 0x3fc;
        return;
    case 0x3fc:
        sub_0228a3cc(sub_0228bcdc(), o->w38 + o->w20 * 0x78, o->w34, o->w3c);
        sub_0228bc7c(o->w38 + o->w20 * 0x78, o->w34, o->w3c);
        sub_0228bcc0(o->w20 + 1, o->w24);
        r = sub_0228bd68();
        if (r == 1) {
            if (o->w24 > 1) {
                o->w20 = (o->w20 + o->w24 - 1) % o->w24;
            }
            sub_0204bfa4(0);
            return;
        }
        if (r == 2) {
            if (o->w24 > 1) {
                o->w20 = (o->w20 + o->w24 + 1) % o->w24;
            }
            sub_0204bfa4(0);
            return;
        }
        if (r == 4) {
            o->w28 = 0;
            sub_0204bfa4(1);
            sub_0228a3a0(1, 0);
            sub_0228bcec();
            o->state = 0x44c;
            return;
        }
        if (r == 3) {
            o->w28 = 1;
            sub_0204bfa4(3);
            sub_0228a3a0(1, 0);
            sub_0228bcec();
            o->state = 0x41a;
        }
        return;
    case 0x41a:
        if (sub_0228a384() == 0) {
            return;
        }
        if (sub_0228bd4c() == 0) {
            return;
        }
        sub_020d3ab4(0xc0, 1);
        o->state = 0x424;
        return;
    case 0x424:
        if (sub_020d3b28() == 1) {
            return;
        }
        r = sub_020d3ae4(1);
        if (r == -1) {
            return;
        }
        sub_020d3b34();
        if (r == 0) {
            o->state = 0x44c;
            return;
        }
        if (r == 1) {
            o->state = 0x3e8;
        }
        return;
    case 0x44c:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x456;
        return;
    case 0x456:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        sub_020d2f58();
        sub_0204f208(2);
        sub_0204F25C(2);
        o->state = 0x460;
        return;
    case 0x460:
        if (sub_020d2f78() == 0) {
            return;
        }
        if (sub_0228a384() == 0) {
            return;
        }
        if (sub_0228bd4c() == 0) {
            return;
        }
        if (o->w28 == 1) {
            o->state = 0x1f40;
            return;
        } else {
            o->state = 0x7d0;
            return;
        }
    case 0x7d0:
        o->w40 = 0;
        o->w44 = 0;
        sub_020e4558(o->w2c, &o->w40, o->w38 + o->w20 * 0x78, o->w34, o->w3c);
        o->state = 0x7d1;
        return;
    case 0x7d1:
        r = sub_020e4620();
        o->w2c = r;
        if (r == 0) {
            return;
        }
        sub_020e26a8();
        if (o->w2c == 1) {
            o->state = 0;
            return;
        }
        if (o->w2c == 2) {
            o->state = 0xbb8;
            return;
        }
        if (o->w2c != 4) {
            return;
        }
        if (o->w40 == 0) {
            o->state = 0;
            return;
        } else {
            o->state = 0x1388;
            return;
        }
    case 0xbb8:
        sub_020e26a8();
        sub_020eb360(g_arm9_02135A50, g_arm9_021391FC, g_arm9_021393DC, 1);
        o->state = 0xbb9;
        return;
    case 0xbb9:
        if (sub_020eb3ec() != 0) {
            o->state = 0x7d0;
        }
        return;
    case 0x1388:
        sub_020e26a8();
        sub_02060440(0x100);
        sub_020e2744();
        sub_020d2ee8(4, 0, 0);
        o->s48.w0 = 0x7f;
        o->s48.w4 = 0;
        o->s48.h8 = 0;
        o->s48.ha = 0;
        o->s48.hc = 0;
        o->s48.he = 0;
        sub_020e8fec(o->s48, 2, 2, 0);
        sub_020e9330(1);
        sub_02285174(0, 7, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x1389;
        return;
    case 0x1389:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        o->w44 = 0;
        sub_020e9330(2);
        o->state = 0x138a;
        return;
    case 0x138a:
        r = sub_020e9320();
        if (r == 0) {
            return;
        }
        sub_020e9330(1);
        o->w44 = 0;
        if (r == 1) {
            o->w44 = sub_020e9400();
        }
        if (o->w44 == 0) {
            o->state = 0x1392;
            return;
        }
        if (sub_02030c20(o->w44) & 0x10) {
            sub_0204bfa4(4);
            o->state = 0x138d;
            return;
        }
        if ((sub_02030c20(o->w44) & 4) == 0) {
            o->state = 0x138b;
            return;
        }
        sub_0204bfa4(4);
        o->state = 0x138e;
        return;
    case 0x138b:
        sub_0203db84(0, sub_020304ec(o->w40));
        sub_0203db84(1, sub_020304ec(o->w44));
        sub_020d3ab4(0x185, 0);
        o->state = 0x138c;
        return;
    case 0x138c:
        if (sub_020d3b28() == 1) {
            return;
        }
        r = sub_020d3ae4(1);
        if (r == -1) {
            return;
        }
        sub_020d3b34();
        if (r == 0) {
            o->state = 0x1392;
            return;
        } else {
            o->state = 0x1389;
            return;
        }
    case 0x138d:
        sub_020d3ab4(0x45, -1);
        o->state = 0x138f;
        return;
    case 0x138e:
        sub_020d3ab4(0x46, -1);
        o->state = 0x138f;
        return;
    case 0x138f:
        if (sub_020d3b28() == 1) {
            return;
        }
        if (sub_020d3ae4(0) == -1) {
            return;
        }
        sub_020d3b34();
        o->state = 0x1389;
        return;
    case 0x1392:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x1393;
        return;
    case 0x1393:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_02286090();
        sub_020e92e4();
        sub_020d2f58();
        sub_020604e8();
        sub_020e27cc();
        o->state = 0x1394;
        return;
    case 0x1394:
        if (sub_020e9304() == 0) {
            return;
        }
        if (sub_020d2f78() == 0) {
            return;
        }
        if (o->w44 == 0) {
            o->state = 0x7d0;
            return;
        } else {
            o->state = 0x1770;
            return;
        }
    case 0x1770:
        sub_020e26a8();
        sub_020603f0();
        sub_020d2ee8(5, 0, 0);
        o->h5c = sub_02034af8(o->w44, o->w40);
        o->h5e = sub_02035818(o->w44, o->w40);
        sub_02035970(o->h5c, o->h5e, o->w44, g_arm9_02135A00, o->w40, o->w30);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x1771;
        return;
    case 0x1771:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        o->b60 = sub_0203e578(0xe8);
        sub_0203ebf8(o->b60, 0, sub_02030698(o->w40->w4));
        sub_0203ebf8(o->b60, 1, sub_02030698(o->w44->w4));
        sub_0203ebf8(o->b60, 2, 0);
        sub_0203ebf8(o->b60, 3, 0);
        sub_0203ebf8(o->b60, 4, 0);
        sub_0203ebf8(o->b60, 5, 0);
        sub_0203ebf8(o->b60, 6, sub_02030698(o->h5c));
        sub_02034774(o->h5e, sub_0203d720(o->h5c));
        o->state = 0x1772;
        return;
    case 0x1772:
        if (sub_0203e924(o->b60) == 1) {
            return;
        }
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x1773;
        return;
    case 0x1773:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d2f58();
        o->state = 0x1774;
        return;
    case 0x1774:
        if (sub_020d2f78() == 0) {
            return;
        }
        sub_02060524();
        o->state = 0x1b58;
        return;
    case 0x1b58:
        sub_020e26a8();
        sub_0204ef08(2, -1, 0xf);
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x1b59;
        return;
    case 0x1b59:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d3ab4(0x186, 0);
        o->state = 0x1b5a;
        return;
    case 0x1b5a:
        if (sub_020d3b28() == 1) {
            return;
        }
        r = sub_020d3ae4(0);
        if (r == -1) {
            return;
        }
        sub_020d3b34();
        if (r == 0) {
            o->w40 = 0;
            o->w44 = 0;
        }
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x1b5b;
        return;
    case 0x1b5b:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d2f58();
        sub_0204F25C(2);
        o->state = 0x1b5c;
        return;
    case 0x1b5c:
        if (sub_020d2f78() == 0) {
            return;
        }
        if (o->w40 == 0 && o->w44 == 0) {
            o->state = 0;
        } else {
            o->state = 0x1f40;
        }
        return;
    case 0x1f40:
        sub_020823e8(g_arm9_021FA8B4[0]);
        return;
    }
}
