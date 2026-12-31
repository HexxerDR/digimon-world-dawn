#include "types.h"

typedef struct {
    u32 w0;
    s16 h4;
    u8 pad6[4];
    s16 ha;
    u16 hc;
    u8 pade[4];
    s16 h12;
    s16 h14;
    u8 pad16[6];
    s32 w1c;
    s32 w20;
    u8 pad24[4];
} Pn_0206BD60;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    s32 w[4];
    u16 h1c;
    u8 pad1e[2];
    s32 w20;
    u16 h24;
    u8 pad26[2];
    s32 w28;
    u16 h2c;
    s16 h2e;
    s16 h30;
    u16 h32;
    u16 h34;
    u16 h36;
    Pn_0206BD60 p38;
    Pn_0206BD60 p60;
    Pn_0206BD60 p88;
    Pn_0206BD60 pb0;
} G_0206BD60;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} Spr_0206BD60;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Sb_0206BD60;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 b4;
    u8 b5;
    u8 pad6[2];
    s16 h8;
    u8 pada[6];
    u32 a0 : 24;
    u32 a24 : 1;
    u32 a25 : 1;
    u32 a26 : 1;
    u32 a27 : 1;
    u32 a28 : 1;
    u32 a29 : 2;
    u32 a31 : 1;
} Ent_0206BD60;

typedef struct {
    s16 x;
    s16 y;
} T_0206BD60;

extern u8 g_arm9_0217EA10[];
extern G_0206BD60 g_arm9_0217EE10[];
extern s16 g_arm9_02125190[];

extern Ent_0206BD60 *func_arm9_02032E4C(u16);
extern void sub_0207c250(s32, s32);
extern void sub_0207c21c(s32, s32);
extern void sub_0207c2bc(s32, s32);
extern void sub_0207c284(s32, s32);
extern Spr_0206BD60 *sub_0207c338(s32);
extern Spr_0206BD60 *sub_0207c2f4(s32);
extern Sb_0206BD60 *sub_0204fbdc(u8);
extern u16 *sub_0204d82c(s32);
extern u16 *sub_0204d86c(s32);
extern u16 *sub_0204d81c(s32);
extern u16 *sub_0204d85c(s32);
extern void sub_0200745c(void *, void *, s32);
extern s32 sub_0203334c(u8, s16, s16, u16, u16);
extern s32 sub_020332d4(u8, s16, s16, u16, u16);
extern void sub_02073524(u8, u8, u8, u8, u8, u8, s32, s32);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_020529ac(void);
extern void sub_02051bc4(void *);
extern void sub_0201a154(void *, s32, s32);
extern u16 *sub_0204a05c(u32);
extern s32 sub_0203d77c(s16);
extern s32 sub_0203d794(s16);
extern void sub_02051330(void *);
extern s32 sub_02052a0c(void *, s32, u16, s32);
extern void sub_020525b0(void *, s32, s32, u8);
extern void sub_0203d86c(unsigned long, unsigned long, void *, long);
extern void sub_020529c4(void);

void func_arm9_0206BD60(void)
{
    s32 i;
    Sb_0206BD60 *sb;
    Ent_0206BD60 *e8;
    s32 off;
    s32 off2;
    s32 i2;
    s32 j;
    Spr_0206BD60 *t;
    u16 *r5;
    u16 *d;
    G_0206BD60 *g;

    g = g_arm9_0217EE10;
    if ((g_arm9_0217EA10[0x401] & 1) == 0) {
        return;
    }
    e8 = func_arm9_02032E4C(g->ha);
    if (e8 == 0) {
        if (g->h34 & 1) {
            sub_0207c250(g->w28, 0x10);
        } else {
            sub_0207c21c(g->w28, 0x10);
        }
    } else {
        if (g->h34 & 1) {
            sub_0207c2bc(g->w28, 0x10);
        } else {
            sub_0207c284(g->w28, 0x10);
        }
    }
    if (g->b0 == 0xff) {
        for (i = 0, off = 0; i < 4; i++, off += 2) {
            if (g->h34 & 1) {
                t = sub_0207c338(g->w[i]);
            } else {
                t = sub_0207c2f4(g->w[i]);
            }
            if (t != 0) {
                t->h2 = (g->h2 + g_arm9_02125190[off]) << 3;
                t->h6 = ((g->h4 + g_arm9_02125190[off + 1]) << 3) + 0x10;
            }
        }
        if (g->h34 & 1) {
            t = sub_0207c338(g->w28);
        } else {
            t = sub_0207c2f4(g->w28);
        }
        if (t != 0) {
            t->h2 = (g->h2 + 0xd) << 3;
            t->h6 = (g->h4 + 4) << 3;
        }
        if (g->h34 & 1) {
            t = sub_0207c338(g->w20);
        } else {
            t = sub_0207c2f4(g->w20);
        }
        if (t != 0) {
            t->h2 = ((g->h2 + 4) << 3) + 3;
            t->h6 = g->h4 << 3;
        }
    } else {
        sb = sub_0204fbdc(g->b0);
        for (i2 = 0, off2 = 0; i2 < 4; i2++, off2 += 2) {
            if (g->h34 & 1) {
                t = sub_0207c338(g->w[i2]);
            } else {
                t = sub_0207c2f4(g->w[i2]);
            }
            if (t != 0) {
                t->h2 = (sb->he + (g->h2 + g_arm9_02125190[off2])) << 3;
                t->h6 = ((sb->h10 + (g->h4 + g_arm9_02125190[off2 + 1])) << 3) + 0x10;
            }
        }
        if (g->h34 & 1) {
            t = sub_0207c338(g->w28);
        } else {
            t = sub_0207c2f4(g->w28);
        }
        if (t != 0) {
            t->h2 = (sb->he + (g->h2 + 0xd)) << 3;
            t->h6 = (sb->h10 + (g->h4 + 4)) << 3;
        }
        if (g->h34 & 1) {
            t = sub_0207c338(g->w20);
        } else {
            t = sub_0207c2f4(g->w20);
        }
        if (t != 0) {
            t->h2 = ((sb->he + (g->h2 + 4)) << 3) + 3;
            t->h6 = (sb->h10 + g->h4) << 3;
        }
    }

    if ((g->b1 & 2) == 0) {
        return;
    }
    g->b1 = g->b1 & ~2;
    if (g->h34 & 1) {
        r5 = sub_0204d82c(g->h24 * 16 + 0x900);
        sub_0200745c(sub_0204d86c(g->h24 * 16 + 0x900), r5, 0x20);
    } else {
        r5 = sub_0204d81c(g->h24 * 16 + 0x900);
        sub_0200745c(sub_0204d85c(g->h24 * 16 + 0x900), r5, 0x20);
    }
    if (e8 != 0) {
        if (g->h34 & 1) {
            sub_0203334c(e8->b4, (s16)((sb->he + (g->h2 + 0xd)) << 3), (s16)((sb->h10 + (g->h4 + 4)) << 3), g->h2c, (u16)g->w28);
            sub_02073524(e8->a31, e8->a28, e8->a27, e8->a26, e8->a25, e8->a24, g->h24, 1);
        } else {
            sub_020332d4(e8->b4, (s16)((sb->he + (g->h2 + 0xd)) << 3), (s16)((sb->h10 + (g->h4 + 4)) << 3), g->h2c, (u16)g->w28);
            sub_02073524(e8->a31, e8->a28, e8->a27, e8->a26, e8->a25, e8->a24, g->h24, 0);
        }
    }
    sub_0204fe74(g->b0, g->h2, g->h4, 0xe, 0xb, 0);
    sub_020529ac();

    if (g->p38.h12 != 0 && g->p38.h14 != 0) {
        sub_02051bc4(&g->p38);
        sub_0201a154(&g->p38, 0, 0x28);
    }
    {
        if (g->ha == 0xffff) {
            d = sub_0204a05c(0x16);
            for (j = 0; j < 9; j++) {
                d[j] = 0x18;
            }
            d[9] = 0xffff;
            r5 = d;
        } else {
            r5 = (u16 *)sub_0203d77c(g->ha);
        }
        g->p38.h4 = g->h2e;
        g->p38.ha = g->h30 + 1;
        g->p38.hc = g->h32;
        g->p38.h12 = 0xa;
        g->p38.h14 = 2;
        g->p38.w1c = (s32)sub_0204a05c(0x280);
        g->p38.w20 = (s32)sub_0204a05c(0x28);
        g->p38.w0 = g->h34;
        sub_02051330(&g->p38);
        sub_02052a0c(&g->p38, (s32)r5, 0, 0x270f);
        sub_020525b0(&g->p38, g->h6, g->h8, g->b0);
    }
    if (g->p60.h12 != 0 && g->p60.h14 != 0) {
        sub_02051bc4(&g->p60);
        sub_0201a154(&g->p60, 0, 0x28);
    }
    {
        r5 = sub_0204a05c(8);
        if (e8 == 0) {
            for (j = 0; j < 3; j++) {
                r5[j] = 0x18;
            }
            r5[3] = 0xffff;
        } else {
            sub_0203d86c(e8->h2, 3, r5, 0);
        }
        g->p60.h4 = g->h2e;
        g->p60.ha = g->h30 + 0x15;
        g->p60.hc = g->h32;
        g->p60.h12 = 4;
        g->p60.h14 = 2;
        g->p60.w1c = (s32)sub_0204a05c(0x100);
        g->p60.w20 = (s32)sub_0204a05c(0x10);
        g->p60.w0 = g->h34;
        sub_02051330(&g->p60);
        sub_02052a0c(&g->p60, (s32)r5, 0, 0x270f);
        sub_020525b0(&g->p60, g->h2 + 0xb, g->h4, g->b0);
    }
    if (g->p88.h12 != 0 && g->p88.h14 != 0) {
        sub_02051bc4(&g->p88);
        sub_0201a154(&g->p88, 0, 0x28);
    }
    {
        r5 = sub_0204a05c(8);
        if (e8 == 0) {
            for (j = 0; j < 3; j++) {
                r5[j] = 0x18;
            }
            r5[3] = 0xffff;
        } else if (e8->b5 == 0) {
            sub_0203d86c(e8->h8, 3, r5, 0);
        } else {
            for (j = 0; j < 3; j++) {
                r5[j] = 0x18;
            }
            r5[3] = 0xffff;
        }
        g->p88.h4 = g->h2e;
        g->p88.ha = g->h30 + 0x1d;
        g->p88.hc = g->h32;
        g->p88.h12 = 4;
        g->p88.h14 = 2;
        g->p88.w1c = (s32)sub_0204a05c(0x100);
        g->p88.w20 = (s32)sub_0204a05c(0x10);
        g->p88.w0 = g->h34;
        sub_02051330(&g->p88);
        sub_02052a0c(&g->p88, (s32)r5, 0, 0x270f);
        sub_020525b0(&g->p88, g->h2 + 5, g->h4 + 2, g->b0);
    }
    if (g->pb0.h12 != 0 && g->pb0.h14 != 0) {
        sub_02051bc4(&g->pb0);
        sub_0201a154(&g->pb0, 0, 0x28);
    }
    {
        if (e8 != 0) {
            r5 = (u16 *)sub_0203d794(g->ha);
            g->pb0.h4 = g->h2e;
            g->pb0.ha = g->h30 + 0x25;
            g->pb0.hc = g->h32;
            g->pb0.h12 = 0xd;
            g->pb0.h14 = 6;
            g->pb0.w1c = (s32)sub_0204a05c(0x9c0);
            g->pb0.w20 = (s32)sub_0204a05c(0x9c);
            g->pb0.w0 = g->h34;
            sub_02051330(&g->pb0);
            sub_02052a0c(&g->pb0, (s32)r5, 0, 0x270f);
            sub_020525b0(&g->pb0, g->h2 + 1, g->h4 + 5, g->b0);
        }
    }
    sub_020529c4();
}
