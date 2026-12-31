#include "types.h"
#include "arm9_aa.h"

extern s32 sub_020dace0(void);
extern void sub_020dbbc8(void);
extern void sub_020da294(s32);
extern s32 sub_020db294(void);
extern s32 sub_02012ef0(void *);
extern s32 sub_020db2ec(void);
extern s32 sub_020da81c(void);
extern s32 sub_020da880(void);

/* The wireless helper's state (as in matched 0x020DA294, 0x020DA4A8). */
typedef struct {
    u8 pad0[0x10];
    s32 sysState;           /* 0x10 */
    s32 w14;
    void (*logPrint)();     /* 0x18 */
    u8 pad1c[0x38 - 0x1c];
    s32 connectMode;        /* 0x38 */
} WHWork020DBC10;

extern WHWork020DBC10 g_021F81E0;
extern u8 g_arm9_0212F80C[];
extern u8 g_arm9_0212F828[];
extern u8 g_arm9_021F8DA0[];

void func_arm9_020DBC10(void)
{
    if (g_021F81E0.sysState == 1) {
        if (g_021F81E0.logPrint != 0) {
            g_021F81E0.logPrint(g_arm9_0212F80C);
        }
        return;
    }
    if (g_021F81E0.logPrint != 0) {
        g_021F81E0.logPrint(g_arm9_0212F828, g_021F81E0.sysState);
    }
    if (g_021F81E0.sysState == 2) {
        if (sub_020dace0() == 0) {
            sub_020dbbc8();
        }
        return;
    }
    if (g_021F81E0.sysState != 6 && g_021F81E0.sysState != 5 && g_021F81E0.sysState != 4) {
        sub_020da294(3);
        sub_020dbbc8();
        return;
    }
    sub_020da294(3);
    switch (g_021F81E0.connectMode) {
    case 3:
        if (sub_020db294() == 0) {
            sub_020dbbc8();
        }
        return;
    case 5:
        if (sub_02012ef0(g_arm9_021F8DA0) != 0) {
            sub_020dbbc8();
            return;
        }
    case 1:
        if (sub_020db2ec() == 0) {
            sub_020dbbc8();
        }
        return;
    case 2:
        if (sub_020da81c() == 0) {
            sub_020dbbc8();
        }
        return;
    case 4:
        if (sub_02012ef0(g_arm9_021F8DA0) != 0) {
            sub_020dbbc8();
            return;
        }
    case 0:
        if (sub_020da880() == 0) {
            sub_020dbbc8();
        }
        return;
    default:
        return;
    }
}
