#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_0217EC6C[];

void func_arm9_02074120(s32 a, s32 b, s32 c)
{
    s32 i = sub_02073f8c(a);

    if (i == -1) {
        return;
    }
    func_02229304(a, g_arm9_0217EC6C[i], b, c);
}
