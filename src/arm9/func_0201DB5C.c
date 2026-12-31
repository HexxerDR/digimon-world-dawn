#include "types.h"
#include "arm9_j.h"

s32 func_arm9_0201DB5C(s8 *p)
{
    s8 c;
    s32 n = -1;
    do {
        c = *p;
        n = n + 1;
        p = p + 1;
    } while (c != 0);
    return n;
}
