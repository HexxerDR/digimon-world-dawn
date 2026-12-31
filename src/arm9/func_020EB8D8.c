#include "types.h"
#include "nitro_hwreg.h"

typedef struct {
    s32 w0;
    s32 w4;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    s32 w10;
} S020EB8D8;

typedef struct {
    u8 b[4];
} B020EB8D8;

typedef struct {
    u16 h;
    u16 pad[3];
} T020EB8D8;

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 state;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    u8 b34;
    u8 b35;
    u8 pad36[2];
    s32 w38;
    u8 pad3c[8];
    s32 *w44;
    s32 *w48;
    S020EB8D8 s4c;
    S020EB8D8 s60;
    u16 h74;
    u8 pad76[2];
    s32 w78;
} O020EB8D8;

extern s32 g_arm9_021FA8E8;
extern B020EB8D8 g_arm9_0211CD84;
extern T020EB8D8 g_arm9_02130808[];
extern T020EB8D8 g_arm9_0213080A[];
extern T020EB8D8 g_arm9_0213080C[];
extern T020EB8D8 g_arm9_0213080E[];

extern O020EB8D8 *sub_020eb2f8(void);
extern void sub_020eb710(O020EB8D8 *);
extern void sub_020eb408(O020EB8D8 *);
extern void sub_020e905c(s32, s32, s32, S020EB8D8, s32, s32, s32);
extern void sub_020e9330(s32);
extern void sub_02285174(s32, s32, s32);
extern void sub_020cc960(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern u32 sub_020e9320(void);
extern void sub_020cca80(s32, s32, s32);
extern void sub_0204bfa4(s32);
extern void sub_020eb4fc(O020EB8D8 *);
extern void sub_0204fbf8(u8, s16, s16);
extern void sub_0204fc2c(u8, s32, s32, s32, s32);
extern u32 sub_0204fc64(u8);
extern void sub_020cfd04(s32, s32);
extern void sub_020cfec4(s32, s32, s32, s32);
extern u16 sub_0208113c(void);
extern u16 sub_0208118c(void);
extern u16 sub_0208119c(void);
extern s32 sub_020ccd2c(B020EB8D8, s32, u32, u32);
extern u16 sub_0208114c(void);
extern s32 sub_020ccbdc(u32, s32);
extern u32 sub_02080abc(void);
extern void sub_020cfd94(s32, s32);
extern s32 *sub_020e9400(void);
extern s32 sub_020ccee8(s32 *);
extern void sub_0203db84(s16, s32);
extern void sub_020e9424(S020EB8D8 *);
extern s32 sub_020ed460(O020EB8D8 *);
extern void sub_020e92e4(void);
extern s32 sub_020e9304(void);
extern void sub_02286090(void);
extern void sub_020eb830(O020EB8D8 *);
extern void sub_020823e8(s32);
extern s32 sub_020ed658(O020EB8D8 *);
extern s32 sub_020ed7c0(O020EB8D8 *);
extern u32 sub_02030c20(s32 *);
extern void sub_0202c1a8(s32, s32, s32, s32, s32, u16);
extern u32 sub_0202cbf8(void);
extern s32 sub_0202cbc4(void);
extern void sub_0202cb34(void);
extern void sub_020ed838(O020EB8D8 *);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0202a610(s32);
extern void sub_0205b53c(s32 *);
extern s32 sub_0205b9c0(void);
extern void sub_0202eb88(s32);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_020eb6c8(void);
extern void sub_020603f0(void);
extern void sub_02035ed8(s32 *, s32, s32, s32, s32, s32);
extern s32 sub_02036c80(void);
extern void sub_02060524(void);
extern void sub_020eb640(void);
extern void sub_020edc08(void);
extern s32 sub_020edc28(void);
extern s32 sub_020eb31c(O020EB8D8 *, s32 *);
extern void sub_020edb6c(s32 *);
extern s32 sub_020ed494(O020EB8D8 *);
extern s32 sub_020cd308(s32);
extern s32 sub_02030b2c(s32);
extern void sub_020ed8a0(O020EB8D8 *);
extern void sub_020ed940(O020EB8D8 *);

void func_arm9_020EB8D8(void)
{
    O020EB8D8 *o;
    s32 sel;
    s32 flags;
    s32 res;
    u16 a;
    s32 r;
    u16 msg;

    o = sub_020eb2f8();
    switch (o->state) {
    case 0:
        sub_020eb710(o);
        sub_020eb408(o);
    case 10:
        sub_020e905c(o->w24, o->w28, o->w2c, o->s4c, 7, 7, 0);
        sub_020e9330(1);
        sub_02285174(0, 1, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 1;
        return;
    case 1:
        o->state = 2;
        return;
    case 2:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020e9330(2);
        o->state = 3;
        return;
    case 3:
        r = sub_020e9320();
        if (r == 0) {
            return;
        }
        if (r == 2) {
            sub_020e9330(1);
            sub_020cca80(1, 0, 4);
            sub_020cca80(0, 0, 4);
            o->state = 0x2710;
            return;
        }
        if (r != 1) {
            return;
        }
        sub_0204bfa4(1);
        sub_020eb4fc(o);
        sub_0204fbf8(o->b35, 0x21, 8);
        o->state = 0x64;
        return;
    case 0x64:
        sub_020e9330(1);
        sub_0204fc2c(o->b35, 0x10, 8, 4, 4);
        o->state = 0x65;
        return;
    case 0x65:
        if (sub_0204fc64(o->b35) == 1) {
            return;
        }
        o->w38 = 0;
        sub_020cfd04(o->w30, 0);
        sub_020cfd04(o->w30, 1);
        sub_020cfec4(o->w30, 0, (o->w38 << 4) + 0x48, 0);
        sub_020cfec4(o->w30, 1, (o->w38 << 4) + 0x48, 0);
        o->state = 0x66;
        return;
    case 0x66:
        sel = o->w38;
        flags = 0;
        if (sub_0208113c() != 0) {
            a = sub_0208118c();
            res = sub_020ccd2c(g_arm9_0211CD84, 4, a, sub_0208119c());
            if (sub_0208114c() != 0) {
                if (res == o->w38) {
                    flags |= 1;
                }
            }
            if (flags == 0 && res >= 0 && res < 4) {
                sel = res;
            }
        } else {
            if (sub_020ccbdc(0x40, o->w38 == 0) != 0) {
                sel = (sel + 3) % 4;
            }
            if (sub_020ccbdc(0x80, o->w38 == 3) != 0) {
                sel = (sel + 5) % 4;
            }
            if (sub_02080abc() & 1) {
                flags |= 1;
            }
            if (sub_02080abc() & 2) {
                flags |= 2;
            }
        }
        if (flags & 1) {
            sub_0204bfa4(1);
            o->state = 0x67;
            return;
        }
        if (flags & 2) {
            sub_0204bfa4(3);
            o->w38 = 3;
            o->state = 0x67;
            return;
        }
        if (sel == o->w38) {
            return;
        }
        sub_020cfec4(o->w30, 0, (sel << 4) + 0x48, 1);
        sub_020cfec4(o->w30, 1, (sel << 4) + 0x48, 1);
        sub_0204bfa4(0);
        o->w38 = sel;
        return;
    case 0x67:
        sub_0204fbf8(o->b35, 0x21, 8);
        sub_020cfd94(o->w30, 0);
        sub_020cfd94(o->w30, 1);
        o->state = 0x68;
        return;
    case 0x68:
        if (sub_0204fc64(o->b35) == 1) {
            return;
        }
        if (o->w38 == 0) {
            o->w44 = sub_020e9400();
            o->w48 = 0;
            if (o->w44 != 0) {
                sub_0203db84(0, sub_020ccee8(o->w44));
            }
            sub_020e9424(&o->s4c);
            if (o->w1c != 1) {
                r = sub_020ed460(o);
                if (r >= 0) {
                    o->h74 = r;
                    o->state = 0x190;
                    return;
                }
            }
            o->state = 0x1f4;
            return;
        } else if (o->w38 == 1) {
            o->state = 0x12c;
            return;
        } else if (o->w38 == 2) {
            o->w44 = sub_020e9400();
            o->w48 = 0;
            if (o->w44 != 0) {
                sub_0203db84(0, sub_020ccee8(o->w44));
            }
            sub_020e9424(&o->s4c);
            o->state = 0xc8;
            return;
        } else if (o->w38 == 3) {
            o->state = 2;
        }
        return;
    case 0x2710:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020e92e4();
        o->state = 0x2711;
        return;
    case 0x2711:
        if (sub_020e9304() == 0) {
            return;
        }
        sub_02286090();
        sub_020eb830(o);
        sub_020823e8(g_arm9_021FA8E8);
        return;
    case 0xc8:
        if (sub_020ed658(o) != 0) {
            o->h74 = 0x172;
            o->state = 0xdc;
            return;
        }
        if (sub_020ed7c0(o) != 0) {
            o->h74 = 0x171;
            o->state = 0xdc;
            return;
        }
        if (sub_02030c20(o->w44) & 6) {
            o->w78 = 1;
        } else if (sub_02030c20(o->w44) & 0x10) {
            o->w78 = 2;
        } else {
            o->w78 = 0;
        }
        o->state = 0xc9;
        return;
    case 0xc9:
        sub_0202c1a8(g_arm9_02130808[o->w78].h, 1, 0, 0xd, 0xe, 0);
        o->state = 0xca;
        return;
    case 0xca:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 0xcb;
            return;
        }
        o->state = 2;
        return;
    case 0xcb:
        sub_0202c1a8(g_arm9_0213080A[o->w78].h, 1, 0, 0xd, 0xe, 0);
        o->state = 0xcc;
        return;
    case 0xcc:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 0xcd;
            return;
        }
        o->state = 2;
        return;
    case 0xcd:
        sub_0202c1a8(g_arm9_0213080C[o->w78].h, 1, 0, 0xd, 0xe, 0);
        o->state = 0xce;
        return;
    case 0xce:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 0xcf;
            return;
        }
        o->state = 2;
        return;
    case 0xcf:
        sub_0202c1a8(g_arm9_0213080E[o->w78].h, 1, 0, 0xd, 0xe, 2);
        o->state = 0xd0;
        return;
    case 0xd0:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0xd1;
        return;
    case 0xd1:
        sub_020ed838(o);
        sub_020e92e4();
        o->state = 0xd2;
        return;
    case 0xd2:
        if (sub_020e9304() == 0) {
            return;
        }
        o->s4c.ha = 0;
        o->s4c.hc = 0;
        o->s4c.he = 0;
        o->state = 10;
        return;
    case 0xdc:
        sub_0204bfa4(4);
        sub_0202c1a8(o->h74, 1, 0, 0xd, 0xe, 2);
        o->state = 0xdd;
        return;
    case 0xdd:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 2;
        return;
    case 0x12c:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x12d;
        return;
    case 0x12d:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        o->w44 = sub_020e9400();
        o->w48 = 0;
        sub_020e9424(&o->s4c);
        sub_020e92e4();
        sub_02286090();
        sub_020eb830(o);
        sub_0202de40();
        sub_0202de5c();
        o->state = 0x12e;
        return;
    case 0x12e:
        if (sub_020e9304() == 0) {
            return;
        }
        sub_0202a610(2);
        sub_0202a610(4);
        sub_0205b53c(o->w44);
        o->state = 0x12f;
        return;
    case 0x12f:
        if (sub_0205b9c0() == 0) {
            return;
        }
        sub_0202de40();
        sub_0202de5c();
        sub_0202a610(1);
        sub_0202a610(3);
        sub_0202eb88(4);
        sub_0202eb88(5);
        reg_GX_POWCNT |= 0x8000;
        sub_0204e82c(0, 1);
        sub_0204e848(0, 1);
        o->state = 0x130;
        return;
    case 0x130:
        o->state = 0;
        return;
    case 0x190:
        sub_0204bfa4(4);
        sub_0202c1a8(o->h74, 1, 0, 0xd, 0xe, 2);
        o->state = 0x191;
        return;
    case 0x191:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 2;
        return;
    case 0x1f4:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x1f5;
        return;
    case 0x1f5:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_02286090();
        sub_020e92e4();
        o->state = 0x1f6;
        return;
    case 0x1f6:
        if (sub_020e9304() == 0) {
            return;
        }
        if (o->w1c == 1) {
            o->state = 0x4b0;
            return;
        }
        o->state = 0x258;
        return;
    case 0x4b0:
        sub_020eb6c8();
        sub_020603f0();
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x4b1;
        return;
    case 0x4b1:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_02035ed8(o->w44, 7, 7, 7, 7, 0);
        o->state = 0x4b2;
        return;
    case 0x4b2:
        if (sub_02036c80() == 1) {
            return;
        }
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x4b3;
        return;
    case 0x4b3:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_02060524();
        sub_020eb640();
        o->state = 10;
        return;
    case 0x320:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x321;
        return;
    case 0x321:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020edc08();
        sub_020e92e4();
        o->state = 0x322;
        return;
    case 0x322:
        if (sub_020e9304() == 0) {
            return;
        }
        if (sub_020edc28() != 0) {
            o->state = 10;
        }
        return;
    case 0x258:
        o->s60.w0 = 0x7e;
        o->s60.w4 = 1;
        o->s60.h8 = 0;
        o->s60.ha = 0;
        o->s60.hc = 0;
        o->s60.he = 0;
        o->s60.w10 = (s32)o->w44;
        o->state = 0x259;
        switch (sub_020eb31c(o, o->w44)) {
        case -1:
        default:
            o->s60.w4 = 1;
            break;
        case 0:
            o->s60.w4 = 2;
            break;
        case 1:
            o->s60.w4 = 3;
            break;
        case 2:
            o->s60.w4 = 4;
            break;
        case 3:
            o->s60.w4 = 5;
            break;
        case 4:
            o->s60.w4 = 1;
            break;
        case 5:
            o->s60.w4 = 6;
            break;
        }
        sub_020e905c(o->w24, o->w28, o->w2c, o->s60, 7, 7, 0x18);
        sub_020e9330(1);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x259;
        return;
    case 0x259:
        sub_020edb6c(o->w44);
        o->state = 0x25a;
        return;
    case 0x25a:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020e9330(2);
        o->state = 0x25b;
        return;
    case 0x25b:
        r = sub_020e9320();
        if (r == 0) {
            return;
        }
        sub_020e9330(1);
        if (r == 2) {
            sub_0204bfa4(3);
            o->state = 0x320;
            return;
        }
        if (r != 1) {
            return;
        }
        sub_0204bfa4(1);
        o->w48 = sub_020e9400();
        sub_020e9424(&o->s60);
        if (o->w48 != 0) {
            sub_0203db84(1, sub_020ccee8(o->w48));
        }
        o->state = 0x25c;
        return;
    case 0x25c:
        r = sub_020ed494(o);
        if (r >= 0) {
            o->h74 = r;
            o->state = 0x2bc;
            return;
        }
        if (o->w48 == 0) {
            o->state = 0x384;
            return;
        }
        o->state = 0x3e8;
        return;
    case 0x2bc:
        sub_0204bfa4(4);
        sub_0202c1a8(o->h74, 1, 0, 0xd, 0xe, 2);
        o->state = 0x2bd;
        return;
    case 0x2bd:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0x25a;
        return;
    case 0x384:
        switch (o->s60.w4) {
        case 1:
            msg = 0x168;
            o->h74 = 0x16b;
            break;
        case 2:
            sub_0203db84(2, sub_020cd308(o->w28));
            msg = 0x169;
            o->h74 = 0x16c;
            break;
        case 3:
            sub_0203db84(2, sub_020cd308(o->w28 + 0x78));
            msg = 0x169;
            o->h74 = 0x16c;
            break;
        case 4:
            sub_0203db84(2, sub_020cd308(o->w28 + 0xf0));
            msg = 0x169;
            o->h74 = 0x16c;
            break;
        case 5:
            sub_0203db84(2, sub_020cd308(o->w28 + 0x168));
            msg = 0x169;
            o->h74 = 0x16c;
            break;
        case 6:
            msg = 0x16a;
            o->h74 = 0x16d;
            break;
        case 0:
        default:
            o->h74 = 0x16c;
            msg = 0x168;
            break;
        }
        sub_0202c1a8(msg, 1, 0, 0xd, 0xe, 0);
        o->state = 0x385;
        return;
    case 0x385:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            if (sub_02030b2c(*o->w44) >= 0) {
                o->state = 0x387;
            } else {
                o->state = 0x389;
            }
        } else {
            o->state = 0x25a;
        }
        return;
    case 0x387:
        sub_0202c1a8(0x16f, 1, 0, 0xd, 0xe, 0);
        o->state = 0x388;
        return;
    case 0x388:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 0x389;
            return;
        }
        o->state = 0x25a;
        return;
    case 0x389:
        sub_0202c1a8(o->h74, 1, 0, 0xd, 0xe, 2);
        o->state = 0x38a;
        return;
    case 0x38a:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0x38b;
        return;
    case 0x38b:
        sub_020ed8a0(o);
        o->s4c.ha = 0;
        o->s4c.hc = 0;
        o->s4c.he = 0;
        o->state = 0x320;
        return;
    case 0x3e8:
        sub_0202c1a8(0x16e, 1, 0, 0xd, 0xe, 0);
        o->state = 0x3e9;
        return;
    case 0x3e9:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            if (sub_02030b2c(*o->w44) >= 0 || sub_02030b2c(*o->w48) >= 0) {
                o->state = 0x3ea;
            } else {
                o->state = 0x3ec;
            }
        } else {
            o->state = 0x25a;
        }
        return;
    case 0x3ea:
        sub_0202c1a8(0x16f, 1, 0, 0xd, 0xe, 0);
        o->state = 0x3eb;
        return;
    case 0x3eb:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 0x3ec;
            return;
        }
        o->state = 0x25a;
        return;
    case 0x3ec:
        sub_0203db84(0, sub_020ccee8(o->w44));
        switch (sub_020eb31c(o, o->w48)) {
        case 0:
        default:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(o->w28));
            break;
        case 1:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(o->w28 + 0x78));
            break;
        case 2:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(o->w28 + 0xf0));
            break;
        case 3:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(o->w28 + 0x168));
            break;
        case 4:
            msg = 0x16b;
            break;
        case 5:
            msg = 0x16d;
            break;
        }
        sub_0202c1a8(msg, 1, 0, 0xd, 0xe, 2);
        o->state = 0x3ed;
        return;
    case 0x3ed:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0x3ee;
        return;
    case 0x3ee:
        sub_0203db84(0, sub_020ccee8(o->w48));
        switch (sub_020eb31c(o, o->w44)) {
        case 0:
        default:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(o->w28));
            break;
        case 1:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(o->w28 + 0x78));
            break;
        case 2:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(o->w28 + 0xf0));
            break;
        case 3:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(o->w28 + 0x168));
            break;
        case 4:
            msg = 0x16b;
            break;
        case 5:
            msg = 0x16d;
            break;
        }
        sub_0202c1a8(msg, 1, 0, 0xd, 0xe, 2);
        o->state = 0x3ef;
        return;
    case 0x3ef:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0x3f0;
        return;
    case 0x3f0:
        sub_020ed940(o);
        o->s4c.ha = 0;
        o->s4c.hc = 0;
        o->s4c.he = 0;
        o->state = 0x320;
        break;
    }
}
