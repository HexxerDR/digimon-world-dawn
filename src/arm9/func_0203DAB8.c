#include "types.h"
#include "arm9_ca.h"
s32 func_arm9_0203DAB8(u16 *p)
{
 s32 i; s32 n; n = 0; i = 0; while (p[i] != 0xffff && p[i] != 0xfffe && p[i] != 0xfffd) { if (p[i] < 0xf000) n++; i++; } return n;
}
