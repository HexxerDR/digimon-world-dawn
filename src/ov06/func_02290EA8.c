#include "types.h"
#include "ov06_v.h"

extern void sub_020823e8(s32);
extern s32 g_02298b48;

void func_ov06_02290EA8(void)
{
    if (g_02298b48 != 0) {
        sub_020823e8(g_02298b48);
    }
}
