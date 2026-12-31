#include "types.h"
#include "arm9_ha.h"

typedef struct CbVt { u32 w[7]; u32 (*fn)(void *); } CbVt;
typedef struct CbObj { u32 w0; CbVt *vt; u8 data[1]; } CbObj;
typedef struct CbRoot { u32 w0; CbObj *obj; } CbRoot;

extern CbRoot g_arm9_021FA820;

u32 func_arm9_020DC0A0(void)
{
    u32 ret = 0;
    CbObj *o = g_arm9_021FA820.obj;

    if (o->vt != 0 && o->vt->fn != 0) {
        ret = o->vt->fn(o->data);
    }
    return ret;
}
