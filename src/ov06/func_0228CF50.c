#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x50]; s32 arr[8]; s32 cnt; } Obj0228CF50;
extern s32 g_02298ae8;
extern Obj0228CF50 *sub_02082478(s32);

s32 func_ov06_0228CF50(s32 i)
{
    Obj0228CF50 *o;
    if (g_02298ae8 == 0) {
        return -1;
    }
    o = sub_02082478(g_02298ae8);
    if (i < 0 || i > o->cnt) {
        return -1;
    }
    return o->arr[i];
}
