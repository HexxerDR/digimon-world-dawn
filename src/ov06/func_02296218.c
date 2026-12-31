#include "types.h"
#include "ov06_v.h"

extern s32 g_02298b64;
extern s32 sub_02082478(void);

s32 func_ov06_02296218(void)
{
    if (g_02298b64 == 0) {
        return 0;
    }
    return sub_02082478();
}
