#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021FA828[];
void sub_020dd0f8(void *);

s32 func_arm9_020DEC7C(void)
{
    sub_020dd0f8(g_arm9_021FA828);
    return 1;
}
