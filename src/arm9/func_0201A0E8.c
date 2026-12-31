#include "types.h"
#include "arm9_lib9.h"

s8 *func_arm9_0201A0E8(s8 *d, s8 *s, u32 n)
{
    s8 *p = d;
    if (n == 0) return d;
    do {
        *p++ = *s++;
    } while (--n);
    return d;
}
