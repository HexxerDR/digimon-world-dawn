#include "types.h"
#include "arm9_j.h"

void sub_0204a1d8(s32, s16, s16, s32);

void func_arm9_0204A368(s32 a, s16 b, u8 *p)
{
    s16 c;
    u32 v;
    switch (*(s32 *)(p + 4)) {
    case 3:
        v = *(u32 *)(p + 0x10) >> 5;
        break;
    case 4:
        v = *(u32 *)(p + 0x10) >> 6;
        break;
    }
    c = (s16)(v << 16 >> 16);
    sub_0204a1d8(a, b, c, *(s32 *)(p + 0x14));
}
