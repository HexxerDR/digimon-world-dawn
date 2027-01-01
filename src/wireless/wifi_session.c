/* arm9 0x020DD308-0x020DE564, 36 functions, with the file's own data (.data 0x0212F844-0x0212F914, .bss 0x021FA884-0x021FA888).
 * The session over the Nintendo Wi-Fi Connection (library DWC): connecting, login, friend list, matching two players and the
 * packets between them. WifiSession_GetInterface hands out the table of its functions.
 * Compiler 2.0/sp1p5 with -str noreuse (the same string stands several times).
 * The end at 0x020DE564 comes from the data: the next table 0x0212F914 stands behind the strings of this file.
 * Way of a session: WIRELESS_CMD_OPEN, LOG_IN (Internet, then login), UPDATE_FRIENDS, MATCH_ANYBODY or MATCH_FRIEND, CLOSE.
 * WifiSession_Update goes on with the step when the library is ready. */
#include "types.h"
#include "shared/dwc.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* Numbers of the library DWC, names from its headers */
enum {
    DWC_INIT_RESULT_DESTROY_OTHER_SETTING = 3,  /* the user data of the console was broken and has been made anew */
    DWC_CONNECTINET_AUTH_RELEASE = 2,
    DWC_INGAMESN_VALID = 1,
    DWC_INIT_WORK_SIZE = 0x700,
    DWC_UTILITY_WORK_SIZE = 0x40000
};

enum {
    DWC_STATUS_OFFLINE = 0,
    DWC_STATUS_ONLINE = 1,
    DWC_STATUS_PLAYING = 2,
    DWC_STATUS_MATCH_ANYBODY = 3,
    DWC_STATUS_MATCH_FRIEND = 4,
    DWC_STATUS_MATCH_SC_CL = 5,
    DWC_STATUS_MATCH_SC_SV = 6
};

/* WifiWork.matched */
enum {
    MATCH_NONE = 0,
    MATCH_FOUND = 1,
    MATCH_CANCELLED = 2
};

enum {
    PLAYERS = 2,                /* in one match */
    MAX_LOGIN_NAME = 25,        /* letters */
    PRODUCT_ID = 0x2b63,        /* of the game at the server, for DWC_InitFriendsMatch */
    RECEIVE_TIMEOUT = 15000,    /* milliseconds without a packet, then WifiSession_OnRecvTimeout */
    MAX_PLAYERS = 16,           /* numbers (aid) that the library can give out */
    MAX_EVALUATION = 0x7fffff
};

/* WirelessPacket.tag of the answers "OK" and "NG" */
#define TAG_PARTNER_READY 0x80000000

/* ---- types ---- */

/* A buffer for one packet, larger than the packet */
typedef union PacketBuffer {
    WirelessPacket packet;
    u8 bytes[0x200];
} PacketBuffer;

/* Work object of this kind of session, 0x123c bytes */
typedef struct WifiWork {
    s32 initResult;         /* 0x00: result of DWC_Init: 3 = WIRELESS_IS_USER_DATA_LOST */
    u16 connected : 1;      /* 0x04: to the Internet */
    u16 loggedIn : 1;
    u16 listReady : 1;      /* the friend list on the server is up to date */
    u16 matched : 2;        /* MATCH_ */
    u16 partnerLeft : 1;    /* the partner is gone */
    u16 sending : 1;        /* nobody sets it */
    u16 received : 1;       /* a packet came in since the last update; then none goes out in this one */
    u16 partnerReady : 1;   /* last answer of the partner: "OK" or "NG" */
    u16 unusedBits : 7;
    u8 pad6[0x1a];
    PacketBuffer send;      /* 0x0020 */
    PacketBuffer recv;      /* 0x0220 */
    FriendName name;        /* 0x0420 */
    u8 inet[0xc];           /* 0x0430: DWCInetControl */
    u8 match[0xdec];        /* 0x043c: DWCFriendsMatchControl */
    FriendRoster *roster;   /* 0x1228 */
    s32 error;              /* 0x122c */
    s32 errorType;          /* 0x1230 */
    s32 pingsUnanswered;    /* 0x1234: sent without an answer */
    u8 ownAid;              /* 0x1238: WIRELESS_NO_AID = none */
    u8 partnerAid;          /* 0x1239 */
    u8 pad123A[2];
} WifiWork;

/* ---- the functions of this file ---- */

void *WifiSession_Alloc(s32 name, u32 size, s32 align);
void WifiSession_Free(s32 name, void *block, u32 size);
void WifiSession_Update(WirelessState *state);
s32 WifiSession_SetName(WirelessState *state, void *text, s32 length);
s32 WifiSession_GetName(WirelessState *state, void *name);
s32 WifiSession_Command(WirelessState *state, s32 command, s32 value);
s32 WifiSession_Test(WirelessState *state, s32 question);
s32 WifiSession_GetLinkLevel(WirelessState *state);
void WifiSession_SetReceiver(WirelessState *state, void *onDone);
s32 WifiSession_Send(WirelessState *state, const void *data, s32 size, s32 tag);
u32 WifiSession_IsSending(WirelessState *state);
s32 WifiSession_SetRoster(WirelessState *state, void *roster);
u32 WifiSession_GetLastError(WirelessState *state);
void WifiSession_InitWork(void);
void WifiSession_RunUtility(void);
s32 WifiSession_InitDwc(void);
void WifiSession_ResetSend(void);
void WifiSession_ResetReceive(void);
s32 WifiSession_StartSend(const void *data, s32 size, s32 tag);
void WifiSession_StartReceive(void *dst, u32 size, void *onDone);
void WifiSession_SendPacket(WirelessState *state);
void WifiSession_ClearReceived(void);
void WifiSession_OnPing(void);
void WifiSession_OnRecvTimeout(u8 aid);
void WifiSession_OnSend(void);
void WifiSession_OnRecv(void);
void WifiSession_OnConnectionClosed(s32 error, s32 isLocal, s32 isServer, s32 aid);
void WifiSession_ReadFriendName(s32 place, s32 status, const char *text, void *param);
void WifiSession_OnFriendStatus(s32 place, s32 status, const char *text, void *param);
void WifiSession_OnFriendDeleted(void);
void WifiSession_OnBuddyFriend(void);
void WifiSession_OnServersUpdated(s32 error, s32 changed);
void WifiSession_OnLogin(s32 error);
void WifiSession_OnMatched(s32 error, s32 cancel);
s32 WifiSession_EvalPlayer(s32 player, void *param);

/* ---- variables ---- */

/* 0x0212F848 the sender can take a block now */
u8 gAnswerOk[] = "OK";
/* 0x0212F844 it can not */
u8 gAnswerNotReady[] = "NG";

/* 0x0212F84C 0 = this kind of session has no such function */
WirelessInterface gWifiSessionInterface = {
    WifiSession_Update,
    0,
    WifiSession_SetName,
    WifiSession_GetName,
    WifiSession_Command,
    WifiSession_Test,
    0,
    WifiSession_GetLinkLevel,
    0,
    0,
    0,
    WifiSession_SetReceiver,
    WifiSession_Send,
    WifiSession_IsSending,
    WifiSession_SetRoster,
    WifiSession_GetLastError,
};

/* 0x021FA884 0 = no such session is open */
static WifiWork *sWifiWork;

/* ---- functions ---- */

/* 0x020DD308: DWCAllocEx */
void *WifiSession_Alloc(s32 name, u32 size, s32 align)
{
    s32 interrupts = OS_DisableInterrupts();
    void *block;

    block = WirelessMemory_Alloc(size, align);
    OS_RestoreInterrupts(interrupts);
    return block;
}

/* 0x020DD33C: DWCFreeEx */
void WifiSession_Free(s32 name, void *block, u32 size)
{
    s32 interrupts;

    if (block == 0) {
        return;
    }
    interrupts = OS_DisableInterrupts();
    WirelessMemory_Free(block);
    OS_RestoreInterrupts(interrupts);
}

/* 0x020DD364 the table of this file's functions, a WirelessInterface */
const void *WifiSession_GetInterface(void)
{
    return &gWifiSessionInterface;
}

/* 0x020DD370 one round of the session: lets the library work and goes on to the next step when it is ready. An error of the
 * library ends in WIRELESS_STEP_ERROR */
void WifiSession_Update(WirelessState *state)
{
    WifiWork *work;
    FriendRoster *roster;
    u32 n;                      /* length of the name, then WifiWork.matched */
    u16 name[MAX_LOGIN_NAME + 1];

    switch (state->step) {
    case WIRELESS_STEP_CLOSING:
        work = sWifiWork;
        if (work->matched != MATCH_NONE) {
            DWC_CloseAllConnectionsHard();
            sWifiWork->matched = MATCH_NONE;
        } else if (work->loggedIn != 0) {
            DWC_ShutdownFriendsMatch();
            sWifiWork->loggedIn = 0;
        } else if (work->connected != 0) {
            if (DWC_CleanupInetAsync() != 0) {
                sWifiWork->connected = 0;
            }
        } else {
            if (work != 0) {
                WirelessMemory_Free(work);
                sWifiWork = 0;
            }
            Transfer_Delete();
            state->step = WIRELESS_STEP_CLOSED;
        }
        break;
    case WIRELESS_STEP_WIFI_CONNECTING:
        DWC_ProcessInet();
        if (DWC_CheckInet() != 0 && DWC_GetLastError(0) == 0) {
            work = sWifiWork;
            work->connected = 1;
            DWC_ReportUserData(work->roster);
            roster = work->roster;
            DWC_InitFriendsMatch(work->match, roster, PRODUCT_ID, "Digidwndskds", "SEmI1f", 0, 0, roster->friends, MAX_FRIENDS);
            MI_CpuFill8(name, 0, sizeof(name));
            n = sWifiWork->name.length;
            if (n > MAX_LOGIN_NAME) {
                n = MAX_LOGIN_NAME;
            }
            MI_CpuCopy8(sWifiWork->name.text, name, n * 2);
            DWC_LoginAsync(name, 0, WifiSession_OnLogin, 0);
            state->step = WIRELESS_STEP_WIFI_LOGIN;
        }
        break;
    case WIRELESS_STEP_WIFI_LOGIN:
        DWC_ProcessFriendsMatch();
        if (sWifiWork->loggedIn != 0) {
            sWifiWork->loggedIn = 1;
            DWC_CreateFriendKey(sWifiWork->roster);
            state->step = WIRELESS_STEP_WIFI_LOGGED_IN;
        }
        break;
    case WIRELESS_STEP_WIFI_LOGGED_IN:
        DWC_ProcessFriendsMatch();
        break;
    case WIRELESS_STEP_WIFI_MATCHING:
        DWC_ProcessFriendsMatch();
        n = sWifiWork->matched;
        if (n != MATCH_NONE) { /* the ROM asks for this first */
            if (n == MATCH_FOUND) {
                state->step = WIRELESS_STEP_WIFI_CONNECTED;
            } else if (n == MATCH_CANCELLED) {
                state->step = WIRELESS_STEP_WIFI_LOGGED_IN;
            }
        }
        break;
    case WIRELESS_STEP_WIFI_CONNECTED:
        DWC_ProcessFriendsMatch();
        WifiSession_SendPacket(state);
        WifiSession_ClearReceived();
        if (Transfer_GetError() > 0) {
            state->step = WIRELESS_STEP_ERROR;
        }
        break;
    }
    if (sWifiWork != 0 && DWC_GetLastErrorEx(&sWifiWork->error, &sWifiWork->errorType) != 0) {
        state->step = WIRELESS_STEP_ERROR;
    }
}

/* 0x020DD630 takes over the own name, which Session_SetName has written to gWirelessOwnName; text and length are not used. Only
 * before the login */
s32 WifiSession_SetName(WirelessState *state, void *text, s32 length)
{
    WifiWork *work = sWifiWork;
    u32 ok = (work != 0);
    u8 step;

    if (!ok) {
        return 0;
    }
    step = state->step;
    if (step != WIRELESS_STEP_CLOSED && step != WIRELESS_STEP_WIFI_OPEN) {
        return 0;
    }
    FriendName_Copy(&gWirelessOwnName, &work->name);
    return 1;
}

/* 0x020DD684 name: FriendName, written */
s32 WifiSession_GetName(WirelessState *state, void *name)
{
    FriendName_Copy(&gWirelessOwnName, name);
    return 1;
}

/* 0x020DD69C command: WIRELESS_CMD_. Answers 0 if it is not possible in this step. value is not used here: Session_Command has
 * stored it in gameMode or grade */
s32 WifiSession_Command(WirelessState *state, s32 command, s32 value)
{
    s32 accepted = 1;
    WifiWork *work;

    if (state->step == WIRELESS_STEP_ERROR && sWifiWork->error != 0) {
        sWifiWork->error = 0;
        DWC_ClearError();
    }
    switch (command) {
    case WIRELESS_CMD_WIFI_SETTINGS:
        if (state->step != WIRELESS_STEP_CLOSED) {
            accepted = 0;
        } else {
            WifiSession_RunUtility();
        }
        break;
    case WIRELESS_CMD_OPEN:
        if (state->step != WIRELESS_STEP_CLOSED) {
            accepted = 0;
        } else {
            Transfer_Create(state->version);
            sWifiWork = WirelessMemory_Alloc(sizeof(WifiWork), 32);
            WifiSession_InitWork();
            DWC_SetMemFunc(WifiSession_Alloc, WifiSession_Free);
            sWifiWork->connected = 0;
            sWifiWork->loggedIn = 0;
            sWifiWork->matched = MATCH_NONE;
            sWifiWork->partnerLeft = 0;
            sWifiWork->sending = 0;
            sWifiWork->received = 0;
            sWifiWork->partnerReady = 0;
            sWifiWork->pingsUnanswered = 0;
            sWifiWork->error = 0;
            DWC_ClearError();
            work = sWifiWork;
            work->initResult = WifiSession_InitDwc();
            state->step = WIRELESS_STEP_WIFI_OPEN;
        }
        break;
    case WIRELESS_CMD_CLOSE:
        state->step = WIRELESS_STEP_CLOSING;
        break;
    case WIRELESS_CMD_LOG_IN:
        work = sWifiWork;
        if (work->connected != 0) {
            accepted = 0;
        } else {
            DWC_InitInet(work->inet);
            DWC_SetAuthServer(DWC_CONNECTINET_AUTH_RELEASE);
            DWC_ConnectInetAsync();
            state->step = WIRELESS_STEP_WIFI_CONNECTING;
        }
        break;
    case WIRELESS_CMD_MATCH_ANYBODY:
        if (state->step != WIRELESS_STEP_WIFI_LOGGED_IN) {
            accepted = 0;
        } else {
            work = sWifiWork;
            if (work->listReady == 0) {
                accepted = 0;
            } else {
                work->matched = MATCH_NONE;
                DWC_AddMatchKeyString(0, "game_mtype", "anybodyfilterUSA");
                DWC_AddMatchKeyInt(0, "gmode", &state->gameMode);
                DWC_AddMatchKeyInt(0, "grade", &state->grade);
                DWC_ConnectToAnybodyAsync(PLAYERS, "game_mtype = 'anybodyfilterUSA'", WifiSession_OnMatched, 0,
                                          WifiSession_EvalPlayer, state);
                state->step = WIRELESS_STEP_WIFI_MATCHING;
            }
        }
        break;
    case WIRELESS_CMD_MATCH_FRIEND:
        if (state->step != WIRELESS_STEP_WIFI_LOGGED_IN) {
            accepted = 0;
        } else {
            work = sWifiWork;
            if (work->listReady == 0) {
                accepted = 0;
            } else {
                work->matched = MATCH_NONE;
                DWC_AddMatchKeyInt(0, "gmode", &state->gameMode);
                DWC_AddMatchKeyInt(0, "grade", &state->grade);
                DWC_ConnectToFriendsAsync(0, 0, PLAYERS, 0, WifiSession_OnMatched, 0, WifiSession_EvalPlayer, state);
                state->step = WIRELESS_STEP_WIFI_MATCHING;
            }
        }
        break;
    case WIRELESS_CMD_CANCEL_MATCH:
        if (DWC_IsValidCancelMatching() == 0) {
            accepted = 0;
        } else {
            DWC_CancelMatchingAsync();
        }
        break;
    case WIRELESS_CMD_UPDATE_FRIENDS:
        work = sWifiWork;
        work->listReady = 0;
        DWC_UpdateServersAsync(0, WifiSession_OnServersUpdated, 0, WifiSession_OnFriendStatus, 0, WifiSession_OnFriendDeleted, 0);
        DWC_SetBuddyFriendCallback(WifiSession_OnBuddyFriend, 0);
        break;
    }
    return accepted;
}

/* 0x020DDA24 question: WIRELESS_IS_ and its sisters; the answer is 0 or 1. The console with the smaller number is the host */
s32 WifiSession_Test(WirelessState *state, s32 question)
{
    s32 answer = 0;
    u8 own;
    u8 partner;

    switch (question) {
    case WIRELESS_IS_CLOSED:
        if (state->step == WIRELESS_STEP_CLOSED) {
            answer = 1;
        }
        break;
    case WIRELESS_IS_USER_DATA_LOST:
        if (sWifiWork->initResult == DWC_INIT_RESULT_DESTROY_OTHER_SETTING) {
            answer = 1;
        }
        break;
    case WIRELESS_IS_LOGGED_IN:
        if (state->step == WIRELESS_STEP_WIFI_LOGGED_IN) {
            answer = 1;
        }
        break;
    case WIRELESS_HAS_ERROR:
        if (state->step == WIRELESS_STEP_ERROR) {
            answer = 1;
        }
        break;
    case WIRELESS_IS_NAME_REFUSED:
        answer = DWC_GetIngamesnCheckResult() != DWC_INGAMESN_VALID;
        break;
    case WIRELESS_IS_CONNECTED:
        if (state->step == WIRELESS_STEP_WIFI_CONNECTED) {
            answer = 1;
        }
        break;
    case WIRELESS_HAS_PARTNER_LEFT:
        if (sWifiWork->partnerLeft == 1) {
            answer = 1;
        }
        break;
    case WIRELESS_IS_PARTNER_SILENT:
        if (sWifiWork->pingsUnanswered > 1) {
            answer = 1;
        }
        break;
    case WIRELESS_IS_FRIENDS_UPDATED:
        if (state->step == WIRELESS_STEP_WIFI_LOGGED_IN && sWifiWork->listReady != 0) {
            answer = 1;
        }
        break;
    case WIRELESS_IS_PARTNER_READY:
        if (sWifiWork->partnerReady == 1) {
            return 1;
        }
        break;
    case WIRELESS_IS_HOST:
        own = sWifiWork->ownAid;
        if (own != WIRELESS_NO_AID) {
            partner = sWifiWork->partnerAid;
            if (partner != WIRELESS_NO_AID && own < partner) {
                answer = 1;
            }
        }
        break;
    }
    return answer;
}

/* 0x020DDB94 how good the connection to the access point is, 0 to 3 */
s32 WifiSession_GetLinkLevel(WirelessState *state)
{
    u32 ok = (sWifiWork != 0);

    if (!ok) {
        return 0;
    }
    switch (DWC_GetLinkLevel()) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    default:
        return 0;
    }
}

/* 0x020DDC04 see Session_SetReceiver. Tells the partner "OK", or "NG" for onDone 0; it becomes WIRELESS_IS_PARTNER_READY there */
void WifiSession_SetReceiver(WirelessState *state, void *onDone)
{
    void *buffer = SessionBuffer_Get(state);
    s32 size = SessionBuffer_GetSize(state);

    WifiSession_StartReceive(buffer, size, onDone);
    if (onDone != 0) {
        Session_Send(gAnswerOk, 2, TAG_PARTNER_READY);
    } else {
        Session_Send(gAnswerNotReady, 2, TAG_PARTNER_READY);
    }
}

/* 0x020DDC60 see Session_Send */
s32 WifiSession_Send(WirelessState *state, const void *data, s32 size, s32 tag)
{
    return WifiSession_StartSend(data, size, tag);
}

/* 0x020DDC78 1 while a block is on its way or the library cannot send */
u32 WifiSession_IsSending(WirelessState *state)
{
    WifiWork *work = sWifiWork;

    if (work->partnerAid == WIRELESS_NO_AID) {
        return 1;
    }
    if (work->sending == 1) {
        return 1;
    }
    if (DWC_IsSendableReliable(work->partnerAid) == 0) {
        return 1;
    }
    return work->send.packet.tag != WIRELESS_NO_DATA;
}

/* 0x020DDCDC roster: FriendRoster of the save data; it has to be set before the login */
s32 WifiSession_SetRoster(WirelessState *state, void *roster)
{
    WifiWork *work = sWifiWork;
    u32 ok = (work != 0);

    if (!ok) {
        return 0;
    }
    work->roster = roster;
    return 1;
}

/* 0x020DDD0C the library's error number without its minus. One expression, not two returns: the ROM predicates both arms (moveq;
 * addne, ldrne, rsbne) */
u32 WifiSession_GetLastError(WirelessState *state)
{
    WifiWork *work = sWifiWork;
    u32 ok = (work != 0);

    return !ok ? 0 : -work->error;
}

/* 0x020DDD3C start values of sWifiWork. If Session_SetName was not called, the own name is that of the console's settings */
void WifiSession_InitWork(void)
{
    WifiWork *work = sWifiWork;
    OwnerInfo info;

    work->initResult = 0;
    work->connected = 0;
    work->loggedIn = 0;
    work->listReady = 0;
    work->matched = MATCH_NONE;
    work->partnerLeft = 0;
    work->sending = 0;
    work->received = 0;
    work->unusedBits = 0;
    MI_CpuFill8(&work->send, 0, sizeof(work->send));
    MI_CpuFill8(&work->recv, 0, sizeof(work->recv));
    MI_CpuFill8(&work->name, 0, sizeof(work->name));
    if (gWirelessOwnName.length == 0) {
        OS_GetOwnerInfo(&info);
        MI_CpuFill8(&gWirelessOwnName, 0, sizeof(gWirelessOwnName));
        gWirelessOwnName.length = info.nameLength;
        if (gWirelessOwnName.length > FRIEND_NAME_LENGTH) {
            gWirelessOwnName.length = FRIEND_NAME_LENGTH;
        }
        MI_CpuCopy8(info.name, gWirelessOwnName.text, gWirelessOwnName.length * 2);
    }
    FriendName_Copy(&gWirelessOwnName, &work->name);
    work->roster = 0;
    work->error = 0;
    work->errorType = 0;
    work->pingsUnanswered = 0;
    work->ownAid = WIRELESS_NO_AID;
    work->partnerAid = WIRELESS_NO_AID;
    WifiSession_ResetSend();
    WifiSession_ResetReceive();
}

/* 0x020DDE88 runs the library's own screens for the Wi-Fi settings; comes back when the player leaves them */
void WifiSession_RunUtility(void)
{
    void *work;

    DWC_CleanupInet();
    DWC_SetAuthServer(DWC_CONNECTINET_AUTH_RELEASE);
    work = WirelessMemory_Alloc(DWC_UTILITY_WORK_SIZE, 32);
    DWC_StartUtility(work, 1, 0x20);
    WirelessMemory_Free(work);
}

/* 0x020DDEC0 answers the result of DWC_Init */
s32 WifiSession_InitDwc(void)
{
    void *work;
    s32 result;

    DWC_CleanupInet();
    DWC_SetAuthServer(DWC_CONNECTINET_AUTH_RELEASE);
    work = WirelessMemory_Alloc(DWC_INIT_WORK_SIZE, 32);
    result = DWC_Init(work);
    WirelessMemory_Free(work);
    return result;
}

/* 0x020DDEF8 nothing to send any more, and the library is not busy with a packet */
void WifiSession_ResetSend(void)
{
    Transfer_ResetSend();
    sWifiWork->sending = 0;
}

/* 0x020DDF1C forgets the receiver */
void WifiSession_ResetReceive(void)
{
    Transfer_ResetReceive();
}

/* 0x020DDF28 gives a block to be sent in parts; 1 = accepted */
s32 WifiSession_StartSend(const void *data, s32 size, s32 tag)
{
    return Transfer_Send(data, size, tag);
}

/* 0x020DDF34 sets where the next block goes and the function for its end */
void WifiSession_StartReceive(void *dst, u32 size, void *onDone)
{
    Transfer_SetReceiver(dst, size, onDone);
}

/* 0x020DDF40 sends the next packet to the partner, if there is one and the library can take it */
void WifiSession_SendPacket(WirelessState *state)
{
    WifiWork *work = sWifiWork;

    if (work->partnerAid == WIRELESS_NO_AID) {
        return;
    }
    if (DWC_IsSendableReliable(work->partnerAid) == 0) {
        return;
    }
    if (sWifiWork->sending == 1 || sWifiWork->received == 1) {
        return;
    }
    if (Transfer_MakePacket(&work->send.packet, state->step, &sWifiWork->name) != 1) {
        return;
    }
    DWC_SendReliableBitmap(1 << sWifiWork->partnerAid, &work->send.packet, sizeof(WirelessPacket));
}

/* 0x020DDFD8 the received packet has been dealt with */
void WifiSession_ClearReceived(void)
{
    sWifiWork->received = 0;
}

/* 0x020DDFF4: DWCUserPingCallback, the partner has answered a ping */
void WifiSession_OnPing(void)
{
    sWifiWork->pingsUnanswered = 0;
}

/* 0x020DE010: DWCUserRecvTimeoutCallback, nothing has come for RECEIVE_TIMEOUT: asks the partner once, then hangs up */
void WifiSession_OnRecvTimeout(u8 aid)
{
    if (sWifiWork->partnerLeft == 1) {
        return;
    }
    sWifiWork->pingsUnanswered++;
    if (sWifiWork->pingsUnanswered <= 1 && DWC_Ping(aid) != 0) {
        return;
    }
    DWC_CloseConnectionHard(aid);
}

/* 0x020DE074: DWCUserSendCallback */
void WifiSession_OnSend(void)
{
    sWifiWork->sending = 0;
}

/* 0x020DE090: DWCUserRecvCallback, a packet of the partner lies in recv */
void WifiSession_OnRecv(void)
{
    WifiWork *work = sWifiWork;

    if (work->recv.packet.tag == TAG_PARTNER_READY) {
        if (work->recv.packet.data[0] == gAnswerOk[0] && work->recv.packet.data[1] == gAnswerOk[1]) {
            work->partnerReady = 1;
            return;
        }
        if (work->recv.packet.data[0] == gAnswerNotReady[0] && work->recv.packet.data[1] == gAnswerNotReady[1]) {
            work->partnerReady = 0;
            return;
        }
    }
    Transfer_TakePacket(&work->recv.packet);
    sWifiWork->received = 1;
}

/* 0x020DE130: DWCConnectionClosedCallback */
void WifiSession_OnConnectionClosed(s32 error, s32 isLocal, s32 isServer, s32 aid)
{
    WifiWork *work = sWifiWork;

    if (aid != work->ownAid && aid == work->partnerAid) {
        work->partnerLeft = 1;
    }
    sWifiWork->ownAid = WIRELESS_NO_AID;
    sWifiWork->partnerAid = WIRELESS_NO_AID;
}

/* 0x020DE184: takes the name out of the status text of a friend, where WifiSession_OnLogin of that console has put it */
void WifiSession_ReadFriendName(s32 place, s32 status, const char *text, void *param)
{
    FriendName name;

    if (DWC_Base64Decode(text, strlen(text), (char *)&name, sizeof(name)) != sizeof(name)) {
        return;
    }
    if (FriendName_IsEqual(name, sWifiWork->roster->names[place]) == 0) {
        FriendName_Copy(&name, &sWifiWork->roster->names[place]);
        sWifiWork->roster->changed = 1;
    }
}

/* 0x020DE284: DWCFriendStatusCallback. place: in the friend list. For OFFLINE and ONLINE the text is not read: it holds the name
 * only from PLAYING on. The ROM has a jump target of its own for every status */
void WifiSession_OnFriendStatus(s32 place, s32 status, const char *text, void *param)
{
    s32 hasName;

    switch (status) {
    case DWC_STATUS_ONLINE:
        hasName = 0;
        break;
    case DWC_STATUS_OFFLINE:
        hasName = 0;
        break;
    case DWC_STATUS_PLAYING:
        hasName = 1;
        break;
    case DWC_STATUS_MATCH_ANYBODY:
        hasName = 1;
        break;
    case DWC_STATUS_MATCH_FRIEND:
        hasName = 1;
        break;
    case DWC_STATUS_MATCH_SC_CL:
        hasName = 1;
        break;
    case DWC_STATUS_MATCH_SC_SV:
        hasName = 1;
        break;
    default:
        hasName = 0;
        break;
    }
    if (hasName != 0) {
        WifiSession_ReadFriendName(place, status, text, param);
    }
}

/* 0x020DE2FC: DWCDeleteFriendListCallback */
void WifiSession_OnFriendDeleted(void)
{
    sWifiWork->roster->changed = 1;
}

/* 0x020DE31C: DWCBuddyFriendCallback, a friend has added this player too */
void WifiSession_OnBuddyFriend(void)
{
    sWifiWork->roster->changed = 1;
}

/* 0x020DE33C: DWCUpdateServersCallback */
void WifiSession_OnServersUpdated(s32 error, s32 changed)
{
    if (error != 0) {
        return;
    }
    sWifiWork->listReady = 1;
    if (changed != 0) {
        sWifiWork->roster->changed = 1;
    }
}

/* 0x020DE37C: DWCLoginCallback. The own name becomes the status text that the friends see */
void WifiSession_OnLogin(s32 error)
{
    if (error != 0) {
        return;
    }
    DWC_SetOwnStatusData((const char *)&sWifiWork->name, sizeof(FriendName));
    DWC_SetConnectionClosedCallback(WifiSession_OnConnectionClosed, 0);
    DWC_SetUserSendCallback(WifiSession_OnSend);
    DWC_SetUserRecvCallback(WifiSession_OnRecv);
    sWifiWork->loggedIn = 1;
}

/* 0x020DE3E0: DWCMatchedCallback */
void WifiSession_OnMatched(s32 error, s32 cancel)
{
    s32 aid;
    u32 aids;

    if (error != 0) {
        return;
    }
    if (cancel == 0) {
        DWC_SetUserRecvTimeoutCallback(WifiSession_OnRecvTimeout);
        DWC_SetUserPingCallback(WifiSession_OnPing);
        sWifiWork->pingsUnanswered = 0;
        aids = DWC_GetAIDBitmap();
        for (aid = 0; aid < MAX_PLAYERS; aid++) {
            if (aids & (1 << aid)) {
                if (aid != DWC_GetMyAID()) {
                    DWC_SetRecvBuffer(aid, &sWifiWork->recv, sizeof(sWifiWork->recv));
                    DWC_SetRecvTimeoutTime(aid, RECEIVE_TIMEOUT);
                    sWifiWork->partnerAid = aid;
                } else {
                    sWifiWork->ownAid = aid;
                }
            }
        }
        sWifiWork->matched = MATCH_FOUND;
    } else {
        sWifiWork->matched = MATCH_CANCELLED;
    }
}

/* 0x020DE4D4: DWCEvalPlayerCallback. param: the WirelessState; the nearer the grade, the better, another gameMode = never */
s32 WifiSession_EvalPlayer(s32 player, void *param)
{
    WirelessState *state = param;
    s32 mode = DWC_GetMatchIntValue(player, "gmode", -1);
    s32 grade = DWC_GetMatchIntValue(player, "grade", -1);
    s32 distance;

    if (state == 0) {
        return -1;
    }
    if (mode == -1 || grade == -1) {
        return -1;
    }
    if (state->gameMode != mode) {
        return -1;
    }
    distance = state->grade - grade;
    if (distance < 0) {
        distance *= -1;
    }
    if (distance > MAX_EVALUATION) {
        distance = MAX_EVALUATION;
    }
    return MAX_EVALUATION - distance;
}
