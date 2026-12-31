#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217A310[];

void func_arm9_02061C08(u32 idx, u32 mask)
{
    u32 *p;
    u32 v;
    if (idx < 0x30) {
        p = (u32 *)(g_arm9_0217A310 + idx * 0x130);
        v = p[9];
        if ((v & 1) != 0) {
            p[9] = v & ~mask;
        }
    }
}
