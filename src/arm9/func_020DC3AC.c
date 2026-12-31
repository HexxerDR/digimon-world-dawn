#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021FA820[];
void func_arm9_020DD25C(s32);

void func_arm9_020DC3AC(void)
{
    func_arm9_020DD25C(g_arm9_021FA820[1] + 8);
}
