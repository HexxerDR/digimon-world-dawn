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
} Ov09S5888;

typedef struct {
    u8 b[12];
} Ov09Blk5888;

#define BW0(x) (*(u32 *)&(x).b[0])
#define BW4(x) (*(s32 *)&(x).b[4])

typedef struct {
    s32 w0;
    u16 h4;
    u8 pad6[0xe];
} Ov09Ent5888;

extern u16 D_022914A8[];
typedef struct {
    u8 pad0[0x244];
    u32 w244;
    u8 pad248[0x3c14 - 0x248];
    Ov09Ent5888 ent[0x32]; /* 0x021393DC */
} Ov09G57C8;

extern Ov09G57C8 g_021357C8;
/* text tables: byte blobs that start with s32 offsets */
extern u8 g_0228F19C[] __attribute__((aligned(4)));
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
extern void sub_0203db84(s32, s32);
extern void sub_0203dc1c(s32, s32, s32, s32);
extern s32 sub_0203d714(void *, s32);
extern void sub_02033918(s32);
extern s32 sub_020ce934(u16);
extern Ov09Blk5888 *sub_020cea54(u16);
extern void sub_020cde3c(u16);
extern void sub_020cdea4(s32);
extern void sub_0228a050(void *, s32);
extern void sub_0228a4ec(void *, s32);
extern void sub_0228a1d4(void *, s32);
extern void sub_0228a490(void *);
extern void sub_0228a714(void *, s32);
extern void sub_0228a178(void *);
extern s32 sub_022888a4(void *);
extern u8 sub_02289680(void *, s32);
extern void sub_0228c9a0(void *, u8);
extern void sub_0228d130(void *);
extern void sub_0228d538(void *);
extern void sub_0228d070(void *);
extern void sub_0228d498(void *);
extern void sub_0228d870(void *);

s32 func_ov09_02285888(Ov09S5888 *o)
{
    s32 st;
    s32 r;
    s32 r5;
    s32 cnt;
    s32 i;
    s32 p1;
    s32 p2;
    s32 p3;
    u16 v;
    Ov09Blk5888 b1;
    Ov09Blk5888 b2;
    Ov09Blk5888 b3;
    Ov09Blk5888 b4;
    Ov09Blk5888 b5;
    st = o->h78;

    if (st == 0) {
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        sub_0228a050(o, 0);
        sub_0228a4ec(o, 1);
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
            for (i = 0; i < 0x32; i++) {
                if (g_021357C8.ent[i].w0 != 0) {
                    cnt++;
                }
            }
            if (cnt == 0x32) {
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
            for (i = 0; i < 0x32; i++) {
                if (g_021357C8.ent[i].w0 != 0) {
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
        v = o->h8a - 1;
        o->h8a = v;
        if (v != 0) {
            goto done;
        }
        sub_0228a714(o, 1);
        sub_0228a490(o);
        sub_0228a178(o);
        return 1;
    }
    if (st == 0xa) {
        o->h88 = 0;
        o->h82 = 0;
        sub_0228a050(o, 7);
        sub_0228c9a0(o, D_022914A8[o->h82 + o->h88]);
        sub_0228d130(o);
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0xb) {
        r = sub_02289680(o, 0);
        if ((u32)r < 0x40) {
            b1 = *sub_020cea54(D_022914A8[o->h82 + o->h88]);
            if (g_021357C8.w244 >= BW0(b1)) {
                o->h78 = 0xc;
            } else {
                o->h78 = 0x10;
            }
            goto done;
        }
        if (r == 0xfd) {
            sub_0228c9a0(o, D_022914A8[o->h82 + o->h88]);
            sub_0228d130(o);
            goto done;
        }
        if (r == 0xfe) {
            sub_0228d070(o);
            sub_0228d498(o);
            sub_0228a1d4(o, 1);
            sub_0228a050(o, 0);
            o->h7c = 0;
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0xc) {
        sub_0203db84(0, sub_0203d714(g_0228F19C, sub_020ce934(D_022914A8[o->h82 + o->h88])));
        b2 = *sub_020cea54(D_022914A8[o->h82 + o->h88]);
        sub_0203dc1c(1, BW0(b2), 6, 8);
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
        if (r5 == 0) {
            b3 = *sub_020cea54(D_022914A8[o->h82 + o->h88]);
            o->h78 = 0xe;
            g_021357C8.w244 -= BW0(b3);
            sub_020cde3c(D_022914A8[o->h82 + o->h88]);
            sub_0228a4ec(o, 1);
        } else {
            o->h78 = 0xb;
        }
        goto done;
    }
    if (st == 0xe) {
        sub_0203db84(0, sub_0203d714(g_0228F19C, sub_020ce934(D_022914A8[o->h82 + o->h88])));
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
        sub_0228d070(o);
        sub_0228d870(o);
        sub_0228a1d4(o, 1);
        sub_0228a050(o, 0);
        o->h7c = 0;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x10) {
        p1 = sub_0203d714(D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x11;
        sub_0204bfa4(4);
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
        sub_0228a050(o, 8);
        sub_0228c9a0(o, g_021357C8.ent[o->h82 + o->h88].h4);
        sub_0228d538(o);
        o->h78 = 0x15;
        goto done;
    }
    if (st == 0x15) {
        r = sub_02289680(o, 1);
        if ((u32)r < 0x40) {
            o->h78 = 0x16;
            goto done;
        }
        if (r == 0xfd) {
            sub_0228c9a0(o, g_021357C8.ent[o->h82 + o->h88].h4);
            sub_0228d538(o);
            goto done;
        }
        if (r == 0xfe) {
            sub_0228d070(o);
            sub_0228d870(o);
            sub_0228a1d4(o, 1);
            sub_0228a050(o, 0);
            o->h7c = 0;
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0x16) {
        sub_0203db84(0, sub_0203d714(g_0228F19C, sub_020ce934(g_021357C8.ent[o->h82 + o->h88].h4)));
        b4 = *sub_020cea54(g_021357C8.ent[o->h82 + o->h88].h4);
        sub_0203dc1c(1, BW4(b4), 6, 8);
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
        if (r5 == 0) {
            b5 = *sub_020cea54(g_021357C8.ent[o->h82 + o->h88].h4);
            o->h8c = g_021357C8.ent[o->h82 + o->h88].h4;
            o->h78 = 0x18;
            sub_02033918(BW4(b5));
            sub_020cdea4(g_021357C8.ent[o->h82 + o->h88].w0);
            sub_0228a4ec(o, 1);
        } else {
            o->h78 = 0x15;
        }
        goto done;
    }
    if (st == 0x18) {
        sub_0203db84(0, sub_0203d714(g_0228F19C, sub_020ce934(o->h8c)));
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
        sub_0228d070(o);
        sub_0228d870(o);
        sub_0228a1d4(o, 1);
        sub_0228a050(o, 0);
        o->h7c = 0;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x1a) {
        sub_0203db84(0, sub_0203d714(g_0228F19C, sub_020ce934(o->h8c)));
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
        o->h7c = 0;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x1c) {
        sub_0203db84(0, sub_0203d714(g_0228F19C, sub_020ce934(o->h8c)));
        p1 = sub_0203d714(D_0228F9E0, 0x3e);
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
        o->h7c = 0;
        o->h78 = 2;
    }

done:
    sub_020cc61c();
    return 0;
}
