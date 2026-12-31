#include "types.h"
#include "ov14_z.h"

void func_ov14_022A67EC(void)
{
    u8 *p = (u8 *)sub_02082320(&g_022A68AC, 0x110);
    *(void **)(p + 0x10) = (void *)func_ov14_022A6888;
    *(s32 *)(p + 0x1c) = 0;
    g_022A74C8 = -1;
    func_ov14_022A6868(p);
    g_022A754C = sub_020824b8(p);
}
