#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
    u8 pad6[0x10 - 6];
    s32 w10;
    u8 pad14[0x80 - 0x14];
    s32 w80;
    u16 h84;
    u16 h86;
} S020DA9D0;

extern S020DA9D0 g_arm9_021F81E0 __attribute__((aligned(4)));
extern u8 g_arm9_021F82C0[];
extern u8 g_arm9_021F8260[];
extern void sub_02006fdc(void);
extern s32 sub_020110c0(s32);
extern void sub_020da2f8(s32);
extern u16 sub_02010ed0(void);
extern s32 sub_02011890(void *, void *);
extern void func_arm9_020DAAB0(void);

s32 func_arm9_020DA9D0(void)
{
    s32 r;
    s32 t;

    t = g_arm9_021F81E0.w10;
    (t == 2) || (sub_02006fdc(), t = 0);
    r = sub_020110c0(t);
    if (r == 0x8000) {
        sub_020da2f8(3);
        return 0;
    }
    if (r == 0) {
        sub_020da2f8(0x16);
        return 0;
    }
    if (g_arm9_021F81E0.h4 == 0) {
        for (;;) {
            g_arm9_021F81E0.h84 = g_arm9_021F81E0.h84 + 1;
            if (g_arm9_021F81E0.h84 > 0x10) {
                g_arm9_021F81E0.h84 = 1;
            }
            if ((r & (1 << (g_arm9_021F81E0.h84 - 1))) != 0) {
                break;
            }
        }
    } else {
        g_arm9_021F81E0.h84 = g_arm9_021F81E0.h4;
    }
    g_arm9_021F81E0.h86 = sub_02010ed0();
    g_arm9_021F81E0.w80 = (s32)g_arm9_021F82C0;
    r = sub_02011890((void *)func_arm9_020DAAB0, g_arm9_021F8260);
    if (r == 2) {
        return 1;
    }
    sub_020da2f8(r);
    return 0;
}



