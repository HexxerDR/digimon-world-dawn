#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
} G_020DB23C;

extern G_020DB23C g_arm9_021F81E0;
extern char g_arm9_021F8580[];
extern s32 sub_020131cc(char *, s32);

s32 func_arm9_020DB23C(void)
{
    s32 r;
    if (g_arm9_021F81E0.w10 == 6) {
        return 1;
    }
    if (g_arm9_021F81E0.w10 != 4) {
        return 0;
    }
    sub_020da294(6);
    r = sub_020131cc(g_arm9_021F8580, 0xd);
    if (r == 0) {
        return 1;
    }
    sub_020da2f8(r);
    return 0;
}
