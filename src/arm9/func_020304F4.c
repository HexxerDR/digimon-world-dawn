#include "types.h"
#include "arm9_j.h"
extern s32 *func_arm9_02032B4C(s32);
s32 func_arm9_020304F4(void)
{
    s32 i; s32 n; s32 *p; i = n = 0; do { p = func_arm9_02032B4C(i); i++; if (*p != 0) { n++; } } while (i < 0x28); return n;
}
