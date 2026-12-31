#include "types.h"
#include "ov07_i.h"

extern u8 g_022A4880[];

void func_ov07_0229FD44(void)
{
    u8 *p = *(u8 **)(g_022A4880 + 0x14);
    if (p != NULL) {
        p[0x7a] = 1;
    }
}
