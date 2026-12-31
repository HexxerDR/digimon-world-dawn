#include "types.h"
#include "arm9_ha.h"

void func_arm9_020D0DCC(u8 *p, s16 *q)
{
    *(u16 *)(p + 0x34) = *(u16 *)(p + 0x34) & ~(1 << *(s16 *)(p + 0x36));
    *(s16 *)(p + 0x36) = *(s16 *)(p + 0x36) - 1;
    *(s32 *)(p + 0x30) = 1;
    sub_020d05f8(q);
}
