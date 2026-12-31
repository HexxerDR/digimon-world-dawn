#include "types.h"

extern s16 g_arm9_0211E0E8[];
extern s16 g_arm9_0211E0EA[];

void func_arm9_0204AA28(s16 *r, s32 idx)
{
    s16 w = g_arm9_0211E0E8[idx * 2];
    s16 h = g_arm9_0211E0EA[idx * 2];

    if (r[0] < 0) {
        r[2] = r[2] + r[0];
        r[0] = 0;
    }
    if (r[1] < 0) {
        r[3] = r[3] + r[1];
        r[1] = 0;
    }
    if (r[0] + r[2] > w) {
        r[2] = w - r[0];
    }
    if (r[1] + r[3] > h) {
        r[3] = h - r[1];
    }
    if (r[0] < w && r[1] < h && r[2] > 0 && r[3] > 0 && r[0] + r[2] >= 1 && r[1] + r[3] >= 1) {
        return;
    }
    r[1] = 0;
    r[0] = 0;
    r[3] = 0;
    r[2] = 0;
}
