#include "types.h"
#include "ov08_x.h"

void func_02030BB0(void *, s32);

void func_ov08_0228BA68(void)
{
    u16 i;
    for (i = 0; i < 0x28; i++) {
        func_02030BB0(&g_02135A50[i], 0x100);
    }
}
