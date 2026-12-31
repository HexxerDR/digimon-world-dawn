/* ov03_02245a1c: the search for the Nintendo Wi-Fi USB Connector of the Wi-Fi setup screen (usbap.c of Nintendo's DWC utility): a
 * scan for access points whose SSID starts with NWCUSBAP. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_h.h"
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
    u8 unk1B87[0x1ba0 - 0x1b87];
} Ov03UsbScan;

const u8 data_0225013C[6] = { 0 }; /* the BSSID of an unused entry */
const u8 data_02250144[] = "NWCUSBAP";
/* every channel, any BSSID, SSIDs that start with 8 given bytes */
const Ov03ScanExParam data_02250150 = { 0, 0x400, 0x3fff, 0, { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff }, 2, 0x20, { 0 }, 8 };
Ov03UsbScan *data_02253B60;

void func_ov03_02245A1C(Ov03Task *task, void *arg);
void func_ov03_02245B68(const Ov03StartScanExCallback *cb);
void func_ov03_02245CA0(const Ov03StartScanExCallback *cb);
void func_ov03_02245E3C(void *arg);
BOOL func_ov03_02245FF8(void);

/* 0x02246038 DWCi_USBAPlBegin */
BOOL func_ov03_02246038(Ov03UsbCallback callback)
{
    Ov03OwnerInfo info;
    Ov03UsbScan *scan;

    scan = func_ov03_0224BB24(sizeof(Ov03UsbScan), 0x20);
    data_02253B60 = scan;
    scan->callback = callback;
    scan = data_02253B60;
    scan->startTick = sub_02006490();
    if (sub_02011c38(scan, func_ov03_02245E3C, 3) != 2) {
        goto cleanup;
    }
    do {
        sub_02011350(&data_02253B60->status);
    } while (data_02253B60->status.state != 2);
    data_02253B60->param = data_02250150;
    data_02253B60->param.scanBuf = (Ov03BssDesc *)data_02253B60->scanBuffer;
    data_02253B60->param.maxChannelTime = sub_02010ed0();
    sub_02006d84(&info);
    sub_020075bc(data_02250144, data_02253B60->param.ssid, 8);
    data_02253B60->param.ssid[9] = 1;
    sub_020075bc(info.nickName, &data_02253B60->param.ssid[12], info.nickNameLength * 2);
    if (func_ov03_02245FF8() == 0) {
        goto cleanup;
    }
    data_02253B60->task = func_ov03_0224CD08(0, func_ov03_02245A1C, 0, 0x78);
    return 1;
cleanup:
    func_ov03_0224BAD4(&data_02253B60);
    return 0;
}

/* 0x02245FF8 startScan */
BOOL func_ov03_02245FF8(void)
{
    return sub_02011710(func_ov03_02245E3C, &data_02253B60->param) == 2;
}

/* 0x02245F00 DWCi_USBAPlEnd */
BOOL func_ov03_02245F00(void)
{
    data_02253B60->stopping = 1;
    sub_02011350(&data_02253B60->status);
    if (data_02253B60->status.state != 2) {
        if (sub_02011bf8(func_ov03_02245E3C) != 2) {
            return 0;
        }
        do {
            sub_02011350(&data_02253B60->status);
        } while (data_02253B60->status.state != 2);
    }
    if (sub_02011bb0(func_ov03_02245E3C) != 2) {
        return 0;
    }
    if (data_02253B60->task != 0) {
        func_ov03_0224CC48(0, data_02253B60->task);
    }
    while (data_02253B60->stopping != 2) {
    }
    func_ov03_0224BAD4(&data_02253B60);
    return 1;
}

/* 0x02245EE8 DWCi_USBAPlSetCallback */
void func_ov03_02245EE8(Ov03UsbCallback callback)
{
    data_02253B60->callback = callback;
}

/* 0x02245E3C cbWm: the wireless calls it; the scan is started again after each channel */
void func_ov03_02245E3C(void *arg)
{
    Ov03StartScanExCallback *cb = arg;

    if (cb->errcode != 0) {
        return;
    }
    if (data_02253B60->stopping != 0) {
        if (cb->apiid == 2) { /* WM_APIID_END */
            data_02253B60->stopping = 2;
        }
        return;
    }
    if (cb->apiid != 0x26) { /* WM_APIID_START_SCAN_EX */
        return;
    }
    switch (cb->state) {
    case 5: /* WM_STATECODE_PARENT_FOUND */
        if (data_02253B60->listed != 0) {
            func_ov03_02245B68(cb);
        } else {
            func_ov03_02245CA0(cb);
        }
        func_ov03_02245FF8();
        return;
    case 4: /* WM_STATECODE_PARENT_NOT_FOUND */
        func_ov03_02245FF8();
        return;
    default:
        sub_02006fdc();
    }
}

/* 0x02245CA0 scanFirst: keeps the connectors found; the result comes at once when one that did not take the console starts to */
void func_ov03_02245CA0(const Ov03StartScanExCallback *cb)
{
    s32 i;
    Ov03BssDesc *desc;
    s32 j;
    Ov03UsbConnector *cn; /* walks the connectors, as in the matched twin 0x02245B68 (add r8, r8, #7 at fn+0xf0) */
    Ov03UsbScan *scan;

    for (i = 0; i < cb->bssDescCount; i++) {
        desc = cb->bssDesc[i];
        sub_02005cac(desc, sizeof(Ov03BssDesc));
        if (sub_0201a1c0(desc->ssid, data_02250144, 8) == 0) {
            scan = data_02253B60;
            for (j = 0, cn = scan->connectors; j < USB_CONNECTORS; cn++, j++) {
                if (sub_0201a1c0(desc->bssid, cn->bssid, 6) == 0) {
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

/* 0x02245B68 scanWait: a connector that did not take the console and now does is the result */
void func_ov03_02245B68(const Ov03StartScanExCallback *cb)
{
    Ov03BssDesc *desc;
    s32 i;
    s32 count;
    s32 j;
    Ov03UsbConnector *cn;
    Ov03UsbScan *scan;

    if (data_02253B60->pending) {
        if (data_02253B60->callback != 0) {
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
            for (j = 0, cn = scan->connectors; j < USB_CONNECTORS; j++, cn++) {
                if (sub_0201a1c0(desc->bssid, cn->bssid, 6) == 0) {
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
void func_ov03_02245A1C(Ov03Task *task, void *arg)
{
    Ov03UsbScan *scan;
    unsigned long long now = sub_02006490();
    s32 i;
    BOOL ready, notReady;

    scan = data_02253B60;
    if (now >= scan->startTick + 0x17f898) {
        notReady = 0;
        ready = 0;
        for (i = 0; i < USB_CONNECTORS; i++) {
            if (sub_0201a1c0(scan->connectors[i].bssid, data_0225013C, 6) != 0) {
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
        data_02253B60->task = 0;
        data_02253B60->listed = 1;
        func_ov03_0224CC54(0, task);
    }
}
