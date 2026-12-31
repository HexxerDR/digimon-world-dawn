#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[4];
    void (*f18)(u8 *);
    u8 pad1c[8];
    s32 w24;
} G020DAE80;

extern G020DAE80 g_arm9_021F81E0;
extern u8 g_arm9_0212F604[];
extern u8 g_arm9_021F82C0[];
extern u8 g_arm9_021F95C0[];
extern u8 g_arm9_020DAF24[];
extern s32 sub_020115ec_r(u8 *, u8 *, u8 *, s32, u16);

s32 func_arm9_020DAE80(void)
{
    s32 s = g_arm9_021F81E0.w10;
    if (!(s != 4 && s != 6 && s != 5)) {
        if (g_arm9_021F81E0.f18 != 0) {
            g_arm9_021F81E0.f18(g_arm9_0212F604);
        }
        return 1;
    }
    sub_020da294(3);
    s = sub_020115ec_r(g_arm9_020DAF24, g_arm9_021F82C0, g_arm9_021F95C0, 1, g_arm9_021F81E0.w24 != 0);
    if (s == 2) {
        return 1;
    }
    sub_020da2f8(s);
    return 0;
}


