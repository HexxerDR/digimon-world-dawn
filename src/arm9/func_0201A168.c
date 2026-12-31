#include "types.h"
#include "arm9_lib9.h"

void *func_arm9_0201A168(const u8 *p, s32 c, u32 n)
{
    u8 ch = c;
    while (n != 0) {
        if (*p++ == ch) {
            return (void *)(p - 1);
        }
        n--;
    }
    return 0;
}
