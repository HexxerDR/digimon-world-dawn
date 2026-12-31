#include "types.h"
#include "arm9_ha.h"

s32 sub_0204cf78(s32);
s32 sub_0204cf8c(s32);

s32 func_arm9_020CCBA0(s32 p)
{
    if (p != 0) {
        if (sub_0204cf78(-1) == 1) {
            return 1;
        }
    } else {
        if (sub_0204cf8c(-1) == 1) {
            return 1;
        }
    }
    return 0;
}
