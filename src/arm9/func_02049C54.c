#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C320[];
extern void func_arm9_02049C7C(void);

void func_arm9_02049C54(u8 m)
{
    g_arm9_0214C320[2] |= m;
    func_arm9_02049B28((void *)func_arm9_02049C7C);
}
