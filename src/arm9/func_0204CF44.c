#include "types.h"
#include "arm9_j.h"

extern s32 sub_0204cf78(s32);
extern s32 sub_0204cf8c(s32);

s32 func_arm9_0204CF44(void)
{
    if (sub_0204cf78(-1) != 0 || sub_0204cf8c(-1) != 0) return 1;
    return 0;
}
