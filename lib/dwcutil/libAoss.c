/* libAoss.c (ov03, 0x02233834): AOSS setup for the Wi-Fi setup screen (libaoss.c of Nintendo's DWC utility): asks the access point for its keys.
 * Our own C. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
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
s32 AOSSi_Init(Ov03Aoss *param); /* AOSSi_Init */
s32 AOSSi_EndLocal(void); /* AOSSi_EndLocal */
s32 AOSSi_InitLocal(void *(*alloc)(u32 size), void (*free)(void *p)); /* AOSSi_InitLocal */

/* 0x0224FC14 */
const char libaoss_NAME[] = "NINTENDO-DS";
/* 0x02253A44 */
u8 libaoss_Success; /* the setup has succeeded */
/* 0x02253A48 */
Ov03Aoss *libaoss_AossInfo;

void aossFree(void *p);
void *aossAlloc(u32 size);

/* 0x0223391C DWCi_AOSSlInit */
void DWCi_AOSSlInit(void)
{
    Ov03AossProduct client;

    libaoss_AossInfo = DWCi_HEAPlAllocEx(sizeof(Ov03Aoss), 4);
    libaoss_Success = FALSE;
    MIi_CpuClear16(0, &client, sizeof(client));
    client.dataType = 0x50;
    client.dataLen = sizeof(libaoss_NAME);
    MI_CpuCopy8(libaoss_NAME, client.productName, sizeof(libaoss_NAME));
    libaoss_AossInfo->supportSecurity = 3; /* WEP with 40 or 104 bits */
    libaoss_AossInfo->productInfo = client;
    libaoss_AossInfo->retryCountScan = 1;
    libaoss_AossInfo->retryIntervalScan = -1;
    libaoss_AossInfo->retryCountComu = 1;
    libaoss_AossInfo->retryIntervalComu = -1;
    libaoss_AossInfo->selectInterval = -1;
    OS_GetMacAddress(libaoss_AossInfo->macAddress);
    if (AOSSi_InitLocal(aossAlloc, aossFree) != 0) {
        OS_Terminate();
    }
}

/* 0x022338C0 DWCi_AOSSlEnd */
void DWCi_AOSSlEnd(BOOL saveKeys)
{
    AOSSi_EndLocal();
    if (saveKeys && libaoss_AossInfo->result == 0 && libaoss_Success == TRUE) {
        DWCi_SETTINGlSetAoss(libaoss_AossInfo->secureInfo);
    }
    DWCi_HEAPlFree_(&libaoss_AossInfo);
}

/* 0x02233850 DWCi_AOSSlStart: 1 = done, 0 = failed but worth another try, 2 = failed */
s32 DWCi_AOSSlStart(void)
{
    u8 result;

    if (AOSSi_Init(libaoss_AossInfo) == 0) {
        libaoss_Success = TRUE;
        return 1;
    }
    result = libaoss_AossInfo->result;
    if (result == 1 || result == 3 || result == 4 || result == 5) {
        return 0;
    }
    return 2;
}

/* 0x02233840 aossAlloc */
void *aossAlloc(u32 size)
{
    return DWCi_HEAPlAlloc(size, 32);
}

/* 0x02233834 aossFree */
void aossFree(void *p)
{
    DWCi_HEAPlFree2(p);
}
