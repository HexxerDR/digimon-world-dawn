#include "types.h"
#include "ov03_h.h"

void func_ov03_0224B6B8(u16 *a, u16 *b, u16 *o)
{
    o[0] = a[0];
    o[1] = a[1];
    o[2] = a[0] + b[0];
    o[3] = a[1] + b[1];
}
