#include "types.h"
#include "ov14_z.h"

void func_ov14_022A527C(void)
{
    u8 *p = (u8 *)sub_02082320(&g_022A5370, 0x110);
    *(void **)(p + 0x10) = (void *)func_ov14_022A533C;
    *(s32 *)(p + 0x1c) = 0;
    g_022A73C4 = -1;
    func_ov14_022A52F8(p);
    g_022A7544 = sub_020824b8(p);
}
