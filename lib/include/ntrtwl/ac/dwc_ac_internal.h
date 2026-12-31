#ifndef DWC_AC_INTERNAL_H_
#define DWC_AC_INTERNAL_H_

/* The automatic connection of the DWC library (NitroDWC, ac): its two blocks of memory and the functions that its files share.
 * Our own header: ntrtwl has none. Names after pokebw2, lib/dwc/include/dwc/ac.h (the DSi version, which has more fields); the layout
 * of this older version after the ROM and after hgss, lib/include/dwc/ap_connect_internal.h.
 * changed copy of lib/include/ntrtwl/ac/dwc_ac_internal.h: ACHOLD has 0x18 bytes (DWC_AC_Create 02093FF8, 02094008), without the
 * spot information; DWC_AC_WORK_WCM; the functions of the files dwc_ac.c to dwc_ac_result.c. */
#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac.h>
#include <auth/dwc_netcheck.h>
#include <bm/dwc_backup.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the blocks that DWCi_AC_GetMemPtr gives out */
#define DWC_AC_WORK_MAIN        0x01
#define DWC_AC_WORK_WCM         0x02
#define DWC_AC_WORK_SOC_CONFIG  0x04
#define DWC_AC_WORK_MEMFUNCS    0x08
#define DWC_AC_WORK_SEARCH      0x10

#define DWC_AC_TARGET_MAX       9
#define DWC_AC_CANDIDATE_MAX    10

/* 0x18 bytes */
typedef struct ACHOLD {
    void * (*alloc)(u32 name, s32 size);
    void (*free)(u32 name, void * ptr, s32 size);
    u8 allocState;
    u8 phase;
    u8 phaseError;
    u8 findAP;
    s32 error;
    s32 errorTest;
    u8 endState;
    u8 endType;
    u8 endSequence;
    u8 type;
} ACHOLD;

/* an SSID that the search looks for */
typedef struct ACSL {
    u8 find : 4;
    u8 duplicate : 4;
    u8 type;
    u8 unk_02;
    u8 length;
    u8 ssid[32];
} ACSL;

/* an access point that the search found */
typedef struct ACFL {
    u8 state;
    u8 type;
    u8 rssi;
    u8 channel : 7;
    u8 find : 1;
} ACFL;

/* 0xD18 bytes */
typedef struct ACWORK {
    DWCMemPage userInfo[3];
    ACSL searchList[DWC_AC_TARGET_MAX];         /* 0x300 */
    ACFL findList[DWC_AC_CANDIDATE_MAX + 1];    /* 0x444 */
    WMBssDesc bssDesc[DWC_AC_CANDIDATE_MAX + 1];/* 0x470 */
    u64 timeOut;                                /* 0xCB0 */
    WCMWepDesc wepKey;                          /* 0xCB8 */
    u8 dmaNo;                                   /* 0xD0A */
    u8 radioOn : 2;                             /* 0xD0B */
    u8 sharedKey : 2;
    u8 round : 4;
    u8 mode : 4;                                /* 0xD0C */
    u8 skipConnectionTest : 2;
    u8 sameSsid : 2;
    u8 connectApType;                           /* 0xD0D */
    u8 resumeState;
    u8 searchListNo;
    u8 searchListNum;                           /* 0xD10 */
    s8 tag;
    u8 candidateCount;
    u8 connectNo;
    u8 failureReason;                           /* 0xD14 */
    u8 attempts;
    u16 stealthChannel;
} ACWORK;

/* dwc_ac.c */
void * DWCi_AC_GetMemPtr(u32 flag);
u8 DWCi_AC_GetPhase(void);
void DWCi_AC_SetError(s32 error);
s32 DWCi_AC_GetError(void);
void DWCi_AC_SetApType(u8 id);
u8 DWCi_ConvConnectAPType(u8 id);
void DWCi_AC_InsertApInfo(int index, const void * setting);

/* dwc_ac_wcm.c */
int DWCi_AC_CheckNintendoSSID(const WMBssDesc * bss);
void DWCi_AC_CallBackWCM(WCMNotice * notice);

/* dwc_ac_connect.c */
u8 DWCi_AC_ConnectAP(void);

/* dwc_ac_cleanup.c */
BOOL DWCi_AC_CloseNetwork(u8 * state);

/* dwc_ac_result.c */
u8 DWCi_AC_Error(void);
s32 DWCi_AC_GetResult(void);

/* dwc_ac_aplist.c */
BOOL DWCi_AC_MakeSearchList(u32 step);
int DWCi_AC_CheckFreespot(const WMBssDesc * bss);

/* dwc_ac_search.c */
u8 DWCi_AC_ConnectRetryAP(void);
u8 DWCi_AC_SearchAP(void);
void DWCi_AC_SetStealthChannel(u32 channel);
void DWCi_AC_SearchReStart(u8 state);

/* dwc_ac_soc.c */
u8 DWCi_AC_Start(void);
u8 DWCi_AC_ConnectTest(void);

#ifdef __cplusplus
}
#endif

#endif
