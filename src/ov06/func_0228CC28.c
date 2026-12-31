#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x74]; s32 f74; } S02082478;
extern S02082478 *sub_02082478(void);
extern s32 g_02298ae8;

s32 func_ov06_0228CC28(void)
{
    if (g_02298ae8 == 0) {
        return 0;
    }
    return sub_02082478()->f74;
}
