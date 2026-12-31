#include "types.h"
#include "arm9_ha.h"

void sub_0209bc44(void);
u8 *sub_020dbda0(s32, s32);
s32 sub_02096a28(void);

s32 func_arm9_020DDEC0(void)
{
    u8 *p;
    s32 r;

    sub_0209bc44();
    sub_0209bf04(2);
    p = sub_020dbda0(0x700, 0x20);
    r = sub_02096a28();
    sub_020dbe10(p);
    return r;
}
