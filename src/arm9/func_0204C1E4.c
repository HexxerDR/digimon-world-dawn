#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0215A920[];

void func_arm9_0204C1E4(void) { *(u16 *)(g_arm9_0215A920 + 0xC0) = *(u16 *)(g_arm9_0215A920 + 0xC0) & ~4; }
