#include "types.h"
#include "arm9_j.h"

void sub_0204a084(s32, s16, s16, s32);

void func_arm9_0204A32C(s32 a, s16 b, u8 *p)
{
    u32 v;
    switch (*(s32 *)(p + 4)) {
    case 3:
        v = *(u32 *)(p + 0x10) >> 5;
        break;
    case 4:
        v = *(u32 *)(p + 0x10) >> 6;
        break;
    }
    sub_0204a084(a, b, (s16)v, *(s32 *)(p + 0x14));
}
