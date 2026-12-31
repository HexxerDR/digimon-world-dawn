#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0211E8E4[];
extern u8 g_arm9_0211E8E8[];
extern u8 g_arm9_0211E8EC[];

void func_arm9_0205428C(s32 key, u16 *o1, s32 *o2)
{
    u16 i;
    *o1 = 0xffff;
    *o2 = 0;
    for (i = 0;; i++) {
        s32 k = *(s32 *)(g_arm9_0211E8E4 + i * 12);
        if (k == -1) {
            return;
        }
        if (key == k) {
            *o1 = *(u16 *)(g_arm9_0211E8E8 + i * 12);
            *o2 = *(s32 *)(g_arm9_0211E8EC + i * 12);
            return;
        }
    }
}
