#include "types.h"
#include "ov07_i.h"

void *func_022A2E4C(s32);

s16 func_ov07_022A2B54(void)
{
    s32 i;
    s32 count;
    u8 *p;
    count = 0;
    i = 0x41;
    do {
        p = func_022A2E4C(i);
        if (p[0x3b] != 0) {
            count++;
        }
        i++;
    } while (i < 0x1F5);
    return count;
}
