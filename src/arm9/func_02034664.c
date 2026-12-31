#include "types.h"
#include "arm9_j.h"
extern u8 g_arm9_0213D300[];
s32 func_arm9_02034664(void)
{
    u8 *p;
    s32 i;
    i = 0;
    p = g_arm9_0213D300;
    goto test;
body:
    if (p[i] != 0) {
        return 1;
    }
    i++;
test:
    if (i < 0x28) goto body;
    return 0;
}
