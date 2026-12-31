#include "types.h"

typedef struct Hc5Cell { u8 pad0; s8 b1; } Hc5Cell;
typedef struct Hc5Ctx { s32 f0; Hc5Cell **f4; s32 f8; s32 fc; } Hc5Ctx;

s32 sub_020c8384(s32, s32, s32, s32);
void sub_020c9c38(Hc5Ctx *, s32, s32, s32, s32, s32 *);

void func_arm9_020C9B34(Hc5Ctx *c, s32 base, s32 pos, s32 w, s32 p5, s32 flags, s32 x)
{
    s32 stride;
    s32 half;
    s32 p;
    s32 v;

    s32 n;

    n = (*c->f4)->b1;
    stride = c->fc + n;
    v = x;
    if (v == 0) {
        return;
    }
    do {
        p = base;
        if (flags & 0x800) {
            p = base + (w - sub_020c8384((s32)c->f4, c->f8, v, 0));
        } else if (flags & 0x400) {
            p = base + (((w + 1) / 2) - (sub_020c8384((s32)c->f4, c->f8, v, 0) + 1) / 2);
        }
        sub_020c9c38(c, p, pos, p5, v, &v);
        pos += stride;
    } while (v != 0);
}
