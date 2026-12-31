#include "types.h"

extern u8 g_arm9_0214C600[];
extern void func_arm9_0204D0BC(s32, u8 *);

void func_arm9_0204D094(s32 a)
{
    func_arm9_0204D0BC(a, g_arm9_0214C600);
}
