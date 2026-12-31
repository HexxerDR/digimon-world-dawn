#include "types.h"
#include "ov06_v.h"

extern void *g_02298b50;
extern void sub_020823e8(void *);

void func_ov06_02293170(void)
{
    if (g_02298b50 == 0) {
        return;
    }
    sub_020823e8(g_02298b50);
}
