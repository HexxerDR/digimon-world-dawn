#include "types.h"
#include "ov11_y.h"

u8 *sub_022a90a4(s32);

s16 func_ov11_022A8B8C(void)
{
    s32 i; s32 n; i = n = 0; do { u8 *p = sub_022a90a4(i); i++; if (p[0x3b] != 0) { n++; } } while (i < 0x30a); return (s16)n;
}
