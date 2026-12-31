#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_0218EA0C[];

void func_arm9_020DBE10(s32 v)
{
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], (void *)v);
}
