#include "types.h"
#include "arm9_j.h"

extern u8 data_02181C68[];

void *func_arm9_0207B19C(s32 i)
{
    if (i != -1) {
        return (u8 *)&data_02181C68 + (i << 4);
    }
    return 0;
}
