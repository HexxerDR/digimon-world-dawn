#include "types.h"
#include "arm9_j.h"
extern u8 g_02187770[];
u8 func_arm9_0207C0BC(s32 idx)
{
    u8 *p;
    if (idx < 0 || idx >= 0x83) {
        return 0;
    }
    p = g_02187770 + idx * 0x58;
    if ((*(u16 *)(p + 0x1a) & 1) != 0) {
        return p[0x30];
    }
    return 0;
}
