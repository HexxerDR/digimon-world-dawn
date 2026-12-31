#include "types.h"
#include "arm9_j.h"

extern u32 g_02134A40[];
extern s32 func_arm9_020537C8(s32);
extern u32 func_arm9_02082478(u32);

s32 func_arm9_0202CBC4(void)
{
    u32 r;
    if (func_arm9_020537C8(1) != 0) {
        r = func_arm9_02082478(g_02134A40[4]);
        return *(s16 *)((u8 *)r + 0x30);
    }
    return 0x270f;
}
