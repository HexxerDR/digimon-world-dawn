#include "types.h"

// taskFirst (DWC utility usbap.c; pokebw2 template): the result of the first USB connector scan

typedef unsigned long long OSTick;

typedef struct {
    u8 bssid[6];
    u8 ready;
} DWCUtilUsbConnector;

typedef struct {
    u8 pad[0x1300];
    DWCUtilUsbConnector connectors[16];     // 0x1300
    void (*callback)(s32);                  // 0x1370
    u8 pad1374[0x1b78 - 0x1374];
    OSTick startTick;                       // 0x1b78
    void *task;                             // 0x1b80
    u8 pad1b84[2];
    u8 listed;                              // 0x1b86
} DWCUtilUsbScan;

OSTick func_02006490(void);
s32 sub_0201a1c0(const void *, const void *, u32);
void sub_0224cc54(s32, void *);

extern DWCUtilUsbScan *data_02253B60;
extern u8 data_0225013C[];

void func_ov03_02245A1C(void *task)
{
    DWCUtilUsbScan *scan;
    OSTick now = func_02006490();
    s32 i;
    BOOL ready, notReady;

    scan = data_02253B60;
    if (now >= scan->startTick + 0x17f898) {
        notReady = FALSE;
        ready = FALSE;

        for (i = 0; i < 16; i++) {
            if (sub_0201a1c0(scan->connectors[i].bssid, data_0225013C, 6) != 0) {
                if (scan->connectors[i].ready) {
                    ready = TRUE;
                } else {
                    notReady = TRUE;
                }
            }
        }
        if (ready && notReady) {
            if (scan->callback != NULL) {
                scan->callback(2);
            }
        } else if (ready) {
            if (scan->callback != NULL) {
                scan->callback(1);
            }
        } else if (!notReady) {
            if (scan->callback != NULL) {
                scan->callback(0);
            }
        }
        data_02253B60->task = NULL;
        data_02253B60->listed = TRUE;
        sub_0224cc54(0, task);
    }
}
