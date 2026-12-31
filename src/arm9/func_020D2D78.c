#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020D2D78(u8 *tbl, s32 key)
{
    s32 i;
    u8 *p;

    i = 0;
    p = tbl;
    do {
        if (key == *(s32 *)p) {
            return *(s32 *)(tbl + i * 0x164 + 4);
        }
        i++;
        p += 0x164;
    } while (i < 0x28);
    return -1;
}
