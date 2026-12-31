#include "types.h"
#include "arm9_ha.h"

void sub_0209bc44(void);
void sub_02233fd8(u8 *, s32, s32);
u8 *sub_020dbda0(s32, s32);

void func_arm9_020DDE88(void)
{
    u8 *p;

    sub_0209bc44();
    sub_0209bf04(2);
    p = sub_020dbda0(0x40000, 0x20);
    sub_02233fd8(p, 1, 0x20);
    sub_020dbe10(p);
}
