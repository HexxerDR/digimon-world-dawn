#include "types.h"
#include "arm9_j.h"

extern u16 *sub_0204F4FC(u32);

s32 func_arm9_0204F114(void)
{
    s32 i;
    u16 *p;
    i = 0x17;
    do {
        p = sub_0204F4FC(i);
        if ((*p & 1) == 0) {
            break;
        }
        i = (s8)(i - 1);
    } while (i >= 0);
    return i;
}
