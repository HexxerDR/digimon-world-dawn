#include "types.h"
#include "ov06_v.h"

extern void sub_020823e8(s32);
extern s32 g_02298a60;

void func_ov06_02288D90(void)
{
    if (g_02298a60 != 0) {
        sub_020823e8(g_02298a60);
    }
}
