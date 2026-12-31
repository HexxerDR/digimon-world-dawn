#include "types.h"
#include "arm9_ha.h"

void sub_020dc5d0(s32, s32, void *);
extern u8 *g_arm9_021FA888;

void func_arm9_020DF81C(u8 *p)
{
    s32 r = sub_020de5a4();
    sub_020dc5d0(r, p[2], g_arm9_021FA888 + 0x20);
}
