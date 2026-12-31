#include "types.h"
#include "arm9_j.h"

extern u8 g_02184A68[];

void func_arm9_0207C2BC(s32 idx, u16 mask)
{
    u8 *p;
    u16 v;
    if (idx < 0) {
        return;
    }
    if (idx < 0x83) {
        p = g_02184A68 + idx * 0x58;
        v = *(u16 *)(p + 0x1a);
        if ((v & 1) != 0) {
            *(u16 *)(p + 0x1a) = v & ~mask;
        }
        return;
    }
    return;
}
