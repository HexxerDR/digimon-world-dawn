#include "types.h"

typedef struct Ov14Ctl {
    u8 pad00[0x1c];
    u16 h1c;
    u8 pad1e[0xa];
    s32 f28;
    s32 f2c;
    u8 pad30[0xc];
    s32 f3c;
    u8 pad40[4];
    s32 f44;
    u8 pad48[4];
    s16 f4c;
    s16 f4e;
    s16 f50;
    u16 h52;
} Ov14Ctl;

void *sub_0208245c(void);
s32 sub_0208113c(void);
s32 sub_0208114c(void);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
typedef struct TouchArea022A5BA0 {
    u8 b[4];
} TouchArea022A5BA0;

extern TouchArea022A5BA0 g_022A7384[];

void sub_020cfd94(s32, s32);
void sub_020cfd04(s32, s32);
void sub_020cfec4(s32, s32, s32, s32);
void sub_022a65a4(u8 *);
s32 sub_020ccd2c(TouchArea022A5BA0, s32, u32, u32);
s32 sub_020cfb40(s32, s32, s32, s32);
s32 sub_020ccbdc(s32, s32);
s32 sub_022a5594(u16, u16);
s32 sub_022a55d0(u16, u16);
s32 sub_022a63e4(Ov14Ctl *, s32);
void sub_0204bfa4(u8);
u32 sub_02080abc(void);
u32 sub_02080aec(void);

void func_ov14_022A5BA0(void)
{
    Ov14Ctl *o;
    s32 r5;
    s32 fl;
    s32 r7;
    s32 fp;
    s32 sl;
    s32 t;

    o = (Ov14Ctl *)sub_0208245c();
    fl = 0;
    o->f28 = fl;
    if (o->f2c == 0) return;

    if (o->f44 <= 6) {
        sub_020cfd94(o->f3c, 7);
    } else {
        sub_020cfd04(o->f3c, 7);
    }
    if (o->f44 == 0) {
        sub_020cfd94(o->f3c, 3);
        sub_020cfd94(o->f3c, 4);
    } else {
        sub_020cfd04(o->f3c, 3);
        sub_020cfd04(o->f3c, 4);
    }

    r5 = o->f50;
    fp = o->f4e;
    sl = o->f4c;

    if (sub_0208113c() != 0) {
    u32 y;
    u32 x;

    x = sub_0208118c();
    y = sub_0208119c();

    r7 = sub_020ccd2c(g_022A7384[2], 6, x, y);
    if (o->f44 < 6 && r7 >= o->f44) {
        r7 = -1;
    }
    if (sub_0208114c() != 0) {
        switch (sub_020cfb40(o->f3c, -1, x, y)) {
        case 1:
            fl |= 2;
            break;
        case 2:
            fl |= 1;
            break;
        case 5:
            if (o->f4e > 0 && o->f44 > 0) {
                o->f4e = o->f4e - 1;
                fl |= 0x200;
                o->f4c = o->f4c - 1;
            }
            break;
        case 6:
            if (o->f4e < o->f44 - 6 && o->f44 > 0) {
                o->f4e = o->f4e + 1;
                fl |= 0x200;
                o->f4c = o->f4c + 1;
            }
            break;
        case 9:
            fl = 0x400;
            break;
        case 8:
            fl = 0x800;
            break;
        default:
            break;
        }
    }

    if (fl == 0 && o->f44 > 0 && r7 >= 0) {
        fl |= 0x100;
        o->f4c = o->f4e + r7;
    }
    if (fl != 0) goto END;
    if (o->f44 <= 6) goto END;
    if (x < 0xe8 || x > 0xf8) goto END;
    if (y < 0x28 || y > 0x98) goto END;

    /* float block: f4c/f4e rescaled */
    t = o->f44 - 6;
    r7 = t;
    {
        float a;
        float b;
        s16 q;
        s32 d;

        a = 96.0f / (float)t;
        b = (float)(s32)(y - 0x30) / a;
        q = (s16)(s32)b;
        if (q < 0) q = 0;
        if (q > r7) q = (s16)r7;
        fl |= 0x200;
        d = o->f4c - o->f4e;
        o->f4e = q;
        o->f4c = q + d;
    }
    goto END;
    }
    if (sub_02080abc() & 1) {
        fl |= 1;
        goto END;
    }
    if (sub_02080abc() & 2) {
        fl |= 2;
        goto END;
    }
    if (sub_020ccbdc(0x40, o->f4c == 0) != 0) {
        if (o->f44 > 0) {
            fl |= 8;
            goto END;
        }
    }
    if (sub_020ccbdc(0x80, o->f4c == o->f44 - 1) != 0) {
        if (o->f44 > 0) {
            fl |= 0x10;
            goto END;
        }
    }
    if (sub_02080aec() & 0x20) {
        if (o->f44 > 0) {
            fl |= 0x20;
            goto END;
        }
    }
    if (sub_02080aec() & 0x10) {
        if (o->f44 > 0) {
            fl |= 0x40;
            goto END;
        }
    }
    if (sub_02080abc() & 0x100) {
        fl = 0x400;
        goto END;
    }
    if (sub_02080abc() & 0x200) {
        fl = 0x800;
    }

END:
    if (fl & 2) {
        sub_0204bfa4(3);
        o->f28 = 2;
        return;
    }
    if (fl & 1) {
        sub_0204bfa4(1);
        o->f28 = 1;
    }
    if (fl == 0) goto L610;
    if (fl & 8) {
        o->f4c = (s16)((o->f4c + o->f44 - 1) % o->f44);
        goto L4C8;
    }
    if (fl & 0x10) {
        o->f4c = (s16)((o->f4c + o->f44 + 1) % o->f44);
        goto L4C8;
    }
    if (fl & 0x20) {
        if (o->f44 <= 6) {
            if (o->f4c != 0) o->f4c = 0;
        } else {
            t = o->f4c - o->f4e;
            if (o->f4e == 0) {
                t = 0;
            } else {
                o->f4e = o->f4e - 6;
                if (o->f4e < 0) o->f4e = 0;
            }
            o->f4c = o->f4e + t;
        }
        goto L4C8;
    }
    if (fl & 0x40) {
        if (o->f44 <= 6) {
            if (o->f4c != o->f44 - 1) o->f4c = o->f44 - 1;
        } else {
            t = o->f4c - o->f4e;
            if (o->f4e == o->f44 - 6) {
                t = 5;
            } else {
                o->f4e = o->f4e + 6;
                if (o->f4e >= o->f44 - 6) o->f4e = o->f44 - 6;
            }
            o->f4c = o->f4e + t;
        }
        goto L4C8;
    }
    goto L4C8;

L4C8:
    if (o->f4c < o->f4e || o->f4c >= o->f4e + 6) {
        if (o->f4c < o->f4e) {
            o->f4e = o->f4c;
        } else if (o->f4c >= o->f4e + 6) {
            o->f4e = o->f4c - 5;
        }
    }
    if (o->f4c < o->f4e || o->f4c >= o->f4e + 6) {
        if (o->f4c < o->f4e) {
            o->f50 = 0;
        } else if (o->f4c >= o->f4e + 6) {
            o->f50 = 5;
        }
    } else {
        o->f50 = o->f4c - o->f4e;
    }

    if (r5 != o->f50) {
        sub_020cfec4(o->f3c, 3, (o->f50 << 4) + 0x30, 1);
        sub_020cfec4(o->f3c, 4, (o->f50 << 4) + 0x30, 1);
    }
    if (fp != o->f4e || (fl & 0x200)) {
        sub_022a65a4((u8 *)o);
    }
    if (!(r5 == o->f50 && sl == o->f4c)) {
        sub_0204bfa4(0);
    }
    r7 = o->f44;
    if (r7 > 6) {
        float v;
        float w;

        v = 96.0f * (float)o->f4e;
        w = v / (float)(r7 - 6);
        t = (s32)w;
        sub_020cfec4(o->f3c, 7, t + 0x28, 1);
    }

L610:
    if (o->f4e == 0) {
        sub_020cfd94(o->f3c, 5);
    } else {
        sub_020cfd04(o->f3c, 5);
    }
    if (o->f4e >= o->f44 - 6) {
        sub_020cfd94(o->f3c, 6);
    } else {
        sub_020cfd04(o->f3c, 6);
    }

    if (fl & 0x400) {
        o->h52 = sub_022a5594(o->h1c, o->h52);
        o->f44 = sub_022a63e4(o, o->h52);
        sub_022a65a4((u8 *)o);
            o->f4c = 0;
        o->f4e = 0;
        o->f50 = 0;
        sub_020cfec4(o->f3c, 3, (o->f50 << 4) + 0x30, 0);
        sub_020cfec4(o->f3c, 4, (o->f50 << 4) + 0x30, 0);
        sub_020cfec4(o->f3c, 7, 0x28, 0);
        sub_020cfd94(o->f3c, 3);
        sub_020cfd94(o->f3c, 4);
        sub_020cfd94(o->f3c, 7);
        sub_022a65a4((u8 *)o);
        sub_0204bfa4(0xd);
        return;
    }
    if (!(fl & 0x800)) return;
    o->h52 = sub_022a55d0(o->h1c, o->h52);
    o->f44 = sub_022a63e4(o, o->h52);
    sub_022a65a4((u8 *)o);
    o->f4c = 0;
    o->f4e = 0;
    o->f50 = 0;
    sub_020cfec4(o->f3c, 3, (o->f50 << 4) + 0x30, 0);
    sub_020cfec4(o->f3c, 4, (o->f50 << 4) + 0x30, 0);
    sub_020cfec4(o->f3c, 7, 0x28, 0);
    sub_020cfd94(o->f3c, 3);
    sub_020cfd94(o->f3c, 4);
    sub_020cfd94(o->f3c, 7);
    sub_022a65a4((u8 *)o);
    sub_0204bfa4(0xd);
}
