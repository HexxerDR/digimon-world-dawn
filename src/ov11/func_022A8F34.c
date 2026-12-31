#include "types.h"
#include "ov11_y.h"

extern u8 *g_022A91C0;

void func_ov11_022A8F34(void)
{
    if (g_022A91C0 != NULL) {
        g_022A91C0[0x9e] = 1;
    }
}
