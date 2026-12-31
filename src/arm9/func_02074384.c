#include "types.h"
#include "arm9_cb.h"

s32 func_arm9_02074384(s32 x)
{
    s32 n;
    s32 d;
    if (x == 0) {
        return 1;
    }
    d = 1;
    n = 1;
    do {
        if (x / d == 0) {
            return n - 1;
        }
        d = d * 10;
        n = n + 1;
    } while (n < 8);
    return 1;
}
