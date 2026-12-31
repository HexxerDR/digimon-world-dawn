#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 state;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    s32 w34;
    s32 w38;
    u8 b3c;
    volatile u8 b3d;
    u8 pad3e[2];
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4c;
} O_020E77BC;

extern u8 g_0212fd0a[];
extern u8 g_0212fdfc[];
extern u16 g_0212fcf8[];
extern u8 g_0212fd9a[];
extern u8 g_021300a8[];
extern u16 g_0212fd02[];
extern u8 g_0212fd4a[];
extern u8 g_0212fee4[];
extern u16 g_0212fcfc[];

extern O_020E77BC *sub_0208245c(void);
extern void sub_0204ef08(s32, s32, s32);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_020e7090(s32, s32);
extern void sub_020cc960(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern s32 sub_020cf668(s32, void *);
extern s32 sub_020cf7c0(s32, s32);
extern s32 sub_020cf9a8(s32, s32, u32);
extern s32 sub_0208113c(void);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern s32 sub_0208114c(void);
extern s32 sub_020cfb40(s32, s32, s32, s32);
extern void sub_0204bfa4(s32);
extern s32 sub_020ccbdc(s32, s32);
extern u32 sub_02080abc(void);
extern void sub_020cfd94(s32, s32);
extern void sub_020cfd04(s32, s32);
extern void sub_020d3ab4(u16, s32);
extern s32 sub_020d3b28(void);
extern s32 sub_020d3ae4(s32);
extern void sub_020d3b34(void);
extern void sub_020cf6bc(s32);
extern void sub_020e713c(s32);
extern s32 sub_020cf88c(s32, s32, s32);
extern s32 sub_020cdcc4(void);
extern s32 sub_020e7754(void);
extern s32 sub_020304f4(void);
extern s32 sub_020e77b0(void);
extern void sub_020e71e0(void);
extern void sub_020e723c(s32);
extern void sub_020e72e0(void);
extern void sub_020cca80(s32, s32, s32);
extern void sub_020e7100(void);
extern void sub_020d2f58(void);
extern s32 sub_020d2f78(void);
extern s32 sub_020e7120(void);
extern void sub_020e75a8(O_020E77BC *);
extern void sub_0204f25c(s32);
extern void sub_020d5c40(s32, s32);
extern s32 sub_020d5cd8(void);
extern void sub_020823d8(O_020E77BC *);
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern s32 sub_0203df14(u16);
extern void sub_02051724(u8, s32, s32, s32, s32, s32, u16, u16, u16);
extern void sub_0204ff40(u8);

void func_arm9_020E77BC(void)
{
    O_020E77BC *o;
    s32 sel;
    s32 cancel;
    s32 ok;
    s32 hit;
    s32 r;
    s32 x;

    o = sub_0208245c();
    cancel = 0;
    ok = 0;
    switch (o->state) {
    case 0:
        sub_0204ef08(2, -1, 0xf);
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(7, 7);
        o->w28 = 0;
        o->w30 = 0;
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 1;
        break;
    case 1:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) != 1) {
            o->state = 0x3e8;
        }
        break;
    case 0x3e8:
        if (o->w28 < 0 || o->w28 >= 2) {
            o->w28 = 0;
        }
        o->w24 = sub_020cf314(g_0212fd0a, 4, 0, 1);
        sub_020cf668(o->w24, g_0212fdfc);
        sub_020cf7c0(o->w24, 0);
        o->state = 0x3e9;
        break;
    case 0x3e9:
        if (sub_020cf9a8(o->w24, -1, 2) == 1) {
            break;
        }
        o->state = 0x3ea;
        sub_020cf7c0(o->w24, o->w28 + 10);
        o->w40 = g_0212fcf8[o->w28];
    case 0x3ea:
        sel = o->w28;
        if (sub_0208113c() != 0) {
            hit = sub_0208118c();
            x = sub_0208119c();
            hit = sub_020cfb40(o->w24, -1, hit, x);
            if (sub_0208114c() != 0) {
                switch (hit) {
                case 0:
                    if (sel == 0 && sel == o->w28) {
                        ok = 1;
                    }
                    break;
                case 1:
                    if (sel == 1 && sel == o->w28) {
                        ok = 1;
                    }
                    break;
                case 3:
                    ok = 1;
                    break;
                case 2:
                    sub_0204bfa4(1);
                    cancel = 1;
                    break;
                }
            }
            if (ok == 0 && cancel == 0) {
                switch (hit) {
                case 0:
                    sel = 0;
                    break;
                case 1:
                    sel = 1;
                    break;
                }
            }
        } else if (sub_020ccbdc(0x40, o->w28 == 0) != 0) {
            sel = (o->w28 + 1) % 2;
        } else if (sub_020ccbdc(0x80, o->w28 == 1) != 0) {
            sel = (o->w28 + 3) % 2;
        } else if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            cancel = 1;
        } else if (sub_02080abc() & 1) {
            ok = 1;
        }
        if (ok != 0) {
            if (o->w28 >= 2) {
                o->w28 = 2;
            } else if (o->w28 <= 0) {
                o->w28 = 0;
            }
            sub_0204bfa4(1);
            sub_020cf7c0(o->w24, o->w28 + 0x14);
            sub_020cfd94(o->w24, 2);
            sub_020cfd94(o->w24, 3);
            o->w40 = -1;
            o->state = 0x3ed;
        } else if (cancel != 0) {
            o->w40 = -1;
            o->state = 0x3eb;
        } else if (sel != o->w28) {
            sub_0204bfa4(0);
            sub_020cf7c0(o->w24, sel + 10);
            o->w28 = sel;
            o->w40 = g_0212fcf8[sel];
        }
        break;
    case 0x3eb:
        sub_020cfd94(o->w24, 2);
        sub_020cfd94(o->w24, 3);
        sub_020d3ab4(0x4b, 1);
        o->state = 0x3ec;
        break;
    case 0x3ec:
        if (sub_020d3b28() == 1) {
            break;
        }
        r = sub_020d3ae4(1);
        if (r == -1) {
            break;
        }
        sub_020d3b34();
        if (r == 1) {
            sub_020cfd04(o->w24, 2);
            sub_020cfd04(o->w24, 3);
            o->w40 = g_0212fcf8[o->w28];
            o->state = 0x3ea;
        } else {
            sub_020cf7c0(o->w24, 0x1e);
            o->w28 = -1;
            o->state = 0x3ed;
        }
        break;
    case 0x3ed:
        if (sub_020cf9a8(o->w24, -1, 6) == 1) {
            break;
        }
        sub_020cf6bc(o->w24);
        o->w24 = -1;
        switch (o->w28) {
        case -1:
        default:
            o->state = 0xfa0;
            break;
        case 0:
            sub_020e713c(1);
            o->w34 = 1;
            o->w30 = 0;
            o->state = 0x7d0;
            break;
        case 1:
            sub_020e713c(2);
            o->w34 = 0;
            o->w30 = 0;
            o->state = 0xbb8;
            break;
        }
        break;
    case 0x7d0:
        if (o->w30 < 0 || o->w30 >= 4) {
            o->w30 = 0;
        }
        o->w2c = sub_020cf314(g_0212fd9a, 6, 0, 1);
        sub_020cf668(o->w2c, g_021300a8);
        sub_020cf88c(o->w2c, 1, o->w1c == 1);
        sub_020cf7c0(o->w2c, 0);
        o->state = 0x7d1;
        break;
    case 0x7d1:
        if (sub_020cf9a8(o->w2c, -1, 2) == 1) {
            break;
        }
        o->state = 0x7d2;
        sub_020cf7c0(o->w2c, o->w30 + 10);
        o->w40 = g_0212fd02[o->w30];
    case 0x7d2:
        sel = o->w30;
        if (sub_0208113c() != 0) {
            hit = sub_0208118c();
            x = sub_0208119c();
            hit = sub_020cfb40(o->w2c, -1, hit, x);
            if (sub_0208114c() != 0) {
                switch (hit) {
                case 0:
                    if (sel == 0 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 1:
                    if (sel == 1 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 2:
                    if (sel == 2 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 3:
                    if (sel == 3 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 5:
                    ok = 1;
                    break;
                case 4:
                    sub_0204bfa4(1);
                    cancel = 1;
                    break;
                }
            }
            if (ok == 0 && cancel == 0) {
                switch (hit) {
                case 0:
                    sel = 0;
                    break;
                case 1:
                    sel = 1;
                    break;
                case 2:
                    sel = 2;
                    break;
                case 3:
                    sel = 3;
                    break;
                }
            }
        } else if (sub_020ccbdc(0x40, o->w30 == 0) != 0) {
            sel = (o->w30 + 3) % 4;
        } else if (sub_020ccbdc(0x80, o->w30 == 3) != 0) {
            sel = (o->w30 + 5) % 4;
        } else if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            cancel = 1;
        } else if (sub_02080abc() & 1) {
            ok = 1;
        }
        if (ok != 0) {
            if (o->w30 >= 4) {
                o->w30 = 4;
            } else if (o->w30 <= 0) {
                o->w30 = 0;
            }
            o->w38 = -1;
            if (o->w30 == 1) {
                if (sub_020cdcc4() == 0) {
                    o->w38 = 0x48;
                }
            } else if (o->w30 == 2) {
                if (sub_020e7754() == 0) {
                    o->w38 = 0x49;
                }
            } else if (o->w30 == 3 && o->w1c == 0) {
                if (sub_020304f4() == 0x28) {
                    o->w38 = 0x44;
                } else if (sub_020e77b0() == 0) {
                    o->w38 = 0x4a;
                }
            }
            if (o->w38 != -1) {
                sub_020cfd94(o->w2c, 4);
                sub_020cfd94(o->w2c, 5);
                o->w40 = -1;
                o->state = 0x7d3;
                break;
            }
            sub_0204bfa4(1);
            sub_020cf7c0(o->w2c, o->w30 + 0x14);
            sub_020cfd94(o->w2c, 4);
            sub_020cfd94(o->w2c, 5);
            o->w40 = -1;
            o->state = 0x7d5;
        } else if (cancel != 0) {
            sub_020e71e0();
            sub_020cf7c0(o->w2c, 0x1e);
            sub_020cfd94(o->w2c, 4);
            sub_020cfd94(o->w2c, 5);
            o->w30 = -1;
            o->w40 = -1;
            o->state = 0x7d5;
        } else if (sel != o->w30) {
            sub_0204bfa4(0);
            sub_020cf7c0(o->w2c, sel + 10);
            o->w30 = sel;
            o->w40 = g_0212fd02[sel];
        }
        break;
    case 0x7d3:
        sub_0204bfa4(4);
        sub_020d3ab4(o->w38, -1);
        o->state = 0x7d4;
        break;
    case 0x7d4:
        if (sub_020d3ae4(1) == -1) {
            break;
        }
        sub_020d3b34();
        sub_020cfd04(o->w2c, 4);
        sub_020cfd04(o->w2c, 5);
        o->w40 = g_0212fd02[o->w30];
        o->state = 0x7d2;
        break;
    case 0x7d5:
        if (sub_020cf9a8(o->w2c, -1, 6) == 1) {
            break;
        }
        sub_020cf6bc(o->w2c);
        o->w2c = -1;
        switch (o->w30) {
        case -1:
        default:
            o->state = 0x3e8;
            break;
        case 0:
            sub_020e723c(3);
            o->state = 0x7da;
            break;
        case 1:
            sub_020e723c(4);
            o->state = 0x7da;
            break;
        case 2:
            sub_020e723c(5);
            o->state = 0x7da;
            break;
        case 3:
            sub_020e723c(o->w1c == 0 ? 6 : 7);
            o->state = 0x7da;
            break;
        }
        break;
    case 0x7da:
        sub_020d3ab4(0x4c, 1);
        o->state = 0x7db;
        break;
    case 0x7db:
        if (sub_020d3b28() == 1) {
            break;
        }
        r = sub_020d3ae4(1);
        if (r == -1) {
            break;
        }
        sub_020d3b34();
        if (r != 1) {
            o->state = 0xfa0;
            break;
        }
        sub_020e72e0();
        o->w44 = -1;
        o->state = 0x7d0;
        break;
    case 0xbb8:
        if (o->w30 < 0 || o->w30 >= 3) {
            o->w30 = 0;
        }
        o->w2c = sub_020cf314(g_0212fd4a, 5, 0, 1);
        sub_020cf668(o->w2c, g_0212fee4);
        sub_020cf7c0(o->w2c, 0);
        o->state = 0xbb9;
        break;
    case 0xbb9:
        if (sub_020cf9a8(o->w2c, -1, 2) == 1) {
            break;
        }
        o->state = 0xbba;
        sub_020cf7c0(o->w2c, o->w30 + 10);
        o->w40 = g_0212fcfc[o->w30];
    case 0xbba:
        sel = o->w30;
        if (sub_0208113c() != 0) {
            hit = sub_0208118c();
            x = sub_0208119c();
            hit = sub_020cfb40(o->w2c, -1, hit, x);
            if (sub_0208114c() != 0) {
                switch (hit) {
                case 0:
                    if (sel == 0 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 1:
                    if (sel == 1 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 2:
                    if (sel == 2 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 4:
                    ok = 1;
                    break;
                case 3:
                    sub_0204bfa4(1);
                    cancel = 1;
                    break;
                }
            }
            if (ok == 0 && cancel == 0) {
                switch (hit) {
                case 0:
                    sel = 0;
                    break;
                case 1:
                    sel = 1;
                    break;
                case 2:
                    sel = 2;
                    break;
                }
            }
        } else if (sub_020ccbdc(0x40, o->w30 == 0) != 0) {
            sel = (o->w30 + 2) % 3;
        } else if (sub_020ccbdc(0x80, o->w30 == 2) != 0) {
            sel = (o->w30 + 4) % 3;
        } else if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            cancel = 1;
        } else if (sub_02080abc() & 1) {
            ok = 1;
        }
        if (ok != 0) {
            if (o->w30 >= 3) {
                o->w30 = 3;
            } else if (o->w30 <= 0) {
                o->w30 = 0;
            }
            o->w38 = -1;
            if (o->w30 != 0) {
                if (sub_020cdcc4() == 0) {
                    o->w38 = 0x48;
                }
            }
            if (o->w38 != -1) {
                sub_020cfd94(o->w2c, 3);
                sub_020cfd94(o->w2c, 4);
                o->w40 = -1;
                o->state = 0xbbb;
                break;
            }
            sub_0204bfa4(1);
            sub_020cf7c0(o->w2c, o->w30 + 0x14);
            sub_020cfd94(o->w2c, 3);
            sub_020cfd94(o->w2c, 4);
            o->w40 = -1;
            o->state = 0xbbd;
        } else if (cancel != 0) {
            sub_020e71e0();
            sub_020cf7c0(o->w2c, 0x1e);
            sub_020cfd94(o->w2c, 3);
            sub_020cfd94(o->w2c, 4);
            o->w30 = -1;
            o->w40 = -1;
            o->state = 0xbbd;
        } else if (sel != o->w30) {
            sub_0204bfa4(0);
            sub_020cf7c0(o->w2c, sel + 10);
            o->w30 = sel;
            o->w40 = g_0212fcfc[sel];
        }
        break;
    case 0xbbb:
        sub_0204bfa4(4);
        sub_020d3ab4(o->w38, -1);
        o->state = 0xbbc;
        break;
    case 0xbbc:
        if (sub_020d3ae4(1) == -1) {
            break;
        }
        sub_020d3b34();
        sub_020cfd04(o->w2c, 4);
        sub_020cfd04(o->w2c, 5);
        o->w40 = g_0212fcfc[o->w30];
        o->state = 0xbba;
        break;
    case 0xbbd:
        if (sub_020cf9a8(o->w2c, -1, 6) == 1) {
            break;
        }
        sub_020cf6bc(o->w2c);
        o->w2c = -1;
        switch (o->w30) {
        case -1:
        default:
            o->state = 0x3e8;
            break;
        case 0:
            sub_020e723c(8);
            o->state = 0xbc2;
            break;
        case 1:
            sub_020e723c(9);
            o->state = 0xbc2;
            break;
        case 2:
            sub_020e723c(10);
            o->state = 0xbc2;
            break;
        }
        break;
    case 0xbc2:
        sub_020d3ab4(0x4c, 1);
        o->state = 0xbc3;
        break;
    case 0xbc3:
        if (sub_020d3b28() == 1) {
            break;
        }
        r = sub_020d3ae4(1);
        if (r == -1) {
            break;
        }
        sub_020d3b34();
        if (r != 1) {
            o->state = 0xfa0;
            break;
        }
        sub_020e72e0();
        o->w44 = -1;
        o->state = 0xbb8;
        break;
    case 0xfa0:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0xfa1;
        break;
    case 0xfa1:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        sub_020e7100();
        sub_020d2f58();
        o->state = 0xfa2;
        break;
    case 0xfa2:
        if (sub_020d2f78() == 0) {
            break;
        }
        if (sub_020e7120() == 0) {
            break;
        }
        sub_020e75a8(o);
        sub_0204f25c(2);
        if (o->w28 != -1) {
            o->state = 0x1388;
        } else {
            o->state = 0x1770;
        }
        break;
    case 0x1388:
        o->w48 = 5;
        o->w4c = 0;
        if (o->w34 == 1) {
            if (o->w30 == 0) {
                o->w48 = 0;
                o->w4c = 0;
            } else if (o->w30 == 1) {
                o->w48 = 1;
                o->w4c = 0;
            } else if (o->w30 == 2) {
                o->w48 = 2;
                o->w4c = 0;
            } else if (o->w30 == 3) {
                o->w48 = o->w1c == 0 ? 3 : 4;
                o->w4c = 0;
            }
        } else {
            if (o->w30 == 0) {
                o->w48 = 0;
                o->w4c = 1;
            } else if (o->w30 == 1) {
                o->w48 = 1;
                o->w4c = 1;
            } else if (o->w30 == 2) {
                o->w48 = 1;
                o->w4c = 2;
            }
        }
        sub_020d5c40(o->w48, o->w4c);
        o->state = 0x1389;
        break;
    case 0x1389:
        if (sub_020d5cd8() != 0) {
            o->state = 0x1770;
        }
        break;
    case 0x1770:
        sub_020823d8(sub_0208245c());
        break;
    }
    if (o->b3d == 0xff || o->w40 == o->w44) {
        return;
    }
    sub_0204fe74(o->b3d, 1, 2, 0x1e, 2, 0xffff);
    if (o->w40 >= 0) {
        sub_02051724(o->b3d, 1, 2, 0x1e, 2, sub_0203df14(o->w40), 0, 2, 0x84);
    }
    sub_0204ff40(o->b3d);
    o->w44 = o->w40;
}
