#include "types.h"

/* template: gsimalloc / AOSS_MALLOC style, return callback(size, ..., 0x20) */
extern s32 (*g_arm9_021F50B8)(s32, s32, s32);

s32 func_arm9_0209BAF8(s32 a, s32 b)
{
    return g_arm9_021F50B8(a, b, 0x20);
}
