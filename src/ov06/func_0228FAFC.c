#include "types.h"
#include "ov06_v.h"

extern void sub_020823e8(s32);
extern s32 g_02298b40;

void func_ov06_0228FAFC(void)
{
    if (g_02298b40 != 0) {
        sub_020823e8(g_02298b40);
    }
}
