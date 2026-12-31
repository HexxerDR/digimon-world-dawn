#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    u8 pad12[0x1c];
    u8 b2e;
    u8 pad2f[3];
    u8 b32[8];
} T0204DFE0;

typedef struct {
    u8 pad0[0x52];
    s16 h52;
    u8 pad54[0x22];
    s16 h76;
    s32 w78[10];
} D0204DFE0;

extern T0204DFE0 *sub_0204fbdc(u8);
extern s32 sub_0203dbac(s16, s32, s32);
extern s32 sub_0203bfac(s16);
extern void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0202e4f8(s32, s32, s32, s32, s32, s32, s32, s16);
extern s32 sub_0202e574(s16);

void func_arm9_0204DFE0(u8 a, u8 b, u8 c, D0204DFE0 *d)
{
    T0204DFE0 *t1;
    T0204DFE0 *t2;
    s32 i;
    s32 sum;

    t1 = sub_0204fbdc(a);
    t2 = sub_0204fbdc(b);
    sub_0204fbdc(c);
    sub_0203dbac(0, d->w78[0], 6);
    sub_0203dbac(1, d->w78[1], 6);
    sub_0203dbac(2, d->w78[2], 6);
    sub_0203dbac(3, d->w78[3], 6);
    sub_0203dbac(4, d->w78[4], 6);
    sub_0203dbac(5, d->w78[5], 6);
    sub_0203dbac(6, d->w78[6], 6);
    sub_0203dbac(7, d->w78[7], 6);
    sub_02051724(a, 3, 1, 0xd, 0x10, sub_0203bfac(7), 0, 2, 0x88);
    t1->b2e = sub_0202e4f8(0x1fa, t1->he * 8 + 0x90, t1->h10 * 8 + 0x10, 0, 0, 0x80, 2, 0);
    i = 0;
    do {
        t1->b32[i] = sub_0202e4f8(0x93, t1->he + 0x10, t1->h10 * 8 + 0x18 + i * 0x10, 2, 0, 0, 0, i);
        i++;
    } while (i < 8);
    sub_02051724(b, 0x13, 2, 0xc, 2, sub_0203bfac(10), 0, 2, 0x84);
    t2->b2e = sub_0202e4f8(0x16d, t2->he + 0x10, t2->h10 * 8 + 8, 1, 0, 0, 0, 2);
    sum = 0;
    i = 0;
    do {
        sum += d->w78[i];
        i++;
    } while (i < 9);
    sub_0203dbac(0, sum, 6);
    sub_02051724(c, 3, 3, 9, 2, sub_0203bfac(8), 0, 2, 0x88);
    if (d->h76 < d->h52) {
        sub_0203dbac(0, d->w78[9], 6);
        sub_02051724(c, 3, 9, 9, 2, sub_0203bfac(8), 0x12, 2, 0x88);
    } else {
        sub_02051724(c, 6, 9, 6, 2, sub_0202e574(0x10), 0x12, 2, 0x88);
    }
    sub_0203dbac(0, d->h52, 2);
    sub_02051724(c, 3, 0xf, 9, 2, sub_0203bfac(9), 0x24, 2, 0x88);
}
