#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[8]; s32 f8; s32 fc; u8 pad10[6]; s8 f16; } Obj02292CB8;
extern s32 sub_020ccf04(s32, s32);

s32 func_ov06_02292CB8(Obj02292CB8 *a, Obj02292CB8 *b)
{
    s32 r;
    s8 c;
    if (a->fc > b->fc) {
        return -1;
    }
    if (a->fc < b->fc) {
        return 1;
    }
    r = sub_020ccf04(a->f8, b->f8);
    if (r != 0) {
        return r;
    }
    c = a->f16;
    if (c == -1 && b->f16 != -1) {
        return 1;
    }
    if (c != -1 && b->f16 == -1) {
        return -1;
    }
    if (c > b->f16) {
        return 1;
    }
    return -(c < b->f16);
}
