#include "types.h"
#include "arm9_j.h"

void sub_0205fc44(s32);
void sub_0201A154(u8 *, s32, s32);
extern u8 g_arm9_0217FE7C[];

void func_arm9_02072030(s16 idx)
{
    u8 *p;
    p = g_arm9_0217FE7C + idx * 0x574;
    if (!(p[1] & 1)) {
        return;
    }
    sub_0205fc44(*(s32 *)(p + 0x570));
    sub_0201A154(p, 0, 0x574);
}
