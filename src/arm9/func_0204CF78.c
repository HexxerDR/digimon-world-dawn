#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214C600[];
void func_arm9_0204CFA0(s32 a, u8 *b);

void func_arm9_0204CF78(s32 a)
{
    func_arm9_0204CFA0(a, g_arm9_0214C600);
}
