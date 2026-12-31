#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[8]; s32 f8; s32 fc; u8 pad10[6]; s8 f16; s8 f17; } Obj02292BF0;
extern s32 sub_020ccf04(s32, s32);

s32 func_ov06_02292BF0(Obj02292BF0 *a, Obj02292BF0 *b)
{
    s8 y;
    s8 x;
    s32 r;
    s32 u;
    s32 w;
    x = a->f16;
    y = a->f17;
    if (x == -1 && b->f16 != -1) {
        return 1;
    }
    if (x != -1 && b->f16 == -1) {
        return -1;
    }
    if (y >= 0) {
        if (x == y && b->f16 != y) {
            return -1;
        }
        if (x != y && b->f16 == y) {
            return 1;
        }
    }
    if (x > b->f16) {
        return 1;
    }
    if (x < b->f16) {
        return -1;
    }
    u = b->fc;
    w = a->fc;
    if (w > u) {
        return -1;
    }
    if (w < u) {
        return 1;
    }
    r = sub_020ccf04(a->f8, b->f8);
    if (r == 0) {
        r = 0;
    }
    return r;
}
