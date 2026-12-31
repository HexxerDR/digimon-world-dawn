#include "types.h"

typedef struct {
    u8 b[4];
} Rect020E99D4;

typedef struct {
    u32 v[4];
} Tab020E99D4;

typedef struct {
    u8 pad0[0x28];
    u8 b28;
    u8 pad29;
    u16 h2a;
    u8 pad2c[4];
    u32 w30;
    u8 pad34[8];
    s32 w3c;
    s32 w40;
    u8 pad44[0xc];
    s32 w50;
    s32 w54;
    s32 w58;
    u8 pad5c[4];
    s16 h60;
    s16 h62;
    s16 h64;
    u16 h66;
} Obj020E99D4;

extern Rect020E99D4 data_0211CD34[];
extern Tab020E99D4 data_0211CD54;

Obj020E99D4 *sub_0208245c(void);
void sub_020e98fc(Obj020E99D4 *);
void sub_020cfd94(s32, s32);
void sub_020cfd04(s32, s32);
s32 sub_0208113c(void);
s32 sub_0208114c(void);
u32 sub_0208118c(void);
u32 sub_0208119c(void);
s32 sub_020ccd2c(Rect020E99D4, s32, u32, u32);
s32 sub_020cfb40(s32, s32, u32, u32);
u32 sub_02080abc(void);
u32 sub_02080aec(void);
s32 sub_020ccbdc(s32, s32);
void sub_020cfc44(s32, s32, u32, s32);
void sub_020cfec4(s32, s32, s32, s32);
void sub_020ea6dc(s32, s32, u8);
void sub_020ea920(Obj020E99D4 *);
s32 sub_020ea4f8(Obj020E99D4 *, u16);
s32 sub_020e99cc(Obj020E99D4 *);
void sub_0204bfa4(s32);
u16 sub_020e8f74(u16, u16);
u16 sub_020e8fb0(u16, u16);

void func_arm9_020E99D4(void)
{
    Obj020E99D4 *o;
    s32 cur;
    u32 fl;
    s32 row;
    u32 y;
    u32 x;
    s32 top;
    s32 sel;
    s32 n;
    s16 pos;
    float step;

    o = sub_0208245c();
    fl = 0;
    o->w3c = 0;
    if (o->w40 == 0) {
        sub_020e98fc(o);
        return;
    }
    if (o->w58 <= 6) {
        sub_020cfd94(o->w50, 7);
    } else {
        sub_020cfd04(o->w50, 7);
    }
    if (o->w58 == 0) {
        sub_020cfd94(o->w50, 3);
        sub_020cfd94(o->w50, 4);
    } else {
        sub_020cfd04(o->w50, 3);
        sub_020cfd04(o->w50, 4);
    }
    cur = o->h64;
    top = o->h62;
    sel = o->h60;
    if (sub_0208113c() != 0) {
        x = sub_0208118c();
        y = sub_0208119c();
        row = sub_020ccd2c(data_0211CD34[2], 6, x, y);
        if (o->w58 < 6 && row >= o->w58) {
            row = -1;
        }
        if (sub_0208114c() != 0) {
            switch (sub_020cfb40(o->w50, -1, x, y)) {
            case 1:
                if (!(o->w30 & 0x20)) {
                    fl |= 2;
                } else {
                    fl |= 1;
                }
                break;
            case 2:
                fl |= 4;
                break;
            case 5:
                if (o->h62 > 0 && o->w58 > 0) {
                    o->h62--;
                    o->h60--;
                    fl |= 0x200;
                }
                break;
            case 6:
                if (o->h62 < o->w58 - 6 && o->w58 > 0) {
                    o->h62++;
                    o->h60++;
                    fl |= 0x200;
                }
                break;
            case 9:
                fl = 0x400;
                break;
            case 8:
                fl = 0x800;
                break;
            case -1:
                if (o->h60 == o->h62 + row && o->w58 > 0) {
                    fl |= 1;
                }
                break;
            }
        }
        if (fl == 0 && o->w58 > 0 && row >= 0) {
            o->h60 = o->h62 + row;
            fl |= 0x100;
        }
        if (fl == 0 && o->w58 > 6 && x >= 0xe8 && x <= 0xf8 && y >= 0x28 && y <= 0x98) {
            n = o->w58 - 6;
            step = 96.0f / n;
            pos = (s32)(y - 0x30) / step;
            if (pos < 0) {
                pos = 0;
            }
            if (pos > n) {
                pos = n;
            }
            n = o->h60 - o->h62;
            o->h62 = pos;
            o->h60 = pos + n;
            fl |= 0x200;
        }
    } else if (sub_02080abc() & 1) {
        if (!(o->w30 & 0x20)) {
            if (o->w58 > 0) {
                fl |= 1;
            }
        } else {
            fl |= 1;
        }
    } else if (sub_02080abc() & 2) {
        if (!(o->w30 & 0x20)) {
            fl |= 2;
        }
    } else if (sub_02080abc() & 0x400) {
        fl |= 4;
    } else if (sub_020ccbdc(0x40, o->h60 == 0) != 0 && o->w58 > 0) {
        fl |= 8;
    } else if (sub_020ccbdc(0x80, o->h60 == o->w58 - 1) != 0 && o->w58 > 0) {
        fl |= 0x10;
    } else if ((sub_02080aec() & 0x20) && o->w58 > 0) {
        fl |= 0x20;
    } else if ((sub_02080aec() & 0x10) && o->w58 > 0) {
        fl |= 0x40;
    } else if (sub_02080abc() & 0x100) {
        fl = 0x400;
    } else if (sub_02080abc() & 0x200) {
        fl = 0x800;
    }

    if (o->w30 & 1) {
        fl &= ~1;
    }
    if (o->w30 & 2) {
        fl &= ~2;
    }
    if (o->w30 & 4) {
        fl &= ~0xc00;
    }
    if (o->w30 & 8) {
        fl &= ~4;
    }
    if (fl & 2) {
        sub_0204bfa4(3);
        o->w3c = 2;
        return;
    }
    if (fl & 4) {
        Tab020E99D4 tab = data_0211CD54;

        o->b28 = (o->b28 + 5) % 4;
        sub_020cfc44(o->w50, 2, tab.v[o->b28], -1);
        sub_020ea6dc(o->w54, o->w58, o->b28);
        sub_020ea920(o);
        sub_0204bfa4(0xe);
    } else if (fl & 1) {
        if (sub_020e99cc(o) != 0) {
            sub_0204bfa4(1);
            o->w3c = 1;
        }
    }

    if (fl != 0) {
        if (fl & 8) {
            o->h60 = (o->h60 + o->w58 - 1) % o->w58;
        } else if (fl & 0x10) {
            o->h60 = (o->h60 + o->w58 + 1) % o->w58;
        } else if (fl & 0x20) {
            if (o->w58 <= 6) {
                if (o->h60 != 0) {
                    o->h60 = 0;
                }
            } else {
                n = o->h60 - o->h62;
                if (o->h62 == 0) {
                    n = 0;
                } else {
                    o->h62 -= 6;
                    if (o->h62 < 0) {
                        o->h62 = 0;
                    }
                }
                o->h60 = o->h62 + n;
            }
        } else if (fl & 0x40) {
            if (o->w58 <= 6) {
                if (o->h60 != o->w58 - 1) {
                    o->h60 = o->w58 - 1;
                }
            } else {
                n = o->h60 - o->h62;
                if (o->h62 == o->w58 - 6) {
                    n = 5;
                } else {
                    o->h62 += 6;
                    if (o->h62 >= o->w58 - 6) {
                        o->h62 = o->w58 - 6;
                    }
                }
                o->h60 = o->h62 + n;
            }
        }

        if (o->h60 < o->h62 || o->h60 >= o->h62 + 6) {
            if (o->h60 < o->h62) {
                o->h62 = o->h60;
            } else if (o->h60 >= o->h62 + 6) {
                o->h62 = o->h60 - 5;
            }
        }
        if (o->h60 < o->h62 || o->h60 >= o->h62 + 6) {
            if (o->h60 < o->h62) {
                o->h64 = 0;
            } else if (o->h60 >= o->h62 + 6) {
                o->h64 = 5;
            }
        } else {
            o->h64 = o->h60 - o->h62;
        }
        if (cur != o->h64) {
            sub_020cfec4(o->w50, 3, o->h64 * 0x10 + 0x30, 1);
            sub_020cfec4(o->w50, 4, o->h64 * 0x10 + 0x30, 1);
        }
        if (top != o->h62 || (fl & 0x200)) {
            sub_020ea920(o);
        }
        if (cur != o->h64 || sel != o->h60) {
            sub_0204bfa4(0);
        }
        if (o->w58 > 6) {
            sub_020cfec4(o->w50, 7, (s32)(96.0f * o->h62 / (o->w58 - 6)) + 0x28, 1);
        }
    }

    if (o->h62 == 0) {
        sub_020cfd94(o->w50, 5);
    } else {
        sub_020cfd04(o->w50, 5);
    }
    if (o->h62 >= o->w58 - 6) {
        sub_020cfd94(o->w50, 6);
    } else {
        sub_020cfd04(o->w50, 6);
    }

    if (fl & 0x400) {
        o->h66 = sub_020e8f74(o->h2a, o->h66);
        o->w58 = sub_020ea4f8(o, o->h66);
        sub_020ea6dc(o->w54, o->w58, o->b28);
        sub_020ea920(o);
        o->h60 = 0;
        o->h62 = 0;
        o->h64 = 0;
        sub_020cfec4(o->w50, 3, o->h64 * 0x10 + 0x30, 0);
        sub_020cfec4(o->w50, 4, o->h64 * 0x10 + 0x30, 0);
        sub_020cfec4(o->w50, 7, 0x28, 0);
        sub_020cfd94(o->w50, 3);
        sub_020cfd94(o->w50, 4);
        sub_020cfd94(o->w50, 7);
        sub_020ea920(o);
        sub_0204bfa4(0xd);
    } else if (fl & 0x800) {
        o->h66 = sub_020e8fb0(o->h2a, o->h66);
        o->w58 = sub_020ea4f8(o, o->h66);
        sub_020ea6dc(o->w54, o->w58, o->b28);
        sub_020ea920(o);
        o->h60 = 0;
        o->h62 = 0;
        o->h64 = 0;
        sub_020cfec4(o->w50, 3, o->h64 * 0x10 + 0x30, 0);
        sub_020cfec4(o->w50, 4, o->h64 * 0x10 + 0x30, 0);
        sub_020cfec4(o->w50, 7, 0x28, 0);
        sub_020cfd94(o->w50, 3);
        sub_020cfd94(o->w50, 4);
        sub_020cfd94(o->w50, 7);
        sub_020ea920(o);
        sub_0204bfa4(0xd);
    }
    sub_020e98fc(o);
}
