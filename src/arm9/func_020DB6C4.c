#include "types.h"
#include "arm9_cb.h"

typedef void (*Fn020DB6C4)(void *, u16);

typedef struct {
    u16 h0;
    u16 pad2[3];
    u16 h8;
    u16 padA[3];
    s32 st10;
    s32 pad14;
    Fn020DB6C4 cb;
} G020DB6C4;

extern G020DB6C4 g_arm9_021F81E0;
extern u8 g_arm9_0212F730[];
extern u16 sub_020db724(u16);

u16 func_arm9_020DB6C4(void)
{
    if (g_arm9_021F81E0.st10 != 7) {
        sub_02006fdc();
    }
    sub_020da294(1);
    g_arm9_021F81E0.h8 = sub_020db724(g_arm9_021F81E0.h0);
    if (g_arm9_021F81E0.cb != 0) {
        g_arm9_021F81E0.cb(g_arm9_0212F730, g_arm9_021F81E0.h8);
    }
    return g_arm9_021F81E0.h8;
}
