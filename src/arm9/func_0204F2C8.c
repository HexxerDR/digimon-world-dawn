#include "types.h"
#include "arm9_ca.h"

u16 *func_arm9_0204F2C8(u32 a)
{
    s32 i;
    u16 *p;
    i = 0;
    do {
        p = (u16 *)sub_0204F4FC(i);
        if ((p[0] & 1) != 0 && (p[0] & 0x10) != 0) {
            if ((p[0] & 4) == 0 && p[1] == a) {
                break;
            }
        }
        i++;
    } while (i < 0x18);
    if (i == 0x18) {
        sub_02006fdc();
    }
    return p;
}
