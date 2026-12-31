#include "types.h"
#include "arm9_cb.h"

s32 func_arm9_020CD41C(s32 *p, s32 n)
{
    if (p == 0 || p[0] == 0) {
        return 0;
    }
    if (n < 0 || n >= 9) {
        return 0;
    }
    if ((p[0xb] & (1 << n)) != 0) {
        p = 0;
    } else {
        p[0xb] |= (1 << n);
        p = (s32 *)1;
    }
    return (s32)p;
}
