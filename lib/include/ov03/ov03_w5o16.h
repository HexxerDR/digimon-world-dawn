#ifndef OV03_W5O16_H
#define OV03_W5O16_H
/* Wi-Fi setup screen (ov03, Nintendo's DWC utility): what step.c, usbap.c, window.c, dwc_mov_mbp.c, dwc_mov_wh.c, dwc_moveid.c and
   cell.c to task.c (0x02244E7C to 0x0224CF64) need beyond ov03_util.h. OUR OWN header, not copied: from our
   matched definitions and the ROM. Names in the comments as in pokebw2, lib/dwcutil and lib/dwcutilui (a newer version). */
#include "types.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h" /* usbap.c's callback and prototypes, the settings page */

/* wm.h of the SDK, only the fields that are known here */
typedef struct {
    Ov03BssDesc *scanBuf;
    u16 scanBufSize;
    u16 channelList;
    u16 maxChannelTime; /* 0x08 */
    u8 bssid[6];
    u16 scanType; /* 0x10 */
    u16 ssidLength;
    u8 ssid[0x20]; /* 0x14 */
    u16 ssidMatchLength; /* 0x34 */
    u16 rsv2[7];
} Ov03ScanExParam; /* WMScanExParam */

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdIdAndResult[2];
    u16 state; /* 0x08 */
    u16 channelListAndReserved[2];
    u16 bssDescCount; /* 0x0e */
    Ov03BssDesc *bssDesc[16];
} Ov03StartScanExCallback; /* WMStartScanExCallback */

typedef struct {
    u16 state; /* 2 = idle */
    u8 pad2[0x7be];
} Ov03WmStatus; /* WMStatus */

/* os.h */
typedef struct {
    u8 language;
    u8 favoriteColor;
    u8 birthMonth;
    u8 birthDay;
    u16 nickName[10]; /* 0x04 */
    u16 nickNameLength; /* 0x18 */
    u16 comment[26]; /* 0x1a */
    u16 commentLength;
    u16 pad50[2];
} Ov03OwnerInfo; /* OSOwnerInfo */

/* mb.h of the SDK */
typedef struct {
    u8 favoriteColor : 4;
    u8 playerNo : 4;
    u8 nameLength;
    u16 name[10];
} Ov03MbUser; /* MBUserInfo */

typedef struct {
    const char *romFilePath; /* 0 = the running program */
    const u16 *gameName;
    const u16 *gameIntroduction;
    const char *iconCharPath;
    const char *iconPalettePath;
    u32 ggid; /* 0x14 */
    u8 maxPlayers;
    u8 pad[3];
    u8 userParam[0x20];
} Ov03MbRegistry; /* MBGameRegistry */

typedef struct {
    u16 errcode;
} Ov03MbError; /* MBErrorStatus */

s32 MB_CommResponseRequest(u16 child, s32 answer); /* MB_CommResponseRequest: 0 kick, 1 accept, 2 download, 3 boot; 0 = failed */
s32 MB_CommIsBootable(u16 child); /* MB_CommIsBootable */
const Ov03MbUser *MB_CommGetChildUser(u16 child); /* MB_CommGetChildUser */
void MB_CommSetParentStateCallback(void (*callback)(u16 child, u32 status, void *arg)); /* MB_CommSetParentStateCallback */
s32 MB_RegisterFile(const Ov03MbRegistry *game, const void *buffer); /* MB_RegisterFile */
s32 MB_ReadSegment(void *file, void *buffer, u32 size); /* MB_ReadSegment */
u32 MB_GetSegmentLength(void *file); /* MB_GetSegmentLength */
void MB_DisconnectChild(u16 child); /* MB_DisconnectChild */
void MB_EndToIdle(void); /* MB_End */
s32 MB_StartParentFromIdle(s32 channel); /* MB_StartParent */
s32 MB_SetParentCommParam(s32 sendSize, s32 maxChildren); /* MB_SetParentCommParam */
s32 MB_Init(void *work, const Ov03MbUser *user, u32 ggid, u32 tgid, u32 dma); /* MB_Init */

/* dwc_mov_mbp.c: the parent of a DS Download Play session */
#define OV03_MBP_CHILDREN 1

enum { OV03_MBP_STOP, OV03_MBP_IDLE, OV03_MBP_ENTRY, OV03_MBP_SENDING, OV03_MBP_REBOOTING, OV03_MBP_COMPLETE, OV03_MBP_CANCEL, OV03_MBP_ERROR };
enum { OV03_MBP_BMP_CONNECT, OV03_MBP_BMP_REQUEST, OV03_MBP_BMP_ENTRY, OV03_MBP_BMP_DOWNLOAD, OV03_MBP_BMP_BOOTABLE, OV03_MBP_BMP_REBOOT };

typedef struct {
    Ov03MbUser user;
    u8 mac[6]; /* 0x16 */
    u16 playerNo; /* 0x1c */
} Ov03MbpChild;

/* state: OV03_MBP_...; the others: one bit for each child */
typedef struct {
    u16 state;
    u16 connect;
    u16 request;
    u16 entry;
    u16 download;
    u16 bootable;
    u16 reboot;
} Ov03MbpState;

/* WMStartParentCallback, only the fields that are known here */
typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdIdAndResult[2];
    u16 state; /* 0x08 */
    u8 mac[6]; /* 0x0a */
    u16 aid; /* 0x10 */
} Ov03StartParentCallback;

/* dwc_mov_wh.c: the wireless of the parent */
enum {
    OV03_WH_STOP,
    OV03_WH_IDLE,
    OV03_WH_SCANNING,
    OV03_WH_BUSY,
    OV03_WH_CONNECTED,
    OV03_WH_DATASHARING,
    OV03_WH_KEYSHARING,
    OV03_WH_MEASURECHANNEL,
    OV03_WH_CONNECT_FAIL,
    OV03_WH_ERROR,
    OV03_WH_FATAL
};
/* MP, key sharing or data sharing, as a parent or as a child */
enum { OV03_WH_MP_PARENT, OV03_WH_MP_CHILD, OV03_WH_KS_PARENT, OV03_WH_KS_CHILD, OV03_WH_DS_PARENT, OV03_WH_DS_CHILD };

typedef struct {
    const u16 *userGameInfo;
    u16 userGameInfoLength;
    u16 padding;
    u32 ggid; /* 0x08 */
    u16 tgid;
    u16 entryFlag;
    u16 maxEntry; /* 0x10 */
    u16 multiBootFlag;
    u16 ksFlag;
    u16 csFlag;
    u16 beaconPeriod; /* 0x18 */
    u16 rsv1[12];
    u16 channel; /* 0x32 */
    u16 parentMaxSize;
    u16 childMaxSize;
    u16 rsv[4];
} Ov03ParentParam; /* WMParentParam */

typedef BOOL (*Ov03JudgeAcceptFunc)(Ov03StartParentCallback *cb); /* 0 = the child may not stay */

typedef struct {
    Ov03ParentParam param;
    s32 state; /* 0x40: OV03_WH_... */
    s32 mode; /* 0x44 */
    s32 unusedFlag; /* guess: Initialize sets it to 0 with the sizes and the bitmap, nobody reads it */
    Ov03JudgeAcceptFunc judgeAccept; /* 0x4c */
    u16 aid; /* 0x50 */
    u16 bitmap; /* 0x52: who is connected */
    s32 error; /* 0x54: the first one */
    u32 seed; /* 0x58: of the choice between equally busy channels */
    u16 channel; /* 0x5c */
    u16 minBusy; /* 0x5e: of the channels measured so far */
    u16 bestBitmap; /* 0x60: the channels that are that busy */
    u16 pad62[15];
    u8 wmBuffer[0xf00]; /* 0x80 */
    u16 sendBuffer[0xe0 / 2]; /* 0xf80 */
    u16 receiveBuffer[0x180 / 2]; /* 0x1060 */
    u8 pad11E0[0xc0];
    u32 sendSize; /* 0x12a0 */
    u32 receiveSize;
    u8 pad12A8[0x100];
    s32 unusedReceiver; /* guess: MemInit clears it together with makeWepKey, nobody reads it */
    u16 (*makeWepKey)(u16 *key, const Ov03ParentParam *param); /* 0x13ac: fills the key and gives the mode */
    s32 unusedChildWepKey; /* guess: MemInit clears it behind makeWepKey; the function for a child would stand here; nobody reads it */
    u8 pad13B4[12];
    u16 wepKey[16]; /* 0x13c0 */
    u8 dataSharing[0x820]; /* 0x13e0: WMDataSharingInfo */
    u8 dataSet[0x200]; /* 0x1c00: WMDataSet */
    u8 keySharing[0x820]; /* 0x1e00: WMKeySetBuf; up to the end of the context that 0x02234518 makes (0x1e280) */
} Ov03WhWork;

BOOL DWCi_MOV_WH_End(void); /* DWCi_MOV_WH_End */
void DWCi_MOV_WH_Finalize(void); /* DWCi_MOV_WH_Finalize: back to idle */
void DWCi_MOV_WH_Reset(void); /* DWCi_MOV_WH_Reset */
BOOL DWCi_MOV_WH_StepDS(const void *data); /* DWCi_MOV_WH_StepDS */
u16 *DWCi_MOV_WH_GetSharedDataAdr(u16 aid); /* DWCi_MOV_WH_GetSharedDataAdr */
void DWCi_MOV_WH_SetJudgeAcceptFunc(Ov03JudgeAcceptFunc func); /* DWCi_MOV_WH_SetJudgeAcceptFunc */
BOOL DWCi_MOV_WH_ParentConnect(u16 mode, u16 tgid, u16 channel); /* DWCi_MOV_WH_ParentConnect */
BOOL DWCi_MOV_WH_Initialize(void); /* DWCi_MOV_WH_Initialize */
u16 DWCi_MOV_WH_GetMeasureChannel(void); /* DWCi_MOV_WH_GetMeasureChannel: the channel to use */
BOOL DWCi_MOV_WH_StartMeasureChannel(void); /* DWCi_MOV_WH_StartMeasureChannel */
s32 DWCi_MOV_WH_GetSystemState(void); /* DWCi_MOV_WH_GetSystemState */
u16 DWCi_MOV_WH_GetBitmap(void); /* DWCi_MOV_WH_GetBitmap */
void DWCi_MOV_WH_SetGgid(u32 ggid); /* DWCi_MOV_WH_SetGgid */
void DWCi_MOV_WH_MemInit(Ov03WhWork *work); /* DWCi_MOV_WH_MemInit */

/* dwc_mov_mbp.c */
typedef struct {
    Ov03MbpState state;
    Ov03MbpChild children[OV03_MBP_CHILDREN]; /* 0x0e */
    u8 fileBuf[0x10000]; /* 0x2c: the part of the program that is sent */
    u8 pad1002C[0x14];
    u8 mbWork[0xb100]; /* 0x10040 */
    void *mbWorkp; /* 0x1b140 */
    void *fileBufp;
    u8 pad1B148[0x18];
    Ov03WhWork whWork; /* 0x1b160 */
} Ov03MbpWork;

u16 DWCi_MOV_MBP_GetPlayerNo(const u8 *mac); /* DWCi_MOV_MBP_GetPlayerNo: 0 = not connected */
Ov03MbpChild *DWCi_MOV_MBP_GetChildInfo(u16 child); /* DWCi_MOV_MBP_GetChildInfo */
u16 DWCi_MOV_MBP_GetChildBmp(s32 kind); /* DWCi_MOV_MBP_GetChildBmp: OV03_MBP_BMP_... */
u16 DWCi_MOV_MBP_GetState(void); /* DWCi_MOV_MBP_GetState */
void DWCi_MOV_MBP_Cancel(void); /* DWCi_MOV_MBP_Cancel */
void DWCi_MOV_MBP_StartRebootAll(void); /* DWCi_MOV_MBP_StartRebootAll */
BOOL DWCi_MOV_MBP_IsBootableAll(void); /* DWCi_MOV_MBP_IsBootableAll */
void DWCi_MOV_MBP_StartDownloadAll(void); /* DWCi_MOV_MBP_StartDownloadAll */
void DWCi_MOV_MBP_Start(const Ov03MbRegistry *game, u16 channel); /* DWCi_MOV_MBP_Start */
void DWCi_MOV_MBP_Init(u32 ggid, u32 tgid); /* DWCi_MOV_MBP_Init */
void DWCi_MOV_MBP_MemInit(Ov03MbpWork *work); /* DWCi_MOV_MBP_MemInit */

/* dwc_moveid.c: the parent hands its settings to another console; one state for each frame. The values are the ROM's, the names ours */
enum {
    OV03_FLOW_READY = 1,
    OV03_FLOW_START_WIRELESS,
    OV03_FLOW_INIT_PARENT,
    OV03_FLOW_ENTRY,
    OV03_FLOW_CHILD_ENTERED,
    OV03_FLOW_SENDING,
    OV03_FLOW_START_CONNECT,
    OV03_FLOW_CONNECT, /* 8 */
    OV03_FLOW_CONNECT_PEER,
    OV03_FLOW_CONNECT_ASKED,
    OV03_FLOW_PEER_DONE,
    OV03_FLOW_DONE,
    OV03_FLOW_CHILD_LEFT,
    OV03_FLOW_END_PARENT = 0x10,
    OV03_FLOW_WAIT_END_PARENT,
    OV03_FLOW_SENT,
    OV03_FLOW_WAIT_END_WIRELESS,
    OV03_FLOW_ENDED_WIRELESS,
    OV03_FLOW_PEER_END,
    OV03_FLOW_WAIT_END_PEER,
    OV03_FLOW_ENDED_PEER,
    OV03_FLOW_PEER_CANCEL, /* 0x18 */
    OV03_FLOW_WAIT_END_CANCEL,
    OV03_FLOW_ENDED_CANCEL,
    OV03_FLOW_ERROR,
    OV03_FLOW_WAIT_END_ERROR,
    OV03_FLOW_ENDED_ERROR,
    OV03_FLOW_DISCONNECT,
    OV03_FLOW_FAILED,
    OV03_FLOW_END_CONNECT, /* 0x20 */
    OV03_FLOW_WAIT_END_CONNECT,
    OV03_FLOW_ENDED
};
/* what is to come once the flow is ready again */
enum { OV03_FLOW_REQUEST_NONE, OV03_FLOW_REQUEST_RESTART, OV03_FLOW_REQUEST_END };

/* what the two consoles hand each other */
typedef struct {
    u16 code;
    u16 step;
    u8 data[0x40];
} Ov03MoveFrame;

typedef struct {
    Ov03MoveFrame sendFrame;
    u8 pad44[0xbc];
    union {
        Ov03MoveFrame frames[2]; /* by console */
        u8 raw[0x100]; /* 0x02249100 clears it as one block */
    } received; /* 0x100 */
    u16 step; /* 0x200: which part of the settings, 0 to 35 */
    u16 childCode;
    u32 silence; /* 0x204: grows while the other console does not answer */
    s32 hasFrame[16]; /* 0x208: by console */
    u8 pad248[0x400];
    u16 tgid; /* 0x648 */
    u16 channel;
    u8 pages[0x404]; /* 0x64c: the settings as the console has them */
    u8 firstData[0x40]; /* 0xa50 */
    u8 state; /* 0xa90: OV03_FLOW_... */
    u8 lastState;
    u8 language; /* 0xa92: Ov03MoveGame.maxPlayers */
    u8 answered; /* 0xa93: the other console is there */
    u32 goOnCount; /* 0xa94 */
    u32 entryFrames; /* 0xa98 */
    u32 timer;
    Ov03MbpChild *children[OV03_MBP_CHILDREN]; /* 0xaa0: by player number - 1 */
    Ov03SettingsPage *settings; /* 0xaa4 */
    u8 padAA8[4];
    u8 request; /* 0xaac: OV03_FLOW_REQUEST_... */
    Ov03MoveFrame *sendFramep; /* 0xab0 */
    Ov03MbRegistry registry; /* 0xab4 */
    u8 padAF0[0x10];
} Ov03MoveWork;

/* what 0x02234518 (move.c) makes, 0x1e280 bytes */
typedef struct {
    Ov03MoveWork move;
    Ov03MbpWork mbp; /* 0xb00 */
} Ov03MoveContext;

/* the program that is sent (as in lib/dwcutil/move.c) */
typedef struct {
    char *program;
    u16 *name;
    u16 *introduction;
    char *iconChar;
    char *iconPalette;
    u32 gameId;
    u8 maxPlayers; /* 0x18: gets the language's digit, '1' for Japanese */
} Ov03MoveGame;

const Ov03MbUser *DWCi_GetChildInfo(void); /* DWCi_GetChildInfo */
void DWCi_MOVGetStatus(u8 *state, u8 *changed); /* DWCi_MOVGetStatus */
void DWCi_MOVFramework(void); /* DWCi_MOVFramework */
BOOL DWCi_MOVStartDownloadandBootChild(void); /* DWCi_MOVStartDownloadandBootChild */
BOOL DWCi_MOVStartAdmitChild(void); /* DWCi_MOVStartAdmitChild */
BOOL DWCi_MOVFinalize(void); /* DWCi_MOVFinalize: 0 = not now */
void DWCi_MOVInit(Ov03MoveContext *context, const Ov03MoveGame *game); /* DWCi_MOVInit */
BOOL DWCi_BACKUPlRead(void *pages); /* DWCBm_ReadAllNtrPages */

/* cell.c */
s32 DWCi_CELLlGetObjNum(Ov03Cell *cell); /* DWCi_CELLlGetObjNum */

/* deque.c */
void DWCi_QUElDelete(Ov03Stack *stack, ...); /* DWCi_QUElDelete; variable arguments in the ROM: it pushes r0 to r3 */
Ov03Stack *DWCi_QUElForm(s32 count); /* DWCi_QUElForm */

/* obj.c */
Ov03Oam *DWCi_OBJlGetOam(s32 screen, s32 index); /* DWCi_OBJlGetOam */
Ov03Oam *DWCi_OBJlFormGx(s32 screen, const Ov03Oam *src); /* DWCi_OBJlFormGx: src is not used */

/* foundation.c */
void DWCi_InputRect(s32 left, s32 top, s32 right, s32 bottom, Ov03Rect *rect); /* DWCi_InputRect */

/* graphics.c: window 0, 1, 2 = the window of the sprites, 3 = outside of all; effect: the colour effect works there */
void DWCi_GXlSetWndPlane(s32 screen, s32 window, s32 planes, s32 effect); /* DWCi_GXlSetWndPlane */
void DWCi_GXlSetWndPosition(s32 screen, s32 window, const Ov03Rect *rect); /* DWCi_GXlSetWndPosition */

/* foundation.c (as in ov03_w5o15.h) */
void DWCi_InputCoord(u16 x, u16 y, Ov03Point *point); /* DWCi_InputCoord */

/* a place on the screen (as in ov03_w5o15.h) */
typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} Ov03TextBox;

/* input.c (the first and last as in ov03_w5o15.h) */
BOOL DWCi_TPlCheckATrigger(const Ov03TextBox *box); /* DWCi_TPlCheckATrigger */
BOOL DWCi_TPlGet(Ov03Point *point); /* DWCi_TPlGet: FALSE = no touch, point is that of the frame before */
BOOL DWCi_TPlCheckRepeat(const Ov03Rect *rect); /* DWCi_TPlCheckRepeat */

/* font.c (as in ov03_w5lo3.h and ov03_w5o15.h) */
void DWCi_FNTlClear(Ov03Text *text, s32 cl); /* DWCi_FNTlClear */
void DWCi_FNTlDrawStringEx(Ov03Text *text, s32 x, s32 y, s32 cl, s32 width, const u16 *str, s32 font); /* DWCi_FNTlDrawStringEx */
void DWCi_FNTlDeleteBg(Ov03Text *text); /* DWCi_FNTlDeleteBg */

/* objvram.c */
void DWCi_OVRlFree(Ov03VNode *p); /* DWCi_OVRlFree */
Ov03VNode *DWCi_OVRlAlloc(s32 screen, s32 size, s16 fromFront, u32 *pos); /* DWCi_OVRlAlloc */

/* Library functions in arm9; reg: BLDCNT of a screen */
void G2x_ChangeBlendBrightness_(volatile u16 *reg, s32 brightness); /* G2x_ChangeBlendBrightness_ */
void G2x_SetBlendBrightness_(volatile u16 *reg, s32 planes, s32 brightness); /* G2x_SetBlendBrightness_ */
s32 WM_ReadStatus(void *status); /* WM_ReadStatus */
s32 WM_StartScanEx(void *callback, const void *param); /* WM_StartScanEx */

#endif
