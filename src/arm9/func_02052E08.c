#include "types.h"
#include "arm9_j.h"

extern s32 sub_0203c5e8(s32);
extern s32 sub_02052a0c(s32, s32, u16, s32);

u16 func_arm9_02052E08(s32 a, s32 b)
{
    s32 r;
    r = sub_0203c5e8(b);
    return sub_02052a0c(a, r, 0, 0x270f);
}
