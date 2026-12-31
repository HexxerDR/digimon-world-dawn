#include "types.h"

void sub_020c8270(s32 *, s32, s32, s32, s32);
void sub_020c9b34(s32 *, s32, s32, s32, s32, s32, s32);

void func_arm9_020C9A84(s32 *o, s32 a, s32 b, s32 c, s32 d, s32 e)
{
    s32 v[3];

    sub_020c8270(v, o[1], o[2], o[3], e);
    if (d & 0x10) {
        a -= (v[0] + 1) / 2;
    } else if (d & 0x20) {
        a -= v[0];
    }
    if (d & 2) {
        b -= (v[1] + 1) / 2;
    } else if (d & 4) {
        b -= v[1];
    }
    sub_020c9b34(o, a, b, v[0], c, d, e);
}

