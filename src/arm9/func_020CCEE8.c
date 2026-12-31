#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0211C03C[];
extern s32 sub_020304ec(u8 *);

s32 func_arm9_020CCEE8(u8 *p)
{
    if (p == NULL) {
        return (s32)g_arm9_0211C03C;
    }
    return sub_020304ec(p);
}
