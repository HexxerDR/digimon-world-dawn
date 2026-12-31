#include "types.h"
#include "arm9_ha.h"

u16 func_arm9_020E8F48(u32 p)
{
    s32 i;
    for (i = 0; i < 7; i++) {
        if (p & (1 << i)) {
            return (u16)i;
        }
    }
    return 0;
}
