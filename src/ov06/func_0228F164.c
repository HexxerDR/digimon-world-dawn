#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[0xc]; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; u8 f34; u8 f35; u8 pad36[2]; s32 f38; s32 f3c; s32 f40; s16 f44; } Obj0228F164;
extern u8 g_0228f340[];
extern void sub_0228f2cc(void);
extern s32 g_02298b3c;
extern Obj0228F164 *sub_02082320(void *, s32);
extern void sub_0228f200(Obj0228F164 *);
extern s32 sub_020824b8(Obj0228F164 *);

void func_ov06_0228F164(s32 a, s32 b)
{
    Obj0228F164 *o = sub_02082320(g_0228f340, 0x110);
    o->f10 = sub_0228f2cc;
    o->f20 = a;
    o->f24 = b;
    o->f28 = -1;
    o->f2c = -1;
    o->f30 = -1;
    o->f34 = 0xFF;
    o->f35 = 0;
    o->f38 = -1;
    o->f3c = 0;
    o->f40 = 0;
    o->f44 = 0;
    sub_0228f200(o);
    g_02298b3c = sub_020824b8(o);
}
