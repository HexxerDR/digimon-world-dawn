#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
void sub_021fd258(s32, s32);
void sub_022a6520(s32, s32, s32);
extern s32 D_022A7E00[];

void func_ov17_022A64A0(s16 a, u16 b)
{
    s32 bit;
    s32 i;
    s32 r = sub_02082478(D_022A7E00[1]);
    if (*(s16 *)(r + 0x44) == a && *(u16 *)(r + 0x46) == b) {
        return;
    }
    for (i = 0; i < 3; i++) {
        sub_021fd258(i, 0);
    }
    i = 0;
    bit = 1;
    do {
        sub_022a6520(a, b & bit, i);
        i++;
        bit = (bit & 0x7fff) << 1;
    } while (i < 3);
}
