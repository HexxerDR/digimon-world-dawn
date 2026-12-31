#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216CF6C[];

void func_arm9_02058EE4(s32 idx) {
    u32 *p = (u32 *)(g_arm9_0216CF6C + idx * 0x2c);
    u32 v = *p;
    v = v | 0x40000;
    *p = v;
    if ((v & 0x80000) != 0) {
        v = v & ~0x80000;
        *p = v;
    }
}
