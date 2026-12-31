#include "types.h"
#include "ov06_v.h"

extern void *sub_02082478(s32);
extern s32 g_02298ae0;

void *func_ov06_0228A2B0(void)
{
    if (g_02298ae0 != 0) {
        return sub_02082478(g_02298ae0);
    }
    return 0;
}
