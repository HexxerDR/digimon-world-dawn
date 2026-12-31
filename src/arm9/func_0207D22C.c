#include "types.h"
#include "arm9_j.h"
void func_arm9_0207D22C(u8 *p, u8 b, u32 n) { u32 i; for (i = 0; i < n; i++) { if (p[i] != 0) { p[i] += (u8)(b << 4); } } }
