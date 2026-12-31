#include "types.h"
#include "arm9_lib9.h"

s32 func_arm9_0201DDD4(const u8 *a, const u8 *b, u32 n)
{
    while (n != 0) {
        u32 d = *b++;
        u32 c = *a++;
        if (c != d) {
            return c - d;
        }
        if (c == 0) {
            break;
        }
        n--;
    }
    return 0;
}
