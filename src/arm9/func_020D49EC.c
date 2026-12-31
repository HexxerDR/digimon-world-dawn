#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    u8 *p10;
    u8 pad14[0x14];
    s8 b28;
    u8 b29;
    u8 b2a;
    u8 pad2b;
    s32 w2c;
} O_020D49EC;

extern u8 g_arm9_020D4D74[];
extern u8 g_arm9_020D4CF4[];
extern s32 g_arm9_021F8160;
extern void sub_020d4b88(O_020D49EC *);

void func_arm9_020D49EC(void)
{
    O_020D49EC *o = (O_020D49EC *)sub_02082320((char *)g_arm9_020D4D74, 0x110);
    o->p10 = g_arm9_020D4CF4;
    o->b28 = -1;
    o->b29 = 0xff;
    o->b2a = 0xff;
    o->w2c = -1;
    sub_020d4b88(o);
    g_arm9_021F8160 = sub_020824b8((u8 *)o);
}
