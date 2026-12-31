#include "types.h"
#include "arm9_lib9.h"

extern void sub_02029690(u8 *);

s32 func_arm9_02029718(s32 a, u8 *b, u32 *np)
{
    u32 i;
    u32 n = *np;
    for (i = 0; i < n; i++) {
        sub_02029690(b + i);
    }
    return 0;
}
