#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[8];
    s32 w1c;
} S_020E3F80;

extern char g_arm9_cb_020E4294[];
extern u8 g_arm9_cb_020E4228[];
extern void sub_020e3fec(void *, s32);
extern s32 g_arm9_cb_021FA8C4;

void func_arm9_020E3F80(s32 a)
{
    S_020E3F80 *o = (S_020E3F80 *)sub_02082320(g_arm9_cb_020E4294, 0x110);
    o->w10 = (s32)g_arm9_cb_020E4228;
    o->w1c = 0;
    sub_020e3fec(o, a);
    g_arm9_cb_021FA8C4 = sub_020824b8((u8 *)o);
}
