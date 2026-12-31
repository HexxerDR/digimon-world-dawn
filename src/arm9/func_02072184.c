#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s32 w8[6];
    u8 pad20[0x2a];
    s16 h4a;
    u8 pad4c[2];
    u16 h4e;
    u8 pad50[2];
    s16 h52;
    u8 pad54[0x51c];
    s32 w570;
} S02072184;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} T02072184;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
} P02072184;

extern u8 g_arm9_0217FA10[];
extern u8 g_arm9_0217FE7C[];
extern T02072184 *sub_0207c338(s32);
extern T02072184 *sub_0207c2f4(s32);
extern P02072184 *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_0205ffa0(s32, s32);
extern void sub_0205ffb8(s32);
extern s32 sub_0203df2c(s32);
extern s32 sub_020743d4(void *);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);

void func_arm9_02072184(void)
{
    s32 i;
    T02072184 *t;
    s32 n;
    P02072184 *p;
    S02072184 *s;
    s32 j;
    s32 m;
    s32 r;

    s = (S02072184 *)g_arm9_0217FE7C;
    if ((g_arm9_0217FA10[0x46d] & 1) == 0) {
        return;
    }
    n = 6;
    if (s->h6 < 6) {
        n = s->h6;
    }
    if (s->b0 == 0xff) {
        if ((s->h4e & 1) != 0) {
            i = 0;
            if (n > 0) {
                j = 0;
                do {
                    t = sub_0207c338(s->w8[i]);
                    if (t != 0) {
                        t->h2 = (s->h2 + 2) * 8;
                        t->h6 = (s->h4 + 1 + j) * 8;
                    }
                    i++;
                    j += 2;
                } while (i < n);
            }
        } else {
            j = 0;
            if (n > 0) {
                i = 0;
                do {
                    t = sub_0207c2f4(s->w8[j]);
                    if (t != 0) {
                        t->h2 = (s->h2 + 2) * 8;
                        t->h6 = (s->h4 + 1 + i) * 8;
                    }
                    j++;
                    i += 2;
                } while (j < n);
            }
        }
    } else {
        p = sub_0204fbdc(s->b0);
        j = 0;
        if ((s->h4e & 1) != 0) {
            if (n > 0) {
                i = j;
                do {
                    t = sub_0207c338(s->w8[j]);
                    if (t != 0) {
                        t->h2 = (p->he + (s->h2 + 2)) * 8;
                        t->h6 = (p->h10 + (s->h4 + 1 + i)) * 8;
                    }
                    j++;
                    i += 2;
                } while (j < n);
            }
        } else {
            if (n > 0) {
                i = j;
                do {
                    t = sub_0207c2f4(s->w8[j]);
                    if (t != 0) {
                        t->h2 = (p->he + (s->h2 + 2)) * 8;
                        t->h6 = (p->h10 + (s->h4 + 1 + i)) * 8;
                    }
                    j++;
                    i += 2;
                } while (j < n);
            }
        }
    }
    if ((s->b1 & 2) == 0) {
        return;
    }
    s->b1 = s->b1 & ~2;
    sub_0204fe74(s->b0, 0, 0, p->h12, p->h14, 0);
    if (n > 0) {
        sub_0205ffa0(s->w570, s->h52);
        sub_0205ffb8(s->w570);
        return;
    }
    r = sub_0203df2c(0x17);
    m = (s8)(sub_020743d4((void *)r) + 1);
    sub_02051724(s->b0, (p->h12 - m) / 2, 5, m, 2, (void *)r, s->h4a + 1, 2, 0x84);
}
