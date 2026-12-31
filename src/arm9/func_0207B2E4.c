#include "types.h"
#include "arm9_j.h"

extern u8 data_02181C68[];

s32 func_arm9_0207B2E4(s32 v)
{
    s32 i;
    i = 0;
    do {
        if (v == *(s16 *)(data_02181C68 + i * 0x10)) {
            return i;
        }
        i = (s16)(i + 1);
    } while (i < 0x40);
    return -1;
}
