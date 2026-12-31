#include "types.h"
#include "arm9_ca.h"

typedef struct { s16 a[65]; } E4BA28;
extern E4BA28 g_arm9_0214CA0A[];

s32 func_arm9_0204BA28(s32 i, s32 d)
{
    s32 n;
    g_arm9_0214CA0A[i].a[0] = g_arm9_0214CA0A[i].a[0] + 1;
    n = ((s16 *)(g_arm9_0214CA0A[i].a))[0];
    if (n > 0x40) {
        sub_02006fdc();
    }
    if (n < 0x3f) {
        ((s16 *)(g_arm9_0214CA0A[i].a))[n + 1] = ((s16 *)(g_arm9_0214CA0A[i].a))[n] - d;
        if (((s16 *)(g_arm9_0214CA0A[i].a))[n + 1] < 0) {
            sub_02006fdc();
        }
    }
    return ((s16 *)(g_arm9_0214CA0A[i].a))[n + 1];
}
