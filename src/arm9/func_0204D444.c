#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C480[];
extern void func_arm9_0204D458(s32 a, u8 *b);

void func_arm9_0204D444(s32 a)
{
    func_arm9_0204D458(a, g_arm9_0214C480);
}
