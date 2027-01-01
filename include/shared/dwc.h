/* Functions of the DWC library (Nintendo Wi-Fi Connection) that the game calls. */
#ifndef SHARED_DWC_H
#define SHARED_DWC_H
#include "types.h"

/* ---- types ---- */

/* Friend data of the library (DWCFriendData) */
typedef struct FriendData {
    u32 words[3];
} FriendData; /* 0x0c */

/* ---- functions, by the file that defines them ---- */

/* lib/dwc/account/dwc_init.c */
s32 DWC_Init(void *work); /* work: 0x700 bytes */

/* lib/dwc/account/dwc_account.c */
/* data, token: FriendData; user: DWCUserData */
s32 DWC_IsBuddyFriendData(const void *data);
s32 DWC_GetFriendDataType(const void *data);
s32 DWC_CheckFriendKey(const void *user, unsigned long long key);
s32 DWC_IsValidFriendData(const void *data);
void DWC_CreateUserData(void *user, u32 gamecode);
s32 DWC_CheckUserData(const void *user);
s32 DWC_CheckHasProfile(const void *user);
s32 DWC_CheckValidConsole(const void *user);
s32 DWC_CheckDirtyFlag(const void *user);
void DWC_ClearDirtyFlag(void *user);
unsigned long long DWC_CreateFriendKey(const void *user);
void DWC_CreateFriendKeyToken(void *token, unsigned long long key);
void DWC_CreateExchangeToken(const void *user, void *token);
s32 DWC_IsEqualFriendData(const void *a, const void *b);
void DWC_ReportUserData(const void *user);

/* lib/dwc/base/dwc_error.c */
s32 DWC_GetLastError(s32 *code); /* code may be 0 */
s32 DWC_GetLastErrorEx(s32 *code, s32 *type);
void DWC_ClearError(void);

/* lib/dwc/base/dwc_memfunc.c */
void DWC_SetMemFunc(void *alloc, void *release);

/* lib/dwc/base/dwc_connectinet.c */
void DWC_InitInet(void *control);
void DWC_SetAuthServer(s32 type);
void DWC_ConnectInetAsync(void);
s32 DWC_CheckInet(void);
void DWC_ProcessInet(void);
void DWC_CleanupInet(void);
s32 DWC_CleanupInetAsync(void);
s32 DWC_GetLinkLevel(void);

/* lib/dwc/base/dwc_nasfunc.c */
s32 DWC_GetIngamesnCheckResult(void);

/* lib/dwc/base/dwc_main.c */
void DWC_InitFriendsMatch(void *control, void *user, s32 product, const char *game, const char *key, s32 sendSize, s32 recvSize,
                  void *friends, s32 friendCount);
void DWC_ShutdownFriendsMatch(void);
void DWC_ProcessFriendsMatch(void);
s32 DWC_LoginAsync(const u16 *name, const char *reserved, void *callback, void *param);
s32 DWC_UpdateServersAsync(const char *name, void *update, void *updateParam, void *status, void *statusParam, void *deleted,
                 void *deletedParam);
s32 DWC_ConnectToAnybodyAsync(u8 numEntry, const char *filter, void *matched, void *matchedParam, void *eval,
                 void *evalParam);
s32 DWC_ConnectToFriendsAsync(const u8 *list, s32 count, u8 numEntry, s32 distantFriend, void *matched, void *matchedParam, void *eval,
                 void *evalParam);
s32 DWC_SetConnectionClosedCallback(void *callback, void *param);
s32 DWC_CloseAllConnectionsHard(void);
s32 DWC_CloseConnectionHard(u8 aid);
u8 DWC_GetMyAID(void);
u32 DWC_GetAIDBitmap(void);

/* lib/dwc/base/dwc_friend.c */
s32 DWC_GetNumFriend(const void *friends, s32 count);
s32 DWC_SetOwnStatusData(const char *data, u32 size);
void DWC_DeleteBuddyFriendData(void *data);
s32 DWC_SetBuddyFriendCallback(void *callback, void *param);
s32 DWC_Base64Decode(const char *src, u32 length, char *dst, u32 size);

/* lib/dwc/base/dwc_match.c */
s32 DWC_CancelMatchingAsync(void);
s32 DWC_IsValidCancelMatching(void);
u8 DWC_AddMatchKeyInt(u8 id, const char *key, const s32 *value);
u8 DWC_AddMatchKeyString(u8 id, const char *key, const char *value);
s32 DWC_GetMatchIntValue(s32 index, const char *key, s32 none); /* none: what it returns when there is no such key */

/* lib/dwc/base/dwc_transport.c */
s32 DWC_IsSendableReliable(u8 aid);
u32 DWC_SendReliableBitmap(u32 bitmap, const void *buffer, s32 size);
s32 DWC_SetRecvBuffer(u8 aid, void *buffer, s32 size);
s32 DWC_Ping(u8 aid);
s32 DWC_SetUserSendCallback(void *callback);
s32 DWC_SetUserRecvCallback(void *callback);
s32 DWC_SetUserRecvTimeoutCallback(void *callback);
s32 DWC_SetUserPingCallback(void *callback);
s32 DWC_SetRecvTimeoutTime(u8 aid, u32 time);

/* lib/dwcutil/main.c */
s32 DWC_StartUtility(void *heap, s32 b, s32 size); /* overlay 3, the screens for the Wi-Fi settings; returns when they are left */

#endif
