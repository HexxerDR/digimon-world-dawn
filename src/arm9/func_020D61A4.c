#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    s32 pad14;
    s32 pad18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 pad34[2];
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
} O020D61A4;

extern void sub_020d63e4(void);
extern void sub_020d63c4(void);
extern void sub_020d63a8(O020D61A4 *);
extern s32 g_arm9_021F8180;

void func_arm9_020D61A4(s32 a, s32 b, s32 c)
{
    O020D61A4 *o = (O020D61A4 *)sub_02082320((char *)sub_020d63e4, 0x110);
    o->f10 = sub_020d63c4;
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = 0;
    o->f28 = 0;
    o->f2c = 0;
    o->f30 = 0;
    o->f44 = a;
    o->f48 = c;
    o->f3c = a;
    o->f40 = b;
    sub_020d63a8(o);
    g_arm9_021F8180 = sub_020824b8((u8 *)o);
}
