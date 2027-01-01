/* arm9 0x020DE564-0x020DF9C0, 37 functions, with the file's own data
 * (.rodata 0x0211C094-0x0211C3A0, .data 0x0212F914-0x0212F954, .bss 0x021FA888-0x021FA88C). Compiler 2.0/sp1p5.
 * The session over local wireless (helper WH of the SDK): offering a session, searching for one, joining, and the packets
 * between the consoles. LocalSession_GetInterface hands out the table of its functions. At the end the two ways between the
 * letters of the game and Unicode.
 * Way of a session: the host goes OPEN, HOST_START, HOST_WAITS; the other console OPEN, SEARCH_START, SEARCHING, JOIN_START,
 * JOINING. The host's command WIRELESS_CMD_CONNECT makes it CONNECTED, the other one sees that in the host's packets and follows. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "shared/text.h"
#include "shared/wireless.h"

/* ---- constants ---- */

enum {
    GAME_GGID = 0x400412,       /* number of this game for the wireless library */
    MAX_FOUND = 4,              /* hosts in the list */
    FOUND_TIME = 240,        /* updates without a sign of a host until it leaves the list */
    CONSOLES = 2,               /* in one session, with the own one */
    MAX_AIDS = 16,              /* of the library */
    EVERY_PLAYER = -1,          /* LocalSession_RemovePlayer */
    UNICODE_MIDDLE_DOT = 0x30fb, /* for a letter that the table lacks; the way back gives LETTER_MIDDLE_DOT */
    UNICODE_END = 0xffff        /* gUnicodeLetters */
};

/* LocalSession_GetError */
enum {
    LOCAL_ERROR_NONE = 0,
    LOCAL_ERROR_NO_ROOM = 1,            /* the host has its player already */
    LOCAL_ERROR_DISCONNECTED = 2,
    LOCAL_ERROR_HOST_NOT_FOUND = 3,
    LOCAL_ERROR_OTHER = 5
};

/* One more of the library's WM_ERRCODE_ (wh.c) */
enum {
    WM_ERRCODE_OVER_MAX_ENTRY = 12
};

/* ---- types ---- */

/* What a console tells about itself in its beacon (user game info), 0x60 bytes */
typedef struct LocalInfo {
    FriendName name;
    u8 childCount;          /* 0x10: other consoles in its session */
    u8 ownAid;              /* 0x11: WIRELESS_NO_AID = not connected */
    u8 partnerAid;          /* 0x12: WIRELESS_NO_AID = none */
    u8 version;             /* 0x13: WirelessState.version */
    s32 gameMode;           /* 0x14: WirelessState.gameMode */
    u8 pad18[8];
    u8 info[WIRELESS_INFO_SIZE];    /* 0x20 */
} LocalInfo;

/* WMBssDesc of the library, 0xc0 bytes */
typedef struct BssDesc {
    u16 length;
    u16 rssi;
    u8 bssid[6];            /* 0x04 */
    u8 padA[0x32];
    u16 gameInfoLength;     /* 0x3c */
    u8 pad3E[0xc];
    u8 userGameInfoLength;  /* 0x4a */
    u8 pad4B[5];
    LocalInfo info;         /* 0x50 */
    u8 padB0[0x10];
} BssDesc;

/* A host that the search has found, 0xd0 bytes */
typedef struct FoundPlayer {
    BssDesc desc;
    u8 timer;               /* 0xc0: updates until it is dropped; 0 = free */
    u8 padC1[0xf];
} FoundPlayer;

typedef union SendBuffer {
    WirelessPacket packet;
    u8 bytes[0x100];
} SendBuffer;

typedef union RecvBuffer {
    WirelessPacket packets[CONSOLES];
    u8 bytes[0x100];
} RecvBuffer;

/* Work object of this kind of session. The three buffers that go to the library WM are aligned to 32 bytes, as the SDK asks
 * for. The layout shows it: tgid (2 bytes) is followed by own at 0x20, chosen (ends at 0x3c8) by send at 0x3e0, and the size is
 * 0x640 although the last field ends at 0x628 */
typedef struct LocalWork {
    u16 tgid;               /* number of this start as host */
    LocalInfo own __attribute__((aligned(32)));     /* 0x020 */
    FoundPlayer players[MAX_FOUND];     /* 0x080 */
    s32 playersChanged;     /* 0x3c0: the list of players is new */
    s32 chosen;             /* 0x3c4: player to join, -1 = none */
    SendBuffer send __attribute__((aligned(32)));   /* 0x3e0 */
    RecvBuffer recv __attribute__((aligned(32)));   /* 0x4e0 */
    s32 received[MAX_AIDS]; /* 0x5e0: 1 = the packet of this console is new */
    s32 notSent;            /* 0x620: 1 = WH_StepDS took no packet, the same one goes out again */
    s32 gameMode;           /* 0x624: WirelessState.gameMode */
} LocalWork;

/* The same letter in both alphabets */
typedef struct Letter {
    u16 game;               /* LETTER_ */
    u16 unicode;
} Letter;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

WirelessPacket *LocalSession_GetPacket(s32 aid);
WirelessPacket *LocalSession_GetOwnPacket(void);
u8 LocalSession_FindPartner(void);
void LocalSession_OnIndication(void);
void LocalSession_OnGameInfoSet(void);
void LocalSession_OnParentFound(BssDesc *desc);
void LocalSession_Update(WirelessState *state);
void LocalSession_Exchange(WirelessState *state);
s32 LocalSession_SetName(WirelessState *state, void *text, s32 length);
s32 LocalSession_GetName(WirelessState *state, void *name);
s32 LocalSession_Command(WirelessState *state, s32 command, s32 value);
s32 LocalSession_Test(WirelessState *state, s32 question);
s32 LocalSession_GetError(WirelessState *state);
s32 LocalSession_GetLinkLevel(WirelessState *state);
void LocalSession_SetInfo(WirelessState *state, const void *info, s32 size);
s32 LocalSession_CountPlayers(WirelessState *state);
u32 LocalSession_GetPlayer(WirelessState *state, s32 index, void *out);
void LocalSession_SetReceiver(WirelessState *state, void *onDone);
s32 LocalSession_Send(WirelessState *state, const void *data, s32 size, s32 tag);
u32 LocalSession_IsSending(WirelessState *state);
void LocalSession_SharePackets(void);
void LocalSession_PreparePacket(WirelessState *state);
void LocalSession_RemovePlayer(s32 index);
s32 LocalSession_AddPlayer(BssDesc *desc);
void LocalSession_RefreshPlayer(FoundPlayer *player, BssDesc *desc);
void LocalSession_InitWork(void);
void LocalSession_ResetSend(void);
void LocalSession_ResetReceive(void);
s32 LocalSession_StartSend(const void *data, s32 size, s32 tag);
void LocalSession_StartReceive(void *dst, u32 size, void *onDone);
void LocalSession_MakePacket(WirelessState *state);
void LocalSession_TakePacket(void);
u16 Letter_FromUnicode(u16 unicode);
u16 Letter_ToUnicode(u16 letter);

/* ---- tables and variables ---- */

/* 0x0211C094 The address "every console" for the search */
const u8 gAnyBssid[6] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

/* 0x0211C09C Letters of the game with their Unicode letters. 9632 = black square: letters without one */
const Letter gUnicodeLetters[193] = {
    { 0, 12288 }, { 1, 65296 }, { 2, 65297 }, { 3, 65298 },
    { 4, 65299 }, { 5, 65300 }, { 6, 65301 }, { 7, 65302 },
    { 8, 65303 }, { 9, 65304 }, { 10, 65305 }, { 11, 65295 },
    { 12, 65285 }, { 13, 65306 }, { 14, 8217 }, { 15, 8221 },
    { 16, 12539 }, { 17, 65292 }, { 18, 65294 }, { 19, 65281 },
    { 20, 65311 }, { 21, 65288 }, { 22, 65289 }, { 23, 65291 },
    { 24, 65293 }, { 25, 65309 }, { 26, 12540 }, { 27, 65374 },
    { 28, 8230 }, { 29, 12300 }, { 30, 12301 }, { 31, 177 },
    { 32, 65313 }, { 33, 65314 }, { 34, 65315 }, { 35, 65316 },
    { 36, 65317 }, { 37, 65318 }, { 38, 65319 }, { 39, 65320 },
    { 40, 65321 }, { 41, 65322 }, { 42, 65323 }, { 43, 65324 },
    { 44, 65325 }, { 45, 65326 }, { 46, 65327 }, { 47, 65328 },
    { 48, 65329 }, { 49, 65330 }, { 50, 65331 }, { 51, 65332 },
    { 52, 65333 }, { 53, 65334 }, { 54, 65335 }, { 55, 65336 },
    { 56, 65337 }, { 57, 65338 }, { 58, 65345 }, { 59, 65346 },
    { 60, 65347 }, { 61, 65348 }, { 62, 65349 }, { 63, 65350 },
    { 64, 65351 }, { 65, 65352 }, { 66, 65353 }, { 67, 65354 },
    { 68, 65355 }, { 69, 65356 }, { 70, 65357 }, { 71, 65358 },
    { 72, 65359 }, { 73, 65360 }, { 74, 65361 }, { 75, 65362 },
    { 76, 65363 }, { 77, 65364 }, { 78, 65365 }, { 79, 65366 },
    { 80, 65367 }, { 81, 65368 }, { 82, 65369 }, { 83, 65370 },
    { 84, 65290 }, { 85, 215 }, { 86, 8208 }, { 87, 8594 },
    { 88, 8592 }, { 89, 8593 }, { 90, 8595 }, { 91, 65286 },
    { 92, 65505 }, { 93, 9650 }, { 94, 23798 }, { 95, 9632 },
    { 96, 945 }, { 97, 946 }, { 98, 947 }, { 99, 949 },
    { 100, 948 }, { 101, 8734 }, { 102, 65312 }, { 103, 9834 },
    { 104, 9733 }, { 105, 65283 }, { 106, 65307 }, { 107, 65284 },
    { 108, 9632 }, { 109, 9632 }, { 110, 9632 }, { 111, 9632 },
    { 112, 9632 }, { 113, 9632 }, { 114, 9632 }, { 115, 9632 },
    { 116, 9632 }, { 117, 9632 }, { 118, 9632 }, { 119, 9632 },
    { 120, 32854 }, { 121, 38343 }, { 122, 28779 }, { 123, 29539 },
    { 124, 39080 }, { 125, 37489 }, { 126, 27700 }, { 127, 38647 },
    { 128, 9632 }, { 129, 9632 }, { 130, 9632 }, { 131, 9632 },
    { 132, 9632 }, { 133, 9632 }, { 134, 9632 }, { 135, 9632 },
    { 136, 9632 }, { 137, 9632 }, { 138, 9632 }, { 139, 9632 },
    { 140, 9632 }, { 141, 9632 }, { 142, 9632 }, { 143, 9632 },
    { 144, 9632 }, { 145, 9632 }, { 146, 9632 }, { 147, 9632 },
    { 148, 9632 }, { 149, 9632 }, { 150, 9632 }, { 151, 9632 },
    { 152, 9632 }, { 153, 9632 }, { 154, 9632 }, { 155, 9632 },
    { 156, 9632 }, { 157, 9632 }, { 158, 9632 }, { 159, 9632 },
    { 160, 9632 }, { 161, 9632 }, { 162, 9632 }, { 163, 9632 },
    { 164, 9632 }, { 165, 9632 }, { 166, 9632 }, { 167, 9632 },
    { 168, 9632 }, { 169, 9632 }, { 170, 9632 }, { 171, 9632 },
    { 172, 9632 }, { 173, 9632 }, { 174, 9632 }, { 175, 9632 },
    { 176, 9632 }, { 177, 9632 }, { 178, 9632 }, { 179, 9632 },
    { 180, 9632 }, { 181, 9632 }, { 182, 9632 }, { 183, 9632 },
    { 184, 9632 }, { 185, 9632 }, { 186, 9632 }, { 187, 9632 },
    { 188, 9632 }, { 189, 9632 }, { 190, 9632 }, { 191, 9632 },
    { LETTER_END, UNICODE_END },
};

/* 0x0212F914 0 = this kind of session has no such function */
WirelessInterface gLocalSessionInterface = {
    LocalSession_Update,
    LocalSession_Exchange,
    LocalSession_SetName,
    LocalSession_GetName,
    LocalSession_Command,
    LocalSession_Test,
    LocalSession_GetError,
    LocalSession_GetLinkLevel,
    LocalSession_SetInfo,
    LocalSession_CountPlayers,
    LocalSession_GetPlayer,
    LocalSession_SetReceiver,
    LocalSession_Send,
    LocalSession_IsSending,
    0,
    0,
};

/* 0x021FA888 0 = no such session is open */
static LocalWork *sLocalWork;

/* ---- functions ---- */

/* Used where the ROM reads the pointer before the value that goes through it (LocalSession_Update, LocalSession_Command) */
static inline LocalWork *GetWork(void)
{
    return sLocalWork;
}

/* 1 = this console offers the session (parent of the library), 0 = it searches for one (child) */
static inline BOOL IsHost(WirelessState *state)
{
    return state->isHost == 1;
}

/* 0x020DE564 the table of this file's functions, a WirelessInterface */
const void *LocalSession_GetInterface(void)
{
    return &gLocalSessionInterface;
}

/* 0x020DE570: the last packet of a console. There is room for two; the third place that the test lets through runs into
 * received[] behind the buffer */
WirelessPacket *LocalSession_GetPacket(s32 aid)
{
    if (aid < 0 || aid > CONSOLES) {
        return 0;
    }
    return &sLocalWork->recv.packets[aid];
}

/* 0x020DE5A4 the packet that goes out */
WirelessPacket *LocalSession_GetOwnPacket(void)
{
    return &sLocalWork->send.packet;
}

/* 0x020DE5B8: for the host: aid of the only partner, WIRELESS_NO_AID = none or several */
u8 LocalSession_FindPartner(void)
{
    u16 children = WH_GetBitmap() & 0xfffe;
    s32 aid = 0;

    if (MATH_CountPopulation(children) != 1) {
        return WIRELESS_NO_AID;
    }
    for (; aid < MAX_AIDS; aid++) {
        if ((children & (1 << aid)) != 0) {
            return aid;
        }
    }
    return 0;
}

/* 0x020DE610: callback for WM_SetIndCallback */
void LocalSession_OnIndication(void)
{
}

/* 0x020DE614: callback for WM_SetGameInfo */
void LocalSession_OnGameInfoSet(void)
{
}

/* 0x020DE618: callback for WH_StartScan, the search has found a host. Those that have a player already or want to do something else
 * are passed by */
void LocalSession_OnParentFound(BssDesc *desc)
{
    LocalInfo *info;
    FoundPlayer *player;
    s32 i;

    if (desc->gameInfoLength == 0 || desc->userGameInfoLength != sizeof(LocalInfo)) {
        return;
    }
    info = &desc->info;
    if (info != 0 && (info->childCount >= 1 || info->gameMode != sLocalWork->gameMode)) {
        return;
    }
    player = sLocalWork->players;
    for (i = 0; i < MAX_FOUND; i++, player++) {
        if (player != 0 && player->desc.bssid[0] == desc->bssid[0] && player->desc.bssid[1] == desc->bssid[1]
            && player->desc.bssid[2] == desc->bssid[2] && player->desc.bssid[3] == desc->bssid[3]
            && player->desc.bssid[4] == desc->bssid[4] && player->desc.bssid[5] == desc->bssid[5]) {
            LocalSession_RefreshPlayer(player, desc);
            return;
        }
    }
    LocalSession_AddPlayer(desc);
}

/* 0x020DE6F0 one round of the session: goes on to the next step when the library or the partner is ready */
void LocalSession_Update(WirelessState *state)
{
    s32 i;
    u16 channel;
    s32 count;
    FoundPlayer *player;

    if (state->step == WIRELESS_STEP_CLOSED) {
        return;
    }

    switch (WH_GetSystemState()) {
    case WH_SYSSTATE_CONNECT_FAIL:
    case WH_SYSSTATE_ERROR:
    case WH_SYSSTATE_FATAL:
        LocalSession_ResetReceive();
        LocalSession_ResetSend();
        WH_Finalize();
        state->step = WIRELESS_STEP_ERROR;
        break;
    case WH_SYSSTATE_MEASURECHANNEL:
        channel = WH_GetMeasureChannel();
        GetWork()->tgid = WM_GetNextTgid();
        WH_ParentConnect(WH_CONNECTMODE_DS_PARENT, sLocalWork->tgid, channel);
        break;
    }

    switch (state->step) {
    case WIRELESS_STEP_HOST_START:
        if (WH_GetSystemState() == WH_SYSSTATE_IDLE) {
            WH_StartMeasureChannel();
            MI_CpuFill8(&sLocalWork->recv, 0, sizeof(sLocalWork->recv));
            state->step = WIRELESS_STEP_HOST_WAITS;
        }
        break;

    case WIRELESS_STEP_HOST_WAITS:
        if (WH_GetSystemState() == WH_SYSSTATE_DATASHARING) {
            count = sLocalWork->own.childCount;
            GetWork()->own.childCount = MATH_CountPopulation(WH_GetBitmap()) - 1;
            if (GetWork()->own.childCount < count) {
                MI_CpuFill8(&GetWork()->recv, 0, sizeof(GetWork()->recv));
            }
            GetWork()->own.ownAid = 0;
            GetWork()->own.partnerAid = LocalSession_FindPartner();
            GetWork()->own.gameMode = GetWork()->gameMode;
            WM_SetGameInfo(LocalSession_OnGameInfoSet, (const u16 *)&GetWork()->own, sizeof(LocalInfo), GAME_GGID,
                           GetWork()->tgid, 1);
        }
        break;

    case WIRELESS_STEP_SEARCH_START:
        if (WH_GetSystemState() == WH_SYSSTATE_IDLE) {
            LocalSession_RemovePlayer(EVERY_PLAYER);
            GetWork()->chosen = -1;
            GetWork()->playersChanged = 1;
            WH_StartScan((void (*)(void *))LocalSession_OnParentFound, (const u16 *)gAnyBssid, 0);
            state->step = WIRELESS_STEP_SEARCHING;
        }
        break;

    case WIRELESS_STEP_SEARCHING:
        GetWork()->own.ownAid = WIRELESS_NO_AID;
        GetWork()->own.partnerAid = WIRELESS_NO_AID;
        for (i = 0; i < MAX_FOUND; i++) {
            if (GetWork()->players[i].timer != 0) {
                GetWork()->players[i].timer--;
            }
        }
        for (i = 0; i < MAX_FOUND; i++) {
            if (GetWork()->players[i].timer - 1 == 0) {
                LocalSession_RemovePlayer(i);
                i = 0;
                GetWork()->playersChanged = 1;
            }
        }
        break;

    case WIRELESS_STEP_JOIN_START:
        if (WH_GetSystemState() == WH_SYSSTATE_SCANNING) {
            WH_EndScan();
        } else if (WH_GetSystemState() == WH_SYSSTATE_IDLE) {
            player = &GetWork()->players[GetWork()->chosen];
            WH_PrintBssDesc(player);
            WH_ChildConnect(WH_CONNECTMODE_DS_CHILD, player);
            state->step = WIRELESS_STEP_JOINING;
        }
        break;

    case WIRELESS_STEP_JOINING:
        if (WH_GetSystemState() == WH_SYSSTATE_DATASHARING) {
            GetWork()->own.ownAid = WM_GetAID();
            GetWork()->own.partnerAid = 0;
            if (LocalSession_GetPacket(sLocalWork->own.partnerAid)->step == WIRELESS_STEP_CONNECTED) {
                state->step = WIRELESS_STEP_CONNECTED;
            }
        }
        break;

    case WIRELESS_STEP_CLOSING:
        if (WH_GetSystemState() == WH_SYSSTATE_DATASHARING) {
            WH_Finalize();
        } else if (WH_GetSystemState() == WH_SYSSTATE_SCANNING) {
            WH_EndScan();
        } else if (WH_GetSystemState() == WH_SYSSTATE_IDLE) {
            WH_End();
        } else if (WH_GetSystemState() == WH_SYSSTATE_STOP) {
            if (sLocalWork != 0) {
                WirelessMemory_Free(sLocalWork);
                sLocalWork = 0;
            }
            Transfer_Delete();
            state->step = WIRELESS_STEP_CLOSED;
        }
        break;

    case WIRELESS_STEP_CONNECTED:
        if (LocalSession_GetPacket(sLocalWork->own.partnerAid)->step == WIRELESS_STEP_LEAVING) {
            state->step = WIRELESS_STEP_LEAVING;
            break;
        }
        if (IsHost(state) && MATH_CountPopulation(WH_GetBitmap()) - 1 == 0) {
            LocalSession_ResetReceive();
            LocalSession_ResetSend();
            WH_Finalize();
            state->step = WIRELESS_STEP_ERROR;
        }
        if (Transfer_GetError() > 0) {
            LocalSession_ResetReceive();
            LocalSession_ResetSend();
            WH_Finalize();
            state->step = WIRELESS_STEP_ERROR;
        }
        break;

    case WIRELESS_STEP_LEAVING:
        if (IsHost(state)) {
            if (MATH_CountPopulation(WH_GetBitmap()) - 1 == 0) {
                WH_Finalize();
                state->step = WIRELESS_STEP_CLOSING;
            }
        } else if (LocalSession_GetPacket(sLocalWork->own.partnerAid)->step == WIRELESS_STEP_LEAVING) {
            WH_Finalize();
            state->step = WIRELESS_STEP_CLOSING;
        }
        break;
    }
}

/* 0x020DEC1C fetches the packets of the others and makes the own next one; once in every frame */
void LocalSession_Exchange(WirelessState *state)
{
    if (state->step == WIRELESS_STEP_CLOSED) {
        return;
    }
    LocalSession_SharePackets();
    LocalSession_PreparePacket(state);
}

/* 0x020DEC40 takes over the own name, which Session_SetName has written to gWirelessOwnName; text and length are not used. Only
 * before a search or an offer. In the step CLOSED sLocalWork is 0 and this writes to 0x20: the original does not test it */
s32 LocalSession_SetName(WirelessState *state, void *text, s32 length)
{
    if (state->step != WIRELESS_STEP_CLOSED && state->step != WIRELESS_STEP_OPEN) {
        return 0;
    }
    FriendName_Copy(&gWirelessOwnName, &sLocalWork->own.name);
    return 1;
}

/* 0x020DEC7C name: FriendName, written */
s32 LocalSession_GetName(WirelessState *state, void *name)
{
    FriendName_Copy(&gWirelessOwnName, name);
    return 1;
}

/* 0x020DEC94 command: WIRELESS_CMD_. Answers 0 if it is not possible in this step */
s32 LocalSession_Command(WirelessState *state, s32 command, s32 value)
{
    s32 accepted = 1;

    switch (command) {
    case WIRELESS_CMD_OPEN:
        if (state->step != WIRELESS_STEP_CLOSED) {
            accepted = 0;
            break;
        }
        Transfer_Create(state->version);
        sLocalWork = WirelessMemory_Alloc(sizeof(LocalWork), 32);
        LocalSession_InitWork();
        sLocalWork->own.version = state->version;
        WH_Initialize();
        WM_SetIndCallback(LocalSession_OnIndication);
        WH_SetGgid(GAME_GGID);
        LocalSession_RemovePlayer(EVERY_PLAYER);
        GetWork()->chosen = -1;
        MI_CpuFill8(&sLocalWork->send, 0, sizeof(sLocalWork->send));
        MI_CpuFill8(&sLocalWork->recv, 0, sizeof(sLocalWork->recv));
        sLocalWork->gameMode = state->gameMode;
        state->isHost = 0;
        state->opened = 1;
        LocalSession_SetInfo(0, gWirelessOwnInfo, gWireless.infoSize);
        state->step = WIRELESS_STEP_OPEN;
        break;
    case WIRELESS_CMD_WAIT_FOR_PLAYER:
        state->isHost = 1;
        state->step = WIRELESS_STEP_HOST_START;
        break;
    case WIRELESS_CMD_SEARCH_PLAYERS:
        state->isHost = 0;
        state->step = WIRELESS_STEP_SEARCH_START;
        break;
    case WIRELESS_CMD_CLOSE:
        if (WH_GetSystemState() == WH_SYSSTATE_STOP) {
            state->step = WIRELESS_STEP_CLOSED;
            break;
        }
        if (WH_GetSystemState() == WH_SYSSTATE_DATASHARING) {
            if (state->step == WIRELESS_STEP_LEAVING) {
                break;
            }
            if (state->step == WIRELESS_STEP_CONNECTED) {
                state->step = WIRELESS_STEP_LEAVING;
                break;
            }
        }
        state->step = WIRELESS_STEP_CLOSING;
        break;
    case WIRELESS_CMD_CONNECT:
        if (IsHost(state)) {
            if (MATH_CountPopulation(WH_GetBitmap()) - 1 == 0) {
                LocalSession_ResetReceive();
                LocalSession_ResetSend();
                WH_Finalize();
                state->step = WIRELESS_STEP_ERROR;
            } else if (LocalSession_GetPacket(sLocalWork->own.partnerAid)->step != WIRELESS_STEP_JOINING) {
                accepted = 0;
            } else {
                state->step = WIRELESS_STEP_CONNECTED;
            }
        } else if (state->step == WIRELESS_STEP_SEARCHING) {
            if (sLocalWork->players[value].timer == 0) {
                accepted = 0;
            } else {
                sLocalWork->chosen = value;
                state->step = WIRELESS_STEP_JOIN_START;
            }
        }
        break;
    }
    return accepted;
}

/* 0x020DEEDC question: WIRELESS_IS_ and its sisters; the answer is 0 or 1 */
s32 LocalSession_Test(WirelessState *state, s32 question)
{
    s32 answer = 0;

    switch (question) {
    case WIRELESS_IS_CLOSED:
        if (state->step == WIRELESS_STEP_CLOSED) {
            answer = 1;
        }
        break;
    case WIRELESS_IS_HOST:
        if (state->isHost == 1) {
            answer = 1;
        }
        break;
    case WIRELESS_PLAYERS_CHANGED:
        if (state->isHost == 1) {
            answer = 1;
        }
        if (answer != 0) {
            answer = 0;
        } else {
            answer = sLocalWork->playersChanged;
            sLocalWork->playersChanged = 0;
        }
        break;
    case WIRELESS_IS_IDLE:
        if (WH_GetSystemState() == WH_SYSSTATE_IDLE) {
            answer = 1;
        }
        break;
    case WIRELESS_HAS_ERROR:
        if (state->step == WIRELESS_STEP_ERROR) {
            answer = 1;
        }
        break;
    case WIRELESS_IS_CONNECTED:
        if (state->step == WIRELESS_STEP_CONNECTED) {
            answer = 1;
        }
        break;
    case WIRELESS_IS_PARTNER_READY:
        if (sLocalWork->own.partnerAid != WIRELESS_NO_AID &&
            LocalSession_GetPacket(sLocalWork->own.partnerAid)->ready == 1) {
            answer = 1;
        }
        break;
    case WIRELESS_HAS_PARTNER_LEFT:
        if (state->step != WIRELESS_STEP_CONNECTED) {
            answer = 1;
        }
        break;
    }
    return answer;
}

/* 0x020DEFF4 answers LOCAL_ERROR_, why the session is in the step ERROR. No caller */
s32 LocalSession_GetError(WirelessState *state)
{
    s32 error = LOCAL_ERROR_OTHER;

    if (state->step != WIRELESS_STEP_ERROR) {
        return LOCAL_ERROR_NONE;
    }
    switch (WH_GetLastError()) {
    case WM_ERRCODE_OVER_MAX_ENTRY:
        error = LOCAL_ERROR_NO_ROOM;
        break;
    case WH_ERRCODE_DISCONNECTED:
        error = LOCAL_ERROR_DISCONNECTED;
        break;
    case WH_ERRCODE_PARENT_NOT_FOUND:
        error = LOCAL_ERROR_HOST_NOT_FOUND;
        break;
    case WH_ERRCODE_LOST_PARENT:
        error = LOCAL_ERROR_NO_ROOM;
        break;
    }
    return error;
}

/* 0x020DF05C how good the connection is, 0 to 3 */
s32 LocalSession_GetLinkLevel(WirelessState *state)
{
    u32 ok = (sLocalWork != 0);

    if (!ok) {
        return 0;
    }
    if (state->step != WIRELESS_STEP_CONNECTED) {
        return 0;
    }
    switch (WM_GetLinkLevel()) {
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

/* 0x020DF0DC info: bytes that go into the beacon beside the own name, up to 64 */
void LocalSession_SetInfo(WirelessState *state, const void *info, s32 size)
{
    u32 ok = (sLocalWork != 0);

    if (!ok || size < 0 || size > WIRELESS_INFO_SIZE) {
        return;
    }
    MI_CpuFill8(sLocalWork->own.info, 0, WIRELESS_INFO_SIZE);
    if (size > 0) {
        MI_CpuCopy8(info, sLocalWork->own.info, size);
    }
}

/* 0x020DF14C number of players: for the host the connected ones, else the hosts found */
s32 LocalSession_CountPlayers(WirelessState *state)
{
    s32 count = 0;
    s32 i;
    u32 ok = (sLocalWork != 0);

    if (!ok) {
        return 0;
    }
    if (IsHost(state)) {
        if (sLocalWork->own.ownAid == WIRELESS_NO_AID) {
            return 0;
        }
        count = sLocalWork->own.childCount;
    } else {
        for (i = 0; i < MAX_FOUND; i++) {
            if (sLocalWork->players[i].timer != 0) {
                count++;
            }
        }
    }
    return count;
}

/* 0x020DF1EC name and information of one of these players. out: WirelessEntry or 0. The host knows only the name of its partner,
 * and index does not matter there. Answers 0 if there is no such player */
u32 LocalSession_GetPlayer(WirelessState *state, s32 index, void *out)
{
    WirelessEntry *entry = out;
    u32 ok = (sLocalWork != 0);

    if (!ok) {
        return FALSE;
    }
    sLocalWork->playersChanged = 0;
    if (IsHost(state)) {
        WirelessPacket *packet;
        u8 aid = sLocalWork->own.partnerAid;
        BOOL result = FALSE;

        if (aid == WIRELESS_NO_AID) {
            return result;
        }
        packet = LocalSession_GetPacket(aid);
        if (entry != 0) {
            FriendName_Copy(&packet->name, &entry->name);
            MI_CpuFill8(entry->info, 0, WIRELESS_INFO_SIZE);
        }
        return TRUE;
    } else {
        LocalInfo *info;
        BOOL result = FALSE;

        if (sLocalWork->players[index].timer == 0) {
            return result;
        }
        info = &sLocalWork->players[index].desc.info;
        if (info != 0) {
            if (entry != 0) {
                FriendName_Copy(&info->name, &entry->name);
                MI_CpuCopy8(info->info, entry->info, WIRELESS_INFO_SIZE);
            }
            return TRUE;
        }
        return TRUE;
    }
}

/* 0x020DF2F4 see Session_SetReceiver */
void LocalSession_SetReceiver(WirelessState *state, void *onDone)
{
    void *buffer = SessionBuffer_Get(state);
    s32 size = SessionBuffer_GetSize(state);

    LocalSession_StartReceive(buffer, size, onDone);
}

/* 0x020DF324 see Session_Send */
s32 LocalSession_Send(WirelessState *state, const void *data, s32 size, s32 tag)
{
    return LocalSession_StartSend(data, size, tag);
}

/* 0x020DF33C 1 while a part of a block lies in the own packet */
u32 LocalSession_IsSending(WirelessState *state)
{
    return LocalSession_GetOwnPacket()->tag != WIRELESS_NO_DATA;
}

/* 0x020DF35C: hands the own packet over and fetches the others */
void LocalSession_SharePackets(void)
{
    u16 *data;
    u16 aid;
    WirelessPacket *packet;

    if (WH_GetSystemState() == WH_SYSSTATE_DATASHARING) {
        if (WH_StepDS(LocalSession_GetOwnPacket()) != 0) {
            for (aid = 0; aid < CONSOLES; aid++) {
                data = 0;
                if ((WH_GetBitmap() & (1 << aid)) != 0) {
                    data = WH_GetSharedDataAdr(aid);
                }
                packet = LocalSession_GetPacket(aid);
                if (data != 0) {
                    MI_CpuCopy8(data, packet, sizeof(WirelessPacket));
                    sLocalWork->received[aid] = 1;
                } else {
                    sLocalWork->received[aid] = 0;
                    if (packet != 0) {
                        packet->tag = WIRELESS_NO_DATA;
                    }
                }
            }
            for (; aid < MAX_AIDS; aid++) {
                packet = LocalSession_GetPacket(aid);
                if (packet != 0) {
                    packet->tag = WIRELESS_NO_DATA;
                }
                sLocalWork->received[aid] = 0;
            }
            sLocalWork->notSent = 0;
            LocalSession_TakePacket();
        } else {
            for (aid = 0; aid < MAX_AIDS; aid++) {
                sLocalWork->received[aid] = 0;
            }
            sLocalWork->notSent = 1;
        }
    } else {
        for (aid = 0; aid < MAX_AIDS; aid++) {
            sLocalWork->received[aid] = 0;
        }
        sLocalWork->notSent = 0;
    }
}

/* 0x020DF4E8 makes the next packet, unless the last one has to go out again */
void LocalSession_PreparePacket(WirelessState *state)
{
    LocalSession_GetOwnPacket();
    if (sLocalWork->notSent == 0) {
        LocalSession_MakePacket(state);
    }
}

/* 0x020DF518: takes a host out of the list, the ones behind move up; EVERY_PLAYER = all */
void LocalSession_RemovePlayer(s32 index)
{
    if (index < 0) {
        MI_CpuFill8(sLocalWork->players, 0, sizeof(sLocalWork->players));
        return;
    }
    if (index >= MAX_FOUND) {
        return;
    }
    for (; index < MAX_FOUND - 1; index++) {
        MI_CpuCopy8(&sLocalWork->players[index + 1], &sLocalWork->players[index], sizeof(FoundPlayer));
    }
    MI_CpuFill8(&sLocalWork->players[index], 0, sizeof(FoundPlayer));
}

/* 0x020DF5B4: puts a host into the first free place */
s32 LocalSession_AddPlayer(BssDesc *desc)
{
    s32 i;
    FoundPlayer *player;

    if (desc == 0) {
        return 0;
    }
    player = sLocalWork->players;
    for (i = 0; i < MAX_FOUND; i++, player++) {
        if (player != 0 && player->timer == 0) {
            player->desc = *desc;
            player->timer = FOUND_TIME;
            sLocalWork->playersChanged = 1;
            return 1;
        }
    }
    return 0;
}

/* 0x020DF638 a host of the list was found again: new data, full time */
void LocalSession_RefreshPlayer(FoundPlayer *player, BssDesc *desc)
{
    player->desc = *desc;
    player->timer = FOUND_TIME;
    sLocalWork->playersChanged = 1;
}

/* 0x020DF67C start values of sLocalWork. If Session_SetName was not called, the own name is that of the console's settings */
void LocalSession_InitWork(void)
{
    OwnerInfo info;
    LocalWork *work = sLocalWork;
    WirelessPacket *packet;
    s32 i;

    work->tgid = WM_GetNextTgid();
    MI_CpuFill8(&work->own, 0, sizeof(work->own));
    if (gWirelessOwnName.length == 0) {
        OS_GetOwnerInfo(&info);
        MI_CpuFill8(&gWirelessOwnName, 0, sizeof(gWirelessOwnName));
        gWirelessOwnName.length = info.nameLength;
        if (gWirelessOwnName.length > FRIEND_NAME_LENGTH) {
            gWirelessOwnName.length = FRIEND_NAME_LENGTH;
        }
        MI_CpuCopy8(info.name, gWirelessOwnName.text, gWirelessOwnName.length * 2);
    }
    FriendName_Copy(&gWirelessOwnName, &sLocalWork->own.name);
    if (gWireless.infoSize == 0) {
        MI_CpuFill8(gWirelessOwnInfo, 0, sizeof(gWirelessOwnInfo));
    }
    LocalSession_SetInfo(0, gWirelessOwnInfo, gWireless.infoSize);
    work->own.ownAid = WIRELESS_NO_AID;
    work->own.partnerAid = WIRELESS_NO_AID;
    LocalSession_RemovePlayer(EVERY_PLAYER);
    work->playersChanged = 1;
    work->chosen = -1;
    MI_CpuFill8(&work->send, 0, sizeof(work->send));
    MI_CpuFill8(&work->recv, 0, sizeof(work->recv));
    for (i = 0; i < MAX_AIDS; i++) {
        packet = LocalSession_GetPacket(i);
        if (packet != 0) {
            packet->tag = WIRELESS_NO_DATA;
        }
        work->received[i] = 0;
    }
    work->notSent = 0;
    LocalSession_ResetSend();
    LocalSession_ResetReceive();
}

/* 0x020DF7EC nothing to send any more */
void LocalSession_ResetSend(void)
{
    Transfer_ResetSend();
}

/* 0x020DF7F8 forgets the receiver */
void LocalSession_ResetReceive(void)
{
    Transfer_ResetReceive();
}

/* 0x020DF804 gives a block to be sent in parts; 1 = accepted */
s32 LocalSession_StartSend(const void *data, s32 size, s32 tag)
{
    return Transfer_Send(data, size, tag);
}

/* 0x020DF810 sets where the next block goes and the function for its end */
void LocalSession_StartReceive(void *dst, u32 size, void *onDone)
{
    Transfer_SetReceiver(dst, size, onDone);
}

/* 0x020DF81C fills the own packet with step, name and the next part of a block */
void LocalSession_MakePacket(WirelessState *state)
{
    Transfer_MakePacket(LocalSession_GetOwnPacket(), state->step, &sLocalWork->own.name);
}

/* 0x020DF844 takes the part of a block out of the partner's packet */
void LocalSession_TakePacket(void)
{
    LocalWork *work = sLocalWork;

    if (work->own.ownAid != WIRELESS_NO_AID && work->own.partnerAid != WIRELESS_NO_AID) {
        Transfer_TakePacket(LocalSession_GetPacket(work->own.partnerAid));
    }
}

/* ---- functions: letters ---- */

/* 0x020DF874 letters of the game to Unicode, as a FriendName has them */
void Letters_ToUnicode(u16 *src, u16 *dst, u32 count)
{
    u16 written = 0;
    u16 i;

    for (i = 0; i < count; i++) {
        dst[written] = Letter_ToUnicode(src[i]);
        written++;
    }
}

/* 0x020DF8C8 the way back; answers the place behind the last letter, where the caller sets the end */
u16 *Letters_FromUnicode(u16 *src, u16 *dst, u32 count)
{
    u16 written = 0;
    u16 i;

    for (i = 0; i < count; i++) {
        dst[written] = Letter_FromUnicode(src[i]);
        written++;
    }
    return dst + written;
}

/* 0x020DF920 one letter of the game for a Unicode one, LETTER_MIDDLE_DOT if the table lacks it */
u16 Letter_FromUnicode(u16 unicode)
{
    s32 i = 0;

    do {
        if (unicode == gUnicodeLetters[i].unicode) {
            return gUnicodeLetters[i].game;
        }
        i++;
    } while (gUnicodeLetters[i].unicode != UNICODE_END);
    return LETTER_MIDDLE_DOT;
}

/* 0x020DF96C the way back, UNICODE_MIDDLE_DOT if the table lacks it */
u16 Letter_ToUnicode(u16 letter)
{
    s32 i = 0;

    do {
        if (letter == gUnicodeLetters[i].game) {
            return gUnicodeLetters[i].unicode;
        }
        i++;
    } while (gUnicodeLetters[i].game != LETTER_END);
    return UNICODE_MIDDLE_DOT;
}
