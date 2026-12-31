#include "types.h"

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

extern void sub_020dc424(void);
extern CbRoot g_arm9_021FA820;

void func_arm9_020DBE38(s32 a)
{
    sub_020dc424();
    if (a < 0) {
        a = 0;
    }
    if (a > 0xff) {
        a = 0xff;
    }
    g_arm9_021FA820.obj->b9 = a;
    g_arm9_021FA820.obj->wc = 0;
    g_arm9_021FA820.obj->w10 = 0;
}
