#include "types.h"
#include "arm9_ca.h"

s32 func_arm9_02030574(s32 v)
{
    s32 i;
    s32 n;
    n = 0;
    i = 0;
    do {
        s32 *p = sub_02032B4C(i);
        if (p[0] != 0 && p[1] == v) {
            n++;
        }
        i++;
    } while (i < 0x28);
    return n;
}
