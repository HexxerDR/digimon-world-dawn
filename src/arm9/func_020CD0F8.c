#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021357C8[];

void func_arm9_020CD0F8(void)
{
    s32 i = 0;
    u8 *p = g_arm9_021357C8;
    do {
        i++;
        *(s32 *)(p + 0x3a34) = 0;
        p += 0x78;
    } while (i < 4);
}
