#include "types.h"
#include "arm9_lib9.h"

extern u16 sub_02082090(u16 n);

s32 func_arm9_020820CC(u16 n)
{
    s32 v = sub_02082090(n);
    if (sub_02082090(2) == 0) {
        v = -v;
    }
    return v;
}
