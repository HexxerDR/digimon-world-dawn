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
    u16 unk36[7];
} Ov03ScanExParam; /* WMScanExParam */

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 unk04[2];
    u16 state; /* 0x08 */
    u16 unk0A[2];
    u16 bssDescCount; /* 0x0e */
    Ov03BssDesc *bssDesc[16];
} Ov03StartScanExCallback; /* WMStartScanExCallback */

typedef struct {
    u16 state; /* 2 = idle */
    u8 unk02[0x7be];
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
    u16 unk50[2];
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
    u8 unk19[3];
    u8 userParam[0x20];
} Ov03MbRegistry; /* MBGameRegistry */

typedef struct {
    u16 errcode;
} Ov03MbError; /* MBErrorStatus */

s32 sub_02014810(u16 child, s32 answer); /* MB_CommResponseRequest: 0 kick, 1 accept, 2 download, 3 boot; 0 = failed */
s32 sub_0201490c(u16 child); /* MB_CommIsBootable */
const Ov03MbUser *sub_02014968(u16 child); /* MB_CommGetChildUser */
void sub_02014a04(void (*callback)(u16 child, u32 status, void *arg)); /* MB_CommSetParentStateCallback */
s32 sub_02014fe0(const Ov03MbRegistry *game, const void *buffer); /* MB_RegisterFile */
s32 sub_0201534c(void *file, void *buffer, u32 size); /* MB_ReadSegment */
u32 sub_020157b8(void *file); /* MB_GetSegmentLength */
void sub_02016408(u16 child); /* MB_DisconnectChild */
void sub_020165b4(void); /* MB_End */
s32 sub_020166c4(s32 channel); /* MB_StartParent */
s32 sub_020169fc(s32 sendSize, s32 maxChildren); /* MB_SetParentCommParam */
s32 sub_02016b10(void *work, const Ov03MbUser *user, u32 ggid, u32 tgid, u32 dma); /* MB_Init */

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
    u16 unk04[2];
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
    u16 unk06;
    u32 ggid; /* 0x08 */
    u16 tgid;
    u16 entryFlag;
    u16 maxEntry; /* 0x10 */
    u16 multiBootFlag;
    u16 ksFlag;
    u16 csFlag;
    u16 beaconPeriod; /* 0x18 */
    u16 unk1A[12];
    u16 channel; /* 0x32 */
    u16 parentMaxSize;
    u16 childMaxSize;
    u16 unk38[4];
} Ov03ParentParam; /* WMParentParam */

typedef BOOL (*Ov03JudgeAcceptFunc)(Ov03StartParentCallback *cb); /* 0 = the child may not stay */

typedef struct {
    Ov03ParentParam param;
    s32 state; /* 0x40: OV03_WH_... */
    s32 mode; /* 0x44 */
    s32 unk48;
    Ov03JudgeAcceptFunc judgeAccept; /* 0x4c */
    u16 aid; /* 0x50 */
    u16 bitmap; /* 0x52: who is connected */
    s32 error; /* 0x54: the first one */
    u32 seed; /* 0x58: of the choice between equally busy channels */
    u16 channel; /* 0x5c */
    u16 minBusy; /* 0x5e: of the channels measured so far */
    u16 bestBitmap; /* 0x60: the channels that are that busy */
    u16 unk62[15];
    u8 wmBuffer[0xf00]; /* 0x80 */
    u16 sendBuffer[0xe0 / 2]; /* 0xf80 */
    u16 receiveBuffer[0x180 / 2]; /* 0x1060 */
    u8 unk11E0[0xc0];
    u32 sendSize; /* 0x12a0 */
    u32 receiveSize;
    u8 unk12A8[0x100];
    s32 unk13A8;
    u16 (*makeWepKey)(u16 *key, const Ov03ParentParam *param); /* 0x13ac: fills the key and gives the mode */
    s32 unk13B0;
    u8 unk13B4[12];
    u16 wepKey[16]; /* 0x13c0 */
    u8 dataSharing[0x820]; /* 0x13e0: WMDataSharingInfo */
    u8 dataSet[0x200]; /* 0x1c00: WMDataSet */
    u8 keySharing[0x820]; /* 0x1e00: WMKeySetBuf; up to the end of the context that 0x02234518 makes (0x1e280) */
} Ov03WhWork;

BOOL func_ov03_02247AA0(void); /* DWCi_MOV_WH_End */
void func_ov03_02247AFC(void); /* DWCi_MOV_WH_Finalize: back to idle */
void func_ov03_02247C4C(void); /* DWCi_MOV_WH_Reset */
BOOL func_ov03_02247C74(const void *data); /* DWCi_MOV_WH_StepDS */
u16 *func_ov03_02247D24(u16 aid); /* DWCi_MOV_WH_GetSharedDataAdr */
void func_ov03_02247D50(Ov03JudgeAcceptFunc func); /* DWCi_MOV_WH_SetJudgeAcceptFunc */
BOOL func_ov03_02247D64(u16 mode, u16 tgid, u16 channel); /* DWCi_MOV_WH_ParentConnect */
BOOL func_ov03_02247FD4(void); /* DWCi_MOV_WH_Initialize */
u16 func_ov03_0224814C(void); /* DWCi_MOV_WH_GetMeasureChannel: the channel to use */
BOOL func_ov03_0224837C(void); /* DWCi_MOV_WH_StartMeasureChannel */
s32 func_ov03_02248454(void); /* DWCi_MOV_WH_GetSystemState */
u16 func_ov03_02248468(void); /* DWCi_MOV_WH_GetBitmap */
void func_ov03_0224847C(u32 ggid); /* DWCi_MOV_WH_SetGgid */
void func_ov03_02248E60(Ov03WhWork *work); /* DWCi_MOV_WH_MemInit */

/* dwc_mov_mbp.c */
typedef struct {
    Ov03MbpState state;
    Ov03MbpChild children[OV03_MBP_CHILDREN]; /* 0x0e */
    u8 fileBuf[0x10000]; /* 0x2c: the part of the program that is sent */
    u8 unk1002C[0x14];
    u8 mbWork[0xb100]; /* 0x10040 */
    void *mbWorkp; /* 0x1b140 */
    void *fileBufp;
    u8 unk1B148[0x18];
    Ov03WhWork whWork; /* 0x1b160 */
} Ov03MbpWork;

u16 func_ov03_02246D98(const u8 *mac); /* DWCi_MOV_MBP_GetPlayerNo: 0 = not connected */
Ov03MbpChild *func_ov03_02246E58(u16 child); /* DWCi_MOV_MBP_GetChildInfo */
u16 func_ov03_02246F58(s32 kind); /* DWCi_MOV_MBP_GetChildBmp: OV03_MBP_BMP_... */
u16 func_ov03_02246FB4(void); /* DWCi_MOV_MBP_GetState */
void func_ov03_0224731C(void); /* DWCi_MOV_MBP_Cancel */
void func_ov03_02247338(void); /* DWCi_MOV_MBP_StartRebootAll */
BOOL func_ov03_02247440(void); /* DWCi_MOV_MBP_IsBootableAll */
void func_ov03_022474AC(void); /* DWCi_MOV_MBP_StartDownloadAll */
void func_ov03_022478E0(const Ov03MbRegistry *game, u16 channel); /* DWCi_MOV_MBP_Start */
void func_ov03_02247938(u32 ggid, u32 tgid); /* DWCi_MOV_MBP_Init */
void func_ov03_02247A54(Ov03MbpWork *work); /* DWCi_MOV_MBP_MemInit */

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
    u8 unk44[0xbc];
    union {
        Ov03MoveFrame frames[2]; /* by console */
        u8 raw[0x100]; /* 0x02249100 clears it as one block */
    } received; /* 0x100 */
    u16 step; /* 0x200: which part of the settings, 0 to 35 */
    u16 childCode;
    u32 silence; /* 0x204: grows while the other console does not answer */
    s32 hasFrame[16]; /* 0x208: by console */
    u8 unk248[0x400];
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
    u8 unkAA8[4];
    u8 request; /* 0xaac: OV03_FLOW_REQUEST_... */
    Ov03MoveFrame *sendFramep; /* 0xab0 */
    Ov03MbRegistry registry; /* 0xab4 */
    u8 unkAF0[0x10];
} Ov03MoveWork;

/* what 0x02234518 (move.c) makes, 0x1e280 bytes */
typedef struct {
    Ov03MoveWork move;
    Ov03MbpWork mbp; /* 0xb00 */
} Ov03MoveContext;

/* the program that is sent (as in ov03_022341b4.c) */
typedef struct {
    char *program;
    u16 *name;
    u16 *introduction;
    char *iconChar;
    char *iconPalette;
    u32 gameId;
    u8 maxPlayers; /* 0x18: gets the language's digit, '1' for Japanese */
} Ov03MoveGame;

const Ov03MbUser *func_ov03_022496CC(void); /* DWCi_GetChildInfo */
void func_ov03_022496DC(u8 *state, u8 *changed); /* DWCi_MOVGetStatus */
void func_ov03_02249724(void); /* DWCi_MOVFramework */
BOOL func_ov03_02249B40(void); /* DWCi_MOVStartDownloadandBootChild */
BOOL func_ov03_02249B80(void); /* DWCi_MOVStartAdmitChild */
BOOL func_ov03_02249C68(void); /* DWCi_MOVFinalize: 0 = not now */
void func_ov03_02249D80(Ov03MoveContext *context, const Ov03MoveGame *game); /* DWCi_MOVInit */
BOOL sub_020a9810(void *pages); /* DWCBm_ReadAllNtrPages */

/* cell.c */
s32 func_ov03_0224A618(Ov03Cell *cell); /* DWCi_CELLlGetObjNum */

/* deque.c */
void func_ov03_0224AB74(Ov03Stack *stack, ...); /* DWCi_QUElDelete; variable arguments in the ROM: it pushes r0 to r3 */
Ov03Stack *func_ov03_0224ABD8(s32 count); /* DWCi_QUElForm */

/* obj.c */
Ov03Oam *func_ov03_0224C4A0(s32 screen, s32 index); /* DWCi_OBJlGetOam */
Ov03Oam *func_ov03_0224C504(s32 screen, const Ov03Oam *src); /* DWCi_OBJlFormGx: src is not used */

/* foundation.c */
void func_ov03_0224B6EC(s32 left, s32 top, s32 right, s32 bottom, Ov03Rect *rect); /* DWCi_InputRect */

/* graphics.c: window 0, 1, 2 = the window of the sprites, 3 = outside of all; effect: the colour effect works there */
void func_ov03_0224B710(s32 screen, s32 window, s32 planes, s32 effect); /* DWCi_GXlSetWndPlane */
void func_ov03_0224B87C(s32 screen, s32 window, const Ov03Rect *rect); /* DWCi_GXlSetWndPosition */

/* foundation.c (as in ov03_w5o15.h) */
void func_ov03_0224B704(u16 x, u16 y, Ov03Point *point); /* DWCi_InputCoord */

/* a place on the screen (as in ov03_w5o15.h) */
typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} Ov03TextBox;

/* input.c (the first and last as in ov03_w5o15.h) */
BOOL func_ov03_0224BCD8(const Ov03TextBox *box); /* DWCi_TPlCheckATrigger */
BOOL func_ov03_0224BC90(Ov03Point *point); /* DWCi_TPlGet: FALSE = no touch, point is that of the frame before */
BOOL func_ov03_0224BD8C(const Ov03Rect *rect); /* DWCi_TPlCheckRepeat */

/* font.c (as in ov03_w5lo3.h and ov03_w5o15.h) */
void func_ov03_0224B01C(Ov03Text *text, s32 cl); /* DWCi_FNTlClear */
void func_ov03_0224B06C(Ov03Text *text, s32 x, s32 y, s32 cl, s32 width, const u16 *str, s32 font); /* DWCi_FNTlDrawStringEx */
void func_ov03_0224B1CC(Ov03Text *text); /* DWCi_FNTlDeleteBg */

/* objvram.c */
void func_ov03_0224C664(Ov03VNode *p); /* DWCi_OVRlFree */
Ov03VNode *func_ov03_0224C6AC(s32 screen, s32 size, s16 fromFront, u32 *pos); /* DWCi_OVRlAlloc */

/* Library functions in arm9; reg: BLDCNT of a screen */
void sub_020027f4(volatile u16 *reg, s32 brightness); /* G2x_ChangeBlendBrightness_ */
void sub_0200283c(volatile u16 *reg, s32 planes, s32 brightness); /* G2x_SetBlendBrightness_ */
s32 sub_02011350(void *status); /* WM_ReadStatus */
s32 sub_02011710(void *callback, const void *param); /* WM_StartScanEx */

#endif
