#include "types.h"
#include "arm9_ha.h"

void *sub_0208245c(void);
void sub_020d0040(s32);

void func_arm9_020CFFC8(void)
{
    s32 i;
    u8 *b;
    s32 off;
    b = sub_0208245c();
    i = 0;
    off = 0;
    do {
        sub_020d0040(*(s32 *)(b + 0x1c) + off);
        i++;
        off += 0x38;
    } while (i < 8);
}
