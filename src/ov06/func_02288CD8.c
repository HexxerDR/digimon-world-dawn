#include "types.h"
#include "ov06_v.h"

extern void *sub_02082478(s32);
extern s32 g_02298a60;

void *func_ov06_02288CD8(void)
{
    if (g_02298a60 != 0) {
        return sub_02082478(g_02298a60);
    }
    return 0;
}
