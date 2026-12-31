#include "types.h"

// DWCi_AC_AddFoundAp (NitroDWC ap_connect_control.c)
typedef struct {
    u8 pad[4];
    u8 bssid[6];
} ApBss;

typedef struct {
    u8 bssid[6];
    u8 pad[0xc0 - 6];
} ApEntry;

typedef struct {
    u8 pad[0x474];
    ApEntry bss[10];
    u8 pad2[0xd12 - 0x474 - 10 * 0xc0];
    u8 numAps;
} ApConnectWork;

extern void func_arm9_02094328(u8 a, ApBss *p, s32 c, ApConnectWork *base);
extern void func_arm9_020942A8(s32 idx, ApBss *p, s32 c, ApConnectWork *base);

s32 func_arm9_02094390(s32 x, ApBss *bss, s32 y, ApConnectWork *w) {
    u8 n;
    s32 i;
    s32 idx;
    n = w->numAps;
    idx = -1;
    for (i = 0; i < n; i++) {
        u8 *b = w->bss[i].bssid;
        if (bss->bssid[0] == b[0] && bss->bssid[1] == b[1] && bss->bssid[2] == b[2] && bss->bssid[3] == b[3] && bss->bssid[4] == b[4] && bss->bssid[5] == b[5]) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        func_arm9_02094328((u8)x, bss, y, w);
        idx = 10;
        if (w->numAps < 10) {
            w->numAps++;
        }
    } else {
        func_arm9_020942A8(idx, bss, y, w);
    }
    return idx;
}

