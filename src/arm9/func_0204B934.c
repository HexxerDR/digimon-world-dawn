#include "types.h"
typedef struct { s16 a[65]; } E4B934;
extern E4B934 g_arm9_0214CF1E[];

void func_arm9_0204B934(s32 i, u32 key)
{
    s16 *p;
    s32 n;
    if (g_arm9_0214CF1E[i].a[0] == 0) {
        return;
    }
    p = g_arm9_0214CF1E[i].a;
    n = 1;
    if (g_arm9_0214CF1E[i].a[0] < 1) {
        return;
    }
    do {
        if ((u16)(key & 0x3ff) == p[n]) {
            p[0] = n - 1;
            return;
        }
        n++;
    } while (n <= p[0]);
}
