#include "types.h"
#include "arm9_ca.h"

s32 func_arm9_0203DB14(u16 *a)
{
    s32 i = 0;
    s32 n = 1;
    u32 c;
    while ((c = a[i]) != 0xffff && c != 0xfffe) {
        if (c == 0xfffd) {
            n = n + 1;
        }
        i = i + 1;
    }
    return n;
}
