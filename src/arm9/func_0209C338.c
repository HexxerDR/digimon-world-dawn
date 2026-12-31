#include "types.h"

/* DWCi_GT2ClosedCallback (NitroDWC dwc_main.c; hgss lib/NitroDWC template written literally). Dawn's older
   version: players/connections decremented without the zero checks, DWCi_SetError gets the code unchanged. */
typedef void (*DwcClosedCallback)(int error, BOOL isLocal, BOOL isServer, u8 aid, int index, void *param);

typedef struct DwcControl {
    u8 pad00[0x24];
    s32 state;                       /* 0x24 */
    u8 pad28[5];
    u8 closing;                      /* 0x2d */
    u8 pad2e[0x90 - 0x2e];
    DwcClosedCallback closedCallback; /* 0x90 */
    void *closedParam;               /* 0x94 */
    u8 pad98[0x361 - 0x98];
    u8 players;                      /* 0x361 */
    u8 pad362[2];
    void *reporting;                 /* 0x364 */
    u8 connections;                  /* 0x368 */
    volatile u8 mode;                /* 0x369 */
    u8 limit;                        /* 0x36a */
    u8 pad36b[0x448 - 0x36b];
    s32 profiles[0x2b];              /* 0x448 */
    u8 pad4f4[0x624 - 0x4f4];
    u8 aids[0x20];                   /* 0x624 */
    u32 aidMask;                     /* 0x644 */
} DwcControl;

typedef struct DwcConnectionInfo {
    u8 index;
    u8 aid;
} DwcConnectionInfo;

extern DwcControl *g_arm9_021F50D8;
extern void *g_arm9_021F50E0[];
extern char g_arm9_0212A8C8[];

BOOL func_020A5CB8(void);                       /* DWCi_IsShutdownMatch */
DwcConnectionInfo *func_020BED80(void *conn);   /* gt2GetConnectionData */
void func_020A8624(u8 aid);                     /* DWCi_ResetTransportChannel */
int func_0209CCC0(u8 aid);                      /* DWCi_GetProfileIDFromAID */
void func_020A5D60(void);                       /* DWCi_UpdateGameServerStatus */
void func_020A6184(int profileId);              /* DWCi_HandlePeerConnectionClosed */
int func_020A61A8(int error, int code, int profileId); /* DWCi_HandleServerConnectionClosed */
void func_0209B864(int error, int code);        /* DWCi_SetError */
void func_020A5F64(int a, int b);               /* DWCi_DeleteHostByIndex */
void func_0209F518(int status, char *str, void *p); /* DWCi_SetGPStatus */
void func_020AB988(void *qr);                   /* qr2_send_statechanged */
int func_0209F600(int profileId);               /* DWCi_GetFriendListIndex */
void func_020C2810(void);                       /* DWCi_NNFreeNegotiateList */
void func_020A64F4(void);                       /* DWCi_ResetReportedPlayerCount */
void func_0209CD20(int state);                  /* DWCi_SetState */

void func_arm9_0209C338(void *connection, int reason)
{
    u8 aid;
    int profileId = 0;
    int code;
    DwcConnectionInfo *info;
    BOOL known;
    BOOL isServer = FALSE;
    int error;
    if (func_020A5CB8()) {
        return;
    }
    switch (reason) {
    case 0:
    case 1:
        error = 0;
        break;
    case 2:
    case 3:
        error = 6;
        code = -7600;
        break;
    case 4:
        code = -7601;
        error = 9;
        break;
    }
    if (error == 0) {
        info = func_020BED80(connection);
        if (info == NULL) {
            return;
        }
        aid = info->aid;
        known = TRUE;
        if (!(g_arm9_021F50D8->aidMask & (1 << aid))) {
            known = FALSE;
        }
        func_020A8624(aid);
        if ((g_arm9_021F50D8->mode == 2 && reason == 0) || (g_arm9_021F50D8->mode == 3 && aid == 0)) {
            isServer = TRUE;
        }
        profileId = func_0209CCC0(aid);
        g_arm9_021F50E0[info->index] = NULL;
        g_arm9_021F50D8->players--;
        g_arm9_021F50D8->connections--;
    }
    if (g_arm9_021F50D8->closing == 0 && g_arm9_021F50D8->state == 6 && known == FALSE) {
        if (g_arm9_021F50D8->mode == 2 && error == 0) {
            func_020A5D60();
            func_020A6184(profileId);
        }
        return;
    }
    if (func_020A61A8(error, code, profileId)) {
        return;
    }
    if (error) {
        func_0209B864(error, code);
        return;
    }
    if (!g_arm9_021F50D8->closing && (g_arm9_021F50D8->mode == 2 || g_arm9_021F50D8->mode == 3)) {
        int n = g_arm9_021F50D8->players;
        if (g_arm9_021F50D8->profiles[n + 2] != 0) {
            g_arm9_021F50D8->aids[n + 1] = g_arm9_021F50D8->aids[n + 2];
            func_020A5F64(g_arm9_021F50D8->players + 1, g_arm9_021F50D8->players + 3);
        }
    }
    if (g_arm9_021F50D8->mode == 2) {
        if (!g_arm9_021F50D8->closing) {
            func_020A5D60();
        } else if (!g_arm9_021F50D8->players) {
            func_0209F518(1, g_arm9_0212A8C8, NULL);
        }
    } else if (!g_arm9_021F50D8->players) {
        func_0209F518(1, g_arm9_0212A8C8, NULL);
    }
    if (g_arm9_021F50D8->mode == 0 || g_arm9_021F50D8->mode == 1) {
        g_arm9_021F50D8->limit = g_arm9_021F50D8->connections;
        func_020AB988(g_arm9_021F50D8->reporting);
    }
    {
        DwcControl *control = g_arm9_021F50D8;
        if (control->closedCallback && known) {
            g_arm9_021F50D8->closedCallback(error, reason == 0, isServer, aid, func_0209F600(profileId), control->closedParam);
        }
    }
    if (!g_arm9_021F50D8->closing && g_arm9_021F50D8->mode == 2) {
        return;
    }
    if (g_arm9_021F50D8->players) {
        return;
    }
    func_020C2810();
    func_020A64F4();
    func_0209CD20(3);
}
