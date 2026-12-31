#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02153D20[];

void func_arm9_0204C22C(void) { *(u16 *)(g_arm9_02153D20 + 0xA0) = *(u16 *)(g_arm9_02153D20 + 0xA0) & ~3; }
