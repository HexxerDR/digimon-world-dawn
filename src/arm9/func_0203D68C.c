#include "types.h"
#include "arm9_ca.h"

s32 func_arm9_0203D68C(s32 a, u8 *b, u8 *c, u8 *d)
{
    s32 r;
    if (a < 0 || a >= 0x19)
        return 0;
    sub_0203D43C();
    if (b != 0)
        sub_0203DB84(0, b);
    if (c != 0)
        sub_0203DB84(1, c);
    if (d != 0)
        sub_0203DB84(2, d);
    r = sub_0203c5e8(sub_0203d4a0(0xd, a));
    func_arm9_0203D524();
    return r;
}
