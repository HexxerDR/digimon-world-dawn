#include "types.h"
#include "arm9_ha.h"

void *sub_020e6da8(void);

void func_arm9_020E6E50(void)
{
    s32 *p = (s32 *)sub_020e6da8();
    if (p != NULL) {
        p[8] = 1;
    }
}
