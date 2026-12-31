#include "types.h"

extern u8 g_arm9_0218A480[];

void func_arm9_0207ED64(s32 *a, s32 *b, u16 *c, u16 *d)
{
    if (a != 0) {
        *a = *(s32 *)(g_arm9_0218A480 + 0x24);
    }
    if (b != 0) {
        *b = *(s32 *)(g_arm9_0218A480 + 0x28);
    }
    if (c != 0) {
        *c = *(u16 *)(g_arm9_0218A480 + 0x2c);
    }
    if (d != 0) {
        *d = *(u16 *)(g_arm9_0218A480 + 0x2e);
    }
}
