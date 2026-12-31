#include "types.h"
#include "ov06_v.h"

extern void *sub_02082478(s32);
extern s32 g_02298b38;

void *func_ov06_0228E80C(void)
{
    if (g_02298b38 != 0) {
        return sub_02082478(g_02298b38);
    }
    return 0;
}
