#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021F81E0[];
extern char g_arm9_cb_020DB410[];
extern s32 sub_02011bb0(char *);

s32 func_arm9_020DBD54(void)
{
    if (g_arm9_021F81E0[4] != 1) {
        sub_02006fdc();
    }
    sub_020da294(3);
    if (sub_02011bb0(g_arm9_cb_020DB410) == 2) {
        return 1;
    }
    sub_020da294(9);
    return 0;
}
