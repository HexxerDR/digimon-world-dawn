#include "types.h"
#include "arm9_ca.h"

extern s32 g_arm9_0216C5D8[];
extern u16 g_arm9_0216C5DE[];

u32 func_arm9_02056BDC(s32 key)
{
    u16 i;
    for (i = 0; i < 0x30; i++) {
        s32 k = *(s32 *)((u8 *)g_arm9_0216C5D8 + i * 8);
        if (k == 0) break;
        if (key == k) return *(u16 *)((u8 *)g_arm9_0216C5DE + i * 8);
    }
    return 0xffff;
}
