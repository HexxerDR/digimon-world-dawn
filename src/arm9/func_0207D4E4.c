#include "types.h"
#include "arm9_j.h"

extern u8 g_0218778A[];

void func_arm9_0207D4E4(s32 a)
{
    u16 v;
    if (a < 0) {
        return;
    }
    if (a >= 0x83) {
        return;
    }
    v = *(u16 *)(g_0218778A + a * 0x58);
    if ((v & 1) != 0) {
        *(u16 *)(g_0218778A + a * 0x58) = v & ~0x20;
    }
}
