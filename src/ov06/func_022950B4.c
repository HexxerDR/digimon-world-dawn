#include "types.h"
#include "ov06_v.h"

extern s32 g_02298b5c;
extern s32 sub_02082478(void);

s32 func_ov06_022950B4(void)
{
    if (g_02298b5c == 0) {
        return 0;
    }
    return sub_02082478();
}
