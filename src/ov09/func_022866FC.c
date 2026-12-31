#include "types.h"

typedef struct {
    u8 pad0[0x78];
    u16 h78;
    u8 pad7a[2];
    u16 h7c;
    u16 h7e;
    u8 pad80[2];
    u16 h82;
    u8 pad84[4];
    u16 h88;
    u16 h8a;
    u16 h8c;
    u16 h8e;
    u16 h90;
    u8 pad92[4];
    u16 h96;
} Ov09S66FC;

typedef struct {
    s32 w0;
    u16 h4;
    s16 h6;
} Ov09E66FC;

typedef struct {
    u8 pad0[4];
    s16 h4;
} Ov09R66FC;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} Ov09F66FC;

typedef struct {
    u8 pad0[0x244];
    u32 w244;
    u8 pad248[0x4530 - 0x248];
    Ov09E66FC items[0x39];
} Ov09G66FC;

extern Ov09G66FC g_021357C8 __attribute__((aligned(4)));
extern u16 D_02291448[];
extern Ov09F66FC D_02291380;
extern u8 D_02290800[];
extern u8 D_0228F9E0[];

extern void sub_020cc7e0(u16, s32);
extern void sub_020cc7b4(u16, u16);
extern void sub_020cc61c(void);
extern void sub_0204bfa4(s32);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern s32 sub_0202d068(s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0202de1c(void);
extern void sub_0202cb34(void);
extern s32 sub_0202cbf8(void);
extern s32 sub_0202cbc4(void);
extern void sub_0202c174(s32, s32, s32, s32);
extern void sub_0202cc2c(s32, s32, s32);
extern s32 sub_0202e574(s16);
extern void sub_0202cf5c(s32, u16 *);
extern s32 sub_0203d528(s16);
extern void sub_0203db84(s32, s32);
extern void sub_0203db5c(void);
extern void sub_0203d86c(u32, u32, u16 *, s32);
extern s32 sub_0203d714(void *, s32);
extern Ov09R66FC *sub_02032d88(u16);
extern u32 sub_02033918(s32);
extern s32 sub_0205ecc8(u16, s16);
extern s32 sub_02055d70(void *, s32);
extern u32 sub_02080abc(void);
extern u32 sub_02080aec(void);
extern void sub_0228a050(void *, s32);
extern void sub_0228a4ec(void *, s32);
extern void sub_0228a1d4(void *, s32);
extern void sub_0228a490(void *);
extern void sub_0228a714(void *, s32);
extern void sub_0228a178(void *);
extern u8 sub_022888a4(void *);
extern u8 sub_02289a78(void *, s32);
extern u8 sub_02289ffc(u16);
extern s32 sub_02289ef8(u16, s32);
extern void sub_0228d910(void *, s32);
extern void sub_0228e35c(void *, u16);
extern void sub_0228e7a8(void *, u16);
extern void sub_0228e980(void *);
extern void sub_0228e530(void *);
extern void sub_0228e2c8(void *);

/* Shop buy / sell screen.
 * The `default: ((void)0);` arms in states 0xe and 0x18 are a STAND-IN, accepted by the owner for this function only
 *. The ROM's order shows that a statement without code of its own stood in or next to the "yes" arms, not
 * what it was or exactly where; a debug print that is empty in the release build would look like this.
 * Evidence for and against:  and .
 * Thanks to brorge for help with this function. */
s32 func_ov09_022866FC(Ov09S66FC *o)
{
    s32 st;
    s32 r;
    u32 ur;
    s32 i;
    s32 cnt;
    s32 p1;
    s32 v;
    u16 h;
    Ov09R66FC *e;
    st = o->h78;

    if (st == 0) {
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        sub_0228a050(o, 0);
        sub_0228a4ec(o, 2);
        sub_0228a1d4(o, 1);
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
            sub_0228a490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h78 = 0xa;
            o->h88 = 0;
            goto done;
        }
        if (r == 1) {
            cnt = 0;
            for (i = 0; i < 0x39; i++) {
                if (g_021357C8.items[i].w0 != 0) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                o->h78 = 0x1b;
                goto done;
            }
            sub_0228a490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h78 = 0x14;
            o->h88 = 0;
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
        h = o->h8a - 1;
        o->h8a = h;
        if (h != 0) {
            goto done;
        }
        sub_0228a714(o, 2);
        sub_0228a490(o);
        sub_0228a178(o);
        return 1;
    }
    if (st == 0xa) {
        o->h88 = 0;
        o->h82 = 0;
        sub_0228a050(o, 1);
        sub_0228d910(o, 0);
        sub_0228e35c(o, D_02291448[o->h82 + o->h88]);
        sub_0228e7a8(o, D_02291448[o->h82 + o->h88]);
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0xb) {
        sub_020cc7e0(0x11, 0);
        sub_020cc7e0(0x12, 0);
        ur = sub_02289a78(o, 0);
        if (ur < 0x40) {
            o->h78 = 0xc;
            for (i = 0; i < 0x39; i++) {
                if (g_021357C8.items[i].h4 == D_02291448[o->h82 + o->h88]) {
                    if (g_021357C8.items[i].h6 >= 0x63) {
                        o->h78 = 0x1e;
                    }
                }
            }
            if (sub_02032d88(D_02291448[o->h82 + o->h88])->h4 > g_021357C8.w244) {
                o->h78 = 0x11;
            }
            goto done;
        }
        if (ur == 0xfd) {
            sub_0228e7a8(o, D_02291448[o->h82 + o->h88]);
            sub_0228e35c(o, D_02291448[o->h82 + o->h88]);
            sub_0228d910(o, 0);
            goto done;
        }
        if (ur == 0xfe) {
            sub_0228e980(o);
            sub_0228e530(o);
            sub_0228e2c8(o);
            sub_0228a1d4(o, 1);
            sub_0228a050(o, 0);
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0xc) {
        u16 num[4];
        u16 msg[8];
        o->h90 = 0x63 - sub_02289ffc(D_02291448[o->h82 + o->h88]);
        e = sub_02032d88(D_02291448[o->h82 + o->h88]);
        if (o->h90 * e->h4 > g_021357C8.w244) {
            o->h90 = g_021357C8.w244 / e->h4;
        }
        sub_0203db5c();
        sub_0203db84(0, sub_0203d528(D_02291448[o->h82 + o->h88]));
        sub_0203d86c(o->h8e, 2, num, 0);
        num[2] = 0xffff;
        sub_0203db84(1, (s32)num);
        msg[0] = 0xffff;
        sub_0202c174(0xa5, 7, 8, 4);
        o->h8e = 1;
        o->h78 = 0xd;
        goto done;
    }
    if (st == 0xd) {
        u16 num[4];
        u16 msg[8];
        if (sub_0202cbf8() != 0) {
            goto done;
        }
        sub_020cc7e0(0x11, 0);
        sub_020cc7e0(0x12, 0);
        sub_020cc7b4(0x11, 0);
        sub_020cc7b4(0x12, 1);
        sub_02032d88(D_02291448[o->h82 + o->h88]);
        sub_0203db5c();
        sub_0203db84(0, sub_0203d528(D_02291448[o->h82 + o->h88]));
        sub_0203d86c(o->h8e, 2, num, 0);
        num[2] = 0xffff;
        sub_0203db84(1, (s32)num);
        msg[0] = 0xffff;
        sub_0202cf5c(sub_0202e574(0xa5), msg);
        o->h78 = 0xe;
        D_02291380.b1 = 0;
        goto done;
    }
    if (st == 0xe) {
        u16 num[4];
        u16 msg[8];
        u16 n0;
        u8 sel;
        r = sub_0202cbc4();
        switch (r) {
        case 0:
            sub_0202cb34();
            e = sub_02032d88(D_02291448[o->h82 + o->h88]);
            sub_0205ecc8(D_02291448[o->h82 + o->h88], o->h8e);
            sub_02033918(-o->h8e * e->h4);
            sub_0202cc2c(0xa6, -1, 2);
            o->h78 = 0xf;
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            sub_0228a4ec(o, 2);
            sub_0204bfa4(1);
            break;
        default:
            ((void)0);
            break;
        case 1:
        case 0x270f:
            sub_0202cb34();
            sub_0204bfa4(3);
            o->h78 = 0xb;
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            break;
        }
        if (sub_02080abc() & 2) {
            sub_0202cb34();
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            o->h78 = 0xb;
            sub_0204bfa4(3);
        }
        v = sub_02055d70(D_02290800, 2);
        sel = 0xff;
        if ((v >> 8) != 0xff) {
            sel = v >> 8;
            if (sel < 2) {
                o->h7e = sel;
            }
            D_02291380.b3 = 0;
        } else if ((u8)v != 0xff) {
            sel = v;
            if (sel > 2) {
                sel = 0xff;
            }
            D_02291380.b3 = 1;
        }
        n0 = o->h8e;
        if ((sub_02080aec() & 0x10) || (sel == 1 && D_02291380.b2 != D_02291380.b3)) {
            o->h8e++;
            if (o->h90 < o->h8e) {
                o->h8e = o->h90;
            } else {
                sub_0204bfa4(0);
            }
        }
        if ((sub_02080aec() & 0x20) || (sel == 0 && D_02291380.b2 != D_02291380.b3)) {
            if (o->h8e > 1) {
                o->h8e = o->h8e - 1;
                sub_0204bfa4(0);
            }
        }
        if (sub_02080aec() & 0x40) {
            if (o->h8e != o->h90) {
                sub_0204bfa4(0);
            }
            o->h8e += 10;
            if (o->h90 <= o->h8e) {
                o->h8e = o->h90;
            }
        }
        if (sub_02080aec() & 0x80) {
            if (o->h8e != 1) {
                sub_0204bfa4(0);
            }
            if (o->h8e >= 10) {
                o->h8e -= 10;
            } else {
                o->h8e = 1;
            }
        }
        if (D_02291380.b1 < 0x3c) {
            D_02291380.b1++;
        }
        if (o->h8e != n0 || D_02291380.b1 == 5) {
            if (o->h8e > 1) {
                sub_020cc7e0(0x11, 1);
            } else {
                sub_020cc7e0(0x11, 0);
            }
            if (o->h8e < o->h90) {
                sub_020cc7e0(0x12, 1);
            } else {
                sub_020cc7e0(0x12, 0);
            }
            sub_0203db5c();
            sub_0203db84(0, sub_0203d528(D_02291448[o->h82 + o->h88]));
            sub_0203d86c(o->h8e, 2, num, 0);
            num[2] = 0xffff;
            sub_0203db84(1, (s32)num);
            e = sub_02032d88(D_02291448[o->h82 + o->h88]);
            sub_0203d86c(o->h8e * e->h4, 6, msg, 0);
            msg[6] = 0x5c;
            msg[7] = 0xffff;
            sub_0202cf5c(sub_0202e574(0xa5), msg);
        }
        D_02291380.b2 = D_02291380.b3;
        goto done;
    }
    if (st == 0xf) {
        sub_020cc7e0(0x11, 0);
        sub_020cc7e0(0x12, 0);
        sub_0203db84(0, sub_0203d528(D_02291448[o->h82 + o->h88]));
        p1 = sub_0203d714(D_0228F9E0, 0x3b);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x10;
        goto done;
    }
    if (st == 0x10) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_0228e980(o);
        sub_0228e530(o);
        sub_0228e2c8(o);
        sub_0228a1d4(o, 1);
        sub_0228a050(o, 0);
        o->h7e = 0;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x11) {
        p1 = sub_0203d714(D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x12;
        goto done;
    }
    if (st == 0x12) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0x14) {
        o->h88 = 0;
        o->h82 = 0;
        sub_0228a050(o, 3);
        sub_0228d910(o, 1);
        sub_0228e35c(o, g_021357C8.items[o->h82 + o->h88].h4);
        sub_0228e7a8(o, g_021357C8.items[o->h82 + o->h88].h4);
        o->h78 = 0x15;
        goto done;
    }
    if (st == 0x15) {
        ur = sub_02289a78(o, 1);
        if (ur < 0x80) {
            o->h78 = 0x16;
            goto done;
        }
        if (ur == 0xfd) {
            sub_0228e7a8(o, g_021357C8.items[o->h82 + o->h88].h4);
            sub_0228e35c(o, g_021357C8.items[o->h82 + o->h88].h4);
            sub_0228d910(o, 1);
            goto done;
        }
        if (ur == 0xfe) {
            sub_0228e980(o);
            sub_0228e530(o);
            sub_0228e2c8(o);
            sub_0228a1d4(o, 1);
            sub_0228a050(o, 0);
            o->h7c = 0;
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0x16) {
        u16 num[4];
        u16 msg[8];
        sub_0228a050(o, 4);
        o->h90 = sub_02289ffc(g_021357C8.items[o->h82 + o->h88].h4);
        sub_02032d88(g_021357C8.items[o->h82 + o->h88].h4);
        sub_0203db5c();
        sub_0203db84(0, sub_0203d528(g_021357C8.items[o->h82 + o->h88].h4));
        sub_0203d86c(o->h8e, 2, num, 0);
        num[2] = 0xffff;
        sub_0203db84(1, (s32)num);
        msg[0] = 0xffff;
        sub_0202c174(0xa7, 7, 8, 4);
        o->h8e = 1;
        o->h78 = 0x17;
        goto done;
    }
    if (st == 0x17) {
        u16 num[4];
        u16 msg[8];
        if (sub_0202cbf8() != 0) {
            goto done;
        }
        sub_020cc7e0(0x11, 0);
        sub_020cc7e0(0x12, 0);
        sub_020cc7b4(0x11, 0);
        sub_020cc7b4(0x12, 1);
        sub_02032d88(g_021357C8.items[o->h82 + o->h88].h4);
        sub_0203db5c();
        sub_0203db84(0, sub_0203d528(g_021357C8.items[o->h82 + o->h88].h4));
        sub_0203d86c(o->h8e, 2, num, 0);
        num[2] = 0xffff;
        sub_0203db84(1, (s32)num);
        msg[0] = 0xffff;
        sub_0202cf5c(sub_0202e574(0xa7), msg);
        o->h78 = 0x18;
        D_02291380.b2 = 0;
        D_02291380.b3 = 0;
        D_02291380.b1 = 0;
        goto done;
    }
    if (st == 0x18) {
        u16 num[4];
        u16 msg[8];
        u16 n0;
        u8 sel;
        r = sub_0202cbc4();
        switch (r) {
        case 0:
            sub_0202cb34();
            o->h8c = g_021357C8.items[o->h82 + o->h88].h4;
            e = sub_02032d88(g_021357C8.items[o->h82 + o->h88].h4);
            sub_02289ef8(g_021357C8.items[o->h82 + o->h88].h4, o->h8e);
            sub_02033918(o->h8e * e->h4 / 2);
            sub_0202cc2c(0xa6, -1, 2);
            o->h78 = 0x19;
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            sub_0228a4ec(o, 2);
            sub_0204bfa4(1);
            break;
        default:
            ((void)0);
            break;
        case 1:
        case 0x270f:
            sub_0202cb34();
            sub_0204bfa4(3);
            o->h78 = 0x15;
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            break;
        }
        if (sub_02080abc() & 2) {
            sub_0202cb34();
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            o->h78 = 0x15;
            sub_0204bfa4(3);
        }
        v = sub_02055d70(D_02290800, 2);
        sel = 0xff;
        if ((v >> 8) != 0xff) {
            sel = v >> 8;
            if (sel < 2) {
                o->h7e = sel;
            }
            D_02291380.b3 = 0;
        } else if ((u8)v != 0xff) {
            sel = v;
            if (sel < 2) {
                sel = 0xff;
            }
            D_02291380.b3 = 1;
        }
        n0 = o->h8e;
        if ((sub_02080aec() & 0x10) || (sel == 1 && D_02291380.b2 != D_02291380.b3)) {
            o->h8e++;
            if (o->h90 < o->h8e) {
                o->h8e = o->h90;
            } else {
                sub_0204bfa4(0);
            }
        }
        if ((sub_02080aec() & 0x20) || (sel == 0 && D_02291380.b2 != D_02291380.b3)) {
            if (o->h8e > 1) {
                o->h8e = o->h8e - 1;
                sub_0204bfa4(0);
            }
        }
        if (sub_02080aec() & 0x40) {
            if (o->h8e != o->h90) {
                sub_0204bfa4(0);
            }
            o->h8e += 10;
            if (o->h90 <= o->h8e) {
                o->h8e = o->h90;
            }
        }
        if (sub_02080aec() & 0x80) {
            if (o->h8e != 1) {
                sub_0204bfa4(0);
            }
            if (o->h8e >= 10) {
                o->h8e -= 10;
            } else {
                o->h8e = 1;
            }
        }
        if (D_02291380.b1 < 0x3c) {
            D_02291380.b1++;
        }
        if (o->h8e != n0 || D_02291380.b1 == 5) {
            if (o->h8e > 1) {
                sub_020cc7e0(0x11, 1);
            } else {
                sub_020cc7e0(0x11, 0);
            }
            if (o->h8e < o->h90) {
                sub_020cc7e0(0x12, 1);
            } else {
                sub_020cc7e0(0x12, 0);
            }
            sub_0203db5c();
            sub_0203db84(0, sub_0203d528(g_021357C8.items[o->h82 + o->h88].h4));
            sub_0203d86c(o->h8e, 2, num, 0);
            num[2] = 0xffff;
            sub_0203db84(1, (s32)num);
            e = sub_02032d88(g_021357C8.items[o->h82 + o->h88].h4);
            sub_0203d86c(o->h8e * e->h4 / 2, 6, msg, 0);
            msg[6] = 0x5c;
            msg[7] = 0xffff;
            sub_0202cf5c(sub_0202e574(0xa7), msg);
        }
        D_02291380.b2 = D_02291380.b3;
        goto done;
    }
    if (st == 0x19) {
        sub_020cc7e0(0x11, 0);
        sub_020cc7e0(0x12, 0);
        sub_0203db84(0, sub_0203d528(o->h8c));
        p1 = sub_0203d714(D_0228F9E0, 0x3c);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x1a;
        goto done;
    }
    if (st == 0x1a) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_0228e980(o);
        sub_0228e530(o);
        sub_0228e2c8(o);
        sub_0228a1d4(o, 1);
        sub_0228a050(o, 0);
        o->h7c = 0;
        o->h7e = 1;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x1b) {
        p1 = sub_0203d714(D_0228F9E0, 0x3d);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x1c;
        goto done;
    }
    if (st == 0x1c) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h7c = 0;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x1e) {
        p1 = sub_0203d714(D_0228F9E0, 0x40);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x1f;
        goto done;
    }
    if (st == 0x1f) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xb;
    }

done:
    sub_020cc61c();
    return 0;
}

