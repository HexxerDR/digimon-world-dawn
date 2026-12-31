#include "types.h"

extern void sub_02046680(void);
extern u8 *func_arm9_0203E4F4(void);
extern u8 *sub_02082320(char *, s32);
extern void sub_0203e8ec(s32, s16);
extern void func_arm9_0202EA00(s32);
extern void sub_020537dc(void);

void func_arm9_02045538(void)
{
    u8 *p;
    sub_02046680();
    if (*(s32 *)(func_arm9_0203E4F4() + 0x2c) != 0) {
        return;
    }
    p = sub_02082320((char *)sub_020537dc, 0x118);
    sub_0203e8ec(0xffff801a, 0);
    sub_0203e8ec(0xffff801b, 0);
    *(s32 *)(p + 0x1c) = 0;
    *(s32 *)(p + 0x20) = 0;
    func_arm9_0202EA00(0xc4a);
}
