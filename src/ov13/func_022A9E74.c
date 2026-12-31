#include "types.h"
#include "ov13_m.h"
extern void func_ov13_022A9EF4(void);

u8 *sub_02082320(void *, s32);
void sub_0203e950(s32);
void func_ov13_022A9EC8(void);

void func_ov13_022A9E74(s32 param_1, u16 param_2)
{
    u8 *p = sub_02082320((void *)func_ov13_022A9EF4, 0x127);
    *(void (**)(void))(p + 0x10) = func_ov13_022A9EC8;
    *(u32 *)(p + 0x1c) = 0;
    *(u32 *)(p + 0x20) = 0;
    *(u16 *)(p + 0x2c) = param_2;
    *(u8 *)(p + 0x26) = (u8)param_1;
    if (param_1 == 0xff) {
        return;
    }
    sub_0203e950(param_1);
}
