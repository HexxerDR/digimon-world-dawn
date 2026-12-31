#include "types.h"
#include "ov06_v.h"

extern void *sub_02082478(s32);
extern s32 g_02298b54;

void *func_ov06_0229357C(void)
{
    if (g_02298b54 != 0) {
        return sub_02082478(g_02298b54);
    }
    return 0;
}
