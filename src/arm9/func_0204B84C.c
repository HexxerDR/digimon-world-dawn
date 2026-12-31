#include "types.h"
#include "arm9_ca.h"
typedef struct { s16 a[65]; } E;
extern E g_arm9_0214CF1E[];
u8 func_arm9_0204B84C(s32 i, s16 d)
{
s32 n; g_arm9_0214CF1E[i].a[0] = g_arm9_0214CF1E[i].a[0] + 1; n = g_arm9_0214CF1E[i].a[0]; if (n < 0x3f) { g_arm9_0214CF1E[i].a[n + 1] = d + g_arm9_0214CF1E[i].a[n]; } return n;
}
