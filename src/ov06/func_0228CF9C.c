#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x4c]; s32 *arr; u8 pad50[0x20]; s32 cnt; } Obj0228CF9C;
extern s32 g_02298ae8;
extern Obj0228CF9C *sub_02082478(s32);

s32 func_ov06_0228CF9C(s32 i)
{
    Obj0228CF9C *o;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (i < 0 || i > o->cnt) {
        return 0;
    }
    return o->arr[i];
}
