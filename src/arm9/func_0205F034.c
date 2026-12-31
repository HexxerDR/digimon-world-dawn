#include "types.h"
#include "arm9_j.h"

extern u8 data_02139854[];

s32 func_arm9_0205F034(void)
{
    s32 i;
    s32 n;
    u8 *p;
    i = 0;
    n = 0;
    p = data_02139854;
    do {
        i++;
        if (*(u16 *)(p + 4) == 0xffff) {
            n++;
        }
        p += 0xc;
    } while (i < 0x63);
    return n;
}
