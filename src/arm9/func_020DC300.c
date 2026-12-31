#include "types.h"
#include "arm9_ha.h"

typedef struct CbVt { u32 w[11]; void (*fn)(void *, s32); } CbVt;
typedef struct CbObj { u32 w0; CbVt *vt; u8 data[1]; } CbObj;
typedef struct CbRoot { u32 w0; CbObj *obj; } CbRoot;

extern CbRoot g_arm9_021FA820;

void func_arm9_020DC300(s32 a)
{
    CbObj *o = g_arm9_021FA820.obj;

    if (o->vt != 0 && o->vt->fn != 0) {
        o->vt->fn(o->data, a);
    }
}
