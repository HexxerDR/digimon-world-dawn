#include "types.h"
extern u8 g_arm9_0218778A[];
extern u8 g_arm9_021877A4[];
extern u8 g_arm9_021877A6[];
s32 func_arm9_0207D390(s32 i)
{
    s32 o;
    s32 h;
    if (i < 0 || i >= 0x83) return 1;
    o = i * 0x58;
    if ((*(u16 *)(g_arm9_0218778A + o) & 1) == 0) return 1;
    h = *(s16 *)(g_arm9_021877A4 + o);
    if (h != -1 && *(s16 *)(g_arm9_021877A6 + o) >= h) return 1;
    return 0;
}
