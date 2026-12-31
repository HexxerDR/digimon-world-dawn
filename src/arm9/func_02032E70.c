#include "types.h"
#include "arm9_j.h"
extern u8 g_arm9_020F01F0[];
u8 *func_arm9_02032E70(u32 i) { if (i >= 0xB1) return 0; return g_arm9_020F01F0 + i * 8; }
