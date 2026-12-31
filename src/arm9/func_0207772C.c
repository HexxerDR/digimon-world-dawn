#include "types.h"
#include "arm9_aa.h"

extern s32 sub_0208115c(void);
extern s32 sub_0208114c(void);

void func_arm9_0207772C(u8 *o, s32 x, s32 y)
{
    s32 i;
    s32 acc;
    s32 in = 0;
    s32 lim;
    s16 q;

    *(s16 *)(*(s32 *)(o + 0x38) + 6) =
        *(s16 *)(o + 0x3e) + (*(s16 *)(o + 0x2c) + (*(s16 *)(o + 0x26) * *(s16 *)(o + 0x34)) / *(s16 *)(o + 0x28));
    if (sub_0208115c() != 0) {
        *(u8 *)(o + 0x45) = 0;
    }
    if (*(s16 *)(o + 0x2a) > x || *(s16 *)(o + 0x2e) < x || *(s16 *)(o + 0x2c) > y || *(s16 *)(o + 0x30) < y) {
    } else {
        in = 1;
    }
    if (in == 0) {
        if (sub_0208114c() != 0) {
            *(u8 *)(o + 0x45) = 1;
        }
        return;
    }
    if (*(u8 *)(o + 0x45) == 1) {
        return;
    }
    q = ((s16)(y - *(s16 *)(o + 0x2c)) * 1000) / *(s16 *)(o + 0x34);
    *(s16 *)(*(s32 *)(o + 0x38) + 6) = y + *(s16 *)(o + 0x3e);
    if (q == 1000) {
        *(s16 *)(o + 0x26) = *(s16 *)(o + 0x28);
        return;
    }
    lim = *(s16 *)(o + 0x28) + 1;
    i = 0;
    if (lim <= 0) {
        return;
    }
    acc = 0;
    do {
        if (q <= acc / lim) {
            *(s16 *)(o + 0x26) = i;
            return;
        }
        i++;
        acc += 1000;
    } while (i < lim);
}
