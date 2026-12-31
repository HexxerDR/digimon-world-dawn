#include "types.h"
#include "ov07_i.h"

extern u8 g_022A4830[];

void *func_02082478(s32);

void func_ov07_0229C63C(void)
{
    u8 *r = func_02082478(*(s32 *)g_022A4830);
    if (r != NULL) {
        *(u32 *)(r + 0x50) = *(u32 *)(r + 0x50) | 1;
    }
}
