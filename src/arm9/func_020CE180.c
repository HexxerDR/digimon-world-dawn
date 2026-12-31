#include "types.h"
#include "arm9_aa.h"

extern void sub_020cd50c(void);
extern s8 *sub_020cd0e8(void);
extern s32 sub_020cdf4c(s32, u8 *);
extern s32 sub_020ce040(s32, u8 *, u8 *, u8 *);
extern s32 sub_020cdc7c(s32);

s32 func_arm9_020CE180(s32 a, u8 *b, u8 *c, s32 *d)
{
    u8 bufA[0x14];
    u8 bufB[0x14];
    s8 *p;
    s32 x;
    s32 n;
    float f;
    s32 bonus;
    s32 flag;
    s32 i;
    s32 sum;

    sub_020cd50c();
    p = sub_020cd0e8();
    x = sub_020cdf4c(a, c);
    n = sub_020ce040(a, b, bufA, bufB);
    if (n <= 0 || x == n) {
        f = 1.0f;
    } else {
        f = (float)x / (float)n;
    }
    if (f > 2.0f) {
        bonus = 30;
    } else if (f > 1.5f) {
        bonus = 20;
    } else if (f > 1.0f) {
        bonus = 10;
    } else if (1.0f == f) {
        bonus = 0;
    } else if (f > 0.5f) {
        bonus = -10;
    } else {
        bonus = -20;
    }
    flag = sub_020cdc7c(a);
    sum = 0;
    for (i = 0; i < 8; i++) {
        d[i] = bonus + (p[i] + 100);
        if (flag != 0) {
            d[i] = d[i] * 140 / 100;
        }
        sum += d[i];
    }
    return sum / 8;
}

