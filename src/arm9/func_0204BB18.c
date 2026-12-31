#include "types.h"
typedef struct { s16 a[65]; } E4BB18;
extern E4BB18 g_arm9_0214CA0A[];

void func_arm9_0204BB18(s32 i, u32 key)
{
    s16 *p;
    s32 n;
    if (g_arm9_0214CA0A[i].a[0] == 0) {
        return;
    }
    p = g_arm9_0214CA0A[i].a;
    n = 0;
    if (g_arm9_0214CA0A[i].a[0] <= 0) {
        return;
    }
    do {
        if ((u16)(key & 0x3ff) == p[n + 2]) {
            p[0] = n;
            return;
        }
        n++;
    } while (n < p[0]);
}
