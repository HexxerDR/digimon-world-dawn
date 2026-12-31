#include "types.h"

extern s32 sub_0209bb90(void);
extern s32 g_arm9_021FA884;

s32 func_arm9_020DDB94(void)
{
    u32 ok = (g_arm9_021FA884 != 0);
    if (!ok) return 0;
    switch (sub_0209bb90()) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    default:
        return 0;
    }
}
