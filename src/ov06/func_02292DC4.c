#include "types.h"
#include "ov06_v.h"

extern void *sub_02082478(s32);
extern s32 g_02298b4c;

void *func_ov06_02292DC4(void)
{
    if (g_02298b4c != 0) {
        return sub_02082478(g_02298b4c);
    }
    return 0;
}
