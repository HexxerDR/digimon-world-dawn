#include "types.h"

/* scanFirst (DWC utility usbap.c; pokebw2 template) */
typedef struct Connector_02245CA0 {
    u8 bssid[6];
    u8 ready;
} Connector_02245CA0;

typedef struct Scan_02245CA0 {
    u8 pad_0000[0x1300];
    Connector_02245CA0 connectors[16]; /* 0x1300 */
    void (*callback)(s32);             /* 0x1370 */
} Scan_02245CA0;

typedef struct BssDesc_02245CA0 {
    u8 pad_00[4];
    u8 bssid[6];  /* 0x04 */
    u8 pad_0a[2];
    u8 ssid[32];  /* 0x0c */
} BssDesc_02245CA0;

typedef struct ScanCb_02245CA0 {
    u8 pad_00[0xe];
    u16 bssDescCount;               /* 0x0e */
    BssDesc_02245CA0 *bssDesc[1];   /* 0x10 */
} ScanCb_02245CA0;

void sub_02005cac(void *, u32);
s32 sub_0201a1c0(const void *, const void *, u32);
void sub_020075bc(const void *, void *, u32);

extern Scan_02245CA0 *data_02253B60;
extern u8 data_02250144[];
extern u8 data_0225013C[];

void func_ov03_02245CA0(const ScanCb_02245CA0 *cb)
{
    int i;
    BssDesc_02245CA0 *desc;
    int j;
    Connector_02245CA0 *cn; /* walks the connectors, as in the matched twin 0x02245B68 (add r8, r8, #7 at fn+0xf0) */
    Scan_02245CA0 *scan;

    for (i = 0; i < cb->bssDescCount; i++) {
        desc = cb->bssDesc[i];

        sub_02005cac(desc, 0xc0);
        if (sub_0201a1c0(desc->ssid, data_02250144, 8) == 0) {
            scan = data_02253B60;
            for (j = 0, cn = scan->connectors; j < 16; cn++, j++) {
                if (sub_0201a1c0(desc->bssid, cn->bssid, 6) == 0) {
                    if (!scan->connectors[j].ready && (desc->ssid[9] & 1)) {
                        if (scan->callback == NULL) {
                            return;
                        }
                        scan->callback(1);
                        return;
                    }
                    goto next;
                }
            }
            for (j = 0, cn = scan->connectors; j < 16; cn++, j++) {
                if (sub_0201a1c0(cn->bssid, data_0225013C, 6) == 0) {
                    sub_020075bc(desc->bssid, scan->connectors[j].bssid, 6);
                    data_02253B60->connectors[j].ready = (desc->ssid[9] & 1) != 0;
                    break;
                }
            }
        }
    next:;
    }
}