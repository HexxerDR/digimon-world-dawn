#include "types.h"

extern u8 g_arm9_02184A82[];
extern u8 g_arm9_02184A9C[];
extern u8 g_arm9_02184A9E[];

s32 func_arm9_0207D400(s32 i)
{
    s32 o;
    s16 a;
    if (i >= 0x83) return 1;
    if (i < 0 || i >= 0x83) return 1;
    o = i * 0x58;
    if ((*(u16 *)(g_arm9_02184A82 + o) & 1) == 0) return 1;
    a = *(s16 *)(g_arm9_02184A9C + o);
    if (a != -1 && *(s16 *)(g_arm9_02184A9E + o) >= a) return 1;
    return 0;
}

