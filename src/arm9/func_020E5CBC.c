#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad14[0xc];
    s32 w20;
} O020E5CBC;

extern void sub_020e5d88(void);
extern void sub_020e5d40(void);
extern void sub_020e5d20(O020E5CBC *);
extern s32 g_arm9_021FA8CC;

void func_arm9_020E5CBC(void)
{
    O020E5CBC *o = (O020E5CBC *)sub_02082320((char *)sub_020e5d88, 0x110);
    o->f10 = sub_020e5d40;
    sub_020e5d20(o);
    o->w20 = -1;
    g_arm9_021FA8CC = sub_020824b8((u8 *)o);
}
