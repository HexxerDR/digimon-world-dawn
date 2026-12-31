#include "types.h"

extern u8 g_ov00_02217344[];
extern void func_arm9_0202EA98(s32 id);

void func_ov00_02204968(void)
{
    *(u8 *)(g_ov00_02217344 + 1) = 1;
    func_arm9_0202EA98(0xbb9);
}
