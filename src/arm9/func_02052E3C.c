#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_021699E8[];

u16 func_arm9_02052E3C(s32 *a, s32 b, s16 c)
{
    s32 r;
    *(u16 *)(g_arm9_021699E8 + 4) = 0;
    r = sub_0203c5e8(b);
    sub_0203c890((u8 *)r, a, c);
    return sub_02052a0c((u8 *)a, r, 0, 0x270f);
}
