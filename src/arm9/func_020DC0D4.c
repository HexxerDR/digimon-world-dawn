#include "types.h"
#include "arm9_cb.h"

typedef struct CbVt { u32 w[5]; s32 (*fn)(void *, s32); } CbVt;
typedef struct CbObj { u32 w0; CbVt *vt; u8 data[1]; } CbObj;
typedef struct CbRoot { u32 w0; CbObj *obj; } CbRoot;

extern CbRoot g_arm9_021FA820;

s32 func_arm9_020DC0D4(s32 idx)
{
    CbObj *o;
    CbVt *v;
    s32 r = 0;

    if (idx > 0xd) {
        return r;
    }
    o = g_arm9_021FA820.obj;
    v = o->vt;
    if (v != 0 && v->fn != 0) {
        r = v->fn(o->data, idx);
    }
    return r;
}
