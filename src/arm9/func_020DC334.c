#include "types.h"

typedef struct CbVt { u8 pad[0x30]; s32 (*fn)(void *, s32, s32, s32); } CbVt;
typedef struct CbObj { u32 w0; CbVt *vt; u8 data[1]; } CbObj;
typedef struct CbRoot { u32 w0; CbObj *obj; } CbRoot;

extern CbRoot g_arm9_021FA820;

s32 func_arm9_020DC334(s32 a, s32 b, s32 c)
{
    CbObj *o = g_arm9_021FA820.obj;

    if (o->vt != 0 && o->vt->fn != 0) {
        return o->vt->fn(o->data, a, b, c);
    }
    return 0;
}
