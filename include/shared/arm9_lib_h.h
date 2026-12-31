#ifndef SHARED_ARM9_LIB_H_H
#define SHARED_ARM9_LIB_H_H
/* Library functions that the arm9 game code of merge wave 3 calls and arm9_lib.h, _b to _g do not declare,
   in address order. Recognised by their bytes  or by the library function a short one calls;
   types from the SDK headers. SDK structs, handles and callbacks stay void *, SDK enums (WMErrCode, DWCError) are s32.
   GUESS = not proven. */
#include "types.h"

void sub_02005cac(void *start, u32 size); /* DC_InvalidateRange */
void sub_02005d08(void); /* DC_WaitWriteBufferEmpty */
s32 sub_02006b84(void); /* OS_DisableInterrupts: the old state */
s32 sub_02006b98(s32 state); /* OS_RestoreInterrupts */
void sub_02006d84(void *info); /* OS_GetOwnerInfo */
void sub_02006e00(u8 *address); /* OS_GetMacAddress: 6 bytes */
s32 sub_0200d5a4(s32 on); /* PM_SetLCDPower */

/* ---- WM. The first ones only read the state; the others return WMErrCode, 2 = started, the callback gets the result ---- */

u16 sub_020102ec(void); /* WM_GetAID */
u16 sub_02010cec(void); /* WM_GetNextTgid */
u16 sub_02010ed0(void); /* WM_GetDispersionScanPeriod */
u16 sub_02010f74(void); /* WM_GetDispersionBeaconPeriod */
s32 sub_02011018(void); /* WM_GetLinkLevel */
u16 sub_020110c0(void); /* WM_GetAllowedChannel: one bit per channel */
s32 sub_02011498(void *callback); /* WM_SetIndCallback */
s32 sub_020114e4(void *callback, u16 aid); /* WM_Disconnect */
s32 sub_020115ec(void *callback, const void *bssDesc, const u8 *ssid, s32 powerSave, u16 authMode); /* WM_StartConnectEx */
s32 sub_020116c8(void *callback); /* WM_EndScan */
s32 sub_02011890(void *callback, const void *param); /* WM_StartScan */
s32 sub_02011990(void *callback); /* WM_EndParent */
s32 sub_020119d8(void *callback); /* WM_StartParent; lost: result of 020119E8(callback, 1) */
s32 sub_02011aa8(void *callback, const void *param); /* WM_SetParentParameter */
s32 sub_02011bb0(void *callback); /* WM_End */
s32 sub_02011bf8(void *callback); /* WM_Reset */
s32 sub_02011c38(void *work, void *callback, u16 dma); /* WM_Initialize */
s32 sub_02011de4(void *callback); /* WM_EndMP */
s32 sub_02011fcc(void *callback, u16 *recv, u16 recvSize, u16 *send, u16 sendSize, u16 mpFreq); /* WM_StartMP */
u16 *sub_020124cc(void *info, void *receiveData, u16 aid); /* WM_GetSharedDataAddress */
s32 sub_02012b70(void *info, const u16 *sendData, void *receiveData); /* WM_StepDataSharing */
s32 sub_02012ef0(void *info); /* WM_EndDataSharing */
s32 sub_02012f44(void *info, u16 port, u16 aidBitmap, u16 dataLength, s32 doubleMode); /* WM_StartDataSharing */
s32 sub_020131c0(void *buf); /* WM_EndKeySharing; lost: result of 02012EF0 */
s32 sub_020131cc(void *buf, u16 port); /* WM_StartKeySharing */
s32 sub_020131f8(void *callback, u16 ccaMode, u16 edThreshold, u16 channel, u16 measureTime); /* WM_MeasureChannel */
s32 sub_02013354(void *callback, const u16 *info, u16 size, u32 ggid, u16 tgid, u8 attr); /* WM_SetGameInfo */
s32 sub_020134bc(void *callback, u16 mode, const u16 *key); /* WM_SetWEPKey */
s32 sub_02019774(const void *bssDesc); /* 1 = the console found runs PictoChat (definition u8 *) */

/* ---- DWC. user = DWCUserData, the first 0x40 bytes of a FriendRoster (structs_h.h); FriendData there = DWCFriendData ---- */

s32 sub_02096a28(void *work); /* DWC_Init: work 0x700 bytes */
void sub_02096a8c(const void *user); /* DWC_ReportUserData */
s32 sub_02096b30(const void *a, const void *b); /* DWC_IsEqualFriendData */
void sub_02096c84(const void *user, void *token); /* DWC_CreateExchangeToken: writes a FriendData */
void sub_02096ce4(void *token, unsigned long long key); /* DWC_CreateFriendKeyToken: writes a FriendData */
unsigned long long sub_02096d20(const void *user); /* DWC_CreateFriendKey */
void sub_02096e20(void *user); /* DWC_ClearDirtyFlag; lost parameter */
s32 sub_02096e44(const void *user); /* DWC_CheckDirtyFlag; lost parameter and result, all 3 callers use it */
s32 sub_02096ea8(const void *user); /* DWC_CheckValidConsole */
s32 sub_02096f10(const void *user); /* DWC_CheckHasProfile */
s32 sub_02096f40(const void *user); /* DWC_CheckUserData */
void sub_02096f84(void *user, u32 gamecode); /* DWC_CreateUserData; lost parameters */
s32 sub_02096f9c(const void *data); /* DWC_IsValidFriendData */
s32 sub_02097370(const void *user, unsigned long long key); /* DWC_CheckFriendKey */
s32 sub_02097440(const void *data); /* DWC_GetFriendDataType; lost parameter and result, all 11 callers use it */
s32 sub_0209744c(const void *data); /* DWC_IsBuddyFriendData */
void sub_0209b8a4(void); /* DWC_ClearError */
s32 sub_0209b8cc(s32 *code, s32 *type); /* DWC_GetLastErrorEx */
s32 sub_0209b9bc(s32 *code); /* DWC_GetLastError; code may be 0 */
void sub_0209bb1c(void *alloc, void *release); /* DWC_SetMemFunc */
s32 sub_0209bb90(void); /* DWC_GetInetStatus; lost: result of 020855A4 */
s32 sub_0209bbc8(void); /* DWC_CleanupInetAsync */
void sub_0209bc44(void); /* DWC_CleanupInet */
void sub_0209bd70(void); /* DWC_ProcessInet */
s32 sub_0209be04(void); /* DWC_CheckInet */
void sub_0209be54(void); /* DWC_ConnectInetAsync */
void sub_0209bf04(s32 type); /* DWC_SetAuthServer */
void sub_0209bf68(void *control); /* DWC_InitInet */
s32 sub_0209bfe0(void); /* reads the word 021F500C */
u32 sub_0209d048(void); /* DWC_GetAIDBitmap */
u8 sub_0209d0f0(void); /* DWC_GetMyAID */
s32 sub_0209d10c(u8 aid); /* DWC_CloseConnectionHard */
s32 sub_0209d178(void); /* DWC_CloseAllConnectionsHard */
s32 sub_0209d230(void *callback, void *param); /* DWC_SetConnectionClosedCallback */
s32 sub_0209d258(const u8 *list, s32 count, u8 numEntry, s32 distantFriend, void *matched, void *matchedParam, void *eval,
                 void *evalParam); /* DWC_ConnectToFriendsAsync */
s32 sub_0209d404(u8 numEntry, const char *filter, void *matched, void *matchedParam, void *eval,
                 void *evalParam); /* DWC_ConnectToAnybodyAsync */
s32 sub_0209d4a4(const char *name, void *update, void *updateParam, void *status, void *statusParam, void *deleted,
                 void *deletedParam); /* DWC_UpdateServersAsync */
s32 sub_0209d54c(const u16 *name, const char *reserved, void *callback, void *param); /* DWC_LoginAsync */
void sub_0209d65c(void); /* DWC_ProcessFriendsMatch */
void sub_0209d8e8(void); /* DWC_ShutdownFriendsMatch */
void sub_0209da5c(void *control, void *user, s32 product, const char *game, const char *key, s32 sendSize, s32 recvSize,
                  void *friends, s32 friendCount); /* DWC_InitFriendsMatch */
s32 sub_0209fb30(const char *src, u32 length, char *dst, u32 size); /* lost: goes on to 0209B520 (DWC_Base64Decode) with all four */
s32 sub_0209fb3c(void *callback, void *param); /* DWC_SetBuddyFriendCallback */
void sub_0209fb64(void *data); /* DWC_DeleteBuddyFriendData */
s32 sub_0209fc04(const char *data, u32 size); /* DWC_SetOwnStatusData */
s32 sub_0209fc90(const void *friends, s32 count); /* DWC_GetNumFriend */
/* DWC_GetMatchIntValue: the library list says DWC_GetMatchStringValue, but 020DE4D4 hands over -1 and counts with the result */
s32 sub_020a7e4c(s32 index, const char *key, s32 none);
u8 sub_020a7eac(u8 id, const char *key, const char *value); /* DWC_AddMatchKeyString */
u8 sub_020a7fe8(u8 id, const char *key, const s32 *value); /* DWC_AddMatchKeyInt */
s32 sub_020a8120(void); /* DWC_IsValidCancelMatching */
s32 sub_020a817c(void); /* DWC_CancelMatchingAsync */
s32 sub_020a8944(u8 aid, u32 time); /* DWC_SetRecvTimeoutTime */
s32 sub_020a8a24(void *callback); /* DWC_SetUserPingCallback */
s32 sub_020a8a44(void *callback); /* DWC_SetUserRecvTimeoutCallback */
s32 sub_020a8a64(void *callback); /* DWC_SetUserRecvCallback */
s32 sub_020a8a84(void *callback); /* DWC_SetUserSendCallback */
s32 sub_020a8aa4(u8 aid); /* DWC_Ping */
s32 sub_020a8b14(u8 aid, void *buffer, s32 size); /* DWC_SetRecvBuffer */
/* DWC_SendReliableBitmap. K3: 020DDF40 has no fourth argument, the 1 in r3 there belongs to 1 << aid */
u32 sub_020a8b6c(u32 bitmap, const void *buffer, s32 size);
s32 sub_020a8dbc(u8 aid); /* DWC_IsSendableReliable; lost: result of 020A8D2C(aid, 1) */

#endif
