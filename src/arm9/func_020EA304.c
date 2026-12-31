#include "types.h"
extern s32 sub_02030b2c(s32);
extern s32 sub_0203deb4(u16);
extern s32 sub_020cd834(s32, s32);
extern s32 sub_020cd308(u8 *);
extern u8 g_arm9_02130464[];
s32 func_arm9_020EA304(s32 *p, u8 *q)
{
    s32 r;
    if (p == 0) return (s32)g_arm9_02130464;
    if (sub_02030b2c(p[0]) != -1) return sub_0203deb4(0x12);
    r = sub_020cd834(p[0], (s32)q);
    if (r >= 0) return sub_020cd308(q + r * 0x78);
    return sub_0203deb4(0x13);
}
