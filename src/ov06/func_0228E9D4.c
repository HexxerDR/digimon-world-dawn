#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x20]; s32 f20; s32 f24; s32 f28; u8 pad2c[0xc]; s8 f38; u8 pad39[3]; s32 f3c; } Obj0228E9D4;
extern s32 g_0229839c;
extern s32 g_02298b38;
extern Obj0228E9D4 *sub_0208245c(void);
extern void sub_020cf6bc(void);
extern void sub_0204f4a4(void);
extern void sub_0204f25c(s32);

void func_ov06_0228E9D4(void)
{
    Obj0228E9D4 *o = sub_0208245c();
    if (o->f20 >= 0) {
        sub_020cf6bc();
    }
    if (o->f38 >= 0) {
        sub_0204f4a4();
    }
    sub_0204f25c(0);
    o->f3c = o->f28;
    if (o->f24 == 1) {
        o->f3c += 0x10000;
    }
    if (o->f24 == 2) {
        o->f3c += 0x20000;
    }
    g_0229839c = o->f3c;
    g_02298b38 = 0;
}
