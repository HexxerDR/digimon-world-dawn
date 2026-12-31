#include "types.h"
#include "arm9_ca.h"

void func_arm9_02043C6C(u8 *a)
{
    s32 x = func_arm9_02049800((s32)a);
    s32 y = func_arm9_02049800((s32)a);
    s32 z = func_arm9_02049800((s32)a);
    u8 *p = func_arm9_0203E7B4((a + x)[5]);
    if (p != NULL) {
        *(u16 *)(p + y * 2 + 0x5c) = z;
    }
}
