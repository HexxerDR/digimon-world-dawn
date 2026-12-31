#include "types.h"
#include "ov06_v.h"

extern void *sub_02082478(s32);
extern s32 g_02298b50;

void *func_ov06_022930E8(void)
{
    if (g_02298b50 != 0) {
        return sub_02082478(g_02298b50);
    }
    return 0;
}
