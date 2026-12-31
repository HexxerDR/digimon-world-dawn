#include "types.h"
#include "arm9_ha.h"

typedef struct CbVt { u32 w[13]; u32 (*fn)(void *); } CbVt;
typedef struct CbObj { u32 w0; CbVt *vt; u8 data[1]; } CbObj;
typedef struct CbRoot { u32 w0; CbObj *obj; } CbRoot;

extern CbRoot g_arm9_021FA820;

u32 func_arm9_020DC378(void)
{
    CbObj *o = g_arm9_021FA820.obj;

    if (o->vt != 0 && o->vt->fn != 0) {
        return o->vt->fn(o->data);
    }
    return 0;
}
