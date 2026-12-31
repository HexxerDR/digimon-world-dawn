#include "types.h"
#include "arm9_ca.h"

s32 func_arm9_02033C64(s32 a)
{
    if (data_021397E0[0x39] < a) {
        data_021397E0[0x39] = a;
    }
    if (data_021397E0[0x39] > 0x270f) {
        data_021397E0[0x39] = 0x270f;
    } else if (data_021397E0[0x39] < 0) {
        data_021397E0[0x39] = 0;
    }
    return data_021397E0[0x39];
}
