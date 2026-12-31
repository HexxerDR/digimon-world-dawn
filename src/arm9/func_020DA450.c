#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[6];
    s16 h6;
    u8 pad8[2];
    s16 ha;
    u8 padc[4];
    u32 w10;
} G_020DA450;

extern G_020DA450 g_arm9_021F81E0;
extern u8 g_arm9_020DA4A8[];
extern s32 sub_020119d8(u8 *);
extern void sub_020da2f8_r(void);

s32 func_arm9_020DA450(void)
{
    if (g_arm9_021F81E0.w10 - 4 <= 2) {
        return 1;
    }
    if (sub_020119d8(g_arm9_020DA4A8) != 2) {
        sub_020da2f8_r();
        return 0;
    }
    g_arm9_021F81E0.ha = 0;
    g_arm9_021F81E0.h6 = 1;
    return 1;
}
