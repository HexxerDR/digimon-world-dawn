#include "types.h"
#include "ov06_v.h"

extern void sub_0228caa0(void *);
extern void sub_020823e8(void *);
extern void *g_02298ae8;

void func_ov06_0228C860(void)
{
    if (g_02298ae8 == 0) {
        return;
    }
    sub_0228caa0(g_02298ae8);
    sub_020823e8(g_02298ae8);
}
