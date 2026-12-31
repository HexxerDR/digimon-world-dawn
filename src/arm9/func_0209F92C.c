#include "types.h"

typedef struct Blk21F {
    s32 f00;
    s32 *f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    void *f18;
    u8 f1c;
    u8 f1d;
    u8 f1e;
    u8 f1f;
} Blk21F;

s32 sub_0209b888(void);
s32 sub_0209e7e0(void);
s32 sub_020bd818(void);
void sub_020bd6bc(void);
s32 sub_0209f3e4(void);
void sub_0209f148(void *, s32);
s32 sub_0209f108(void);
extern Blk21F *g_arm9_021F526C;

s32 func_arm9_0209F92C(void)
{
    Blk21F *s;
    u32 c;

    s = g_arm9_021F526C;
    if (s == 0) {
        return (s32)s;
    }
    if (s->f18 == 0) {
        return (s32)s->f18;
    }
    c = sub_0209b888();
    if (c != 0) {
        return c;
    }
    if (sub_0209e7e0() != 0 || sub_020bd818() != 0) {
        sub_020bd6bc();
    }
    s = g_arm9_021F526C;
    if (s->f04 == 0) {
        goto tail;
    }
    if (*s->f04 == 0) {
        goto tail;
    }
    c = sub_0209f3e4();
    if (c != 0) {
        return c;
    }
    s = g_arm9_021F526C;
    if (s->f18 == 0) {
        goto tail;
    }
    if (s->f1e == 3) {
        goto tail;
    }
    if ((u32)s->f08 <= 7) {
        goto tail;
    }
    if (s->f1e <= 1) {
        sub_0209f148(s->f18, s->f14);
    }
    s = g_arm9_021F526C;
    if (s->f1c < s->f14) {
        goto tail;
    }
    s->f1e = 3;
    g_arm9_021F526C->f1f = g_arm9_021F526C->f1f + 1;
tail:
    s = g_arm9_021F526C;
    c = s->f1f;
    if (c < 2) {
        return c;
    }
    s->f1f = 0;
    return sub_0209f108();
}
