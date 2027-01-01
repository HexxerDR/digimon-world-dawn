/* Playing with others, local and over the internet: connections, friends, trades, matches, the texts of these screens. */
#ifndef SHARED_WIRELESS_H
#define SHARED_WIRELESS_H
#include "types.h"
#include "shared/dwc.h"
#include "shared/save_data.h"

/* ---- constants ---- */

/* What two consoles do together: LinkJob_Start, Connection_Start */
enum {
    LINK_JOB_BATTLE = 0,
    LINK_JOB_MATCHING = 1,              /* a DigiEgg of two Digimon */
    LINK_JOB_TRADE = 2,
    LINK_JOB_SEND_TO_TRAINING = 3,
    LINK_JOB_END_TRAINING = 4,          /* the Digimon come back */
    LINK_JOB_FRIEND_CODES = 5,          /* the two players add each other to their friend lists */
    LINK_JOB_COUNT = 6
};

/* Second parameter of the same two: with whom */
enum {
    LINK_WITH_NEARBY = 0,               /* DS Wireless Communications */
    LINK_WITH_FRIEND = 1,               /* Nintendo Wi-Fi Connection, a player of the friend list */
    LINK_WITH_ANYBODY = 2               /* Nintendo Wi-Fi Connection; only for battle and matching */
};

/* Connection_Select */
enum {
    CONNECTION_LOCAL = 0,
    CONNECTION_WIFI = 1
};

/* Connection_GetState: what the connection screen tells the job. Every number but the first stands for one frame, OVER for all from then on */
enum {
    CONNECTION_BUSY = 0,
    CONNECTION_READY = 1,               /* connected, the job can begin */
    CONNECTION_OVER = 2,
    CONNECTION_FAILED = 3
};

/* Connection_Resume: why the connection screen comes back */
enum {
    CONNECTION_SHOW_ERROR = 1,
    CONNECTION_HANG_UP = 2
};

/* Link_GetErrors */
enum {
    LINK_ERROR_BROKEN = 1,              /* error of the session, or the partner is silent */
    LINK_ERROR_PARTNER_LEFT = 2
};

/* Session_SetMode: kind of the session */
enum {
    WIRELESS_MODE_NONE = 0,
    WIRELESS_MODE_LOCAL = 1,
    WIRELESS_MODE_WIFI = 2
};

/* Session_Command. 6 to 11 only over the Wi-Fi Connection */
enum {
    WIRELESS_CMD_OPEN = 1,              /* value: the job; partners must have the same one */
    WIRELESS_CMD_WAIT_FOR_PLAYER = 2,
    WIRELESS_CMD_SEARCH_PLAYERS = 3,
    WIRELESS_CMD_CLOSE = 4,
    WIRELESS_CMD_CONNECT = 5,           /* value: place in the list of the players found */
    WIRELESS_CMD_WIFI_SETTINGS = 6,     /* DWC_StartUtility: the library's screens for the Wi-Fi settings; nobody uses it */
    WIRELESS_CMD_LOG_IN = 7,
    WIRELESS_CMD_UPDATE_FRIENDS = 8,
    WIRELESS_CMD_MATCH_ANYBODY = 9,     /* value: the grade, players with the nearest one are preferred */
    WIRELESS_CMD_MATCH_FRIEND = 10,     /* the same */
    WIRELESS_CMD_CANCEL_MATCH = 11
};

/* Session_Test: questions to the session; the answer is 0 or 1. 13 is not used */
enum {
    WIRELESS_IS_CLOSED = 0,
    WIRELESS_IS_HOST = 1,
    WIRELESS_PLAYERS_CHANGED = 2,       /* the list of the players found; asking resets it */
    WIRELESS_IS_IDLE = 3,               /* WH_SYSSTATE_IDLE; only local wireless answers it, nobody asks */
    WIRELESS_HAS_ERROR = 4,
    WIRELESS_IS_CONNECTED = 5,
    WIRELESS_IS_PARTNER_READY = 6,      /* the partner has set a function that receives */
    WIRELESS_IS_USER_DATA_LOST = 7,     /* the Wi-Fi user information of the console */
    WIRELESS_IS_LOGGED_IN = 8,
    WIRELESS_IS_FRIENDS_UPDATED = 9,
    WIRELESS_IS_NAME_REFUSED = 10,
    WIRELESS_IS_PARTNER_SILENT = 11,
    WIRELESS_HAS_PARTNER_LEFT = 12
};

/* WirelessState.step and WirelessPacket.step: how far a session is. 2 to 9 only local wireless, 0xc on only the Wi-Fi Connection */
enum {
    WIRELESS_STEP_CLOSED = 0,
    WIRELESS_STEP_OPEN = 1,
    WIRELESS_STEP_HOST_START = 2,
    WIRELESS_STEP_HOST_WAITS = 3,       /* a channel is chosen, other consoles can find this one */
    WIRELESS_STEP_SEARCH_START = 4,
    WIRELESS_STEP_SEARCHING = 5,
    WIRELESS_STEP_JOIN_START = 6,       /* ends the search, then connects to the chosen host */
    WIRELESS_STEP_JOINING = 7,          /* until the host is at CONNECTED too */
    WIRELESS_STEP_CONNECTED = 8,
    WIRELESS_STEP_LEAVING = 9,          /* until the partner knows it */
    WIRELESS_STEP_ERROR = 10,
    WIRELESS_STEP_CLOSING = 11,
    WIRELESS_STEP_WIFI_OPEN = 0xc,
    WIRELESS_STEP_WIFI_CONNECTING = 0xd,        /* to the Internet */
    WIRELESS_STEP_WIFI_LOGIN = 0xe,
    WIRELESS_STEP_WIFI_LOGGED_IN = 0xf,
    WIRELESS_STEP_WIFI_MATCHING = 0x10,
    WIRELESS_STEP_WIFI_CONNECTED = 0x11
};

/* Instead of the number of a console (aid) */
enum {
    WIRELESS_NO_AID = 0xff
};

/* WirelessPacket.tag */
enum {
    WIRELESS_NO_DATA = -1
};

/* WirelessPacket.data: the parts in which Transfer_ sends a block */
enum {
    WIRELESS_PART_SIZE = 0x40
};

/* Session_SetInfo, WirelessEntry.info */
enum {
    WIRELESS_INFO_SIZE = 0x40
};

/* FriendRoster_CheckCode, FriendRoster_Add and FriendRoster_AddByCode: why a friend cannot be added; 0 or more = it can, or its place */
enum {
    FRIEND_KNOWN = -1,
    FRIEND_LIST_FULL = -2,
    FRIEND_DATA_INVALID = -3,
    FRIEND_CODE_WRONG = -4,
    FRIEND_CODE_OWN = -5
};

/* FriendRoster */
enum {
    MAX_FRIENDS = 16
};

/* FriendName.text */
enum {
    FRIEND_NAME_LENGTH = 7
};

/* FriendRoster_GetKind: DWC_FRIENDDATA_ of the library and one more */
enum {
    FRIEND_KIND_NONE = 0,
    FRIEND_KIND_LOGIN_ID = 1,
    FRIEND_KIND_FRIEND_CODE = 2,
    FRIEND_KIND_PROFILE_ID = 3,
    FRIEND_KIND_MUTUAL = 4              /* DWC_IsBuddyFriendData: both have added each other */
};

/* FriendList_SetMode */
enum {
    FRIEND_LIST_PAUSED = 1,
    FRIEND_LIST_ACTIVE = 2
};

/* FriendList_GetAnswer */
enum {
    FRIEND_LIST_NOTHING = 0,
    FRIEND_LIST_CHOSEN = 1,
    FRIEND_LIST_BACK = 2
};

/* LinkDialog_SetTextTable. Any other number shows "ERR". */
enum {
    LINK_TEXTS_WIRELESS = 0,            /* WIRELESS_TEXT_..., Wireless_GetText */
    LINK_TEXTS_SYSTEM = 1               /* Text_GetSystemText */
};

/* LinkDialog_Show and its sisters: instead of the answer that the cursor starts on */
enum {
    LINK_DIALOG_NO_QUESTION = -1
};

/* LinkIcon_Create: flags and corner */
enum {
    LINK_ICON_SUB = 1,                  /* on the sub screen, else main screen */
    LINK_ICON_WIFI = 4,                 /* image of the Wi-Fi Connection, else that of local wireless */
    LINK_ICON_SAME = 8                  /* the image that the last icon had */
};

/* The corner */
enum {
    LINK_ICON_BOTTOM_RIGHT = 0,
    LINK_ICON_TOP_RIGHT = 1
};

/* LinkTitle_ShowConnection takes the first two, LinkTitle_ShowJob the others, LinkTitle_ShowBoth one of each. The words are those of
 * image 0x262 */
enum {
    LINK_TITLE_NONE = 0,
    LINK_TITLE_LOCAL = 1,                       /* Wireless Communications */
    LINK_TITLE_WIFI = 2,                        /* Nintendo WFC */
    LINK_TITLE_BATTLE = 3,
    LINK_TITLE_MATCHING = 4,
    LINK_TITLE_TRADE = 5,
    LINK_TITLE_SEND_TO_TRAINING = 6,
    LINK_TITLE_END_TRAINING = 7,
    LINK_TITLE_WIFI_BATTLE = 8,                 /* Play against Friends */
    LINK_TITLE_MATCHING_FRIEND = 9,
    LINK_TITLE_MATCHING_ANYBODY = 10,
    LINK_TITLE_COUNT = 11
};

/* Numbers of the wireless texts (Wireless_GetText); the names give what they say */
enum {
    WIRELESS_TEXT_NO_CODE_YET = 0,
    WIRELESS_TEXT_YOUR_CODE = 1,
    WIRELESS_TEXT_NO_FRIENDS = 2,
    WIRELESS_TEXT_ASK_REMOVE = 3,
    WIRELESS_TEXT_REMOVED = 4,
    WIRELESS_TEXT_ASK_SAVE = 5,
    WIRELESS_TEXT_ASK_SAVE_FOR_LINK = 6,
    WIRELESS_TEXT_SAVING = 7,
    WIRELESS_TEXT_SAVED = 8,
    WIRELESS_TEXT_SAVE_FAILED = 9,
    WIRELESS_TEXT_CODE_IS_YOURS = 0xa,
    WIRELESS_TEXT_CODE_WRONG = 0xb,
    WIRELESS_TEXT_CODE_KNOWN = 0xc,
    WIRELESS_TEXT_ENTER_NAME = 0xd,
    WIRELESS_TEXT_FRIEND_ADDED = 0xe,
    WIRELESS_TEXT_ROSTER_FULL = 0xf,
    WIRELESS_TEXT_ASK_QUIT_CODE = 0x10,
    WIRELESS_TEXT_USER_INFO_ERASED = 0x11,
    WIRELESS_TEXT_ASK_CONNECT_WIFI = 0x12,
    WIRELESS_TEXT_ASK_BIND_CONSOLE = 0x13,      /* Game Card and console become a set */
    WIRELESS_TEXT_CONSOLE_BOUND = 0x14,
    WIRELESS_TEXT_OTHER_CONSOLE = 0x15,
    WIRELESS_TEXT_ASK_UPDATE_USER_INFO = 0x16,
    WIRELESS_TEXT_ASK_STILL_UPDATE = 0x17,
    WIRELESS_TEXT_CONNECTING_WIFI = 0x18,
    WIRELESS_TEXT_NAME_REFUSED = 0x19,
    WIRELESS_TEXT_ASK_DISCONNECT = 0x1a,
    WIRELESS_TEXT_DISCONNECTING = 0x1b,
    WIRELESS_TEXT_DISCONNECTED = 0x1c,
    WIRELESS_TEXT_WIFI_UNABLE = 0x1d,           /* 0x1d to 0x29: WifiError_GetText */
    WIRELESS_TEXT_WIFI_BUSY = 0x1e,
    WIRELESS_TEXT_WIFI_ID_REMOVED = 0x1f,
    WIRELESS_TEXT_WIFI_DISCONTINUED = 0x20,
    WIRELESS_TEXT_ACCESS_POINT_BUSY = 0x21,
    WIRELESS_TEXT_NO_ACCESS_POINT = 0x22,
    WIRELESS_TEXT_NOT_COMPATIBLE = 0x23,
    WIRELESS_TEXT_CHECK_SETTINGS = 0x24,
    WIRELESS_TEXT_CHECK_ACCESS_POINT = 0x25,
    WIRELESS_TEXT_NO_RESPONSE = 0x26,
    WIRELESS_TEXT_WIFI_ERROR = 0x27,
    WIRELESS_TEXT_LINK_ERROR = 0x28,
    WIRELESS_TEXT_PLAYER_LEFT = 0x29,
    WIRELESS_TEXT_ROSTER_WILL_CLEAR = 0x2a,
    WIRELESS_TEXT_SEARCHING_ANYBODY = 0x2b,     /* the same words as the next */
    WIRELESS_TEXT_SEARCHING_FRIEND = 0x2c,
    WIRELESS_TEXT_ASK_BEGIN_LOCAL = 0x2d,
    WIRELESS_TEXT_WAIT_FOR_RESPONSE = 0x2e,
    WIRELESS_TEXT_SEARCHING = 0x2f,
    WIRELESS_TEXT_WAITING_FOR_PLAYER = 0x30,
    WIRELESS_TEXT_ASK_BEGIN_WITH = 0x31,
    WIRELESS_TEXT_PLEASE_WAIT = 0x32,
    WIRELESS_TEXT_ASK_ADD_FRIEND = 0x33,
    WIRELESS_TEXT_ADD_CANCELED = 0x34,
    WIRELESS_TEXT_PLAYER_ADDED = 0x35,
    WIRELESS_TEXT_PLAYER_KNOWN = 0x36,
    WIRELESS_TEXT_ADD_FAILED = 0x37,
    WIRELESS_TEXT_CONNECTION_LOST = 0x38,
    WIRELESS_TEXT_CONNECT_FAILED = 0x39,
    WIRELESS_TEXT_DAWN = 0x3a,
    WIRELESS_TEXT_DUSK = 0x3b,
    WIRELESS_TEXT_NO_VERSION = 0x3c,            /* dashes */
    WIRELESS_TEXT_NO_NAME = 0x3d,
    WIRELESS_TEXT_NO_POINTS = 0x3e,
    WIRELESS_TEXT_PLAYER_FOUND = 0x3f,
    WIRELESS_TEXT_PLAYER_INFO = 0x40,           /* name, version, play time, points, wins, losses, matchings of the partner */
    WIRELESS_TEXT_EMPTY = 0x41,
    WIRELESS_TEXT_PLAYER_GONE = 0x42,
    WIRELESS_TEXT_ALREADY_TRAINING = 0x43,
    WIRELESS_TEXT_TOO_MANY_DIGIMON = 0x44,
    WIRELESS_TEXT_NONE_IN_TRAINING = 0x45,
    WIRELESS_TEXT_MOVING_TO_FARM = 0x46,
    WIRELESS_TEXT_ARRIVED_AT_FARM = 0x47,
    WIRELESS_TEXT_NO_FARM_DIGIMON = 0x48,       /* matching needs a Digimon on a farm */
    WIRELESS_TEXT_NONE_FOR_TRADE = 0x49,        /* 0x49 to 0x56: the access counter */
    WIRELESS_TEXT_NONE_FOR_TRAINING = 0x4a,
    WIRELESS_TEXT_ASK_QUIT = 0x4b,              /* "Quit access counter?" */
    WIRELESS_TEXT_ASK_CORRECT = 0x4c,           /* "Are these selections correct?" */
    WIRELESS_TEXT_HELP_LOCAL = 0x4d,
    WIRELESS_TEXT_HELP_WIFI = 0x4e,
    WIRELESS_TEXT_HELP_BATTLE = 0x4f,
    WIRELESS_TEXT_HELP_MATCHING = 0x50,
    WIRELESS_TEXT_HELP_TRADE = 0x51,
    WIRELESS_TEXT_HELP_SEND_TO_TRAINING = 0x52,
    WIRELESS_TEXT_HELP_END_TRAINING = 0x53,
    WIRELESS_TEXT_HELP_WIFI_BATTLE = 0x54,
    WIRELESS_TEXT_HELP_MATCHING_FRIEND = 0x55,
    WIRELESS_TEXT_HELP_MATCHING_ANYBODY = 0x56
};

/* TradeScreen_StartTraining: the training at a friend's */
enum {
    TRAINING_SEND = 0,
    TRAINING_BRING_BACK = 1,
    TRAINING_SHOW_RESULT = 2
};

/* Trade_GetRefusal: why a Digimon cannot be traded or sent */
enum {
    REFUSAL_UNKNOWN = -1,           /* it never gives this one and REFUSAL_UNUSED */
    REFUSAL_NONE = 0,
    REFUSAL_UNUSED = 1,
    REFUSAL_EGG = 2,
    REFUSAL_IN_PARTY = 3,
    REFUSAL_CLIENT = 4,             /* asks for the running quest */
    REFUSAL_TRAINING = 5            /* a guest, or away at a friend's */
};

/* WH_GetSystemState. WH is the sample code of the SDK for local wireless; the names are its own, all but FATAL stand in the ROM */
enum {
    WH_SYSSTATE_STOP = 0,
    WH_SYSSTATE_IDLE = 1,
    WH_SYSSTATE_SCANNING = 2,
    WH_SYSSTATE_BUSY = 3,
    WH_SYSSTATE_CONNECTED = 4,
    WH_SYSSTATE_DATASHARING = 5,
    WH_SYSSTATE_KEYSHARING = 6,
    WH_SYSSTATE_MEASURECHANNEL = 7,     /* measuring is over, WH_GetMeasureChannel gives the result */
    WH_SYSSTATE_CONNECT_FAIL = 8,
    WH_SYSSTATE_ERROR = 9,
    WH_SYSSTATE_FATAL = 10
};

/* First parameter of WH_ParentConnect and WH_ChildConnect. This game uses only the last two */
enum {
    WH_CONNECTMODE_MP_PARENT = 0,
    WH_CONNECTMODE_MP_CHILD = 1,
    WH_CONNECTMODE_KS_PARENT = 2,       /* key sharing */
    WH_CONNECTMODE_KS_CHILD = 3,
    WH_CONNECTMODE_DS_PARENT = 4,       /* data sharing */
    WH_CONNECTMODE_DS_CHILD = 5
};

/* WH_GetLastError gives these or a WM_ERRCODE_... of the library. The names but for the last two stand in the ROM */
enum {
    WH_ERRCODE_DISCONNECTED = 0x14,
    WH_ERRCODE_PARENT_NOT_FOUND = 0x15,
    WH_ERRCODE_NO_RADIO = 0x16,
    WH_ERRCODE_LOST_PARENT = 0x17,      /* LocalSession_GetError asks for it, nobody sets it; the row is that of the SDK's WH */
    WH_ERRCODE_NOMORE_CHANNEL = 0x18    /* no more channel to measure */
};

/* ---- types ---- */

/* What a player tells the partner, out of the save data */
typedef struct WirelessProfile {
    s32 received;           /* 0x00 */
    s16 name[6];            /* 0x04: SaveData.name */
    u16 version;            /* 0x10 or 0x11: the low four bits say which game */
    u8 pad12[2];
    s32 playerId;           /* 0x14: SaveData.playerId */
    u32 playTime;           /* 0x18: SaveData.playTime */
    s32 tamerPoints;        /* 0x1c: SaveData.tamerPoints */
    u16 wirelessRecord[8];  /* 0x20: by LINK_RECORD_..., SaveData.wirelessRecord */
} WirelessProfile; /* 0x30 */

/* All Digimon, farms and goods of a player, for the partner; on the heap */
typedef struct WirelessParty {
    s32 received;
    DigimonData digimon[0x28];  /* 0x0004 */
    SaveFarm farms[4];          /* 0x37a4 */
    SaveItem goods[50];         /* 0x3984 */
} WirelessParty; /* 0x3d6c */

/* What the training at a friend's has brought; on the heap */
typedef struct WirelessPair {
    s32 received;
    DigimonData digimon[2];     /* 0x004, 0x168: the same Digimon before the training and after it */
} WirelessPair; /* 0x2cc */

/* Name of a player as the wireless code keeps it. Letters_ToUnicode and Letters_FromUnicode turn the letters of the game into these
 * and back */
typedef struct FriendName {
    u8 version;     /* 0x10 + VERSION_...: the low four bits say which game */
    u8 length;      /* 0 to FRIEND_NAME_LENGTH */
    u16 text[7];
} FriendName; /* 0x10 */

/* The friend list: SaveData.friendRoster */
typedef struct FriendRoster {
    u8 user[0x40];          /* DWCUserData of the library */
    FriendData friends[16]; /* 0x040 */
    FriendName names[16];   /* 0x100 */
    u8 changed;             /* 0x200: 1 = not saved yet */
    u8 unused[0xf];
} FriendRoster; /* 0x210 */

/* The player's name in Unicode, with its end */
typedef struct OwnName {
    u16 letters[8];
} OwnName;

/* State of the session, which all functions of a WirelessInterface get */
typedef struct WirelessState {
    u8 online : 1;      /* WIRELESS_MODE_WIFI */
    u8 isHost : 1;      /* WIRELESS_CMD_WAIT_FOR_PLAYER sets it, SEARCH_PLAYERS clears it. Only local wireless */
    u8 opened : 1;      /* set with WIRELESS_CMD_OPEN, nobody reads it */
    u8 unusedBits : 5;
    u8 version;         /* 0x01: 0x10 + VERSION_... */
    u8 step;            /* 0x02: WIRELESS_STEP_... */
    s32 gameMode;       /* 0x04: LINK_JOB_..., given with WIRELESS_CMD_OPEN; partners must have the same one */
    s32 grade;          /* 0x08: given with WIRELESS_CMD_MATCH_ANYBODY and MATCH_FRIEND */
    void *buffer;       /* 0x0c: received data, see SessionBuffer_Create */
    s32 bufferSize;     /* 0x10 */
} WirelessState; /* 0x14 */

/* The functions of a kind of session, of which there are two: local wireless and the Wi-Fi Connection. 0 = this kind has no such
 * function. The Session_ functions of the same names call them */
typedef struct WirelessInterface {
    void (*update)(WirelessState *state);                                   /* 0x00 */
    void (*exchange)(WirelessState *state);                                 /* 0x04: own packet out, the others in */
    s32 (*setName)(WirelessState *state, void *text, s32 length);           /* 0x08 */
    s32 (*getName)(WirelessState *state, void *name);                       /* 0x0c: copies the own FriendName; nobody calls it */
    s32 (*command)(WirelessState *state, s32 command, s32 value);           /* 0x10 */
    s32 (*test)(WirelessState *state, s32 what);                            /* 0x14 */
    s32 (*error)(WirelessState *state);                                     /* 0x18: nobody calls it */
    s32 (*linkLevel)(WirelessState *state);                                 /* 0x1c */
    void (*setInfo)(WirelessState *state, const void *src, s32 size);       /* 0x20: up to WIRELESS_INFO_SIZE bytes */
    s32 (*countPlayers)(WirelessState *state);                              /* 0x24 */
    u32 (*getPlayer)(WirelessState *state, s32 i, void *out);               /* 0x28: out: WirelessEntry */
    void (*setReceiver)(WirelessState *state, void *done);                  /* 0x2c */
    s32 (*send)(WirelessState *state, const void *data, s32 size, s32 tag); /* 0x30 */
    u32 (*isSending)(WirelessState *state);                                 /* 0x34 */
    s32 (*setRoster)(WirelessState *state, void *roster);                   /* 0x38: FriendRoster */
    u32 (*lastError)(WirelessState *state);                                 /* 0x3c */
} WirelessInterface; /* 0x40 */

typedef struct WirelessSession {
    s32 mode;           /* 0x00: WIRELESS_MODE_... */
    const WirelessInterface *functions; /* 0x04 */
    WirelessState state;    /* 0x08 */
} WirelessSession; /* 0x1c */

typedef struct WirelessRoot {
    u8 infoSize;        /* bytes used in gWirelessOwnInfo */
    WirelessSession *volatile session;  /* 0x04: the pointer is volatile, not the session: Session_SetMode loads it again in each arm
                                         * of its last if */
} WirelessRoot;

/* A player who was found: the name and what that player gave to Session_SetInfo */
typedef struct WirelessEntry {
    FriendName name;
    u8 info[0x40];      /* 0x10 */
} WirelessEntry; /* 0x50 */

/* One packet; both kinds of session send the same one */
typedef struct WirelessPacket {
    u8 version;         /* 0x00: WirelessState.version */
    u8 step;            /* WirelessState.step of the sender */
    u8 ready;           /* 1 = the sender has set a function with Session_SetReceiver */
    u8 pad3;
    s32 tag;            /* 0x04: from Session_Send; WIRELESS_NO_DATA = no data */
    u32 size;           /* 0x08: bytes in data */
    u32 offset;         /* 0x0c */
    u32 total;          /* 0x10 */
    u32 index;          /* 0x14: from 1 */
    u8 pad18[8];
    FriendName name;    /* 0x20 */
    u8 data[0x40];      /* 0x30 */
} WirelessPacket; /* 0x70 */

/* ---- variables ---- */

extern WirelessRoot gWireless;
extern u8 gWirelessOwnInfo[0x40];       /* what the other players see of this one, Session_SetInfo */
extern FriendName gWirelessOwnName;

/* ---- functions, by the file that defines them ---- */

/* wireless/link_dialog.c */
void LinkDialog_SetStyle(u8 sub, u8 spritePriority, u8 paletteSlot);
void LinkDialog_SetTextTable(u8 textTable);
void LinkDialog_Show(u16 textId, s32 choice); /* choice: the answer that the cursor starts on, or LINK_DIALOG_NO_QUESTION */
void LinkDialog_ShowWide(u16 textId, s32 choice);
void LinkDialog_ShowFull(u16 textId, s32 choice);
s32 LinkDialog_GetAnswer(s32 canCancel);
s32 LinkDialog_IsMoving(void);
void LinkDialog_Close(void);
unsigned long long FriendCode_FromLetters(u16 *letters); /* 12 letters to a number */

/* wireless/add_friend.c */
void AddFriend_Start(void);
s32 AddFriend_IsClosed(void);

/* wireless/remove_friend.c */
void RemoveFriend_Start(void);
s32 RemoveFriend_IsClosed(void);

/* wireless/friend_list.c */
void FriendList_Start(void);
void FriendList_Stop(void);
s32 FriendList_IsClosed(void);
s32 FriendList_GetChoice(void);
u16 *FriendList_GetChosenName(void);
s32 FriendList_GetAnswer(void);
void FriendList_SetMode(s32 mode);

/* wireless/own_friend_code.c */
void OwnFriendCode_Start(void);
s32 OwnFriendCode_IsClosed(void);

/* wireless/connection.c */
/* The connection of the kind that Connection_Select has chosen, and the task that watches it */
void Connection_Select(s32 kind);
void Connection_Start(s32 job, s32 partner, s32 value);
s32 Connection_GetState(void);
void Connection_Resume(s32 reason);
void Connection_Stop(void);
s32 Connection_IsClosed(void);
void LinkGuard_Task(void);
void LinkGuard_End(void);
void AccessCounter_StartByScript(void);
s32 AccessCounter_IsOverForScript(void);

/* wireless/link_job.c */
void LinkJob_Start(s32 job, s32 partner);
s32 LinkJob_IsOver(void);

/* wireless/wifi_connection.c */
/* These and the same five of LocalConnection_ stand behind those of Connection_ */
void WifiConnection_Start(s32 job, s32 partner, s32 grade);
s32 WifiConnection_GetState(void);
void WifiConnection_Resume(s32 reason);
void WifiConnection_Stop(void);
s32 WifiConnection_IsClosed(void);

/* wireless/local_connection.c */
void LocalConnection_Start(s32 job, s32 partner, s32 value);
s32 LocalConnection_GetState(void);
void LocalConnection_Resume(s32 reason);
void LocalConnection_Stop(void);
s32 LocalConnection_IsClosed(void);

/* wireless/link_icon.c */
void LinkIcon_Create(s32 flags, s32 corner, s32 palette);
void LinkIcon_MakeVisible(void);
void LinkIcon_MakeInvisible(void);
void LinkIcon_Delete(void);

/* wireless/friend_exchange.c */
void FriendExchange_Start(void);
s32 FriendExchange_IsOver(void);
void RosterFull_Start(void);
s32 RosterFull_IsOver(void);
u32 Link_GetErrors(void);

/* wireless/link.c */
void Link_SetFailed(void);
void Link_ClearFailed(void);
s32 Link_HasFailed(void);
s32 Link_IsPartnerReady(void);
s32 Link_Send(const void *data, s32 size, s32 tag);
u32 Link_IsSending(void);
void Link_SetReceiver(void *onReceive); /* a function or 0 */
void *Link_GetReceived(void);
s32 Link_IsHost(void);
void Link_RequestSave(void);
void LinkPartner_SetProfile(void *profile); /* WirelessProfile, copied; 0 = empties it */
void *LinkPartner_GetProfile(void);
s32 Link_IsLocal(void);
/* These make, free and return the WirelessPair */
void LinkTraining_CreateResult(void);
void LinkTraining_FreeResult(void);
void *LinkTraining_GetResult(void);
/* and these the WirelessParty of the partner */
void LinkPartner_CreateFarms(void);
void LinkPartner_FreeFarms(void);
void *LinkPartner_GetFarms(void);

/* wireless/wh.c */
/* address: three halfwords (MAC address). channel: 0 = all */
s32 WH_StartScan(void (*callback)(void *bssDesc), const u16 *address, u16 channel);
s32 WH_EndScan(void);
void WH_SetGgid(u32 ggid);
u16 WH_GetBitmap(void); /* one bit per console */
s32 WH_GetSystemState(void); /* WH_SYSSTATE_... */
s32 WH_GetLastError(void); /* WH_ERRCODE_... or WM_ERRCODE_... */
void WH_PrintBssDesc(void *bssDesc); /* does nothing */
s32 WH_StartMeasureChannel(void);
u16 WH_GetMeasureChannel(void);
s32 WH_Initialize(void);
s32 WH_ParentConnect(s32 mode, u16 tgid, u16 channel); /* WH_CONNECTMODE_... */
s32 WH_ChildConnect(s32 mode, const void *bssDesc);
u16 *WH_GetSharedDataAdr(u16 aid);
s32 WH_StepDS(const void *data);
void WH_Finalize(void);
s32 WH_End(void);

/* wireless/wireless_session.c */
void *WirelessMemory_Alloc(u32 size, s32 align); /* block of the main heap, cleared */
void WirelessMemory_Free(void *block);
void Session_Create(s32 version);
void Session_Update(void);
void Session_Exchange(void);
void Session_SetVersion(s32 version);
s32 Session_SetMode(s32 mode, s32 bufferSize); /* WIRELESS_MODE_... */
u32 Session_GetMode(void);
s32 Session_Command(s32 command, s32 value); /* WIRELESS_CMD_... */
/* These call the functions of the WirelessInterface; without one they return 0 */
s32 Session_GetLinkLevel(void); /* 0 to 3 */
s32 Session_Test(s32 question); /* WIRELESS_IS_... and its sisters */
void Session_SetInfo(void *info, s32 size);
s32 Session_CountPlayers(void);
u32 Session_GetPlayer(s32 index, void *out); /* out: WirelessEntry or 0 */
s32 Session_SetName(void *text, s32 length); /* text: letters of a FriendName */
s32 Session_SetRoster(void *roster); /* FriendRoster */
u32 Session_GetLastError(void);
void Session_SetReceiver(void *onDone); /* void (u32 version, s32 tag, u32 size) or 0 */
s32 Session_Send(const void *data, s32 size, s32 tag);
u32 Session_IsSending(void);
void *Session_GetReceived(void);

/* wireless/friend_roster.c */
/* Sends and receives a block in parts of WIRELESS_PART_SIZE */
void Transfer_Create(u8 version);
void Transfer_Delete(void);
void Transfer_ResetSend(void);
void Transfer_ResetReceive(void);
s32 Transfer_Send(const void *src, s32 size, s32 tag); /* 1 = accepted */
void Transfer_SetReceiver(void *dst, u32 size, void (*onDone)(u32 version, s32 tag, u32 total));
s32 Transfer_MakePacket(void *packet, s32 step, const void *name); /* fills a WirelessPacket; name: FriendName or 0 */
s32 Transfer_TakePacket(const void *packet); /* takes a WirelessPacket; 1 = all parts are here */
s32 Transfer_GetError(void); /* 0, 2 or 3 = error of the last packet */
/* roster: FriendRoster */
void FriendRoster_Reset(void *roster);
s32 FriendRoster_Init(void *roster, s32 force);
s32 FriendRoster_HasNoProfile(void *roster);
s32 FriendRoster_IsOwnConsole(void *roster);
s32 FriendRoster_IsChanged(void *roster);
s32 FriendRoster_ClearChanged(void *roster);
unsigned long long FriendRoster_GetOwnCode(void *roster);
s32 FriendRoster_GetOwnData(void *roster, void *data); /* data: FriendData, written */
s32 FriendRoster_Count(void *roster);
s32 FriendRoster_GetName(void *roster, s32 place, void *name); /* name: FriendName, written; 0 = none */
s32 FriendRoster_CheckCode(void *roster, unsigned long long code); /* 0 or FRIEND_KNOWN and its sisters */
s32 FriendRoster_Add(void *roster, FriendData data, void *name); /* name: FriendName, read. Returns the place or why not */
s32 FriendRoster_AddByCode(void *roster, unsigned long long code, void *name);
void FriendRoster_Remove(void *roster, s32 place);
s32 FriendRoster_GetKind(void *roster, s32 place); /* FRIEND_KIND_... */
void FriendRoster_CloseGaps(void *roster);
void FriendName_Set(FriendName *name, const void *text, u8 length, u8 version);
void FriendName_Copy(const void *src, void *dst);
s32 FriendName_IsEqual(FriendName a, FriendName b); /* 1 = equal */
/* The buffer of the session for received data; state: WirelessState */
void SessionBuffer_Create(void *state, u32 size);
void SessionBuffer_Delete(void *state);
void *SessionBuffer_Get(void *state);
s32 SessionBuffer_GetSize(void *state);

/* wireless/wireless_tasks.c */
void Wireless_Start(s32 version); /* makes the session and its two tasks */

/* wireless/wifi_session.c */
const void *WifiSession_GetInterface(void); /* WirelessInterface */

/* wireless/local_session.c */
const void *LocalSession_GetInterface(void); /* WirelessInterface */
void Letters_ToUnicode(u16 *src, u16 *dst, u32 count); /* letters of the game to those of a FriendName */
u16 *Letters_FromUnicode(u16 *src, u16 *dst, u32 count); /* and back; returns the place behind the last one */

/* wireless/link_battle_job.c */
u32 SlidePieces_Start(s16 pattern, u16 palette, u16 flags);
s32 SlidePieces_IsOver(u32 id);
void SlidePieces_Delete(u32 id);
void LinkBattleJob_Start(void);
s32 LinkBattleJob_IsOver(void);

/* wireless/profile_exchange.c */
void ProfileExchange_Start(s32 job);
s32 ProfileExchange_IsOver(void);

/* wireless/link_trade.c */
void LinkTrade_Start(void);
s32 LinkTrade_IsOver(void);

/* wireless/end_training.c */
void EndTraining_Start(void);
s32 EndTraining_IsOver(void);
void EndTrainingCheck_Start(void);
s32 EndTrainingCheck_IsOver(void);
void EndTrainingResult_Start(void);
s32 EndTrainingResult_IsOver(void);

/* wireless/digimon_matching.c */
void SendTraining_Start(void);
s32 SendTraining_IsOver(void);
void SendTrainingCheck_Start(void);
s32 SendTrainingCheck_IsOver(void);
void Matching_Start(void);
s32 Matching_IsOver(void);

/* wireless/link_matching.c */
void LinkMatching_Start(void);
s32 LinkMatching_IsOver(void);
void MatchingCheck_Start(void);
s32 MatchingCheck_IsOver(void);
void MatchingAfterLink_Start(void);
s32 MatchingAfterLink_IsOver(void);

/* wireless/partner_farm.c */
void FarmsExchange_Start(s32 keepNames);
s32 FarmsExchange_IsOver(void);
/* chosen: where the chosen Digimon is stored; farm: SaveFarm; digimon and goods: the whole lists of the partner */
void PartnerFarm_Start(s32 lastResult, DigimonData **chosen, void *farm, void *digimon, void *goods);
u32 PartnerFarm_GetResult(void);
void QuestMenu_StartByScript(void);
s32 QuestMenu_IsOverForScript(void);
void WayBlocks_InitNewGame(void);
void WayBlocks_SetForQuest(s32 questId);
void WayBlocks_Restore(void);
void WayBlocks_KeepOfQuest(void);

/* wireless/link_title.c */
void LinkTitle_Start(s32 palette, s32 spritePalette);
void LinkTitle_Stop(void);
s32 LinkTitle_IsOver(void);
void LinkTitle_ShowConnection(s32 connection);
void LinkTitle_Hide(void);
void LinkTitle_ShowJob(s32 job);
void LinkTitle_HideJob(void);
void LinkTitle_ShowBoth(s32 connection, s32 job);
void LinkTitle_RemoveBackground(void);
void AccessCounter_OpenHelpLine(void *counter); /* AccessCounterTask of access_counter.c */
void AccessCounter_FreePanels(void *counter); /* the same */

/* wireless/access_counter.c */
void AccessCounter_Start(void);
s32 AccessCounter_IsClosed(void);

/* wireless/trade_screen.c */
void TradeScreen_Start(void);
void TradeScreen_StartTraining(s32 mode); /* TRAINING_SEND ... */
u8 FriendCodeTrade_IsOver(void);
void FriendCodeTrade_Start(void); /* two players near each other exchange their friend codes */
u8 TradeScreen_IsClosed(void);

#endif
