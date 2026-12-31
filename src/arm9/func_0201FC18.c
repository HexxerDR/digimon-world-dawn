#include "types.h"
#include "arm9_lib9.h"

u16 *func_arm9_0201FC18(u16 *p, u16 c, u32 n)
{
    while (n != 0) {
        if (*p == c) {
            return p;
        }
        p++;
        n--;
    }
    return 0;
}
