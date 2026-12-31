#include "types.h"
#include "arm9_ha.h"

extern char g_arm9_020DA8B0[];
s32 sub_02011de4(char *);

s32 func_arm9_020DA880(void)
{
    s32 r;

    sub_020da294(3);
    r = sub_02011de4(g_arm9_020DA8B0);
    if (r != 2) {
        sub_020da2f8(r);
        return 0;
    }
    return 1;
}
