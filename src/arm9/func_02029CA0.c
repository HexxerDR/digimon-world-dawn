#include "types.h"
#include "arm9_lib9.h"

extern s32 data_02134984[];

s32 func_arm9_02029CA0(void)
{
    s32 v = data_02134984[0];
    if (v == 2) {
        return 1;
    }
    if (v == -1) {
        return 1;
    }
    return 0;
}
