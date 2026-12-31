#include "types.h"
#include "arm9_j.h"

extern u16 data_02139EC0[];

s32 func_arm9_0205F4BC(void)
{
    s32 i;
    i = 0;
    do {
        if (data_02139EC0[i] == 0xffff) {
            return i;
        }
        i++;
    } while (i < 0x83);
    return -1;
}
