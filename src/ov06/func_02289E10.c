#include "types.h"
#include "ov06_v.h"

extern void *sub_02082478(s32);
extern s32 g_02298a64;

void *func_ov06_02289E10(void)
{
    if (g_02298a64 != 0) {
        return sub_02082478(g_02298a64);
    }
    return 0;
}
