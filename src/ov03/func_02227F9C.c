#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Copies an 8-byte value, adds two scaled 64-bit terms, then calls 0x0208D7EC. */
typedef struct W2 {
    u32 a;
    u32 b;
} W2;

void sub_0208d7ec(void *ctx, s32 one, long long v);

void func_ov03_02227F9C(void *unused, W2 *p, s32 b, s32 c, s32 *ctx) {
    W2 tmp;
    long long acc = 0;
    s32 q;
    tmp = *p;
    q = ctx[0] * 0x1FF6210 / 64;
    acc += q;
    q = ctx[1] * 0x1FF6210 / 64;
    acc += q;
    sub_0208d7ec(&tmp, 1, acc);
}
