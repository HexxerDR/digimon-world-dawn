#include "types.h"
#include "ov06_s.h"

typedef struct { s32 v; s32 w; } Pair0228CE64;
typedef struct { u8 pad0[0x80]; Pair0228CE64 *pair; } Obj0228CE64;
extern s32 g_02298ae8;
extern Obj0228CE64 *sub_02082478(s32);
extern void sub_0228e680(Obj0228CE64 *);
extern void sub_0228e484(Obj0228CE64 *);

void func_ov06_0228CE64(s32 a, s32 b)
{
    Obj0228CE64 *o;
    if (g_02298ae8 == 0) {
        return;
    }
    o = sub_02082478(g_02298ae8);
    if (o->pair->v != 0) {
        sub_0228e680(o);
    }
    o->pair->v = b;
    o->pair->w = a;
    sub_0228e484(o);
}
