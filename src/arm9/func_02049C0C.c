#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C320;
extern void func_arm9_02049C2C(void);

void func_arm9_02049C0C(u8 v)
{
    g_arm9_0214C320 = v;
    func_arm9_02049B28(func_arm9_02049C2C);
}
