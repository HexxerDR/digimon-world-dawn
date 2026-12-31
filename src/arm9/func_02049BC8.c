#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[2];
    u8 b2;
} G0214C320;

extern G0214C320 g_arm9_0214C320;

void func_arm9_02049BE8(void);

void func_arm9_02049BC8(u8 v)
{
    g_arm9_0214C320.b2 = v;
    func_arm9_02049B28(func_arm9_02049BE8);
}
