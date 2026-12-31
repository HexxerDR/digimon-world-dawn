#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
s32 sub_0204fbdc(s32);
s32 sub_02080abc(s32);
s32 sub_0208117c(s32);
void sub_0204bfa4(s32);
void sub_02050304(s32, s32, s32, s32);
extern s32 D_022A7E00[];

void func_ov17_022A7884(s32 a, s32 b)
{
    s32 r;
    s32 u;
    s32 r5;
    s32 q;
    r = sub_02082478(D_022A7E00[2]);
    if (r == 0) {
        return;
    }
    if (*(s32 *)(r + 0x1c) != 0x258 || *(s32 *)(r + 0x54) != -1) {
        return;
    }
    q = sub_0204fbdc(*(s32 *)(r + 0x2c));
    r5 = *(s32 *)(r + 0x34);
    u = sub_02080abc(q);
    if ((u & 1) || (sub_0208117c(u) != 0 && a >= 0)) {
        sub_0204bfa4(1);
        *(s32 *)(r + 0x54) = b;
    } else if (u & 2) {
        sub_0204bfa4(3);
        *(s32 *)(r + 0x54) = 0x270f;
    } else if (a >= 0) {
        r5 = a;
    }
    *(s32 *)(r + 0x34) = r5;
    sub_02050304(-*(s32 *)(r + 0x2c), 0, *(s16 *)(q + 0xe) * 8 + 0x20,
                 ((*(s16 *)(q + 0x10) + *(s16 *)(q + 0x14) - 1) * 8) - (*(s32 *)(r + 0x38) - r5) * 0x10);
}