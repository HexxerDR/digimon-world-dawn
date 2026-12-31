#include "types.h"
#include "arm9_j.h"

extern s8 g_0217EA10[];
extern void sub_0204F4A4(u32);

void func_arm9_02068770(void)
{
    if (g_0217EA10[0] == -1) {
        return;
    }
    sub_0204F4A4(g_0217EA10[0]);
    g_0217EA10[0] = -1;
}
