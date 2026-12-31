#include "types.h"

void func_arm9_02007D00(s32);

void func_arm9_020C334C(u8 **p)
{
    s32 unused;
    u8 *q;

    q = *p;
    if (q == 0) {
        return;
    }
    func_arm9_02007D00(q[0x3c]);
}
