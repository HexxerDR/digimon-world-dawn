#include "types.h"
#include "arm9_cb.h"

typedef s32 (*Fn020DADC8)(void *, void *);

extern s32 g_arm9_021F81E0[];
extern u8 g_arm9_021F8240[];
extern u8 g_arm9_021F82C0[];
extern u8 g_arm9_020DAE28[];
extern s32 sub_020134bc(void *, s32, void *);

s32 func_arm9_020DADC8(void)
{
    s32 r;
    sub_020da294(3);
    r = ((Fn020DADC8)g_arm9_021F81E0[9])(g_arm9_021F8240, g_arm9_021F82C0);
    r = sub_020134bc(g_arm9_020DAE28, r, g_arm9_021F8240);
    if (r == 2) {
        return 1;
    }
    sub_020da2f8(r);
    sub_020da294(9);
    return 0;
}
