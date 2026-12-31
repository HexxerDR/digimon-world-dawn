#include "types.h"
#include "arm9_cb.h"

extern u8 *sub_020e706c(void);
extern void sub_020cf7c0(s32, s32);

void func_arm9_020E71E0(void)
{
    u8 *p = sub_020e706c();
    s32 s;
    if (p == 0 || (s = *(s32 *)(p + 0x24)) == 0) return;
    switch (s) {
    case 1:
        sub_020cf7c0(*(s32 *)(p + 0x30), 0);
        *(s32 *)(p + 0x24) = 0;
        break;
    case 2:
        sub_020cf7c0(*(s32 *)(p + 0x30), 0);
        *(s32 *)(p + 0x24) = 0;
        break;
    }
}
