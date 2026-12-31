#include "types.h"
#include "arm9_lib9.h"

s32 func_arm9_02082060(s32 a, s32 b)
{
    a += b;
    while (a < 0 || a >= 0x168) {
        if (a >= 0x168) {
            a -= 0x168;
        } else if (a < 0) {
            a += 0x168;
        }
    }
    return a;
}
