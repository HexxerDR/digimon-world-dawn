#include "types.h"

/* DWCi_GPProfileSearchCallback (NitroDWC dwc_friend.c; pokebw2 template written literally). Dawn's older
   version: friendListChanged is set before the loops, and the buddy branch sets no account flags. */
typedef struct DWCFriendData {
    u8 data[0xc];
} DWCFriendData;

typedef struct FriendControl {
    s32 state;                 /* 0x00 */
    u8 pad04[0x14];
    DWCFriendData *friendList; /* 0x18 */
    u8 buddyUpdateIdx;         /* 0x1c */
    u8 friendListChanged;      /* 0x1d */
    u8 buddyUpdateState;       /* 0x1e */
} FriendControl;

typedef struct GPProfileSearchMatch {
    int profile;
    u8 rest[0xa8];
} GPProfileSearchMatch;

typedef struct GPProfileSearchResponseArg {
    int result;
    int numMatches;
    int more;
    GPProfileSearchMatch *matches;
} GPProfileSearchResponseArg;

extern FriendControl *g_arm9_021F526C;

int func_02097440(DWCFriendData *data);                               /* DWC_GetFriendDataType */
BOOL func_0209EFE8(DWCFriendData *list, int index, int profile);       /* DWCi_RefreshFriendListForth */
int func_020B2020(void *connection, int profile, int *buddyIndex);     /* gpGetBuddyIndex */
int func_0209ED60(int error);                                         /* DWCi_HandleFriendGPError */
void func_0209EEA4(int profile);                                      /* DWCi_GPSendBuddyRequest */
void func_02096C48(DWCFriendData *data, int profile);                 /* DWC_SetGsProfileId */
void func_020973D0(DWCFriendData *data);                              /* DWCi_SetBuddyFriendData */
void func_0209F48C(int index);                                        /* DWCi_CallBuddyFriendCallback */

void func_arm9_0209EAFC(void *connection, GPProfileSearchResponseArg *arg, void *param)
{
    int index = (int)param;
    int i;
    int buddyIndex;

    if (arg->result == 0 && arg->numMatches != 0 &&
        func_02097440(&g_arm9_021F526C->friendList[index]) != 0) {
        if (g_arm9_021F526C->state != 1) {
            return;
        }
        g_arm9_021F526C->friendListChanged = 1;
        for (i = 0; i < arg->numMatches; i++) {
            if (func_0209EFE8(g_arm9_021F526C->friendList, index, arg->matches[i].profile)) {
                g_arm9_021F526C->buddyUpdateIdx++;
                g_arm9_021F526C->buddyUpdateState = 1;
                arg->more = 0x601;
                return;
            }
        }
        for (i = 0; i < arg->numMatches; i++) {
            func_0209ED60(func_020B2020(connection, arg->matches[i].profile, &buddyIndex));
            if (buddyIndex == -1) {
                func_0209EEA4(arg->matches[i].profile);
            } else {
                func_02096C48(&g_arm9_021F526C->friendList[index], arg->matches[0].profile);
                func_020973D0(&g_arm9_021F526C->friendList[index]);
                func_0209F48C(index);
                g_arm9_021F526C->buddyUpdateIdx++;
                g_arm9_021F526C->buddyUpdateState = 1;
                arg->more = 0x601;
                return;
            }
        }
        if (arg->more != 0x600) {
            g_arm9_021F526C->buddyUpdateIdx++;
            g_arm9_021F526C->buddyUpdateState = 1;
        }
        return;
    }
    if (arg->result != 0) {
        if (func_0209ED60(arg->result) != 0) {
            return;
        }
    } else if (g_arm9_021F526C->state == 1 ||
               func_02097440(&g_arm9_021F526C->friendList[index]) == 0) {
        g_arm9_021F526C->buddyUpdateIdx++;
        g_arm9_021F526C->buddyUpdateState = 1;
    }
}
