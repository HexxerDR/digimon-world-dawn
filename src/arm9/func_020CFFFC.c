#include "types.h"

extern u8 *sub_0208245c(void);
extern void sub_02007528(void *, u8, s32);

void func_arm9_020CFFFC(void)
{
    s32 i;
    u8 *p;
    s32 off;

    p = sub_0208245c();
    i = 0;
    off = 0;
    do {
        sub_02007528(*(u8 **)(p + 0x1c) + off, 0, 0x38);
        i = i + 1;
        off = off + 0x38;
    } while (i < 8);
}
