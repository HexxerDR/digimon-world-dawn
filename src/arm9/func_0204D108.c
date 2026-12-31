#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C600[];
extern void func_arm9_0204D130(s32 i, u8 *base);

void func_arm9_0204D108(s32 i)
{
    func_arm9_0204D130(i, g_arm9_0214C600);
}
