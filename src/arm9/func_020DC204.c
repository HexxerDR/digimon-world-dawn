#include "types.h"
#include "arm9_cb.h"

typedef struct CbVt {
    u32 w[2];
    s32 (*f8)(void *, s32, s32);
} CbVt;
typedef struct CbObj {
    u32 w0;
    CbVt *vt;
    u8 b8;
    u8 b9;
} CbObj;
typedef struct CbRoot { u32 w0; CbObj *obj; } CbRoot;

extern u8 g_arm9_021FA828[];
extern CbRoot g_arm9_021FA820;
extern void sub_020dd0ac(void *, s32, u8, u8);

s32 func_arm9_020DC204(s32 a, s32 b)
{
    CbObj *o;

    sub_02007528(g_arm9_021FA828, 0, 0x10);
    if (b < 0) {
        return 1;
    }
    if (b > 7) {
        b = 7;
    }
    sub_020dd0ac(g_arm9_021FA828, a, b, g_arm9_021FA820.obj->b9);
    o = g_arm9_021FA820.obj;
    if (o->vt != 0 && o->vt->f8 != 0) {
        return o->vt->f8((u8 *)o + 8, a, b);
    }
    return 0;
}
