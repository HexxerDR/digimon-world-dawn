#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[0x10];
    void (*f10)(void);
    u8 pad2[8];
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
} O020D5C40;

extern void sub_020dbefc(s32);
extern void sub_020d5cf4(void *);
extern void sub_020d5df4(void);
extern u8 g_arm9_020D5E5C[];
extern s32 g_arm9_021F817C;

void func_arm9_020D5C40(s32 a, s32 b)
{
    O020D5C40 *o;
    if (b != 0 && a != 0 && a != 1) {
        sub_02006fdc();
    }
    sub_020dbefc((func_arm9_020CC8C4() != 0 ? 1 : 0) + 0x10);
    o = (O020D5C40 *)sub_02082320((char *)g_arm9_020D5E5C, 0x11b);
    o->f10 = sub_020d5df4;
    o->w20 = 0;
    o->w1c = 0;
    o->w20 = 0;
    o->w24 = a;
    o->w28 = b;
    sub_0202a610(10);
    sub_020d5cf4(o);
    g_arm9_021F817C = sub_020824b8((u8 *)o);
}
