#include "types.h"
#include "arm9_j.h"

extern u8 g_0216C758[];
extern u8 g_0216C5A8[];

void func_arm9_02054FA4(void)
{
    s32 i;
    u16 *p;
    i = 0;
    p = (u16 *)g_0216C758;
    do {
        i++;
        *p = 0xffff;
        p += 0x26;
    } while (i < 0x1b);
    g_0216C5A8[0] = 0;
}
