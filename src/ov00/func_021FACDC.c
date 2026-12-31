#include "types.h"
#include "ov00_t.h"

extern u8 *func_ov00_021FA95C(s32);

s32 func_ov00_021FACDC(void)
{
    s32 i;
    s32 n = 0;
    i = 0;
    do {
        u8 *p = func_ov00_021FA95C(i);
        i++;
        if (p[5] <= 4) {
            n++;
        }
    } while (i < 0x60);
    return n;
}
