#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 padC[4];
    s32 w10;
    u16 h14;
    u8 pad16[2];
} E02291294;

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 w20;
    s32 w24;
    u8 pad28[8];
    s32 w30;
    u8 pad34[5];
    u8 b39;
    u8 b3a;
    u8 pad3b;
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
    s16 h48;
    u8 pad4a[2];
    E02291294 *w4c;
    s32 w50;
    s32 w54;
    s32 w58;
    s32 w5c;
    u16 h60;
} O02291294;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} C02291294;

typedef struct {
    C02291294 a;
    u8 pad4[4];
    C02291294 b;
} G02291294;

extern G02291294 g_02297e80;

extern O02291294 *sub_02290dcc(void);
extern s32 sub_0208113c(void);
extern u32 sub_0208118c(void);
extern u32 sub_0208119c(void);
extern s32 sub_0208114c(void);
extern void sub_020cfd94(s32, s32);
extern void sub_020cfd04(s32, s32);
extern s32 sub_020ccd2c(C02291294, s32, u32, u32);
extern u32 sub_020cfb40(s32, s32, u32, u32);
extern s32 sub_02028540(s32);
extern s32 sub_02028090(s32, s32);
extern s32 sub_020284cc(void);
extern s32 sub_020285d0(s32, s32);
extern u32 sub_02080abc(void);
extern u32 sub_02080aec(void);
extern s32 sub_020ccbdc(s32, s32);
extern void sub_0204bfa4(s32);
extern void sub_020cfec4(s32, s32, s32, s32);
extern void sub_020cfc44(s32, s32, s32, s32);
extern void sub_020cfe24(s32, s32, s32, s32);
extern void sub_022923d0(O02291294 *, s32);
extern void sub_0229249c(O02291294 *);
extern s32 sub_02292818(O02291294 *, s32);
extern s32 sub_0229298c(O02291294 *);
extern void sub_0204fc2c(u8, s32, s32, s32, s32);
extern s32 sub_0204fc64(u8);
extern void sub_0204fbf8(u8, s32, s32);
extern void sub_0203db84(s16, s32);
extern void sub_0202c1a8(s32, s32, s32, s32, s32, u16);
extern s32 sub_0202cbc4(void);
extern s32 sub_0202cbf8(void);
extern void sub_0202cb34(void);

void func_ov06_02291294(void)
{
    O02291294 *o;
    C02291294 col;
    s32 flags;
    s32 d;
    s32 v;
    s32 r;
    s16 q;
    s16 oh48;
    s16 oh46;
    s16 oh44;
    s32 o58;
    s32 hit;
    s32 id;
    u32 y;
    u32 x;

    o = sub_02290dcc();
    flags = 0;
    o->w20 = 0;
    if (o->w24 != 1) {
        return;
    }
    if (o->w50 <= 6) {
        sub_020cfd94(o->w3c, 7);
    } else {
        sub_020cfd04(o->w3c, 7);
    }

    switch (o->state) {
    case 0:
        if (o->w50 == 0) {
            o->state = 10;
            return;
        }
        oh48 = o->h48;
        oh46 = o->h46;
        oh44 = o->h44;
        if (sub_0208113c() != 0) {
            x = sub_0208118c();
            y = sub_0208119c();
            col = g_02297e80.b;
            hit = sub_020ccd2c(col, 6, x, y);
            if (o->w50 < 6) {
                if (hit >= o->w50) {
                    hit = -1;
                }
            }
            if (sub_0208114c() != 0) {
                switch ((s32)sub_020cfb40(o->w3c, -1, x, y)) {
                case 0:
                case 3:
                case 4:
                    break;
                case 1:
                    flags |= 2;
                    break;
                case 2:
                    flags |= 4;
                    break;
                case 5:
                    if (o->h46 > 0) {
                        o->h46--;
                        flags |= 0x200;
                        o->h44--;
                    }
                    break;
                case 6:
                    if (o->h46 < o->w50 - 6) {
                        o->h46++;
                        flags |= 0x200;
                        o->h44++;
                    }
                    break;
                case -1:
                    if (o->h44 == o->h46 + hit) {
                        flags |= 1;
                    }
                    break;
                default:
                    break;
                }
            }
            if (flags == 0 && hit >= 0) {
                flags |= 0x100;
                o->h44 = (s16)(o->h46 + hit);
            }
            if (flags == 0 && o->w50 > 6 && x >= 0xe8 && x <= 0xf8 && y >= 0x20 && y <= 0x90) {
                hit = o->w50 - 6;
                x = sub_02028090(0x42c00000, sub_02028540(hit));
                sub_02028090(sub_02028540(y - 0x28), x);
                q = (s16)sub_020284cc();
                if (q < 0) {
                    q = 0;
                }
                if (q > hit) {
                    q = (s16)hit;
                }
                d = o->h44 - o->h46;
                flags |= 0x200;
                o->h46 = q;
                o->h44 = (s16)(q + d);
            }
        } else {
            if (sub_02080abc() & 1) {
                flags |= 1;
            } else if (sub_02080abc() & 2) {
                flags |= 2;
            } else if (sub_02080abc() & 0x400) {
                flags |= 4;
            } else if (sub_020ccbdc(0x40, o->h44 == 0)) {
                flags |= 8;
            } else if (sub_020ccbdc(0x80, o->h44 == o->w50 - 1)) {
                flags |= 0x10;
            } else if (sub_02080aec() & 0x20) {
                flags |= 0x20;
            } else if (sub_02080aec() & 0x10) {
                flags |= 0x40;
            }
        }

        if (o->w30 == 0) {
            flags &= ~1;
        }
        if (flags & 2) {
            sub_0204bfa4(3);
            o->w20 = 4;
            return;
        }
        if (flags & 4) {
            o->w40 = (o->w40 + 1) % 3;
            if (o->w4c != 0 && o->w50 > 1) {
                sub_022923d0(o, o->w40);
                sub_0229249c(o);
                flags |= 0x80;
                sub_020cfc44(o->w3c, 2, o->w40, 1);
                sub_0204bfa4(0xe);
            }
        } else if (flags & 1) {
            if (o->w4c[o->h44].h14 == 0x80) {
                sub_0204bfa4(1);
                sub_020cfc44(o->w3c, 3, 1, 1);
                sub_020cfc44(o->w3c, 4, 3, 1);
                sub_020cfd94(o->w3c, 1);
                sub_020cfd94(o->w3c, 2);
                o->state = 1;
                return;
            }
            sub_0204bfa4(4);
        }

        if (flags != 0) {
            if (flags & 8) {
                o->h44 = (s16)((o->h44 + o->w50 - 1) % o->w50);
            } else if (flags & 0x10) {
                o->h44 = (s16)((o->h44 + o->w50 + 1) % o->w50);
            } else if (flags & 0x20) {
                if (o->w50 <= 6) {
                    if (o->h44 != 0) {
                        o->h44 = 0;
                    }
                } else {
                    d = o->h44 - o->h46;
                    if (o->h46 == 0) {
                        d = 0;
                    } else {
                        o->h46 = (s16)(o->h46 - 6);
                        if (o->h46 < 0) {
                            o->h46 = 0;
                        }
                    }
                    o->h44 = (s16)(o->h46 + d);
                }
            } else if (flags & 0x40) {
                if (o->w50 <= 6) {
                    if (o->h44 != o->w50 - 1) {
                        o->h44 = (s16)(o->w50 - 1);
                    }
                } else {
                    d = o->h44 - o->h46;
                    if (o->h46 == o->w50 - 6) {
                        d = 5;
                    } else {
                        o->h46 = (s16)(o->h46 + 6);
                        if (o->h46 >= o->w50 - 6) {
                            o->h46 = (s16)(o->w50 - 6);
                        }
                    }
                    o->h44 = (s16)(o->h46 + d);
                }
            }

            if (o->h44 < o->h46 || o->h44 >= o->h46 + 6) {
                if (o->h44 < o->h46) {
                    o->h46 = o->h44;
                } else if (o->h44 >= o->h46 + 6) {
                    o->h46 = (s16)(o->h44 - 5);
                }
            }

            if (o->h44 < o->h46 || o->h44 >= o->h46 + 6) {
                if (o->h44 < o->h46) {
                    o->h48 = 0;
                } else if (o->h44 >= o->h46 + 6) {
                    o->h48 = 5;
                }
            } else {
                o->h48 = (s16)(o->h44 - o->h46);
            }

            if (oh48 != o->h48) {
                sub_020cfec4(o->w3c, 3, o->h48 * 16 + 0x28, 1);
                sub_020cfec4(o->w3c, 4, o->h48 * 16 + 0x28, 1);
            }
            if (oh46 != o->h46 || (flags & 0x200)) {
                sub_0229249c(o);
            }
            if (!(oh48 == o->h48 && oh44 == o->h44)) {
                sub_0204bfa4(0);
            }

            r = o->w50;
            if (r > 6) {
                v = sub_020285d0(0x42c00000, sub_02028540(o->h46));
                sub_02028090(v, sub_02028540(r - 6));
                sub_020cfec4(o->w3c, 7, sub_020284cc() + 0x20, 1);
            }
        }

        if (o->h46 == 0) {
            sub_020cfd94(o->w3c, 5);
        } else {
            sub_020cfd04(o->w3c, 5);
        }
        if (o->h46 >= o->w50 - 6) {
            sub_020cfd94(o->w3c, 6);
        } else {
            sub_020cfd04(o->w3c, 6);
        }
        return;

    case 1:
        o->w54 = 0;
        if (o->w30 == 0) {
            o->w54 = 3;
        } else if (o->w4c[o->h44].w10 == 0) {
            o->w54 = 2;
        } else {
            o->w54 = 5;
        }
        o->w58 = sub_02292818(o, o->w54);
        o->w5c = sub_0229298c(o);
        sub_0204fc2c(o->b39, 0x16, 6, 4, 4);
        if (o->w30 != 0) {
            sub_0204fc2c(o->b3a, 0xe, 0x13, 2, 2);
        }
        o->state = 2;
        return;

    case 2:
        if (sub_0204fc64(o->b39) == 1) {
            return;
        }
        if (sub_0204fc64(o->b3a) == 1) {
            return;
        }
        sub_020cfe24(o->w3c, 0xe, 0xbc, 0);
        sub_020cfe24(o->w3c, 0xf, 0xdc, 0);
        sub_020cfec4(o->w3c, 0xe, o->w58 * 16 + 0x38, 0);
        sub_020cfec4(o->w3c, 0xf, o->w58 * 16 + 0x38, 0);
        sub_020cfec4(o->w3c, 0x10, o->w5c == 1 ? 0x96 : 0xd6, 0);
        sub_020cfec4(o->w3c, 0x11, o->w5c == 2 ? 0x96 : 0xd6, 0);
        o->state = 3;
        return;

    case 3:
        o58 = o->w58;
        if (sub_0208113c() != 0) {
            x = sub_0208118c();
            y = sub_0208119c();
            col = g_02297e80.a;
            hit = sub_020ccd2c(col, 4, x, y);
            if (sub_0208114c() != 0) {
                if (hit == o->w58) {
                    flags |= 1;
                }
            }
            if (flags == 0 && hit >= 0) {
                o->w58 = hit;
                flags |= 0x100;
            }
        } else {
            if (sub_020ccbdc(0x40, o->w58 == 0)) {
                o->w58 = (o->w58 + 3) % 4;
                flags |= 0x100;
            } else if (sub_020ccbdc(0x80, o->w58 == 3)) {
                flags |= 0x100;
                o->w58 = (o->w58 + 5) % 4;
            } else if (sub_02080abc() & 2) {
                flags |= 2;
            } else if (sub_02080abc() & 1) {
                flags |= 1;
            }
        }
        if (flags & 1) {
            if (o->w54 & (1 << o->w58)) {
                flags &= ~1;
            }
        }
        if (flags & 3) {
            sub_020cfec4(o->w3c, 0xe, 0x3e7, 0);
            sub_020cfec4(o->w3c, 0xf, 0x3e7, 0);
            sub_0204fbf8(o->b39, 0x26, 6);
            sub_0204fbf8(o->b3a, 0xe, 0x1b);
            sub_020cfec4(o->w3c, 0x10, 0xd6, 0);
            sub_020cfec4(o->w3c, 0x11, 0xd6, 0);
            sub_0204bfa4(3);
        }
        if (flags & 0x100) {
            sub_020cfec4(o->w3c, 0xe, o->w58 * 16 + 0x38, 1);
            sub_020cfec4(o->w3c, 0xf, o->w58 * 16 + 0x38, 1);
        } else if (flags & 2) {
            sub_0204bfa4(3);
            o->state = 8;
        } else if (flags & 1) {
            sub_0203db84(0, o->w4c[o->h44].w8);
            sub_0204bfa4(1);
            if (o->w58 == 0) {
                id = 0x147;
                if (o->w5c == 2) {
                    sub_0204bfa4(4);
                    sub_0202c1a8(0x14e, 1, 0, 0xc, 7, 2);
                    o->state = 8;
                    return;
                }
            } else if (o->w58 == 1) {
                id = 0x148;
            } else if (o->w58 == 2) {
                id = 0x149;
            } else if (o->w58 == 3) {
                o->state = 8;
                return;
            }
            sub_0202c1a8(id, 1, 0, 0xc, 7, 0);
            o->state = 4;
        }
        if (o58 != o->w58) {
            sub_0204bfa4(0);
        }
        return;

    case 4:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r < 0) {
            return;
        }
        sub_0202cb34();
        switch (r) {
        case 0:
            if (o->w58 == 2) {
                o->state = 5;
                return;
            }
            if (o->w58 == 0) {
                o->h60 = 0x14b;
                o->state = 7;
                return;
            }
            if (o->w58 != 1) {
                return;
            }
            o->h60 = 0x14c;
            o->state = 7;
            return;
        case 1:
            sub_0202cb34();
            o->state = 8;
            return;
        }
        return;

    case 5:
        sub_0203db84(0, o->w4c[o->h44].w8);
        sub_0202c1a8(0x14a, 1, 0, 0xc, 7, 0);
        o->state = 6;
        return;

    case 6:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r < 0) {
            return;
        }
        sub_0202cb34();
        if (r != 0) {
            if (r == 1) {
                o->state = 8;
            }
            return;
        }
        o->h60 = 0x14d;
        o->state = 7;
        return;

    case 7:
        sub_0203db84(0, o->w4c[o->h44].w8);
        sub_0202c1a8(o->h60, 1, 0, 0xc, 7, 2);
        o->state = 9;
        return;

    case 8:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        sub_020cfc44(o->w3c, 3, 0, -1);
        sub_020cfc44(o->w3c, 4, 2, -1);
        sub_020cfd04(o->w3c, 1);
        sub_020cfd04(o->w3c, 2);
        o->state = 0;
        return;

    case 9:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        switch (o->h60) {
        case 0x14b:
            o->w20 = 1;
            break;
        case 0x14c:
            o->w20 = 2;
            break;
        case 0x14d:
            o->w20 = 3;
            break;
        }
        o->state = 12;
        return;

    case 10:
        sub_0204bfa4(4);
        sub_0202c1a8(0x14f, 1, 0, 0xc, 7, 2);
        o->state = 11;
        return;

    case 11:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        o->w20 = 4;
        o->state = 12;
        return;
    }
}
