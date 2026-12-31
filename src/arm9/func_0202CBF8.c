#include "types.h"
#include "arm9_j.h"

extern u32 g_02134A40[];
extern s32 func_arm9_020537C8(s32);
extern u32 func_arm9_02082478(u32);
extern u32 sub_0204fc64(u8);

u32 func_arm9_0202CBF8(void)
{
    u32 r;
    if (func_arm9_020537C8(1) != 0) {
        r = func_arm9_02082478(g_02134A40[4]);
        return sub_0204fc64(*(u8 *)((u8 *)r + 0x3f));
    }
    return 0;
}
