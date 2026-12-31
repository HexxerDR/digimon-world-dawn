#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    s32 pad14;
    s32 pad18;
    s32 w1c;
    u16 h20;
    u8 pad22;
    u8 b23;
    u16 h24;
} O020E0238;

extern void sub_020e029c(void);
extern void sub_020e0564(void);
extern s32 g_arm9_021FA88C[];

void func_arm9_020E0238(u32 a, u16 b)
{
    O020E0238 *o = (O020E0238 *)sub_02082320((char *)sub_020e029c, 0x12d);
    o->f10 = sub_020e0564;
    o->w1c = 0;
    o->h20 = 0;
    o->b23 = a;
    o->h24 = b;
    sub_0203e950((u8)a);
    g_arm9_021FA88C[0] = sub_020824b8((u8 *)o);
}
