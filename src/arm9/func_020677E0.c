#include "types.h"
#include "arm9_j.h"

extern s32 g_0217EA10[];
extern void sub_0202b404(s32);

void func_arm9_020677E0(void)
{
    if (g_0217EA10[2] == -1) {
        return;
    }
    sub_0202b404(g_0217EA10[2]);
    g_0217EA10[2] = -1;
}
