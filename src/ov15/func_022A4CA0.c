#include "types.h"
#include "ov15_l.h"

s32 sub_02082320(void *, s32);
void sub_0203e950(u8);
void sub_0202ea00(s32);
void func_ov15_022A4D00(void);
void func_ov15_022A4D20(void);

void func_ov15_022A4CA0(u8 a, u16 b) {
    u8 *p = (u8 *)sub_02082320((void *)func_ov15_022A4D20, 0x126);
    *(void **)(p + 0x10) = (void *)func_ov15_022A4D00;
    *(u32 *)(p + 0x1c) = 0;
    *(u32 *)(p + 0x20) = 0;
    *(u16 *)(p + 0x26) = b;
    p[0x24] = a;
    if (a != 0xff) {
        sub_0203e950(a);
    }
    sub_0202ea00(0xc3d);
}
