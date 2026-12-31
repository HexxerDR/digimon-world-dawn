#include "types.h"

typedef s32 (*Fn20BE644)(void *, void *, s32, s32, s32, s32, s32);

typedef struct A20BE644 {
    u8 pad00[0x14];
    s32 f14;
    s32 f18;
    s32 f1c;
    Fn20BE644 f20;
} A20BE644;

typedef struct B20BE644 {
    u8 pad00[0x24];
    s32 f24;
} B20BE644;

void sub_02019ad4(void *, void *, s32, s32);
void sub_020c1470(void *);
extern u8 g_arm9_0212CCEC[];
extern u8 data_0212CCD0[];

s32 func_arm9_020BE644(A20BE644 *a, B20BE644 *b, s32 x2, s32 x3, s32 p5, s32 p6, s32 p7)
{
    if (a == 0 || b == 0) {
        sub_02019ad4(g_arm9_0212CCEC, data_0212CCD0, 0, 0x3d);
    }
    if (a == 0 || b == 0) {
        return 1;
    }
    if (a->f20 == 0) {
        return 1;
    }
    if (p7 == 0 || p6 == 0) {
        p6 = 0;
        p7 = 0;
    }
    a->f1c = a->f1c + 1;
    b->f24 = b->f24 + 1;
    a->f20(a, b, x2, x3, p5, p6, p7);
    a->f1c = a->f1c - 1;
    b->f24 = b->f24 - 1;
    if (a->f14 != 0 && a->f1c == 0) {
        sub_020c1470(a);
        return 0;
    }
    return 1;
}

