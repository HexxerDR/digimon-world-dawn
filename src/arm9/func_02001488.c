#include "types.h"

extern u8 g_arm9_02130848[];
void func_arm9_0200150C(u8 *p);

void func_arm9_02001488(void)
{
    func_arm9_0200150C(g_arm9_02130848 + 0x8);
}
