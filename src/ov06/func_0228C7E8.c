#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; s32 f24; u8 pad28[0x18]; s32 f40; s32 f44; u8 pad48[0x38]; void *f80; } Obj0228C7E8;
extern u8 g_0228d280[];
extern u8 g_02298aec[];
extern s32 g_02298ae8;
extern Obj0228C7E8 *sub_02082320(void *, s32);
extern void sub_02007528(void *, s32, u8);
extern void sub_0228d10c(Obj0228C7E8 *);
extern s32 sub_020824b8(Obj0228C7E8 *);

void func_ov06_0228C7E8(s32 a, s32 b, s32 c)
{
    Obj0228C7E8 *o = sub_02082320(g_0228d280, 0x110);
    sub_02007528(g_02298aec, 0, 0x4c);
    o->f80 = g_02298aec;
    o->f1c = a;
    o->f20 = c;
    o->f24 = b;
    sub_0228d10c(o);
    g_02298ae8 = sub_020824b8(o);
    o->f40 = -1;
    o->f44 = -1;
}
