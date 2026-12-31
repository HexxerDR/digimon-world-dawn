#include "types.h"
#include "arm9_ha.h"

void *sub_020e706c(void);
void sub_020cf7c0(s32, s32);

void func_arm9_020E72E0(void)
{
    u8 *p = sub_020e706c();
    s32 st;

    if (p == NULL) {
        return;
    }
    st = *(s32 *)(p + 0x24);
    if (st == 0) {
        return;
    }
    if (st == 1) {
        return;
    }
    if (st != 2) {
        return;
    }
    sub_020cf7c0(*(s32 *)(p + 0x30), 1);
    *(s32 *)(p + 0x24) = 1;
}
