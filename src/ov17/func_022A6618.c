#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
extern s32 D_022A7E00[];

void func_ov17_022A6618(u16 a, u16 b)
{
    s32 r = sub_02082478(D_022A7E00[1]);
    *(u16 *)(r + 0x3e) = a;
    *(u16 *)(r + 0x42) = b;
    *(s32 *)(r + 0x1c) = 500;
}
