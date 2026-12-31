#include "types.h"
#include "arm9_bb.h"

typedef void (*Fn2067094)(s32, s32, s32);

extern Fn2067094 g_arm9_021191F8[];

void func_arm9_02067094(s32 a, s32 b, s32 c, u32 n, s32 idx)
{
    Fn2067094 f;

    if (n == 0) {
        f = g_arm9_021191F8[idx];
        f(a, 0, -1);
        f(b, 0, -1);
        f(c, 0, -1);
        return;
    }
    if (n >= 100) {
        f = g_arm9_021191F8[idx];
        f(a, 5, -1);
        f(b, 5, -1);
        f(c, 5, -1);
        return;
    }
    if (n == 99) {
        f = g_arm9_021191F8[idx];
        f(a, 4, -1);
        f(b, 4, -1);
        f(c, 4, -1);
        return;
    }
    if (n == 1) {
        f = g_arm9_021191F8[idx];
        f(a, 1, -1);
        f(b, 0, -1);
        f(c, 0, -1);
        return;
    }
    if (n <= 0x21) {
        f = g_arm9_021191F8[idx];
        f(a, (s32)n / 9 + 1, -1);
        f(b, 0, -1);
        f(c, 0, -1);
        return;
    }
    if (n <= 0x42) {
        f = g_arm9_021191F8[idx];
        f(a, 4, -1);
        f(b, (s32)(n - 0x21) / 9 + 1, -1);
        f(c, 0, -1);
        return;
    }
    if (n > 99) return;
    f = g_arm9_021191F8[idx];
    f(a, 4, -1);
    f(b, 4, -1);
    f(c, (s32)(n - 0x42) / 9 + 1, -1);
}
