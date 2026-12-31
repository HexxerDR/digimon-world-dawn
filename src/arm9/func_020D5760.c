#include "types.h"
#include "arm9_cb.h"

extern char g_arm9_cb_020D58A0[];
extern void sub_020d5874(void);
extern void sub_020d57c8(s32 *);
extern s32 g_arm9_021F8164;

void func_arm9_020D5760(void)
{
    s32 *p = (s32 *)sub_02082320(g_arm9_cb_020D58A0, 0x110);
    p[4] = (s32)sub_020d5874;
    p[8] = 0;
    p[9] = 0;
    sub_020d57c8(p);
    g_arm9_021F8164 = sub_020824b8((u8 *)p);
}
