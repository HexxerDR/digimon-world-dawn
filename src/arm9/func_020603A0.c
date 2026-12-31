#include "types.h"
#include "arm9_cb.h"

extern char g_arm9_cb_02062C6C[];
extern u8 g_arm9_cb_02170F38[];

void func_arm9_020603A0(void)
{
    u8 *p = sub_02082320(g_arm9_cb_02062C6C, 0x121);
    s32 h = sub_020824b8(p);
    *(s32 *)(g_arm9_cb_02170F38 + 0x1c) = h;
    *(s32 *)(p + 0x10) = 0;
    *(u16 *)(g_arm9_cb_02170F38 + 0x10) = 0x300;
    *(u16 *)(g_arm9_cb_02170F38 + 0x12) = sub_0204b8e4(4, 0x300);
}
