#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 pad14;
    s32 pad18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 pad2c;
    s32 f30;
} O020D8DDC;

extern void sub_020d9050(void);
extern void sub_020d8f24(O020D8DDC *);
extern s32 g_arm9_021F8188[];

void func_arm9_020D8DDC(s32 a, s32 b, s32 c)
{
    O020D8DDC *o = (O020D8DDC *)sub_02082320((char *)sub_020d9050, 0x102);
    o->f10 = 0;
    if (b >= 1) {
        b = 1;
    } else if (b <= 0) {
        b = 0;
    }
    o->f1c = a;
    o->f20 = b;
    o->f24 = c;
    o->f30 = -1;
    o->f28 = 0;
    sub_020d8f24(o);
    g_arm9_021F8188[1] = sub_020824b8((u8 *)o);
}
