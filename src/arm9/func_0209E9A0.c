#include "types.h"

/* DWCi_GPRecvBuddyRequestInfoCallback (NitroDWC friend callback, older version) */
typedef struct {
    u8 data[12];
} FriendData;

typedef struct {
    u8 pad[0x14];
    s32 count;
    FriendData *list;
} FriendWork;

typedef struct {
    s32 result;
    s32 profileId;
    u8 pad8[0x8e - 8];
    char userName[1];
} FriendRequest;

extern FriendWork *g_arm9_021F526C;

s32 func_02097440(FriendData *p);
void *func_0209E5E8(void);
void func_02096C30(void *user, FriendData *p, char *name);
s32 func_0201DCC0(const char *a, const char *b);
void func_020B2300(s32 a, s32 b);
void func_02096C48(FriendData *p, s32 b);
s32 func_02096D58(void *user, FriendData *p);
void func_0209EEA4(s32 a);
void func_020B2220(s32 a, s32 b);

void func_arm9_0209E9A0(s32 connection, FriendRequest *request)
{
    char userName[21];
    s32 i;
    BOOL found = FALSE;
    if (request->result != 0) {
        return;
    }
    for (i = 0; i < g_arm9_021F526C->count; i++) {
        if (func_02097440(&g_arm9_021F526C->list[i]) == 1) {
            func_02096C30(func_0209E5E8(), &g_arm9_021F526C->list[i], userName);
            if (func_0201DCC0(userName, request->userName) == 0) {
                func_020B2300(connection, request->profileId);
                func_02096C48(&g_arm9_021F526C->list[i], request->profileId);
                found = TRUE;
            }
        } else if (func_02097440(&g_arm9_021F526C->list[i]) == 3 || func_02097440(&g_arm9_021F526C->list[i]) == 2) {
            if (request->profileId == func_02096D58(func_0209E5E8(), &g_arm9_021F526C->list[i])) {
                func_020B2300(connection, request->profileId);
                found = TRUE;
            }
        }
    }
    if (found) {
        func_0209EEA4(request->profileId);
    } else {
        func_020B2220(connection, request->profileId);
    }
}
