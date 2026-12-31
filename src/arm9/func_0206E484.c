#include "types.h"
#include "arm9_j.h"

extern u8 g_0217EEE8[];

void sub_0205fc44(s32);
void sub_0201A154(u8 *, s32, s32);

void func_arm9_0206E484(s16 idx)
{
    u8 *p;
    p = g_0217EEE8 + idx * 0xd8;
    if ((p[1] & 1) == 0) {
        return;
    }
    sub_0205fc44(*(s32 *)(p + 0xd4));
    sub_0201A154(p, 0, 0xd8);
}
