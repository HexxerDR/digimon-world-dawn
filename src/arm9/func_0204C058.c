#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C320[];
extern s32 g_arm9_0218EA7C;
extern u8 *func_arm9_02082478(s32);
extern void sub_020c444c(s32, s32);

void func_arm9_0204C058(void)
{
    u8 *o = func_arm9_02082478(*(s32 *)(g_arm9_0214C320 + 0x14));
    if (*(s16 *)(o + 0x26) == -1) return;
    sub_020c444c(g_arm9_0218EA7C, *(s32 *)(o + 0x30) - 1);
    *(s16 *)(o + 0x26) = -1;
    *(s32 *)(o + 0x30) = -1;
}
