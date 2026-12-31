#include "types.h"

/* DWC dwc_connectinet.c (libref ntrtwl): DWC_ProcessInet */
typedef struct {
    volatile s32 ac_state;
    u16 state;
    u16 online;
    u16 dmaNo;
    u16 powerMode;
} DWCInetControl;

extern DWCInetControl *g_arm9_021F50BC;

s32 func_02093F08(void);
s32 func_02083C74(void);

void func_arm9_0209BD70(void)
{
    if (g_arm9_021F50BC == NULL) {
        return;
    }
    if (g_arm9_021F50BC->state == 2) {
        g_arm9_021F50BC->ac_state = func_02093F08();
        return;
    }
    if (g_arm9_021F50BC->state != 4) {
        return;
    }
    if (g_arm9_021F50BC->online == 0) {
        return;
    }
    if (func_02083C74() == 9) {
        return;
    }
    g_arm9_021F50BC->online = 0;
    g_arm9_021F50BC->state = 6;
}
