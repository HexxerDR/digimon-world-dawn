/* arm9 0x020DBDA0-0x020DC448, 23 functions, with the file's own variables (.bss 0x021FA820-0x021FA878).
 * The session behind the wireless code: one interface for local wireless and Nintendo Wi-Fi Connection. The functions of the
 * running kind come from a table (WirelessInterface); without one the calls return 0. */
#include "types.h"
#include "shared/heap.h"
#include "shared/nitro_sdk.h"
#include "shared/wireless.h"

/* ---- constants ---- */

enum {
    MAX_VERSION = 255,          /* it goes out as one byte */
    LAST_QUESTION = 13          /* highest number that Session_Test lets through */
};

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void Session_Clear(void);
void Session_Alloc(void);

/* ---- variables ---- */

/* 0x021FA820 the session and the size of gWirelessOwnInfo */
WirelessRoot gWireless;
/* 0x021FA828 own name */
FriendName gWirelessOwnName;
/* 0x021FA838 own bytes that the partners get */
u8 gWirelessOwnInfo[WIRELESS_INFO_SIZE];

/* ---- functions ---- */

/* 0x020DBDA0 block of the main heap, cleared */
void *WirelessMemory_Alloc(u32 size, s32 align)
{
    void *block = HeapAlloc(size, align);

    MI_CpuFill8(block, 0, size);
    return block;
}

/* 0x020DBE10 frees such a block */
void WirelessMemory_Free(void *block)
{
    HeapFree(block);
}

/* 0x020DBE38 makes the session, without a mode. version: 0 to 255, goes out with every packet and in the own name */
void Session_Create(s32 version)
{
    Session_Alloc();
    if (version < 0) {
        version = 0;
    }
    if (version > MAX_VERSION) {
        version = MAX_VERSION;
    }
    gWireless.session->state.version = version;
    gWireless.session->state.gameMode = 0;
    gWireless.session->state.grade = 0;
}

/* 0x020DBE7C goes on with the steps of the session; once in every frame (Wireless_UpdateTask) */
void Session_Update(void)
{
    WirelessSession *session = gWireless.session;
    u32 ok = (session != 0);

    if (ok && session->functions != 0 && session->functions->update != 0) {
        session->functions->update(&session->state);
    }
}

/* 0x020DBEBC gives the own packet away and fetches those of the others; once in every frame (Wireless_ExchangeTask). Only local
 * wireless has a function for it */
void Session_Exchange(void)
{
    WirelessSession *session = gWireless.session;
    u32 ok = (session != 0);

    if (ok && session->functions != 0 && session->functions->exchange != 0) {
        session->functions->exchange(&session->state);
    }
}

/* 0x020DBEFC version as in Session_Create */
void Session_SetVersion(s32 version)
{
    WirelessSession *session = gWireless.session;
    u32 ok = (session != 0);

    if (!ok) {
        return;
    }
    if (version < 0) {
        version = 0;
    }
    if (version > MAX_VERSION) {
        version = MAX_VERSION;
    }
    session->state.version = version;
}

/* 0x020DBF34 chooses the kind of the session, WIRELESS_MODE_, and makes a buffer of bufferSize bytes for the blocks that come in
 * (0 = none). Only while the session is closed; answers 0 if it is not */
s32 Session_SetMode(s32 mode, s32 bufferSize)
{
    const void *functions;
    WirelessSession *session;

    if (gWireless.session->state.step != WIRELESS_STEP_CLOSED) {
        return 0;
    }
    switch (mode) {
    default:
        return 0;
    case WIRELESS_MODE_NONE:
        functions = 0;
        break;
    case WIRELESS_MODE_LOCAL:
        functions = LocalSession_GetInterface();
        break;
    case WIRELESS_MODE_WIFI:
        functions = WifiSession_GetInterface();
        break;
    }
    gWireless.session->functions = functions;
    gWireless.session->mode = mode;
    session = gWireless.session;
    session->state.online = (mode == WIRELESS_MODE_WIFI);
    if (bufferSize > 0) {
        SessionBuffer_Create(&gWireless.session->state, bufferSize);
    } else {
        SessionBuffer_Delete(&gWireless.session->state);
    }
    return 1;
}

/* 0x020DC004 answers WIRELESS_MODE_ */
u32 Session_GetMode(void)
{
    return gWireless.session->mode;
}

/* 0x020DC018 gives a command to the session. command: WIRELESS_CMD_, value: see there. The answer does not say whether the command
 * was possible: the result of the session's own function is thrown away */
s32 Session_Command(s32 command, s32 value)
{
    WirelessSession *session;

    if (command >= WIRELESS_CMD_CANCEL_MATCH + 1) { /* the ROM compares with the number after the last one */
        return 0;
    }
    if (command == WIRELESS_CMD_OPEN) {
        gWireless.session->state.gameMode = value;
    }
    if (command == WIRELESS_CMD_WAIT_FOR_PLAYER || command == WIRELESS_CMD_SEARCH_PLAYERS) {
        gWireless.session->state.grade = 0;
    }
    if (command == WIRELESS_CMD_MATCH_ANYBODY || command == WIRELESS_CMD_MATCH_FRIEND) {
        gWireless.session->state.grade = value;
    }
    session = gWireless.session;
    if (session->functions != 0 && session->functions->command != 0) {
        session->functions->command(&session->state, command, value);
    }
    return 1;
}

/* 0x020DC0A0 how good the connection is, 0 to 3 */
s32 Session_GetLinkLevel(void)
{
    s32 level = 0;
    WirelessSession *session = gWireless.session;

    if (session->functions != 0 && session->functions->linkLevel != 0) {
        level = session->functions->linkLevel(&session->state);
    }
    return level;
}

/* 0x020DC0D4 asks the session something. question: WIRELESS_IS_ and its sisters; the answer is 0 or 1. It lets 13 through too, which
 * neither kind of session knows */
s32 Session_Test(s32 question)
{
    WirelessSession *session;
    const WirelessInterface *functions;
    s32 result = 0;

    if (question > LAST_QUESTION) {
        return result;
    }
    session = gWireless.session;
    functions = session->functions;
    if (functions != 0 && functions->test != 0) {
        result = functions->test(&session->state, question);
    }
    return result;
}

/* 0x020DC114 sets the bytes that the others see beside the own name while they search (WirelessEntry.info), up to 63 of them; with
 * another size there are none */
void Session_SetInfo(void *info, s32 size)
{
    WirelessSession *session;

    if (size < 0 || size >= WIRELESS_INFO_SIZE) {
        size = 0;
    }
    MI_CpuFill8(gWirelessOwnInfo, 0, WIRELESS_INFO_SIZE);
    gWireless.infoSize = size;
    if (gWireless.infoSize != 0) {
        MI_CpuCopy8(info, gWirelessOwnInfo, gWireless.infoSize);
    }
    session = gWireless.session;
    if (session->functions != 0 && session->functions->setInfo != 0) {
        session->functions->setInfo(&session->state, info, size);
    }
}

/* 0x020DC194 number of hosts found, or for a host: number of players connected to it. Only local wireless */
s32 Session_CountPlayers(void)
{
    WirelessSession *session = gWireless.session;

    if (session->functions != 0 && session->functions->countPlayers != 0) {
        return session->functions->countPlayers(&session->state);
    }
    return 0;
}

/* 0x020DC1C8 one of these players. out: WirelessEntry or 0; answers 0 if there is no such player */
u32 Session_GetPlayer(s32 index, void *out)
{
    WirelessSession *session = gWireless.session;

    if (session->functions != 0 && session->functions->getPlayer != 0) {
        return session->functions->getPlayer(&session->state, index, out);
    }
    return 0;
}

/* 0x020DC204 sets the own name. text: Unicode letters, up to 7 */
s32 Session_SetName(void *text, s32 length)
{
    WirelessSession *session;

    MI_CpuFill8(&gWirelessOwnName, 0, sizeof(FriendName));
    if (length < 0) {
        return 1;
    }
    if (length > FRIEND_NAME_LENGTH) {
        length = FRIEND_NAME_LENGTH;
    }
    FriendName_Set(&gWirelessOwnName, text, length, gWireless.session->state.version);
    session = gWireless.session;
    if (session->functions != 0 && session->functions->setName != 0) {
        return session->functions->setName(&session->state, text, length);
    }
    return 0;
}

/* 0x020DC28C tells the session the FriendRoster of the save data; only the Wi-Fi Connection needs it */
s32 Session_SetRoster(void *roster)
{
    WirelessSession *session;
    const WirelessInterface *functions;

    if (roster == 0) {
        return 0;
    }
    session = gWireless.session;
    functions = session->functions;
    if (functions != 0 && functions->setRoster != 0) {
        return functions->setRoster(&session->state, roster);
    }
    return 0;
}

/* 0x020DC2CC the error number of the Wi-Fi Connection, as the player sees it; 0 = none */
u32 Session_GetLastError(void)
{
    WirelessSession *session = gWireless.session;

    if (session->functions != 0 && session->functions->lastError != 0) {
        return session->functions->lastError(&session->state);
    }
    return 0;
}

/* 0x020DC300 onDone: void (u32 version, s32 tag, u32 size), called when a whole block has arrived (Session_GetReceived); 0 = nothing
 * is taken any more. The partner learns of it: WIRELESS_IS_PARTNER_READY */
void Session_SetReceiver(void *onDone)
{
    WirelessSession *session = gWireless.session;

    if (session->functions != 0 && session->functions->setReceiver != 0) {
        session->functions->setReceiver(&session->state, onDone);
    }
}

/* 0x020DC334 sends a block to the partner. data has to stay as it is until Session_IsSending says 0. tag: any number but -1, the
 * partner's function gets it. Answers 0 if another block is still on its way */
s32 Session_Send(const void *data, s32 size, s32 tag)
{
    WirelessSession *session = gWireless.session;

    if (session->functions != 0 && session->functions->send != 0) {
        return session->functions->send(&session->state, data, size, tag);
    }
    return 0;
}

/* 0x020DC378 answers not 0 while a block is on its way */
u32 Session_IsSending(void)
{
    WirelessSession *session = gWireless.session;

    if (session->functions != 0 && session->functions->isSending != 0) {
        return session->functions->isSending(&session->state);
    }
    return 0;
}

/* 0x020DC3AC the block that has arrived */
void *Session_GetReceived(void)
{
    return SessionBuffer_Get(&gWireless.session->state);
}

/* 0x020DC3C8 start values: closed, without a mode */
void Session_Clear(void)
{
    WirelessSession *session = gWireless.session;

    if (session == 0) {
        return;
    }
    session->mode = WIRELESS_MODE_NONE;
    session->functions = 0;
    session->state.online = 0;
    session->state.isHost = 0;
    session->state.opened = 0;
    session->state.unusedBits = 0;
    session->state.version = 0;
    session->state.step = WIRELESS_STEP_CLOSED;
    session->state.buffer = 0;
    session->state.bufferSize = 0;
}

/* 0x020DC424 makes the memory of the session */
void Session_Alloc(void)
{
    gWireless.session = WirelessMemory_Alloc(sizeof(WirelessSession), 32);
    Session_Clear();
}
