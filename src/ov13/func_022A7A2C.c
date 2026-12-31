#include "types.h"
#include "ov13_m.h"

u32 func_ov13_022A7A2C(u32 param_1)
{
    u32 r = 0xFFFF;
    if (param_1 >= 0x8F && param_1 < 0x121) {
        r = 0;
    }
    if (param_1 >= 0xB1 && param_1 < 0x121) {
        r = 1;
    }
    if (param_1 >= 0xEB && param_1 < 0x121) {
        r = 2;
    }
    return r;
}
