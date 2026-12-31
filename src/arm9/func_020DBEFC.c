#include "types.h"
#include "arm9_ha.h"

typedef struct CbVt CbVt;
typedef struct CbObj {
    s32 w0;
    CbVt *vt;
    u8 b8;
    u8 b9;
    u8 ba;
    s32 wc;
    s32 w10;
} CbObj;
typedef struct CbRoot { u32 w0; CbObj *obj; } CbRoot;

extern CbRoot g_arm9_021FA820;

void func_arm9_020DBEFC(s32 v)
{
    CbObj *o = g_arm9_021FA820.obj;
    u32 ok = (o != 0);

    if (!ok) {
        return;
    }
    if (v < 0) {
        v = 0;
    }
    if (v > 0xff) {
        v = 0xff;
    }
    o->b9 = v;
}
