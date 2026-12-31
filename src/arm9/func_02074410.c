#include "types.h"
#include "arm9_cb.h"

s32 func_arm9_02074410(u16 *p)
{
    s32 i;
    s32 n = 0;

    for (i = 0; i < 0x10; i++) {
        u16 v = p[i];
        if (v != 0) {
            n++;
            if ((u16)(v + 2) <= 1) {
                return (s8)n;
            }
        }
    }
    return 0;
}
