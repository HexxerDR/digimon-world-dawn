#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C320[];
extern void func_arm9_02049D6C(void);

void func_arm9_02049D40(u8 m)
{
    g_arm9_0214C320[0] &= ~m;
    func_arm9_02049B28(func_arm9_02049D6C);
}
