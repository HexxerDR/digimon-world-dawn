#include "types.h"
#include "arm9_ha.h"

typedef struct CbVt { u32 w[10]; u32 (*fn)(void *, s32, s32); } CbVt;
typedef struct CbObj { u32 w0; CbVt *vt; u8 data[1]; } CbObj;
typedef struct CbRoot { u32 w0; CbObj *obj; } CbRoot;

extern CbRoot g_arm9_021FA820;

u32 func_arm9_020DC1C8(s32 a, s32 b)
{
    CbObj *o = g_arm9_021FA820.obj;

    if (o->vt != 0 && o->vt->fn != 0) {
        return o->vt->fn(o->data, a, b);
    }
    return 0;
}
