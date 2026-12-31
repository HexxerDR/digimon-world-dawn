#include "types.h"
#include "ov13_m.h"
extern void func_ov13_022AA040(void);

u8 *sub_02082320(void *, s32);
void sub_0203e950(s32);
void func_ov13_022AA010(void);

void func_ov13_022A9FC4(s32 param_1)
{
    u8 *p = sub_02082320((void *)func_ov13_022AA040, 0x127);
    *(void (**)(void))(p + 0x10) = func_ov13_022AA010;
    *(u32 *)(p + 0x1c) = 0;
    *(u32 *)(p + 0x20) = 0;
    *(u8 *)(p + 0x26) = (u8)param_1;
    if (param_1 == 0xff) {
        return;
    }
    sub_0203e950(param_1);
}
