#include "types.h"
#include "arm9_cb.h"

typedef struct CbVt { u32 w0; void (*fn)(void *); } CbVt;
typedef struct CbObj { u32 w0; CbVt *vt; u8 data[1]; } CbObj;
typedef struct CbRoot { u32 w0; CbObj *obj; } CbRoot;

extern CbRoot g_arm9_021FA820;

void func_arm9_020DBEBC(void)
{
    CbObj *o = g_arm9_021FA820.obj;

    u32 ok = (o != 0);
    if (ok && o->vt != 0 && o->vt->fn != 0) {
        o->vt->fn(o->data);
    }
}
