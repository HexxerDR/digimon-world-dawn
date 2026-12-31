#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[8]; s32 key; u8 pad0c[0xa]; s8 prio; } Ent02292D4C;
extern s32 sub_020ccf04(s32, s32);

s32 func_ov06_02292D4C(Ent02292D4C *a, Ent02292D4C *b)
{
    s32 r = sub_020ccf04(a->key, b->key);
    s8 p;
    if (r != 0) {
        return r;
    }
    p = a->prio;
    if (p == -1 && b->prio != -1) {
        return 1;
    }
    if (p != -1 && b->prio == -1) {
        return -1;
    }
    if (p > b->prio) {
        return 1;
    }
    return -(p < b->prio);
}
