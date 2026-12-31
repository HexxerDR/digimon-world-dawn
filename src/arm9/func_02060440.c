#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    u16 h10;
    u16 h12;
    u8 pad14[8];
    s32 w1c;
} G_02060440;

extern char g_arm9_cb_02062C6C[];
extern G_02060440 g_arm9_cb_02170F38;
extern s32 sub_0204b8e4(u8, s32);

void func_arm9_02060440(s32 a)
{
    u8 *o = sub_02082320(g_arm9_cb_02062C6C, 0x121);
    g_arm9_cb_02170F38.w1c = sub_020824b8(o);
    *(s32 *)(o + 0x10) = 0;
    g_arm9_cb_02170F38.h10 = a;
    g_arm9_cb_02170F38.h12 = sub_0204b8e4(4, a);
}
