#include "types.h"
#include "arm9_ca.h"

s32 func_arm9_020338C4(s32 add)
{
    data_02138BE0[0x185] += add;
    if (data_02138BE0[0x185] > 999999) {
        data_02138BE0[0x185] = 999999;
    }
    if (data_02138BE0[0x185] < 0) {
        data_02138BE0[0x185] = 0;
    }
    return data_02138BE0[0x185];
}
