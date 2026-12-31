#include "types.h"
#include "arm9_j.h"

extern s8 g_0217EA10[];
extern void sub_0204f4a4(u32);

void func_arm9_020687A0(void)
{
    if (g_0217EA10[1] == -1) {
        return;
    }
    sub_0204f4a4(g_0217EA10[1]);
    g_0217EA10[1] = -1;
}
