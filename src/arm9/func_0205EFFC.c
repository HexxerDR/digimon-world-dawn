#include "types.h"
#include "arm9_j.h"

extern u8 data_02139854[];

s32 func_arm9_0205EFFC(void)
{
    s32 i;
    u8 *p;
    i = 0;
    p = data_02139854;
    do {
        if (*(u16 *)(p + 4) == 0xffff) {
            return i;
        }
        i++;
        p += 0xc;
    } while (i < 0x63);
    return -1;
}
