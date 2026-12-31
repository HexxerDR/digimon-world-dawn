#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
} E020E6AB8;

typedef struct {
    u8 pad[0x30];
    u8 b30;
    u8 pad1[7];
    volatile s32 w38;
} O020E6AB8;

extern E020E6AB8 g_arm9_0212FA28[];

void func_arm9_020E6AB8(O020E6AB8 *o)
{
    u32 r;
    sub_0204fe74(o->b30, -1, -1, -1, -1, 0xffff);
    r = func_arm9_0203D40C(g_arm9_0212FA28[o->w38].h0);
    sub_02051724(o->b30, 0, 0, 0x20, 0xc, (void *)r, 0, ((E020E6AB8 *)(&g_arm9_0212FA28[o->w38]))->h4, ((E020E6AB8 *)(&g_arm9_0212FA28[o->w38]))->h2);
    sub_0204ff40(o->b30);
}
