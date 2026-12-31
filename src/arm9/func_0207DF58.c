#include "types.h"
#include "arm9_j.h"

void func_arm9_0207DF58(s8 *d, s8 *a, s8 *b)
{
    s32 i;
    s32 c;
    i = 0;
    for (;;) {
        c = *a;
        if (c == 0) {
            break;
        }
        d[i] = c;
        a++;
        i++;
    }
    for (;;) {
        c = *b;
        if (c == 0) {
            break;
        }
        d[i] = c;
        b++;
        i++;
    }
    d[i] = 0;
}
