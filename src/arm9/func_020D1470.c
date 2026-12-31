#include "types.h"
#include "arm9_cb.h"

extern char g_arm9_cb_020D15D0[];
extern void sub_020d1548(void);
extern void sub_020d14d8(s32 *);
extern s32 g_arm9_021F8144[];

void func_arm9_020D1470(void)
{
    s32 *p = (s32 *)sub_02082320(g_arm9_cb_020D15D0, 0x110);
    p[4] = (s32)sub_020d1548;
    p[0xe] = -1;
    p[0xf] = -1;
    sub_020d14d8(p);
    g_arm9_021F8144[0] = sub_020824b8((u8 *)p);
}
