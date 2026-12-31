#include "types.h"
#include "ov06_v.h"

extern void *sub_02082478(s32);
extern s32 g_02298b44;

void *func_ov06_02290034(void)
{
    if (g_02298b44 != 0) {
        return sub_02082478(g_02298b44);
    }
    return 0;
}
