#include "types.h"
#include "arm9_cb.h"

void func_arm9_0207100C(s16 idx)
{
    u8 *p = g_arm9_0217F5C0 + idx * 0x3e0;

    if ((p[1] & 1) == 0) {
        return;
    }
    sub_0205fc44(*(s32 *)(p + 0x3d8));
    sub_0205fc44(*(s32 *)(p + 0x3dc));
    sub_0201A154(p, 0, 0x3e0);
}
