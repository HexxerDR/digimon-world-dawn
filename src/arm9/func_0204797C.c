#include "types.h"
#include "arm9_j.h"

extern s8 g_arm9_0214AFF8[];
extern void sub_0204d044(s32);

void func_arm9_0204797C(void)
{
    if (g_arm9_0214AFF8[2] != -1) {
        sub_0204d044(g_arm9_0214AFF8[2]);
    }
    g_arm9_0214AFF8[2] = -1;
}
