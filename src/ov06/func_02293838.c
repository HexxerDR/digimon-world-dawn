#include "types.h"
#include "ov06_v.h"

extern s32 g_02298b58;
extern s32 sub_02082478(void);

s32 func_ov06_02293838(void)
{
    if (g_02298b58 == 0) {
        return 0;
    }
    return sub_02082478();
}
