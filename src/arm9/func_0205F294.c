#include "types.h"
#include "arm9_j.h"

extern u16 data_02139CF8[][4];

s32 func_arm9_0205F294(void)
{
    s32 i;
    i = 0;
    do {
        if (data_02139CF8[i][2] == 0xffff) {
            return i;
        }
        i++;
    } while (i < 0x39);
    return -1;
}
