#include "types.h"
#include "ov07_i.h"

void *func_02082478(s32);

void func_ov07_0229CF0C(u8 *p)
{
    u8 *r = func_02082478(*(s32 *)(p + 0x48));
    *(u16 *)(r + 0x5c) = 0x14;
}
