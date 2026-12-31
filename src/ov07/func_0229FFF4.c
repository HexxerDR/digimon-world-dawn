#include "types.h"
#include "ov07_i.h"

extern u8 g_022A4880[];

void func_ov07_0229FFF4(void)
{
    u8 *p = *(u8 **)(g_022A4880 + 0x14);
    if (p != NULL) {
        *(u16 *)(p + 0x7c) = 0x3e9;
    }
}
