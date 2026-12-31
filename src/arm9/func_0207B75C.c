#include "types.h"
#include "arm9_cb.h"
u16 func_arm9_0207B75C(u16 *a)
{
s32 i; s32 j; u16 *p; for (i = 0; i < 0x10; i++) { p = a + i * 16; for (j = 0; j < 0x10; j++) { if (p[j] != 0) { break; } } if (j == 0x10) { break; } } return i;
}
