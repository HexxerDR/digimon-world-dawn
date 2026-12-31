#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[8];
    s32 w1c;
    u8 pad20[0x68];
    s32 w88;
} S_020E0E30;

extern char g_arm9_cb_020E101C[];
extern u8 g_arm9_cb_020E0FE4[];
extern void sub_020e0e9c(void *);
extern s32 g_arm9_cb_021FA898;

void func_arm9_020E0E30(s32 a)
{
    S_020E0E30 *o = (S_020E0E30 *)sub_02082320(g_arm9_cb_020E101C, 0x110);
    o->w10 = (s32)g_arm9_cb_020E0FE4;
    o->w1c = 0;
    o->w88 = a;
    sub_020e0e9c(o);
    g_arm9_cb_021FA898 = sub_020824b8((u8 *)o);
}
