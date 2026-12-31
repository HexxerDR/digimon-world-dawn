#include "types.h"

extern u8 g_arm9_020C9338[];
extern u8 g_arm9_020C90B4[];
extern u8 g_arm9_020C8ED4[];

void func_arm9_020C8C80(s32, s32, s32, s32, s32, u8 *, u8 *, u8 *, s32);

void func_arm9_020C8B78(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    func_arm9_020C8C80(a0, a1, a2, a3, a4, g_arm9_020C9338, g_arm9_020C90B4, g_arm9_020C8ED4, a2);
}
