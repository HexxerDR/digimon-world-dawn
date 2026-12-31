#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
extern s32 D_022A7E00[];

void func_ov17_022A7B5C(s32 a, s32 b, u16 c)
{
    s32 z = 2;
    s32 r;
    if (D_022A7E00[2] == 0) {
        return;
    }
    r = sub_02082478(D_022A7E00[2]);
    *(s32 *)(r + 0x48) = a;
    *(s32 *)(r + 0x40) = b;
    *(u16 *)(r + 0x44) = z;
    *(u16 *)(r + 0x6c) = c;
    *(s32 *)(r + 0x54) = z - 3;
}
