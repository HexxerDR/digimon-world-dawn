#include "types.h"
#include "arm9_ca.h"

s32 func_arm9_0204F148(u32 a, u32 b)
{
    s8 i;
    u16 *p;
    i = 0;
    do {
        p = (u16 *)sub_0204F4FC(i);
        if ((p[0] & 1) != 0) {
            if ((p[0] & 0x14) == 0 && p[1] == a && *(u8 *)(p + 2) == b) {
                return i;
            }
        }
        i++;
    } while (i < 0x18);
    return -1;
}
