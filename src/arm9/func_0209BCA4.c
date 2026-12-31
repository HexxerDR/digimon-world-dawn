#include "types.h"

/* DWC dwc_connectinet.c (libref ntrtwl): DWC_GetInetStatus */
typedef struct {
    volatile s32 ac_state;
    u16 state;
    u16 online;
    u16 dmaNo;
    u16 powerMode;
} DWCInetControl;

extern DWCInetControl *g_arm9_021F50BC;

s32 func_02093E70(void);
void func_0209B864(s32 a, u32 b);

s32 func_arm9_0209BCA4(void)
{
    s32 result = 0;
    s32 state;

    if (g_arm9_021F50BC == NULL) {
        return result;
    }
    result = g_arm9_021F50BC->state;
    if (result == 1) {
        return result;
    }
    state = func_02093E70();
    if (state == 5) {
        result = 4;
        g_arm9_021F50BC->state = result;
        g_arm9_021F50BC->online = 1;
    } else if (state < 0) {
        if (state >= -10) {
            func_0209B864(9, (u32)(state - 0x2bc));
            result = 8;
            g_arm9_021F50BC->state = result;
        } else {
            func_0209B864(5, (u32)state);
            result = 7;
            g_arm9_021F50BC->state = result;
        }
    } else {
        result = 2;
    }
    return result;
}
