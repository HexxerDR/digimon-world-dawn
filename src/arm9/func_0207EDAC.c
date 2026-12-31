#include "types.h"

extern u8 g_arm9_0218A480[];

void func_arm9_0207EDAC(s32 *a, s32 *b, u16 *c, u16 *d)
{
    if (a != 0) {
        *a = *(s32 *)(g_arm9_0218A480 + 0x88);
    }
    if (b != 0) {
        *b = *(s32 *)(g_arm9_0218A480 + 0x8c);
    }
    if (c != 0) {
        *c = *(u16 *)(g_arm9_0218A480 + 0x90);
    }
    if (d != 0) {
        *d = *(u16 *)(g_arm9_0218A480 + 0x92);
    }
}
