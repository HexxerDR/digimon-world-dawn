#include "types.h"
#include "arm9_ca.h"

extern u8 data_02139FC8[];

s32 func_arm9_0202EAFC(s16 a)
{
    if (a < 0 || a >= 0x1388) {
        return 1;
    }
    switch (a) {
    case 0xc3e:
        return 0;
    default:
        return func_arm9_0202BDAC(a, data_02139FC8);
    }
}
