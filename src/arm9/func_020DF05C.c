#include "types.h"

extern u8 *g_arm9_021FA888;
extern s32 sub_02011018(void);

s32 func_arm9_020DF05C(u8 *p)
{
    u32 ok = (g_arm9_021FA888 != 0);
    if (!ok) return 0;
    if (p[2] != 8) return 0;
    switch (sub_02011018()) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    default: return 0;
    }
}
