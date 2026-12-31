#include "types.h"
#include "arm9_ha.h"

extern char g_arm9_020DB388[];

s32 func_arm9_020DB350(void)
{
    s32 r;

    sub_020da294(3);
    r = sub_020114e4((s32)g_arm9_020DB388, 0);
    if (r != 2) {
        sub_020da2f8(r);
        sub_020dbbc8();
        return 0;
    }
    return 1;
}
