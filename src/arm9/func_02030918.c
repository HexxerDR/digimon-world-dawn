#include "types.h"
#include "arm9_ca.h"

u8 func_arm9_02030918(u32 mask)
{
    u8 list[8];
    u16 n = 0;
    s32 i;
    for (i = 0; i < 8; i++) {
        if ((mask & (1 << i)) != 0) {
            list[n] = i;
            n++;
        }
    }
    return list[(u8)(Rand(0xffff) % n)];
}
