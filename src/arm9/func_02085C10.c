#include "types.h"

extern u32 g_arm9_021F3470;
extern u32 g_arm9_021F349C;
extern u32 g_arm9_021F3488;

void func_02087658(void);
void func_020876FC(void);
void func_0208768C(s32 a, s32 b, u32 c);
u32 func_0208615C(u32 mode);
u32 func_02085D9C(u32 a, u32 b);
void func_02087638(void);

/* dhcp_request_server (NitroWiFi CPS, cps_dhcp.c) */
s32 func_arm9_02085C10(s32 *timer, s32 mode)
{
    s32 result, i;
    u32 retry;
    func_02087658();
    func_020876FC();
    if (mode == 1) {
        func_0208768C(0x44, 0x43, g_arm9_021F3470);
    } else {
        func_0208768C(0x44, 0x43, -1);
    }
    for (i = 0; i < 4; i++) {
        result = func_02085D9C(func_0208615C(mode), i);
        if (result) {
            break;
        }
    }
    func_02087638();
    if (result == 2) {
        *timer = g_arm9_021F349C >> 1;
        g_arm9_021F3488 = (g_arm9_021F349C * 3) >> 3;
        return TRUE;
    }
    retry = g_arm9_021F3488 >> 1;
    g_arm9_021F3488 = retry;
    *timer = retry;
    switch (mode) {
    case 1:
        if (retry < 60) {
            *timer = 1;
            g_arm9_021F3488 = g_arm9_021F349C >> 3;
        }
        break;
    case 2:
        if (retry < 60) {
            *timer = 1;
        }
        break;
    }
    return FALSE;
}