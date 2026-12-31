#include "types.h"

typedef struct CbVt2 {
    u8 pad[0x20];
    void (*fn)(void *, s32, s32);
} CbVt2;
typedef struct CbObj2 { u32 w0; CbVt2 *vt; u8 data[1]; } CbObj2;
typedef struct CbRoot2 { s8 b0; u8 pad[3]; CbObj2 *obj; } CbRoot2;

extern CbRoot2 g_arm9_021FA820;
extern u8 g_arm9_021FA838[];
extern void sub_02007528(void *, u8, s32);
extern void sub_020075bc(u8 *, void *, s32);

void func_arm9_020DC114(u8 *src, s32 a)
{
    CbObj2 *o;
    if (a < 0 || a >= 0x40) {
        a = 0;
    }
    sub_02007528(g_arm9_021FA838, 0, 0x40);
    g_arm9_021FA820.b0 = a;
    if ((a & 0xff) != 0) {
        sub_020075bc(src, g_arm9_021FA838, (u8)a);
    }
    o = g_arm9_021FA820.obj;
    if (o->vt != 0 && o->vt->fn != 0) {
        o->vt->fn(o->data, (s32)src, a);
    }
}


