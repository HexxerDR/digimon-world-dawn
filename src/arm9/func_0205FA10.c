#include "types.h"

typedef struct {
    s32 w0;
    s16 h4;
    s16 h6;
    s32 w8;
} S0205FA10;

extern s32 sub_0206ea90(u16);
extern s32 sub_0203d528(s32);
extern s32 sub_020ccf04(s32, s32);

s32 func_arm9_0205FA10(S0205FA10 *a, S0205FA10 *b)
{
    s32 x;
    s32 y;
    s32 r;

    if (a->w0 == 0 && b->w0 == 0) {
        return 0;
    }
    if (a->w0 == 0 && b->w0 != 0) {
        return 1;
    }
    if (a->w0 != 0 && b->w0 == 0) {
        return -1;
    }
    x = sub_0206ea90(a->h4);
    y = sub_0206ea90(b->h4);
    if (x > y) {
        return 1;
    }
    if (x < y) {
        return -1;
    }
    x = sub_0203d528(a->h4);
    y = sub_0203d528(b->h4);
    r = sub_020ccf04(x, y);
    if (r != 0) {
        return r;
    }
    if (a->w8 == 0 && b->w8 != 0) {
        return 1;
    }
    if (a->w8 != 0 && b->w8 == 0) {
        return -1;
    }
    return 0;
}
