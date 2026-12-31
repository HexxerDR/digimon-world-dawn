#include "types.h"
#include "arm9_j.h"

extern s32 sub_02052a0c(s32, s32, u16, s32);
extern void sub_0205167c(void);

u16 func_arm9_02052E94(s32 a, s32 b)
{
    sub_0205167c();
    return sub_02052a0c(a, b, 0, 0x270f);
}
