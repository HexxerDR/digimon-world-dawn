#include "types.h"

typedef struct {
    u8 pad0[0x78];
    u16 h78;
    u8 pad7a[2];
    u16 h7c;
    u8 pad7e[4];
    u16 h82;
    u8 pad84[4];
    u16 h88;
    u16 h8a;
    u16 h8c;
    u8 pad8e[8];
    u16 h96;
} Ov09S;

typedef struct {
    u8 pad0[4];
    unsigned long w4;
} Ov09RecU;

extern u8 g_02139854[] __attribute__((aligned(4)));
extern u8 g_021357C8[];
extern u16 D_022913E8[];
extern u8 D_0228F9E0[];

extern void sub_020cc7e0(u16, long);
extern void sub_020cc7b4(u16, u16);
extern void sub_020cc61c(void);
extern void sub_0204bfa4(long);
extern void sub_0202e000(long, long, long);
extern void sub_0202e088(long, long, long);
extern void sub_0202e110(long, long, long);
extern void sub_0202e1bc(long, long, long);
extern void sub_0202d068(long, long, long, long, long, long, long);
extern long sub_0202de1c(void);
extern void sub_0202cb34(void);
extern long sub_0203d528(s16);
extern void sub_0203db84(long, long);
extern void sub_0203dc1c(long, long, long, long);
extern long sub_0203d714(void *, long);
extern Ov09RecU *sub_02032ccc(u16);
extern void sub_02033918(long);
extern void sub_0205f0ac(u16);
extern void sub_0205f0fc(long);
extern void sub_0228a050(void *, long);
extern void sub_0228a4ec(void *, long);
extern void sub_0228a1d4(void *, long);
extern void sub_0228a490(void *);
extern void sub_0228a714(void *, long);
extern void sub_0228a178(void *);
extern long sub_022888a4(void *);
extern long sub_02289a78(void *, long);
extern void sub_0228e9dc(void *, u16);
extern void sub_0228ed50(void *, u16);
extern void sub_0228ef5c(void *);
extern void sub_0228f008(void *);
extern void sub_0228ecdc(void *);
extern void sub_0228e2c8(void *);
extern void sub_0228ef3c(void *);
extern void sub_0228d070(void *);
extern void sub_0228d870(void *);
extern void sub_0228d910(void *, long);

long func_ov09_02287D6C(Ov09S *o)
{
    long st;
    long r;
    long r5;
    long t;
    long cnt;
    long i;
    long p1;
    long p2;
    long p3;
    long w;
    u16 v;
    Ov09RecU *pw;
    st = o->h78;

    if (st == 0) {
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        sub_0228a050(o, 0);
        sub_0228a4ec(o, 3);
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
            cnt = 0;
            for (i = 0; i < 0x63; i++) {
                if (*(long *)(g_02139854 + i * 12) != 0) {
                    cnt++;
                }
            }
            if (cnt == 0x63) {
                o->h78 = 0x1c;
                goto done;
            }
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
            for (i = 0; i < 0x63; i++) {
                if (*(long *)(g_02139854 + i * 12) != 0) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                o->h78 = 0x1a;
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
        if (--o->h8a != 0) {
            goto done;
        }
        sub_0228a714(o, 3);
        sub_0228a490(o);
        sub_0228a178(o);
        return 1;
    }
    if (st == 0xa) {
        o->h88 = 0;
        o->h82 = 0;
        sub_0228a050(o, 5);
        sub_0228e9dc(o, D_022913E8[o->h82 + o->h88]);
        sub_0228ed50(o, D_022913E8[o->h82 + o->h88]);
        sub_0228d910(o, 2);
        sub_0228ef5c(o);
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0xb) {
        r = sub_02289a78(o, 2);
        if ((unsigned long)r < 0x40) {
            v = D_022913E8[o->h82 + o->h88];
            pw = sub_02032ccc(v);
            if (*(unsigned long *)(g_021357C8 + 0x244) >= pw->w4) {
                o->h78 = 0xc;
            } else {
                o->h78 = 0x10;
            }
            goto done;
        }
        if (r == 0xfd) {
            sub_0228e9dc(o, D_022913E8[o->h82 + o->h88]);
            sub_0228ed50(o, D_022913E8[o->h82 + o->h88]);
            sub_0228d910(o, 2);
            goto done;
        }
        if (r == 0xfe) {
            sub_0228f008(o);
            sub_0228ecdc(o);
            sub_0228e2c8(o);
            sub_0228ef3c(o);
            sub_0228a1d4(o, 1);
            sub_0228a050(o, 0);
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0xc) {
        v = D_022913E8[o->h82 + o->h88];
        t = sub_0203d528((s16)v);
        sub_0203db84(0, t);
        v = D_022913E8[o->h82 + o->h88];
        pw = sub_02032ccc(v);
        sub_0203dc1c(1, pw->w4, 6, 8);
        p1 = sub_0203d714(D_0228F9E0, 0xb);
        p2 = sub_0203d714(D_0228F9E0, 0xc);
        p3 = sub_0203d714(D_0228F9E0, 0xd);
        sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        o->h78 = 0xd;
        goto done;
    }
    if (st == 0xd) {
        r5 = sub_0202de1c();
        if (r5 == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r5 != 0) {
            o->h78 = 0xb;
            goto done;
        }
        v = D_022913E8[o->h82 + o->h88];
        pw = sub_02032ccc(v);
        o->h78 = 0xe;
        sub_02033918(-(long)pw->w4);
        v = D_022913E8[o->h82 + o->h88];
        sub_0205f0ac(v);
        sub_0228a4ec(o, 3);
        goto done;
    }
    if (st == 0xe) {
        v = D_022913E8[o->h82 + o->h88];
        t = sub_0203d528((s16)v);
        sub_0203db84(0, t);
        p1 = sub_0203d714(D_0228F9E0, 0x3b);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0xf;
        goto done;
    }
    if (st == 0xf) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_0228f008(o);
        sub_0228ecdc(o);
        sub_0228e2c8(o);
        sub_0228ef3c(o);
        sub_0228a1d4(o, 1);
        sub_0228a050(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0x10) {
        p1 = sub_0203d714(D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x11;
        goto done;
    }
    if (st == 0x11) {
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
        sub_0228a050(o, 6);
        sub_0228e9dc(o, *(u16 *)(g_02139854 + 4 + (o->h82 + o->h88) * 12));
        sub_0228d910(o, 3);
        o->h78 = 0x15;
        goto done;
    }
    if (st == 0x15) {
        r = sub_02289a78(o, 3);
        if ((unsigned long)r < 0x63) {
            o->h78 = 0x16;
            goto done;
        }
        if (r == 0xfd) {
            sub_0228e9dc(o, *(u16 *)(g_02139854 + 4 + (o->h82 + o->h88) * 12));
            sub_0228d910(o, 3);
            goto done;
        }
        if (r == 0xfe) {
            sub_0228ecdc(o);
            sub_0228e2c8(o);
            sub_0228a1d4(o, 1);
            sub_0228a050(o, 0);
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0x16) {
        t = sub_0203d528((s16)*(u16 *)(g_02139854 + 4 + (o->h82 + o->h88) * 12));
        sub_0203db84(0, t);
        pw = sub_02032ccc(*(u16 *)(g_02139854 + 4 + (o->h82 + o->h88) * 12));
        sub_0203dc1c(1, pw->w4 >> 1, 6, 8);
        p1 = sub_0203d714(D_0228F9E0, 0xe);
        p2 = sub_0203d714(D_0228F9E0, 0xf);
        p3 = sub_0203d714(D_0228F9E0, 0x10);
        sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        o->h78 = 0x17;
        goto done;
    }
    if (st == 0x17) {
        r5 = sub_0202de1c();
        if (r5 == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r5 != 0) {
            o->h78 = 0x15;
            goto done;
        }
        pw = sub_02032ccc(*(u16 *)(g_02139854 + 4 + (o->h82 + o->h88) * 12));
        w = *(long *)(g_02139854 + (o->h82 + o->h88) * 12);
        o->h8c = *(u16 *)(g_02139854 + 4 + (o->h82 + o->h88) * 12);
        o->h78 = 0x18;
        sub_02033918(pw->w4 >> 1);
        sub_0205f0fc(w);
        sub_0228a4ec(o, 3);
        goto done;
    }
    if (st == 0x18) {
        t = sub_0203d528((s16)o->h8c);
        sub_0203db84(0, t);
        p1 = sub_0203d714(D_0228F9E0, 0x3c);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x19;
        goto done;
    }
    if (st == 0x19) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_0228ecdc(o);
        sub_0228e2c8(o);
        sub_0228a1d4(o, 1);
        sub_0228a050(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0x1a) {
        p1 = sub_0203d714(D_0228F9E0, 0x3d);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x1b;
        goto done;
    }
    if (st == 0x1b) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_0228d070(o);
        sub_0228d870(o);
        sub_0228a1d4(o, 1);
        sub_0228a050(o, 0);
        o->h78 = 2;
        o->h7c = 0;
        goto done;
    }
    if (st == 0x1c) {
        p1 = sub_0203d714(D_0228F9E0, 0x3f);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x1d;
        goto done;
    }
    if (st == 0x1d) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_0228d070(o);
        sub_0228d870(o);
        sub_0228a1d4(o, 1);
        sub_0228a050(o, 0);
        o->h78 = 2;
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        goto done;
    }

done:
    sub_020cc61c();
    return 0;
}





