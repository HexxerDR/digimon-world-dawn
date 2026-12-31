#include "types.h"
#include "arm9_ha.h"

s32 *func_arm9_020CDDA0(s32 *p, s32 v)
{
    s32 i = 0;
    s32 *q = p;

    do {
        if (v == *q) {
            return (s32 *)((u8 *)p + i * 0x14);
        }
        i++;
        q += 5;
    } while (i < 0x32);
    return NULL;
}
