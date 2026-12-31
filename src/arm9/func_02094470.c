#include "types.h"

// DWCi_AC_FindKnownSsid (NitroDWC ap_connect_control.c)
typedef struct {
    u8 pad[0xa];
    u16 ssidLength;
    u8 ssid[0x20];
    u8 pad2[0xc0 - 0x2c];
} ApBss;

typedef struct {
    u8 unk0;
    u8 index;
    u8 rssi;
    u8 channel;
} ApStatus;

typedef struct {
    u8 pad[0x444];
    ApStatus ap[11];
    ApBss bss[11];
    u8 pad2[0xd12 - 0x470 - 11 * 0xc0];
    u8 numAps;
} ApConnectWork;

extern s32 sub_02094598(ApBss *ap);
extern s32 func_arm9_0201DDD4(u8 *a, u8 *b, s32 c);

s32 func_arm9_02094470(ApBss *ap, ApConnectWork *w) {
    s32 i;
    u8 n;
    u16 len;
    if (ap->ssidLength == 0x20) {
        s32 r = sub_02094598(ap);
        if (r > 0) {
            return r;
        }
    }
    n = w->numAps;
    i = 0;
    if (i < n) {
        len = ap->ssidLength;
        do {
            /* The local is a guess: without it neither this ROM nor Digimon World DS (0x020FC51C) comes out,
               with it both do. A (u16) cast on the compared length gives the same bytes in both. */
            s32 bssLen = w->bss[i].ssidLength;
            if (len == bssLen &&func_arm9_0201DDD4(ap->ssid, w->bss[i].ssid, len) == 0) {
                return w->ap[i].index;
            }
            i++;
        } while (i < n);
    }
    return -1;
}

