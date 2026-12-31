#include "types.h"
#include "arm9_cb.h"

extern void sub_020cccac(s32, s32);
extern void sub_020d2a70(s32, s32);

void func_arm9_020EB4A0(u8 *p)
{
    if (*(s32 *)(p + 0x3c) >= 0) {
        sub_020cccac(1, *(s32 *)(p + 0x3c));
        *(s32 *)(p + 0x3c) = -1;
    }
    sub_020d2a70(1, 3);
    if (*(s32 *)(p + 0x40) >= 0) {
        sub_020cccac(0, *(s32 *)(p + 0x40));
        *(s32 *)(p + 0x40) = -1;
    }
    sub_020d2a70(0, 3);
}
