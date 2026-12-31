#include "types.h"
#include "ov07_i.h"

extern s32 g_022A4828[];

void *func_02082478(s32);

void func_ov07_0229ACDC(void)
{
    u8 *r;
    if (g_022A4828[1] == 0) {
        return;
    }
    r = func_02082478(g_022A4828[0]);
    r[0x86] = 0;
}
