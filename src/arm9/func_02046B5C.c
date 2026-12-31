#include "types.h"
#include "arm9_ca.h"

extern s32 func_021FAC88(void);
extern u8 *sub_021FA95C(void);
extern s32 func_arm9_0203E908(s32 a);

void func_arm9_02046B5C(u8 *p)
{
    u8 *q;
    func_021FAC88();
    q = sub_021FA95C();
    if (q != 0 && func_arm9_0202EAFC(*(s16 *)(q + 0x28)) != 0 && func_arm9_0202EAFC(*(s16 *)(q + 0x2a)) == 0
        && func_arm9_0203E908(-0x7fe3) == 0) {
        func_arm9_0202EA00(*(s16 *)(q + 0x2a));
        *(s32 *)(p + 0x18) += 2;
    } else {
        s32 s = *(s32 *)(p + 0x18);
        *(s32 *)(p + 0x18) = s + *(u16 *)s * 2;
    }
}
