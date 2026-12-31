#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_021699E8[];

void func_arm9_02052964(void) { *(u16 *)(g_arm9_021699E8 + 4) = *(u16 *)(g_arm9_021699E8 + 4) & ~0x20; }
