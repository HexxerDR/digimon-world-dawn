#include "types.h"

extern void sub_020c801c(u8 *, s32, s32);
extern void sub_020c7c84(u8 *);
extern void sub_020c80b0(u8 *, s32);

void func_arm9_020C80CC(u8 *p, s32 b, s32 c)
{
    s32 m;

    *(s32 *)(p + 0x30) = c;
    m = -1;
    *(s32 *)(p + 0x34) = m;
    sub_020c801c(p + 0x38, 1, m);
    sub_020c7c84(p);
    sub_020c80b0(p, b);
    return;
}
