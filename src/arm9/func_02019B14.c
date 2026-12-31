#include "types.h"
#include "arm9_lib9.h"

void func_arm9_02019B14(u32 *p)
{
    u32 t;
    p[9] = p[7];
    t = p[8];
    p[10] = t;
    p[10] = t - (p[6] & p[11]);
    p[13] = p[6];
}
