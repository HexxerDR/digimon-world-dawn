#include "types.h"
#include "ov06_v.h"

extern void sub_020823e8(s32);
extern s32 g_02298b5c;

void func_ov06_02295138(void)
{
    if (g_02298b5c != 0) {
        sub_020823e8(g_02298b5c);
    }
}
