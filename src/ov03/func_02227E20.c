#include "types.h"

// name in pokediamond's asm: ov13_022172DC (template is a B-type shape; not used)
void func_ov03_02227E20(s32 a, s32 *p)
{
    *p = a;
    *((u16 *)p + 2) = 1;
}
