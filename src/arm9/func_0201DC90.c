#include "types.h"
#include "arm9_lib9.h"

s8 *func_arm9_0201DC90(s8 *d, s8 *s)
{
    s8 *p = d;
    s8 *e;
    s8 *q;
    while (*p++ != 0) {
    }
    e = p - 1;
    do {
        q = e;
        e++;
        *q = *s++;
    } while (*q);
    return d;
}
