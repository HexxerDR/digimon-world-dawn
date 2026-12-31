#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214C600[];
void func_arm9_0204D458(s32 a, u8 *b);

void func_arm9_0204D430(s32 a)
{
    func_arm9_0204D458(a, g_arm9_0214C600);
}
