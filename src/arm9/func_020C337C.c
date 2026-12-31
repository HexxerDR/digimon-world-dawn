#include "types.h"

extern s32 sub_02007d28(u8);

void func_arm9_020C337C(u8 *p)
{
    u8 *q = *(u8 **)p;
    if (q == 0) {
        return;
    }
    sub_02007d28(q[0x3c]);
}
