#include "types.h"
#include "arm9_cb.h"

typedef unsigned long long u64;

u64 func_arm9_020D3B40(u16 *p)
{
    u64 sum = 0;
    u64 m = 100000000000ULL;
    s32 i;
    for (i = 0; i < 12; i++) {
        u16 v = p[i];
        if (v == 0xffff || v < 1 || v > 10) {
            break;
        }
        sum += m * (u64)(v - 1);
        m = m / 10;
    }
    return sum;
}
