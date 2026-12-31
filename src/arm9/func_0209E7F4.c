#include "types.h"

/* DWCi_GPGetInfoCallback_RecvAuthMessage (NitroDWC dwc_friend.c; older than the pokebw2 template) */
typedef struct FriendData_0209E7F4 {
    u8 data[12];
} FriendData_0209E7F4;

typedef struct FriendControl_0209E7F4 {
    u8 pad_00[0x14];
    int friendListLen;                 /* 0x14 */
    FriendData_0209E7F4 *friendList;   /* 0x18 */
    u8 pad_1c;
    u8 friendListChanged;              /* 0x1d */
} FriendControl_0209E7F4;

typedef struct GetInfoArg_0209E7F4 {
    int result;          /* 0x00 */
    int profile;         /* 0x04 */
    u8 pad_08[0x8e - 0x08];
    char lastname[1];    /* 0x8e */
} GetInfoArg_0209E7F4;

extern FriendControl_0209E7F4 *g_arm9_021F526C;

int func_02097440(FriendData_0209E7F4 *f);
void *func_0209E5E8(void);
void func_02096C30(void *userData, FriendData_0209E7F4 *f, char *name);
int func_0201DCC0(const char *a, const char *b);
void func_02096C48(FriendData_0209E7F4 *f, int profile);
void func_020973D0(FriendData_0209E7F4 *f);
int func_0209744C(FriendData_0209E7F4 *f);
int func_02096D58(void *userData, FriendData_0209E7F4 *f);
int func_0209EED8(FriendData_0209E7F4 *list, int len, int profile);
void func_0209F48C(int index);

void func_arm9_0209E7F4(void *connection, GetInfoArg_0209E7F4 *arg, void *param)
{
    int i;
    char loginName[0x18];
    BOOL found = FALSE;
    BOOL notBuddy = TRUE;
    int index;

    if (arg->result == 0) {
        for (i = 0; i < g_arm9_021F526C->friendListLen; i++) {
            if (func_02097440(&g_arm9_021F526C->friendList[i]) == 1) {
                func_02096C30(func_0209E5E8(), &g_arm9_021F526C->friendList[i], loginName);
                if (func_0201DCC0(loginName, arg->lastname) == 0) {
                    func_02096C48(&g_arm9_021F526C->friendList[i], arg->profile);
                    func_020973D0(&g_arm9_021F526C->friendList[i]);
                    found = TRUE;
                }
            } else if (func_02097440(&g_arm9_021F526C->friendList[i]) == 3 ||
                       func_02097440(&g_arm9_021F526C->friendList[i]) == 2) {
                if (func_0209744C(&g_arm9_021F526C->friendList[i]) == TRUE) {
                    notBuddy = FALSE;
                } else if (arg->profile == func_02096D58(func_0209E5E8(), &g_arm9_021F526C->friendList[i])) {
                    func_02096C48(&g_arm9_021F526C->friendList[i], arg->profile);
                    func_020973D0(&g_arm9_021F526C->friendList[i]);
                    found = TRUE;
                }
            }
        }
        if (found) {
            index = func_0209EED8(g_arm9_021F526C->friendList, g_arm9_021F526C->friendListLen, arg->profile);

            if (notBuddy) {
                func_0209F48C(index);
            }
            g_arm9_021F526C->friendListChanged = 1;
        }
    }
}

