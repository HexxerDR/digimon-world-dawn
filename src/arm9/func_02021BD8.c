#include "types.h"
#include "arm9_lib9.h"

u16 *func_arm9_02021BD8(u16 *d, u16 *s)
{
    u16 *p = d;
    u16 *q;
    do {
        q = p;
        p++;
        *q = *s++;
    } while (*q);
    return d;
}
