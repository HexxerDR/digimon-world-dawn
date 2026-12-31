#include "types.h"

extern s32 func_021FAC88(void);
extern u8 *sub_021FA95C(void);
extern s32 func_arm9_0202EAFC(s16);
extern s32 func_arm9_0203E908(s32);

void func_arm9_02046BD4(u8 *p)
{
    u8 *q;
    func_021FAC88();
    q = sub_021FA95C();
    if (q != 0 && func_arm9_0202EAFC(*(s16 *)(q + 0x2a)) != 0 && func_arm9_0202EAFC(*(s16 *)(q + 0x2c)) == 0
        && func_arm9_0203E908(0xffff801d) == 0) {
        *(s32 *)(p + 0x18) += 2;
        return;
    }
    *(u16 **)(p + 0x18) = *(u16 **)(p + 0x18) + **(u16 **)(p + 0x18);
}
