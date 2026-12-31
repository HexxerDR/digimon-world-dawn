#include "types.h"
#include "ov07_i.h"
void func_ov07_0228CDF4(u8 *p)
{
    u8 *q = *(u8 **)(p + 0x1c);
    q = q + 0x100;
    if (*(u16 *)(q + 0x28) == 0) {
        *(u16 *)(q + 0x28) = 10;
    }
}
