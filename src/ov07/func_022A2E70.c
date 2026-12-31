#include "types.h"
#include "ov07_u.h"

void *func_02032BA4(s32);
void func_020075BC(void *, void *, s32);

void func_ov07_022A2E70(u8 *p)
{
    s32 i = 0;
    s32 off = 0;
    do {
        func_020075BC(func_02032BA4(i), *(u8 **)(p + 0x1c) + 0x2468 + off, 0x44);
        i++;
        off += 0x44;
    } while (i < 0x1f5);
}
