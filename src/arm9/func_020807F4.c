#include "types.h"
#include "arm9_lib9.h"

extern s32 sub_020c6d00(s32);
extern s32 data_0218EA0C[];

s32 func_arm9_020807F4(void)
{
    s32 r = sub_020c6d00(data_0218EA0C[0]);
    return data_0218EA0C[2] - r;
}
