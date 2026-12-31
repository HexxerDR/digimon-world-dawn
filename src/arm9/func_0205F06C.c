#include "types.h"
#include "arm9_j.h"

extern u8 data_02139854[];

s32 func_arm9_0205F06C(s32 x)
{
    s32 i;
    u8 *p;
    i = 0;
    p = data_02139854;
    for (i = 0; i < 0x63; i++) {
        if (*(s32 *)p != 0) {
            if (x == *(u16 *)(p + 4)) {
                return 1;
            }
        }
        p += 0xc;
    }
    return 0;
}
