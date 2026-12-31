#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217EA5C[];

void sub_02068064(u8 *p);

void func_arm9_0206828C(void)
{
    s32 i;
    u8 *p;
    i = 0;
    p = g_arm9_0217EA5C;
    do {
        if ((p[2] & 1) != 0) {
            sub_02068064(p);
        }
        i++;
        p += 0xa;
    } while (i < 8);
}
