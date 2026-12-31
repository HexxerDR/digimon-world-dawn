#include "types.h"
#include "arm9_ha.h"

extern u8 *g_arm9_021FA878;

void func_arm9_020DC4EC(void)
{
    u8 *p = g_arm9_021FA878;
    u32 ok = (p != NULL);

    if (ok == 0) {
        return;
    }
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0x28) = 0;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x2c) = 0;
    p[0x30] = 0;
}
