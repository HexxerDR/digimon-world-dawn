#include "types.h"
#include "arm9_j.h"

extern u16 data_02139EC0[];

s32 func_arm9_0205F4F4(u32 a)
{
    s32 i;
    u16 *b;
    b = data_02139EC0;
    i = 0;
    do {
        if (a == b[i]) {
            return i;
        }
        i++;
    } while (i < 0x83);
    return -1;
}
