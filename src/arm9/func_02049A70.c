#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214C320[];

void func_arm9_02049A70(void) { *(u16 *)(g_arm9_0214C320 + 4) = *(u16 *)(g_arm9_0214C320 + 4) & ~2; }
