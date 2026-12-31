#include "types.h"

// dwcutilui usbap.c: scanWait (name in pokediamond's asm: ov13_02235024)

typedef struct {
    u16 length;
    u16 rssi;
    u8 bssid[6];
    u16 ssidLength;
    u8 ssid[32];
} WMBssDesc_;

typedef struct {
    u8 pad0[0xe];
    u16 bssDescCount;
    WMBssDesc_ *bssDesc[16];
} WMStartScanExCallback_;

typedef struct {
    u8 bssid[6];
    u8 ready;
} UsbConnector_;

typedef struct {
    u8 pad0[0xf00];
    u8 scanBuffer[0x400];
    UsbConnector_ connectors[0x10]; /* 0x1300 */
    void (*callback)(s32); /* 0x1370 */
    u8 pad1374[0x1b85 - 0x1374];
    u8 pending; /* 0x1b85 */
} UsbScan_;

void sub_02005cac(void *, s32);
s32 sub_0201a1c0(const void *, const void *, s32);

extern UsbScan_ *data_02253B60;
extern u8 data_02250144[];

void func_ov03_02245B68(const WMStartScanExCallback_ *cb)
{
    WMBssDesc_ *desc;
    int i;
    int count;
    s32 j;
    UsbConnector_ *cn; /* fo156: explicit connector pointer IV declared before scan */
    UsbScan_ *scan;

    if (data_02253B60->pending) {
        if (data_02253B60->callback != NULL) {
            data_02253B60->callback(data_02253B60->pending);
        }
        return;
    }
    sub_02005cac(data_02253B60->scanBuffer, sizeof(data_02253B60->scanBuffer));
    i = 0;
    count = cb->bssDescCount;
    if (count <= 0) {
        return;
    }
    scan = data_02253B60;
    do {
        desc = cb->bssDesc[i];

        if (sub_0201a1c0(desc->ssid, data_02250144, 8) == 0 && (desc->ssid[9] & 1)) {
            for (j = 0, cn = scan->connectors; j < 0x10; j++, cn++) {
                if (sub_0201a1c0(desc->bssid, cn->bssid, 6) == 0) {
                    if (!scan->connectors[j].ready) {
                        if (scan->callback != NULL) {
                            scan->callback(1);
                            return;
                        }
                        scan->pending = 1;
                        return;
                    }
                    break;
                }
            }
        }
        i++;
    } while (i < count);
}
