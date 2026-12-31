#include "types.h"
#include "ov06_s.h"

typedef struct { void *f0; u8 pad4[0xc]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; s32 f34; s8 f38; u8 f39; u8 pad3a[2]; s32 f3c; } Obj0228E830;
extern u8 g_0228ea5c[];
extern void sub_0228e9d4(void);
extern s32 g_0229839c;
extern void *g_02298b38;
extern Obj0228E830 *sub_02082320(void *, s32);
extern void sub_0228e8e8(Obj0228E830 *, s32);
extern void *sub_020824b8(Obj0228E830 *);

void func_ov06_0228E830(s32 a)
{
    Obj0228E830 *o = sub_02082320(g_0228ea5c, 0x110);
    o->f10 = sub_0228e9d4;
    o->f0 = g_0228ea5c;
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = 0;
    o->f28 = 0;
    o->f2c = 0;
    o->f30 = -1;
    o->f34 = 0;
    o->f38 = -1;
    o->f39 = 0xFF;
    o->f3c = a;
    g_0229839c = -1;
    sub_0228e8e8(o, 0);
    g_02298b38 = sub_020824b8(o);
}
