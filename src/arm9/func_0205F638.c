#include "types.h"
#include "arm9_j.h"

extern u16 data_02139EC0[];

s16 func_arm9_0205F638(void)
{
    s32 i;
    s32 n;
    u16 *b;
    i = 0;
    b = data_02139EC0;
    n = 0;
    for (; i < 0x83; i++) {
        if (b[i] != 0xffff) {
            n++;
        }
    }
    return (s16)n;
}
