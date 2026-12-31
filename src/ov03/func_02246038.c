#include "types.h"

/* newer-version name: DWCi_USBAPlBegin (dwcutilui usbap.c) */

typedef unsigned long long u64;

typedef struct {
    void *scanBuf;
    u32 w1;
    u16 maxChannelTime;
    u16 ha;
    u32 w3;
    u32 w4;
    u8 ssid[0x30];
} ScanParam; /* 0x44 bytes */

typedef struct {
    u8 pad0[0xf00];
    u8 scanBuffer[0x470];
    s32 callback;          /* 0x1370 */
    ScanParam param;       /* 0x1374 */
    u16 status;            /* 0x13b8 */
    u8 pad13ba[0x1b78 - 0x13ba];
    u64 startTick;         /* 0x1b78 */
    s32 task;              /* 0x1b80 */
} UsbScan;

extern UsbScan *data_02253B60;
extern u8 data_02245E3C[];
extern u8 data_02250144[];
extern ScanParam data_02250150;

void *sub_0224bb24(s32, s32);
u64 func_02006490(void);
s32 sub_02011c38(void *, void *, s32);
void sub_02011350(void *);
s32 sub_02010ed0(void);
void sub_02006d84(void *);
void sub_020075bc(void *, void *, s32);
s32 sub_02245ff8(void);
s32 sub_0224cd08(s32, void *, s32, s32);
void func_0224BAD4(void *);
void func_ov03_02245A1C(s32 arg);

s32 func_ov03_02246038(s32 a0)
{
    u8 loc[0x54];
    UsbScan *base;

    base = sub_0224bb24(0x1ba0, 0x20);
    data_02253B60 = base;
    base->callback = a0;
    base = data_02253B60;
    base->startTick = func_02006490();
    if (sub_02011c38(base, data_02245E3C, 3) != 2) {
        goto cleanup;
    }
    do {
        sub_02011350(&data_02253B60->status);
    } while (data_02253B60->status != 2);
    data_02253B60->param = data_02250150;
    data_02253B60->param.scanBuf = data_02253B60->scanBuffer;
    data_02253B60->param.maxChannelTime = (u16)sub_02010ed0();
    sub_02006d84(loc);
    sub_020075bc(data_02250144, data_02253B60->param.ssid, 8);
    data_02253B60->param.ssid[9] = 1;
    sub_020075bc(loc + 4, &data_02253B60->param.ssid[12], *(u16 *)(loc + 0x18) * 2);
    if (sub_02245ff8() == 0) {
        goto cleanup;
    }
    data_02253B60->task = sub_0224cd08(0, (void *)func_ov03_02245A1C, 0, 0x78);
    return 1;

cleanup:
    func_0224BAD4(&data_02253B60);
    return 0;
}


