#include "types.h"

// Thumb; clears one word and two halfwords of the struct at p.
void func_ov03_02227E28(s32 *p)
{
    p[0] = 0;
    *((u16 *)p + 2) = 0;
    *((u16 *)p + 3) = 0;
}
