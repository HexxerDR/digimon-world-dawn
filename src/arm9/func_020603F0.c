#include "types.h"
#include "arm9_cb.h"

extern char g_arm9_cb_02063268[];
extern u8 g_arm9_cb_02170F38[];

extern s32 sub_0204b90c(u8, s32);

void func_arm9_020603F0(void)
{
    u8 *p = sub_02082320(g_arm9_cb_02063268, 0x121);
    s32 h = sub_020824b8(p);
    *(s32 *)(g_arm9_cb_02170F38 + 0x20) = h;
    *(s32 *)(p + 0x10) = 0;
    *(u16 *)(g_arm9_cb_02170F38 + 0) = 0x300;
    *(u16 *)(g_arm9_cb_02170F38 + 0xe) = sub_0204b90c(4, 0x300);
}
