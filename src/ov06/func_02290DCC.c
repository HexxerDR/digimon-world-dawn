#include "types.h"
#include "ov06_v.h"

extern void *sub_02082478(s32);
extern s32 g_02298b48;

void *func_ov06_02290DCC(void)
{
    if (g_02298b48 != 0) {
        return sub_02082478(g_02298b48);
    }
    return 0;
}
