#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214B208[];

void func_arm9_0203EBC4(s32 i)
{
    u16 *e;
    u16 v;
    e = (u16 *)(g_arm9_0214B208 + i * 0x88);
    v = *e;
    if (v == 0) {
        return;
    }
    *e = v & ~4;
    e[0xf] = 0;
}
