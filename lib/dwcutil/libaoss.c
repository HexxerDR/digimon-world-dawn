/* ov03_02233834: AOSS setup for the Wi-Fi setup screen (libaoss.c of Nintendo's DWC utility): asks the access point for its keys.
 * Our own C. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_h.h"
#include "ov03_util.h"

typedef struct {
    u8 dataType;
    u16 dataLen;
    u8 productName[0x100];
} Ov03AossProduct;

/* the work area of the AOSS library; names from dwcutil/aoss.h of pokebw2 */
typedef struct {
    u16 supportSecurity;
    Ov03AossProduct productInfo;
    u16 retryCountScan; /* 0x106 */
    s16 retryIntervalScan;
    u16 retryCountComu;
    s16 retryIntervalComu;
    s16 selectInterval;
    u8 macAddress[6]; /* 0x110 */
    u8 result; /* 0x116 */
    u8 secureInfo[0x155]; /* 0x117 */
} Ov03Aoss;

/* the AOSS library */
s32 func_ov03_0222A2DC(Ov03Aoss *param); /* AOSSi_Init */
s32 func_ov03_0222A7E0(void); /* AOSSi_EndLocal */
s32 func_ov03_0222A89C(void *(*alloc)(u32 size), void (*free)(void *p)); /* AOSSi_InitLocal */

const char data_0224FC14[] = "NINTENDO-DS";
u8 data_02253A44; /* the setup has succeeded */
Ov03Aoss *data_02253A48;

void func_ov03_02233834(void *p);
void *func_ov03_02233840(u32 size);

/* 0x0223391C DWCi_AOSSlInit */
void func_ov03_0223391C(void)
{
    Ov03AossProduct client;

    data_02253A48 = func_ov03_0224BB24(sizeof(Ov03Aoss), 4);
    data_02253A44 = FALSE;
    sub_02007444(0, &client, sizeof(client));
    client.dataType = 0x50;
    client.dataLen = sizeof(data_0224FC14);
    sub_020075bc(data_0224FC14, client.productName, sizeof(data_0224FC14));
    data_02253A48->supportSecurity = 3; /* WEP with 40 or 104 bits */
    data_02253A48->productInfo = client;
    data_02253A48->retryCountScan = 1;
    data_02253A48->retryIntervalScan = -1;
    data_02253A48->retryCountComu = 1;
    data_02253A48->retryIntervalComu = -1;
    data_02253A48->selectInterval = -1;
    sub_02006e00(data_02253A48->macAddress);
    if (func_ov03_0222A89C(func_ov03_02233840, func_ov03_02233834) != 0) {
        sub_02006fdc();
    }
}

/* 0x022338C0 DWCi_AOSSlEnd */
void func_ov03_022338C0(BOOL saveKeys)
{
    func_ov03_0222A7E0();
    if (saveKeys && data_02253A48->result == 0 && data_02253A44 == TRUE) {
        func_ov03_02244450(data_02253A48->secureInfo);
    }
    func_ov03_0224BAD4(&data_02253A48);
}

/* 0x02233850 DWCi_AOSSlStart: 1 = done, 0 = failed but worth another try, 2 = failed */
s32 func_ov03_02233850(void)
{
    u8 result;

    if (func_ov03_0222A2DC(data_02253A48) == 0) {
        data_02253A44 = TRUE;
        return 1;
    }
    result = data_02253A48->result;
    if (result == 1 || result == 3 || result == 4 || result == 5) {
        return 0;
    }
    return 2;
}

/* 0x02233840 aossAlloc */
void *func_ov03_02233840(u32 size)
{
    return func_ov03_0224BB48(size, 32);
}

/* 0x02233834 aossFree */
void func_ov03_02233834(void *p)
{
    func_ov03_0224BA8C(p);
}
