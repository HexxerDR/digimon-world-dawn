#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 w8;
    s32 wc;
    u8 pad10[4];
    s32 w14[3];
    s32 w20[3];
    u8 pad2c[4];
    s16 h30;
    u16 h32;
    u16 h34;
    u8 pad36[0x128 - 0x36];
} E_0206F6A8;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} Spr_0206F6A8;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
} Sb_0206F6A8;

typedef struct {
    u8 pad0[2];
    u8 b2;
} Q_0206F6A8;

extern u8 g_arm9_0217EA10[];
extern E_0206F6A8 g_arm9_0217EFC0[];

extern Spr_0206F6A8 *sub_0207c338(s32);
extern Spr_0206F6A8 *sub_0207c2f4(s32);
extern long sub_0206ea6c(long, long);
extern void sub_0207c078(s32, s32, s32);
extern void sub_0207c034(s32, s32, s32);
extern Sb_0206F6A8 *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_0204ff40(u8);
extern s32 sub_0205f804(s32, u8);
extern s32 sub_0203d528(s16);
extern Q_0206F6A8 *sub_02032ccc(s32);
extern void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0203d86c(unsigned long, unsigned long, u8 *, long);
extern long sub_0203deb4(u16);

void func_arm9_0206F6A8(void)
{
    E_0206F6A8 *e = g_arm9_0217EFC0;
    Sb_0206F6A8 *sb;
    Spr_0206F6A8 *t;
    Q_0206F6A8 *q;
    s32 r6;
    s32 r4;
    s32 i;
    s32 off;
    u16 a[32];

    if ((g_arm9_0217EA10[0x5b1] & 1) == 0) {
        return;
    }
    if (e->b0 == 0xff) {
        if (e->h34 & 1) {
            t = sub_0207c338(e->wc);
            if (t != 0) {
                t->h2 = (e->h2 + 9) << 3;
                t->h6 = (e->h4 - 1) << 3;
            }
            for (i = 0; i < 3; i++) {
                off = i * 2;
                t = sub_0207c338(e->w14[i]);
                if (t != 0) {
                    t->h2 = (e->h2 + 1) << 3;
                    t->h6 = (e->h4 + 1 + off) << 3;
                }
                t = sub_0207c338(e->w20[i]);
                if (t != 0) {
                    t->h2 = (e->h2 + 1) << 3;
                    t->h6 = (e->h4 + 1 + off) << 3;
                }
                sub_0207c078(e->w14[i], sub_0206ea6c(e->w8, i), -1);
            }
        } else {
            t = sub_0207c2f4(e->wc);
            if (t != 0) {
                t->h2 = (e->h2 + 9) << 3;
                t->h6 = (e->h4 - 1) << 3;
            }
            for (i = 0; i < 3; i++) {
                off = i * 2;
                t = sub_0207c338(e->w14[i]);
                if (t != 0) {
                    t->h2 = (e->h2 + 1) << 3;
                    t->h6 = (e->h4 + 1 + off) << 3;
                }
                t = sub_0207c338(e->w20[i]);
                if (t != 0) {
                    t->h2 = (e->h2 + 1) << 3;
                    t->h6 = (e->h4 + 1 + off) << 3;
                }
                sub_0207c034(e->w14[i], sub_0206ea6c(e->w8, i), -1);
            }
        }
    } else {
        sb = sub_0204fbdc(e->b0);
        if (e->h34 & 1) {
            t = sub_0207c338(e->wc);
            if (t != 0) {
                t->h2 = (sb->he + (e->h2 + 9)) << 3;
                t->h6 = (sb->h10 + (e->h4 - 1)) << 3;
            }
            for (i = 0; i < 3; i++) {
                off = i * 2;
                t = sub_0207c338(e->w14[i]);
                if (t != 0) {
                    t->h2 = (sb->he + (e->h2 + 1)) << 3;
                    t->h6 = (sb->h10 + (e->h4 + 1 + off)) << 3;
                }
                t = sub_0207c338(e->w20[i]);
                if (t != 0) {
                    t->h2 = (sb->he + (e->h2 + 1)) << 3;
                    t->h6 = (sb->h10 + (e->h4 + 1 + off)) << 3;
                }
                sub_0207c078(e->w14[i], sub_0206ea6c(e->w8, i), -1);
            }
        } else {
            t = sub_0207c2f4(e->wc);
            if (t != 0) {
                t->h2 = (sb->he + (e->h2 + 9)) << 3;
                t->h6 = (sb->h10 + (e->h4 - 1)) << 3;
            }
            for (i = 0; i < 3; i++) {
                off = i * 2;
                t = sub_0207c2f4(e->w14[i]);
                if (t != 0) {
                    t->h2 = (sb->he + (e->h2 + 1)) << 3;
                    t->h6 = (sb->h10 + (e->h4 + 1 + off)) << 3;
                }
                t = sub_0207c2f4(e->w20[i]);
                if (t != 0) {
                    t->h2 = (sb->he + (e->h2 + 1)) << 3;
                    t->h6 = (sb->h10 + (e->h4 + 1 + off)) << 3;
                }
                sub_0207c034(e->w14[i], sub_0206ea6c(e->w8, i), -1);
            }
        }
    }

    if ((e->b1 & 2) == 0) {
        return;
    }
    e->b1 = e->b1 & ~2;
    sub_0204fe74(e->b0, 0, 0, sb->h12, sb->h14, 0);
    sub_0204ff40(e->b0);

    r6 = sub_0205f804(*(s32 *)e->w8, 0);
    if (r6 != 0xffff) {
        r4 = sub_0203d528(r6);
        if (r4 != 0) {
            q = sub_02032ccc(r6);
            sub_02051724(e->b0, e->h2 + 3, e->h4 + 1, 9, 2, r4, e->h30 + 0x10001, e->h32, (u16)(e->h34 | 0x80));
            a[0] = 0x2b;
            a[1] = 0x35;
            sub_0203d86c(q->b2, 2, (u8 *)&a[2], 0);
            sub_02051724(e->b0, e->h2 + 0xc, e->h4 + 1, 4, 2, (s32)a, e->h30 + 0x10037, 3, (u16)(e->h34 | 0x82));
        }
    } else {
        sub_02051724(e->b0, e->h2 + 3, e->h4 + 1, 9, 2, sub_0203deb4(0x15), e->h30 + 0x10001, e->h32, (u16)(e->h34 | 0x80));
        a[0] = 0x2b;
        a[1] = 0x35;
        a[3] = 0x18;
        a[2] = 0x18;
        a[4] = 0xffff;
        sub_02051724(e->b0, e->h2 + 0xc, e->h4 + 1, 4, 2, (s32)a, e->h30 + 0x10037, 3, (u16)(e->h34 | 0x82));
    }

    r6 = sub_0205f804(*(s32 *)e->w8, 1);
    if (r6 != 0xffff) {
        r4 = sub_0203d528(r6);
        if (r4 != 0) {
            q = sub_02032ccc(r6);
            sub_02051724(e->b0, e->h2 + 3, e->h4 + 3, 9, 2, r4, e->h30 + 0x10013, e->h32, (u16)(e->h34 | 0x80));
            a[0] = 0x2b;
            a[1] = 0x35;
            sub_0203d86c(q->b2, 2, (u8 *)&a[2], 0);
            sub_02051724(e->b0, e->h2 + 0xc, e->h4 + 3, 4, 2, (s32)a, e->h30 + 0x1003f, 3, (u16)(e->h34 | 0x82));
        }
    } else {
        sub_02051724(e->b0, e->h2 + 3, e->h4 + 3, 9, 2, sub_0203deb4(0x15), e->h30 + 0x10013, e->h32, (u16)(e->h34 | 0x80));
        a[0] = 0x2b;
        a[1] = 0x35;
        a[3] = 0x18;
        a[2] = 0x18;
        a[4] = 0xffff;
        sub_02051724(e->b0, e->h2 + 0xc, e->h4 + 3, 4, 2, (s32)a, e->h30 + 0x1003f, 3, (u16)(e->h34 | 0x82));
    }

    r6 = sub_0205f804(*(s32 *)e->w8, 2);
    if (r6 != 0xffff) {
        r4 = sub_0203d528(r6);
        if (r4 == 0) {
            return;
        }
        q = sub_02032ccc(r6);
        sub_02051724(e->b0, e->h2 + 3, e->h4 + 5, 9, 2, r4, e->h30 + 0x10025, e->h32, (u16)(e->h34 | 0x80));
        a[0] = 0x2b;
        a[1] = 0x35;
        sub_0203d86c(q->b2, 2, (u8 *)&a[2], 0);
        sub_02051724(e->b0, e->h2 + 0xc, e->h4 + 5, 4, 2, (s32)a, e->h30 + 0x10047, 3, (u16)(e->h34 | 0x82));
    } else {
        sub_02051724(e->b0, e->h2 + 3, e->h4 + 5, 9, 2, sub_0203deb4(0x15), e->h30 + 0x10025, e->h32, (u16)(e->h34 | 0x80));
        a[0] = 0x2b;
        a[1] = 0x35;
        a[3] = 0x18;
        a[2] = 0x18;
        a[4] = 0xffff;
        sub_02051724(e->b0, e->h2 + 0xc, e->h4 + 5, 4, 2, (s32)a, e->h30 + 0x10047, 3, (u16)(e->h34 | 0x82));
    }
}
