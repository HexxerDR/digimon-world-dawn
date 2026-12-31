#include "types.h"
#include "arm9_ha.h"

void sub_020d1030(s32, s32, s32);

void func_arm9_020D8E5C(void)
{
    u8 *p = (u8 *)sub_020d8db8();

    if (p == NULL) {
        return;
    }
    if (*(s32 *)(p + 0x30) < 0) {
        return;
    }
    sub_020d1030((*(u32 *)(p + 0x1c) & 1) == 0, *(s32 *)(p + 0x30), 0x10);
}
