#include "types.h"
#include "arm9_ha.h"

extern char g_arm9_020DB3DC[];
s32 sub_02011bf8(char *);

s32 func_arm9_020DB3AC(void)
{
    s32 r;

    sub_020da294(3);
    r = sub_02011bf8(g_arm9_020DB3DC);
    if (r != 2) {
        sub_020da2f8(r);
        return 0;
    }
    return 1;
}
