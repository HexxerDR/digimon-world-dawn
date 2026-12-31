#include "types.h"
#include "arm9_j.h"

extern s8 g_arm9_0214AFF8[];
extern void sub_0204d030(s32);

void func_arm9_0204794C(void)
{
    if (g_arm9_0214AFF8[7] != -1) {
        sub_0204d030(g_arm9_0214AFF8[7]);
    }
    g_arm9_0214AFF8[7] = -1;
}
