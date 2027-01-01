/* usbap.c (ov03, 0x02245A1C): the search for the Nintendo Wi-Fi USB Connector of the Wi-Fi setup screen (usbap.c of Nintendo's DWC utility): a
 * scan for access points whose SSID starts with NWCUSBAP. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define USB_CONNECTORS 16

/* a connector that the scan found; ready: it takes the console (bit 0 of the tenth byte of its SSID) */
typedef struct {
    u8 bssid[6];
    u8 ready;
} Ov03UsbConnector;

typedef struct {
    u8 wmBuffer[0xf00];
    u8 scanBuffer[0x400]; /* 0x0f00 */
    Ov03UsbConnector connectors[USB_CONNECTORS]; /* 0x1300 */
    Ov03UsbCallback callback; /* 0x1370 */
    Ov03ScanExParam param; /* 0x1374 */
    Ov03WmStatus status; /* 0x13b8 */
    unsigned long long startTick; /* 0x1b78 */
    Ov03Task *task; /* 0x1b80: gives the result of the first scan */
    volatile u8 stopping; /* 0x1b84: 1 while the wireless is stopped, 2 when WM_End is done. volatile: 02245F00 waits in a loop for the
                           * value that the callback 02245E3C sets */
    u8 pending; /* 0x1b85: a result found while there was no callback */
    u8 listed; /* 0x1b86: the first scan has given its result */
    u8 pad1B87[0x1ba0 - 0x1b87];
} Ov03UsbScan;

/* 0x0225013C */
const u8 usbap_ESSID_EMPTY[6] = { 0 }; /* the BSSID of an unused entry */
/* 0x02250144 */
const u8 USBAP_SSID[] = "NWCUSBAP";
/* every channel, any BSSID, SSIDs that start with 8 given bytes */
/* 0x02250150 */
const Ov03ScanExParam usbap_SCAN_PRM = { 0, 0x400, 0x3fff, 0, { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff }, 2, 0x20, { 0 }, 8 };
/* 0x02253B60 */
Ov03UsbScan *MemUsb;

void taskFirst(Ov03Task *task, void *arg);
void scanWait(const Ov03StartScanExCallback *cb);
void scanFirst(const Ov03StartScanExCallback *cb);
void cbWm(void *arg);
BOOL usbap_startScan(void);

/* 0x02246038 DWCi_USBAPlBegin */
BOOL DWCi_USBAPlBegin(Ov03UsbCallback callback)
{
    Ov03OwnerInfo info;
    Ov03UsbScan *scan;

    scan = DWCi_HEAPlAllocEx(sizeof(Ov03UsbScan), 0x20);
    MemUsb = scan;
    scan->callback = callback;
    scan = MemUsb;
    scan->startTick = OS_GetTick();
    if (WM_Initialize(scan, cbWm, 3) != 2) {
        goto cleanup;
    }
    do {
        WM_ReadStatus(&MemUsb->status);
    } while (MemUsb->status.state != 2);
    MemUsb->param = usbap_SCAN_PRM;
    MemUsb->param.scanBuf = (Ov03BssDesc *)MemUsb->scanBuffer;
    MemUsb->param.maxChannelTime = WM_GetDispersionScanPeriod();
    OS_GetOwnerInfo(&info);
    MI_CpuCopy8(USBAP_SSID, MemUsb->param.ssid, 8);
    MemUsb->param.ssid[9] = 1;
    MI_CpuCopy8(info.nickName, &MemUsb->param.ssid[12], info.nickNameLength * 2);
    if (usbap_startScan() == 0) {
        goto cleanup;
    }
    MemUsb->task = DWCi_TSKlForm(0, taskFirst, 0, 0x78);
    return 1;
cleanup:
    DWCi_HEAPlFree_(&MemUsb);
    return 0;
}

/* 0x02245FF8 startScan */
BOOL usbap_startScan(void)
{
    return WM_StartScanEx(cbWm, &MemUsb->param) == 2;
}

/* 0x02245F00 DWCi_USBAPlEnd */
BOOL DWCi_USBAPlEnd(void)
{
    MemUsb->stopping = 1;
    WM_ReadStatus(&MemUsb->status);
    if (MemUsb->status.state != 2) {
        if (WM_Reset(cbWm) != 2) {
            return 0;
        }
        do {
            WM_ReadStatus(&MemUsb->status);
        } while (MemUsb->status.state != 2);
    }
    if (WM_End(cbWm) != 2) {
        return 0;
    }
    if (MemUsb->task != 0) {
        DWCi_TSKlDeleteEx(0, MemUsb->task);
    }
    while (MemUsb->stopping != 2) {
    }
    DWCi_HEAPlFree_(&MemUsb);
    return 1;
}

/* 0x02245EE8 DWCi_USBAPlSetCallback */
void DWCi_USBAPlSetCallback(Ov03UsbCallback callback)
{
    MemUsb->callback = callback;
}

/* 0x02245E3C cbWm: the wireless calls it; the scan is started again after each channel */
void cbWm(void *arg)
{
    Ov03StartScanExCallback *cb = arg;

    if (cb->errcode != 0) {
        return;
    }
    if (MemUsb->stopping != 0) {
        if (cb->apiid == 2) { /* WM_APIID_END */
            MemUsb->stopping = 2;
        }
        return;
    }
    if (cb->apiid != 0x26) { /* WM_APIID_START_SCAN_EX */
        return;
    }
    switch (cb->state) {
    case 5: /* WM_STATECODE_PARENT_FOUND */
        if (MemUsb->listed != 0) {
            scanWait(cb);
        } else {
            scanFirst(cb);
        }
        usbap_startScan();
        return;
    case 4: /* WM_STATECODE_PARENT_NOT_FOUND */
        usbap_startScan();
        return;
    default:
        OS_Terminate();
    }
}

/* 0x02245CA0 scanFirst: keeps the connectors found; the result comes at once when one that did not take the console starts to */
void scanFirst(const Ov03StartScanExCallback *cb)
{
    s32 i;
    Ov03BssDesc *desc;
    s32 j;
    Ov03UsbConnector *cn; /* walks the connectors, as in the matched twin 0x02245B68 (add r8, r8, #7 at fn+0xf0) */
    Ov03UsbScan *scan;

    for (i = 0; i < cb->bssDescCount; i++) {
        desc = cb->bssDesc[i];
        DC_InvalidateRange(desc, sizeof(Ov03BssDesc));
        if (memcmp(desc->ssid, USBAP_SSID, 8) == 0) {
            scan = MemUsb;
            for (j = 0, cn = scan->connectors; j < USB_CONNECTORS; cn++, j++) {
                if (memcmp(desc->bssid, cn->bssid, 6) == 0) {
                    if (!scan->connectors[j].ready && (desc->ssid[9] & 1)) {
                        if (scan->callback == 0) {
                            return;
                        }
                        scan->callback(OV03_USB_FOUND);
                        return;
                    }
                    goto next;
                }
            }
            for (j = 0, cn = scan->connectors; j < USB_CONNECTORS; cn++, j++) {
                if (memcmp(cn->bssid, usbap_ESSID_EMPTY, 6) == 0) {
                    MI_CpuCopy8(desc->bssid, scan->connectors[j].bssid, 6);
                    MemUsb->connectors[j].ready = (desc->ssid[9] & 1) != 0;
                    break;
                }
            }
        }
    next:;
    }
}

/* 0x02245B68 scanWait: a connector that did not take the console and now does is the result */
void scanWait(const Ov03StartScanExCallback *cb)
{
    Ov03BssDesc *desc;
    s32 i;
    s32 count;
    s32 j;
    Ov03UsbConnector *cn;
    Ov03UsbScan *scan;

    if (MemUsb->pending) {
        if (MemUsb->callback != 0) {
            MemUsb->callback(MemUsb->pending);
        }
        return;
    }
    DC_InvalidateRange(MemUsb->scanBuffer, sizeof(MemUsb->scanBuffer));
    i = 0;
    count = cb->bssDescCount;
    if (count <= 0) {
        return;
    }
    scan = MemUsb;
    do {
        desc = cb->bssDesc[i];
        if (memcmp(desc->ssid, USBAP_SSID, 8) == 0 && (desc->ssid[9] & 1)) {
            for (j = 0, cn = scan->connectors; j < USB_CONNECTORS; j++, cn++) {
                if (memcmp(desc->bssid, cn->bssid, 6) == 0) {
                    if (!scan->connectors[j].ready) {
                        if (scan->callback != 0) {
                            scan->callback(OV03_USB_FOUND);
                            return;
                        }
                        scan->pending = OV03_USB_FOUND;
                        return;
                    }
                    break;
                }
            }
        }
        i++;
    } while (i < count);
}

/* 0x02245A1C taskFirst: the result of the first scan, when it has run for three seconds */
void taskFirst(Ov03Task *task, void *arg)
{
    Ov03UsbScan *scan;
    unsigned long long now = OS_GetTick();
    s32 i;
    BOOL ready, notReady;

    scan = MemUsb;
    if (now >= scan->startTick + 0x17f898) {
        notReady = 0;
        ready = 0;
        for (i = 0; i < USB_CONNECTORS; i++) {
            if (memcmp(scan->connectors[i].bssid, usbap_ESSID_EMPTY, 6) != 0) {
                if (scan->connectors[i].ready) {
                    ready = 1;
                } else {
                    notReady = 1;
                }
            }
        }
        if (ready && notReady) {
            if (scan->callback != 0) {
                scan->callback(OV03_USB_SEVERAL);
            }
        } else if (ready) {
            if (scan->callback != 0) {
                scan->callback(OV03_USB_FOUND);
            }
        } else if (!notReady) {
            if (scan->callback != 0) {
                scan->callback(OV03_USB_NONE);
            }
        }
        MemUsb->task = 0;
        MemUsb->listed = 1;
        DWCi_TSKlDelete(0, task);
    }
}
