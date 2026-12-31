#include "types.h"
#include "arm9_cb.h"

extern s16 g_arm9_0212CF10[][46];
extern s16 g_arm9_0212CF12[][46];

s32 func_arm9_020CD05C(s32 a, s32 b, s16 *out)
{
    out[0] = g_arm9_0212CF10[a][b * 2];
    out[1] = g_arm9_0212CF12[a][b * 2];
    return 1;
}
