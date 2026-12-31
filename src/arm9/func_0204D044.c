#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C480[];
extern void func_arm9_0204D058(s32 a, u8 *b);

void func_arm9_0204D044(s32 a)
{
    func_arm9_0204D058(a, g_arm9_0214C480);
}
