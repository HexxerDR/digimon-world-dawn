#include "types.h"
#include "arm9_ca.h"

extern u8 g_0216C5A8[];

s32 func_arm9_02054934(void)
{
    g_0216C5A8[1]++;
    if (g_0216C5A8[1] % 3 == 0) {
        g_0216C5A8[1] = 0;
        return 1;
    }
    return 0;
}
