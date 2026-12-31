#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Allocates two buffers, runs two rounds of the mixing helpers, then frees them. */
u8 *func_0222A3F8(u32 c);
void sub_0222a3e4(u8 *t);
void func_0222817C(s32 a0, s8 *buf, s32 a2, s8 *key, s32 n);
void func_02228150(s8 *a, u8 *b, s32 n);
void func_02228114(u8 *p, s32 n, u8 *c);

s32 func_ov03_022281C8(u8 *ctx, s32 n, s8 *key, s32 cnt) {
    u8 *t1 = func_0222A3F8(n / 2);
    u8 *t2;
    s32 i;
    if (t1 == 0) {
        return -1;
    }
    t2 = func_0222A3F8(n);
    if (t2 == 0) {
        sub_0222a3e4(t1);
        return -1;
    }
    for (i = 0; i < 2; i++) {
        func_0222817C(i, (s8 *)t1, n, key, cnt);
        func_02228150((s8 *)t1, ctx, n);
        func_02228114(ctx, n, t2);
    }
    sub_0222a3e4(t1);
    sub_0222a3e4(t2);
    return 0;
}
