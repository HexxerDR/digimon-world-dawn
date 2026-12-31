#include "types.h"
#include "arm9_cb.h"

extern char g_arm9_02077334[];
extern s32 g_arm9_02181C08[];
extern void func_arm9_020772D0(void);

void func_arm9_0207728C(void)
{
    u8 *p;

    sub_02049A70();
    p = sub_02082320(g_arm9_02077334, 0x126);
    g_arm9_02181C08[1] = (s32)p;
    *(void **)(p + 0x10) = (void *)func_arm9_020772D0;
    *(s16 *)(p + 0x1c) = 0;
    g_arm9_02181C08[0] = 0;
}
