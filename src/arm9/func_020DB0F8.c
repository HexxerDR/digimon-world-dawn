#include "types.h"

/* WH_StateOut... of the wireless helper (wh.c); child half. */
typedef struct {
    u16 apiid;
    u16 errcode;
    u16 state;
} WMStartMPCallback_020DB0F8;

typedef struct {
    u8 pad0[0x10];
    s32 sysState;
    s32 unk14;
    void (*logPrint)(const char *, ...);
    u8 pad1c[0x38 - 0x1c];
    s32 connectMode;
} WHWork_020DB0F8;

extern WHWork_020DB0F8 g_021F81E0 __attribute__((aligned(4)));
extern u8 g_arm9_021F8DA0[];
extern const char g_arm9_0212F698[];
extern const char g_arm9_0212F6F4[];

extern void sub_020da2f8(s32);
extern const char g_arm9_0212F6C0[];
extern void sub_020da294(s32);
extern void sub_020dbc10(void);
extern s32 sub_020db23c(void);
extern s32 sub_02012f44(void *, u16, u16, u16, s32);

void func_arm9_020DB0F8(void *arg)
{
    WMStartMPCallback_020DB0F8 *cb = arg;

    if (cb->errcode != 0) {
        if (cb->errcode == 15 || cb->errcode == 9 || cb->errcode == 13) {
            return;
        }
        sub_020da2f8(cb->errcode);
        sub_020da294(9);
        return;
    }
    switch (cb->state) {
    case 10:
        if (g_021F81E0.connectMode == 3) {
            if (g_021F81E0.sysState == 6) {
                return;
            }
            if (g_021F81E0.sysState == 4) {
                if (sub_020db23c() != 0) {
                    return;
                }
                if (g_021F81E0.logPrint != NULL) {
                    g_021F81E0.logPrint(g_arm9_0212F698);
                }
                sub_020dbc10();
                return;
            }
        } else if (g_021F81E0.connectMode == 5) {
            /* parent and child 1; named because the ROM loads the 3 before the 13 (: here and in 0x020DA6C4
             * only */
            u16 aidBitmap = 3;
            s32 result = sub_02012f44(g_arm9_021F8DA0, 13, aidBitmap, 0x70, 1);

            if (result != 0) {
                sub_020da2f8(result);
                sub_020dbc10();
                return;
            }
            if (g_021F81E0.logPrint != NULL) {
                g_021F81E0.logPrint(g_arm9_0212F6C0);
            }
            sub_020da294(5);
            return;
        }
        sub_020da294(4);
        return;
    case 12:
        break;
    case 13:
        break;
    case 11:
    default:
        if (g_021F81E0.logPrint != NULL) {
            g_021F81E0.logPrint(g_arm9_0212F6F4, cb->state);
        }
        break;
    }
}
