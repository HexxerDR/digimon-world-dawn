#include "types.h"

extern u8 g_arm9_02130848[];
void func_arm9_02001304(u8 *p);

void func_arm9_0200126C(void)
{
    func_arm9_02001304(g_arm9_02130848 + 0xa);
}
