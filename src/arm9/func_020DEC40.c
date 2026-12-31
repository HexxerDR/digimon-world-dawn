#include "types.h"
#include "arm9_ha.h"

extern u8 *g_arm9_021FA888;
extern u8 g_arm9_021FA828[];
void sub_020dd0f8(void *, void *);

s32 func_arm9_020DEC40(u8 *p)
{
    if (p[2] != 0 && p[2] != 1) {
        return 0;
    }
    sub_020dd0f8(g_arm9_021FA828, g_arm9_021FA888 + 0x20);
    return 1;
}
