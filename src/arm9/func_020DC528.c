#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    s32 w8;
    s32 wc;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1c;
} O020DC528;

extern O020DC528 *g_arm9_021FA878;

s32 func_arm9_020DC528(s32 a, s32 n, s32 c)
{
    O020DC528 *p = g_arm9_021FA878;
    u32 ok = (p != 0);

    if (!ok) {
        return 0;
    }
    if (p->w4 != -1) {
        return 0;
    }
    p->w4 = c;
    p->w8 = n;
    p->wc = 0x40;
    p->w10 = 0;
    p->w14 = ((u32)n + 0x3f) >> 6;
    p->w18 = 0;
    if (p->w14 == 1) {
        p->wc = n;
    }
    p->w1c = a;
    return 1;
}

