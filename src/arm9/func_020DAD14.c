#include "types.h"
#include "arm9_ha.h"

s32 sub_020116c8(void *);
void sub_020da2f8(s32);
extern char g_arm9_020DAD3C[];

s32 func_arm9_020DAD14(void)
{
    s32 r = sub_020116c8(g_arm9_020DAD3C);
    if (r != 2) {
        sub_020da2f8(r);
        return 0;
    }
    return 1;
}
