#include "types.h"
#include "arm9_ha.h"

extern char g_arm9_021F8580[];
s32 sub_020131cc(char *, s32);

s32 func_arm9_020DA7E8(void)
{
    s32 r;

    sub_020da294(6);
    r = sub_020131cc(g_arm9_021F8580, 0xd);
    if (r != 0) {
        sub_020da2f8(r);
        return 0;
    }
    return 1;
}
