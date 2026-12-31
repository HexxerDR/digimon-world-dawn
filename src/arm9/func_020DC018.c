#include "types.h"
#include "arm9_cb.h"

typedef struct CbVt {
    u8 pad0[0x10];
    void (*f10)(void *, s32, s32);
} CbVt;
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

s32 func_arm9_020DC018(s32 a, s32 b)
{
    CbObj *o;

    if (a >= 0xc) {
        return 0;
    }
    if (a == 1) {
        g_arm9_021FA820.obj->wc = b;
    }
    if (a == 2 || a == 3) {
        g_arm9_021FA820.obj->w10 = 0;
    }
    if (a == 9 || a == 10) {
        g_arm9_021FA820.obj->w10 = b;
    }
    o = g_arm9_021FA820.obj;
    if (o->vt != 0 && o->vt->f10 != 0) {
        o->vt->f10((u8 *)o + 8, a, b);
    }
    return 1;
}
