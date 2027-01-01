/* arm9 0x020D760C-0x020D8DB8, 15 functions (.rodata 0x0211C074-0x0211C094, .data 0x0212ECD0-0x0212ED10, .bss 0x021F8184):
 * LocalConnection_, the screen that connects with another player by DS Wireless Communications, for a job of LinkJob_, and hangs up
 * after it. Its sister over the Nintendo Wi-Fi Connection is wifi_connection.c.
 * Border in front: the .rodata goes by size, 16 bytes at 0x0211C064 (used by WifiConnection_Task) and then again 4, 4, 4, 4, 16.
 * LocalConnection_ShowJob is on this side because only LocalConnection_Task calls it, with its task. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* LocalConnectionTask.state. ..._WAIT = the message stays until the player confirms it. */
enum {
    STATE_OPEN = 0,
    STATE_FADE_IN = 100,
    STATE_SAVING = 101,
    STATE_ASK_BEGIN = 200,
    STATE_ANSWER_BEGIN = 201,

    /* the list of the players that wait: this console goes to one of them */
    STATE_OPEN_LIST = 500,
    STATE_LIST = 501,
    STATE_GIVE_UP = 502,
    STATE_LIST_TO_WAITING = 503,
    STATE_CONNECT = 510,
    STATE_CONNECTING = 511,
    STATE_BACK_TO_LIST = 512,
    STATE_CONNECT_FAILED = 515,
    STATE_CONNECT_FAILED_WAIT = 516,
    STATE_CLOSE_FOR_JOB = 520,
    STATE_START_JOB = 521,

    /* the other side: this console waits */
    STATE_WAIT_FOR_PLAYER = 700,
    STATE_WAITING = 701,
    STATE_WAITING_TO_LIST = 702,
    STATE_ASK_PLAYER = 710,
    STATE_ANSWER_PLAYER = 711,
    STATE_HOST_CLOSE_FOR_JOB = 712,
    STATE_HOST_START_JOB = 713,
    STATE_PLAYER_GONE = 715,
    STATE_PLAYER_GONE_WAIT = 716,

    STATE_JOB = 1000,
    STATE_FADE_IN_AFTER_JOB = 1001,
    STATE_DISCONNECT = 1100,
    STATE_CLOSE_SESSION = 1101,
    STATE_CLOSING_SESSION = 1102,       /* at least DISCONNECT_TIME frames */

    STATE_ERROR = 1200,                 /* until the job has ended too */
    STATE_OPEN_FOR_ERROR = 1201,
    STATE_FADE_IN_FOR_ERROR = 1202,
    STATE_SHOW_ERROR = 1210,
    STATE_SHOW_ERROR_WAIT = 1211,

    STATE_SAVE_ROSTER = 1300,
    STATE_SAVING_ROSTER = 1301,
    STATE_FADE_OUT = 1310,
    STATE_CLOSE = 1311,
    STATE_CLOSING = 1312,
    STATE_OVER = 1313
};

/* LocalConnectionTask.cursor: the four rows of the list and the button beside it */
enum {
    LIST_ROWS = 4,
    CURSOR_WAIT_BUTTON = 4,             /* this console waits for a player itself */
    CURSOR_PLACES = 5
};

/* places on the screen, in pixels */
enum {
    LIST_X = 32,                        /* of the cursor */
    LIST_Y = 64,
    ROW_HEIGHT = 16,
    WAIT_BUTTON_X = 168,
    WAIT_BUTTON_Y = 168
};

/* what the player did in this frame */
enum {
    INPUT_OK = 1,
    INPUT_BACK = 2,
    INPUT_WAIT_FOR_PLAYER = 4
};

/* gPlayerListSprites */
enum {
    LIST_SPRITE_TITLE = 0,
    LIST_SPRITE_BACK = 1,
    LIST_SPRITE_WAIT_BUTTON = 2,
    LIST_SPRITE_CURSOR = 3,
    LIST_SPRITE_COUNT = 4
};

/* their images */
enum {
    IMAGE_CURSOR = 0x169,
    IMAGE_WAIT_BUTTON = 0x216,
    IMAGE_TITLE = 0x217
};

enum {
    BUFFER_SIZE = 0x800,                /* for what the partner sends */
    BUFFER_SIZE_MATCHING = 0x3d80,      /* room for a WirelessParty */
    NAME_BUFFER_SIZE = 24,              /* bytes */
    DISCONNECT_TIME = 30,               /* frames */
    ANSWER_PLAYER_GONE = -2             /* own number beside those of the dialog */
};

/* ---- types ---- */

/* the task LocalConnection_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    s32 hasFailed;              /* 0x20 */
    s32 canShowError;           /* 0x24: the job knows about the error and has left the screens */
    s32 isJobStarted;           /* 0x28: from then on the screens belong to the job */
    s32 isJobDone;              /* 0x2c */
    s32 saveResult;             /* 0x30: SAVE_DIALOG_ */
    s32 connectionState;        /* 0x34: CONNECTION_, for LocalConnection_GetState */
    s32 job;                    /* 0x38: LINK_JOB_ */
    s32 partner;                /* 0x3c: LINK_WITH_NEARBY; nobody reads it */
    s32 sessionKey;             /* 0x40: the job again; both players must have the same one */
    s32 unusedValue;            /* 0x44: third parameter of Connection_Start; nobody reads it */
    s32 listSprites;            /* 0x48: group, -1 = none */
    u8 listWindow;              /* 0x4c: NO_WINDOW = none */
    u8 titleWindow;             /* 0x4d: "Searching for a player" */
    u8 pad4e[2];
    s32 cursor;                 /* 0x50 */
    s32 framesLeft;             /* 0x54 */
    s32 tamerPoints;            /* 0x58: own ones, shown in the partner's list */
} LocalConnectionTask;

/* A player that was found: WirelessEntry with the word that this file puts at the start of its information */
typedef struct {
    FriendName name;
    u32 tamerPoints;            /* 0x10 */
    u8 pad14[0x3c];
} FoundPlayer;

/* ---- the functions of this file ---- */

void LocalConnection_ShowJob(LocalConnectionTask *task);
LocalConnectionTask *LocalConnection_GetTask(void);
void LocalConnection_OpenPlayerList(LocalConnectionTask *task);
void LocalConnection_ClosePlayerList(LocalConnectionTask *task);
void LocalConnection_OpenScreen(void);
void LocalConnection_CloseScreen(void);
void LocalConnection_Init(LocalConnectionTask *task);
void LocalConnection_End(void);
void LocalConnection_Task(void);
s32 LocalConnection_DrawPlayerList(LocalConnectionTask *task);

/* ---- tables and variables ---- */

/* The first row of the player list, in tiles. Four objects, not one struct: the ROM copies 0x0211C078 as an argument with two loads
 * and two stores (0x020D7F10), a member of a struct with one load after the other. The definition order gives the ROM's order of the
 * equal sizes */
/* 0x0211C074 Tamer points */
const Box8 gPlayerListPointsBox = { 17, 0, 6, 2 };
/* 0x0211C080 Name */
const Box8 gPlayerListNameBox = { 0, 0, 5, 2 };
/* 0x0211C07C Game version */
const Box8 gPlayerListVersionBox = { 8, 0, 6, 2 };
/* 0x0211C078 For the pen */
const Box8 gPlayerListTouchRow = { 5, 8, 23, 2 };
/* 0x0211C084 */
const OwnName gLocalEmptyName = {
    { LETTER_END, LETTER_END, LETTER_END, LETTER_END, LETTER_END, LETTER_END, LETTER_END, LETTER_END }
};

/* 0x0212ECD0 LIST_SPRITE_ */
SpriteEntry gPlayerListSprites[LIST_SPRITE_COUNT] = {
    { IMAGE_TITLE, 24, 32, 1, 0, 1, 0, 0, ANIM_FOREVER, 0 },
    { IMAGE_BACK, 8, 192, 1, 0, 1, 0, 0, ANIM_FOREVER, 0 },
    { IMAGE_WAIT_BUTTON, WAIT_BUTTON_X, WAIT_BUTTON_Y, 1, 0, 1, 0, 0, ANIM_FOREVER, 0 },
    { IMAGE_CURSOR, LIST_X, LIST_Y, 2, 0, 0, 0, 0, ANIM_FOREVER, 0 },
};

/* 0x021F8184 Number of the task, 0 = none */
s32 gLocalConnectionTask;

/* ---- functions ---- */

/* 0x020D760C Shows what is being connected for */
void LocalConnection_ShowJob(LocalConnectionTask *task)
{
    switch (task->job) {
    case LINK_JOB_BATTLE:
        LinkTitle_ShowBoth(LINK_TITLE_LOCAL, LINK_TITLE_BATTLE);
        return;
    case LINK_JOB_MATCHING:
        LinkTitle_ShowBoth(LINK_TITLE_LOCAL, LINK_TITLE_MATCHING);
        return;
    case LINK_JOB_TRADE:
        LinkTitle_ShowBoth(LINK_TITLE_LOCAL, LINK_TITLE_TRADE);
        return;
    case LINK_JOB_SEND_TO_TRAINING:
        LinkTitle_ShowBoth(LINK_TITLE_LOCAL, LINK_TITLE_SEND_TO_TRAINING);
        return;
    case LINK_JOB_END_TRAINING:
        LinkTitle_ShowBoth(LINK_TITLE_LOCAL, LINK_TITLE_END_TRAINING);
        return;
    case LINK_JOB_FRIEND_CODES:
        LinkTitle_RemoveBackground();
        return;
    }
}

/* 0x020D7690 The task, 0 = none */
LocalConnectionTask *LocalConnection_GetTask(void)
{
    if (gLocalConnectionTask != 0) {
        return Task_GetById(gLocalConnectionTask);
    }
    return 0;
}

/* 0x020D76B4 Opens the screen; Connection_Start calls it */
void LocalConnection_Start(s32 job, s32 partner, s32 value)
{
    LocalConnectionTask *task = Task_Create(LocalConnection_Task, 0x110);

    task->onEnd = LocalConnection_End;
    task->state = STATE_OPEN;
    task->hasFailed = 0;
    task->canShowError = 0;
    task->isJobStarted = 0;
    task->isJobDone = 0;
    task->sessionKey = job;
    task->unusedValue = value;
    task->listSprites = -1;
    task->listWindow = NO_WINDOW;
    task->titleWindow = NO_WINDOW;
    task->job = job;
    task->partner = partner;
    task->tamerPoints = gSaveData.tamerPoints;
    LocalConnection_Init(task);
    gLocalConnectionTask = Task_GetId(task);
}

/* 0x020D774C CONNECTION_: what the job has to know */
s32 LocalConnection_GetState(void)
{
    LocalConnectionTask *task = LocalConnection_GetTask();

    if (task == NULL) {
        return CONNECTION_BUSY;
    }
    return task->connectionState;
}

/* 0x020D7764 The job gives the screens back. CONNECTION_SHOW_ERROR: shows that the connection was lost; CONNECTION_HANG_UP: the job is
 * done */
void LocalConnection_Resume(s32 reason)
{
    LocalConnectionTask *task = LocalConnection_GetTask();

    if (task == NULL) {
        return;
    }
    if (reason == CONNECTION_SHOW_ERROR) {
        if (task->hasFailed == 1) {
            task->canShowError = 1;
        }
        if (Link_HasFailed() != 0) {
            task->hasFailed = 1;
            task->canShowError = 1;
            task->state = STATE_ERROR;
        }
    }
    if (reason == CONNECTION_HANG_UP && task->isJobStarted == 1) {
        task->isJobDone = 1;
    }
}

/* 0x020D77C8 Closes the screen */
void LocalConnection_Stop(void)
{
    if (gLocalConnectionTask != 0) {
        Task_EndById(gLocalConnectionTask);
    }
}

/* 0x020D77E8 1 = the screen is closed */
s32 LocalConnection_IsClosed(void)
{
    return gLocalConnectionTask == 0;
}

/* 0x020D7804 Sprites and windows for the list of the players found */
void LocalConnection_OpenPlayerList(LocalConnectionTask *task)
{
    WindowDesc listDesc;
    WindowDesc titleDesc;

    LocalConnection_ClosePlayerList(task);
    task->listSprites = SpriteGroup_Create(gPlayerListSprites, LIST_SPRITE_COUNT, 0, GROUP_SCREEN_SUB);
    listDesc.flags = WINDOW_SUB | WINDOW_NO_FRAME;
    listDesc.x = 5;
    listDesc.y = 8;
    listDesc.graphic = 0;
    listDesc.graphicX = 5;
    listDesc.graphicY = 8;
    listDesc.width = 28;
    listDesc.height = 8;
    listDesc.textFill = 0;
    listDesc.frameFill = 0;
    listDesc.textTiles = 136;
    listDesc.frameTiles = NO_TILES;
    listDesc.objTiles = NO_TILES;
    listDesc.callback = 0;
    task->listWindow = Window_Open(&listDesc);
    titleDesc.flags = WINDOW_SUB | WINDOW_NO_FRAME;
    titleDesc.x = 0;
    titleDesc.y = 1;
    titleDesc.graphic = 0;
    titleDesc.graphicX = 0;
    titleDesc.graphicY = 1;
    titleDesc.width = 32;
    titleDesc.height = 4;
    titleDesc.textFill = 0;
    titleDesc.frameFill = 0;
    titleDesc.textTiles = 128;
    titleDesc.frameTiles = NO_TILES;
    titleDesc.objTiles = NO_TILES;
    titleDesc.callback = 0;
    task->titleWindow = Window_Open(&titleDesc);
}

/* 0x020D78F4 Removes them */
void LocalConnection_ClosePlayerList(LocalConnectionTask *task)
{
    if (task->listSprites >= 0) {
        SpriteGroup_Delete(task->listSprites);
        task->listSprites = -1;
    }
    if (task->listWindow != NO_WINDOW) {
        Window_Close(task->listWindow);
        task->listWindow = NO_WINDOW;
    }
    if (task->titleWindow != NO_WINDOW) {
        Window_Close(task->titleWindow);
        task->titleWindow = NO_WINDOW;
    }
}

/* 0x020D7948 Clears the screens, loads the fonts, sets the dialogs, makes the icon but hides it */
void LocalConnection_OpenScreen(void)
{
    s32 bg;

    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(11);
    reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
    for (bg = 0; bg < 4; bg++) {
        Background_SetScrollMain(bg, 0, 0);
        Background_SetScrollSub(bg, 0, 0);
    }
    Window_SetLayersMain(0, 1);
    Window_SetLayersSub(0, 1);
    Font_LoadSub(FONT_00, -1, 15);
    Font_LoadSub(FONT_B00, -1, 14);
    LinkDialog_SetStyle(1, 0, 6);
    LinkDialog_SetTextTable(LINK_TEXTS_WIRELESS);
    LinkIcon_Create(0, LINK_ICON_BOTTOM_RIGHT, 0);
    LinkIcon_MakeInvisible();
}

/* 0x020D7A10 Takes that back */
void LocalConnection_CloseScreen(void)
{
    LinkIcon_Delete();
    Font_ReleaseSub(FONT_B00);
    Font_ReleaseSub(FONT_00);
    Screen_ClearMain();
    Screen_ClearSub();
}

/* 0x020D7A34 Start of the task */
void LocalConnection_Init(LocalConnectionTask *task)
{
    LocalConnection_OpenScreen();
    task->connectionState = CONNECTION_BUSY;
    task->state = STATE_OPEN;
}

/* 0x020D7A50 Runs when the task ends */
void LocalConnection_End(void)
{
    LocalConnection_ClosePlayerList(Task_GetCurrent());
    LocalConnection_CloseScreen();
    gLocalConnectionTask = 0;
}

/* 0x020D7A74 The task: saves (not for the exchange of friend codes), shows the players that wait or waits itself, lets the job run,
 * hangs up, saves the friend list if it has changed. After the states it looks for errors of the session. */
void LocalConnection_Task(void)
{
    LocalConnectionTask *task = Task_GetCurrent();
    s32 value;                  /* size of the buffer, or an answer */
    u16 length;
    s32 cursor;
    s32 input;
    s32 touchedRow;
    s32 touchY;
    s32 touchX;
    s32 version;
    u16 *playerName;
    u16 *versionText;
    OwnName name;
    FoundPlayer player;

    task->connectionState = CONNECTION_BUSY;
    switch (task->state) {
    case STATE_OPEN:
        Backdrop_Start(0, 0, 0);
        LinkTitle_Start(2, 8);
        LocalConnection_ShowJob(task);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_FADE_IN;
        break;
    case STATE_FADE_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            break;
        }
        if (task->job == LINK_JOB_FRIEND_CODES) {
            task->state = STATE_ASK_BEGIN;
            break;
        }
        SaveDialog_Start(SAVE_DIALOG_SUB | SAVE_DIALOG_ASK | SAVE_DIALOG_FOR_LINK, 0, 6, 0);
        task->state = STATE_SAVING;
        break;
    case STATE_SAVING:
        task->saveResult = SaveDialog_GetResult();
        if (task->saveResult == SAVE_DIALOG_RUNNING) {
            break;
        }
        if (task->saveResult == SAVE_DIALOG_SAVED) {
            task->state = STATE_ASK_BEGIN;
        } else {
            task->state = STATE_SAVE_ROSTER;
        }
        break;
    case STATE_ASK_BEGIN:
        value = BUFFER_SIZE;
        if (task->sessionKey == LINK_JOB_MATCHING) {
            value = BUFFER_SIZE_MATCHING;
        }
        Session_SetMode(WIRELESS_MODE_LOCAL, value);
        Session_SetInfo(&task->tamerPoints, sizeof(task->tamerPoints));
        LinkDialog_Show(WIRELESS_TEXT_ASK_BEGIN_LOCAL, ANSWER_NO);
        task->state = STATE_ANSWER_BEGIN;
        break;
    case STATE_ANSWER_BEGIN:
        value = LinkDialog_GetAnswer(1);
        if (value == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        if (value == ANSWER_NO) {
            task->state = STATE_SAVE_ROSTER;
            break;
        }
        LinkIcon_MakeVisible();
        task->state = STATE_OPEN_LIST;
        break;
    case STATE_OPEN_LIST:
        Session_Command(WIRELESS_CMD_OPEN, task->sessionKey);
        Session_SetRoster(gSaveData.friendRoster);
        name = gLocalEmptyName;
        for (length = 0; gSaveData.name[length] != (s16)LETTER_END; length++) {
        }
        Letters_ToUnicode((u16 *)gSaveData.name, name.letters, length);
        Session_SetName(name.letters, length);
        Session_Command(WIRELESS_CMD_SEARCH_PLAYERS, 0);
        LocalConnection_OpenPlayerList(task);
        task->cursor = 0;
        SpriteGroup_MoveY(task->listSprites, LIST_SPRITE_CURSOR, task->cursor * ROW_HEIGHT + LIST_Y, MOVE_AT_ONCE);
        task->state = STATE_LIST;
        break;
    case STATE_LIST:
        LocalConnection_DrawPlayerList(task);
        input = 0;
        if (Touch_IsHeld() != 0) {
            touchX = Touch_GetX();
            touchY = Touch_GetY();
            touchedRow = Rows_FindAt(gPlayerListTouchRow, LIST_ROWS, touchX, touchY);
            cursor = task->cursor;
            if (touchedRow >= 0 && touchedRow <= LIST_ROWS - 1) {
                cursor = touchedRow;
            } else if (SpriteGroup_FindAt(task->listSprites, LIST_SPRITE_WAIT_BUTTON, touchX, touchY) != -1) {
                touchedRow = CURSOR_WAIT_BUTTON;
                cursor = touchedRow;
            }
            if (Touch_IsPressed() != 0) {
                if (SpriteGroup_FindAt(task->listSprites, LIST_SPRITE_BACK, touchX, touchY) != -1) {
                    input |= INPUT_BACK;
                } else if (task->cursor == cursor && touchedRow != -1) {
                    input |= INPUT_OK;
                }
            }
        } else {
            cursor = task->cursor;
            if (Keys_RepeatedUntilEnd(KEY_UP, cursor == 0) != 0) {
                cursor = (task->cursor + CURSOR_PLACES - 1) % CURSOR_PLACES;
            } else if (Keys_RepeatedUntilEnd(KEY_DOWN, task->cursor == CURSOR_PLACES - 1) != 0) {
                cursor = (task->cursor + CURSOR_PLACES + 1) % CURSOR_PLACES;
            } else if ((Keys_Pressed() & KEY_RIGHT) && task->cursor != CURSOR_WAIT_BUTTON) {
                cursor = CURSOR_WAIT_BUTTON;
            } else if ((Keys_Pressed() & KEY_LEFT) && task->cursor == CURSOR_WAIT_BUTTON) {
                cursor = LIST_ROWS - 1;
            } else if (Keys_Pressed() & KEY_B) {
                input |= INPUT_BACK;
            } else if (Keys_Pressed() & KEY_A) {
                input |= INPUT_OK;
            }
        }
        if (cursor != task->cursor) {
            if (cursor >= 0 && cursor <= LIST_ROWS - 1) {
                SpriteGroup_MoveX(task->listSprites, LIST_SPRITE_CURSOR, LIST_X, MOVE_HALFWAY);
                SpriteGroup_MoveY(task->listSprites, LIST_SPRITE_CURSOR, cursor * ROW_HEIGHT + LIST_Y, MOVE_HALFWAY);
            } else {
                SpriteGroup_MoveX(task->listSprites, LIST_SPRITE_CURSOR, WAIT_BUTTON_X, MOVE_HALFWAY);
                SpriteGroup_MoveY(task->listSprites, LIST_SPRITE_CURSOR, WAIT_BUTTON_Y, MOVE_HALFWAY);
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->cursor = cursor;
        }
        if ((input & INPUT_OK) && task->cursor == CURSOR_WAIT_BUTTON) {
            input = (input & ~INPUT_OK) | INPUT_WAIT_FOR_PLAYER;
        }
        if ((input & INPUT_OK) && task->cursor >= 0 && task->cursor <= LIST_ROWS - 1) {
            if (Session_GetPlayer(task->cursor, 0) == 1) {
                if (Session_Command(WIRELESS_CMD_CONNECT, task->cursor) == 1) {
                    Sound_PlayEffect(SOUND_CONFIRM);
                    LocalConnection_ClosePlayerList(task);
                    task->state = STATE_CONNECT;
                    break;
                }
            } else {
                Sound_PlayEffect(SOUND_ERROR);
            }
        }
        if (input & INPUT_BACK) {
            Sound_PlayEffect(SOUND_CANCEL);
            LocalConnection_ClosePlayerList(task);
            Session_Command(WIRELESS_CMD_CLOSE, 0);
            task->state = STATE_GIVE_UP;
            break;
        }
        if (input & INPUT_WAIT_FOR_PLAYER) {
            Sound_PlayEffect(SOUND_CONFIRM);
            LocalConnection_ClosePlayerList(task);
            Session_Command(WIRELESS_CMD_CLOSE, 0);
            task->state = STATE_LIST_TO_WAITING;
        }
        break;
    case STATE_GIVE_UP:
        if (Session_Test(WIRELESS_IS_CLOSED) != 0) {
            task->state = STATE_SAVE_ROSTER;
        }
        break;
    case STATE_LIST_TO_WAITING:
        if (Session_Test(WIRELESS_IS_CLOSED) != 0) {
            task->state = STATE_WAIT_FOR_PLAYER;
        }
        break;
    case STATE_CONNECT:
        LinkDialog_Show(WIRELESS_TEXT_WAIT_FOR_RESPONSE, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_CONNECTING;
        break;
    case STATE_CONNECTING:
        if (Session_Test(WIRELESS_HAS_ERROR) != 0) {
            LinkDialog_Close();
            Session_Command(WIRELESS_CMD_CLOSE, 0);
            task->state = STATE_CONNECT_FAILED;
            break;
        }
        if (Session_Test(WIRELESS_IS_CONNECTED) == 0) {
            break;
        }
        LinkDialog_Close();
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_CLOSE_FOR_JOB;
        break;
    case STATE_BACK_TO_LIST:
        if (Session_Test(WIRELESS_IS_CLOSED) != 0) {
            task->state = STATE_OPEN_LIST;
        }
        break;
    case STATE_CONNECT_FAILED:
        LinkDialog_Show(WIRELESS_TEXT_CONNECT_FAILED, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_CONNECT_FAILED_WAIT;
        break;
    case STATE_CONNECT_FAILED_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        task->state = STATE_BACK_TO_LIST;
        break;
    case STATE_CLOSE_FOR_JOB:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            break;
        }
        Backdrop_Stop();
        LinkTitle_Stop();
        task->state = STATE_START_JOB;
        break;
    case STATE_START_JOB:
        if (Backdrop_IsOver() == 0 || LinkTitle_IsOver() == 0) {
            break;
        }
        LocalConnection_CloseScreen();
        task->isJobStarted = 1;
        task->connectionState = CONNECTION_READY;
        task->state = STATE_JOB;
        break;
    case STATE_WAIT_FOR_PLAYER:
        Session_Command(WIRELESS_CMD_OPEN, task->sessionKey);
        Session_Command(WIRELESS_CMD_WAIT_FOR_PLAYER, 0);
        LinkDialog_Show(WIRELESS_TEXT_WAITING_FOR_PLAYER, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_WAITING;
        break;
    case STATE_WAITING:
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            LinkDialog_Close();
            Session_Command(WIRELESS_CMD_CLOSE, 0);
            task->state = STATE_WAITING_TO_LIST;
            break;
        }
        if (Session_CountPlayers() > 0) {
            Sound_PlayEffect(SOUND_PLAYER_FOUND);
            LinkDialog_Close();
            task->state = STATE_ASK_PLAYER;
        }
        break;
    case STATE_WAITING_TO_LIST:
        if (Session_Test(WIRELESS_IS_CLOSED) != 0) {
            task->state = STATE_OPEN_LIST;
        }
        break;
    case STATE_ASK_PLAYER:
        if (Session_GetPlayer(0, &player) == 0) {
            Session_Command(WIRELESS_CMD_CLOSE, 0);
            task->state = STATE_WAITING_TO_LIST;
            break;
        }
        if (player.name.length == 0) {
            break;
        }
        playerName = Video_AllocForFrame(NAME_BUFFER_SIZE);
        *Letters_FromUnicode(player.name.text, playerName, player.name.length) = LETTER_END;
        TextInsert_SetText(0, playerName);
        version = player.name.version & 0xf;
        if (version == VERSION_DAWN) {
            versionText = Wireless_GetText(WIRELESS_TEXT_DAWN);
        } else if (version == VERSION_DUSK) {
            versionText = Wireless_GetText(WIRELESS_TEXT_DUSK);
        } else {
            versionText = Wireless_GetText(WIRELESS_TEXT_NO_VERSION);
        }
        TextInsert_SetText(1, versionText);
        LinkDialog_ShowWide(WIRELESS_TEXT_ASK_BEGIN_WITH, ANSWER_YES);
        task->state = STATE_ANSWER_PLAYER;
        break;
    case STATE_ANSWER_PLAYER:
        value = LinkDialog_GetAnswer(1);
        if (Session_CountPlayers() == 0) {
            value = ANSWER_PLAYER_GONE;
        }
        if (value == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        if (value == ANSWER_NO) {
            Session_Command(WIRELESS_CMD_CLOSE, 0);
            task->state = STATE_LIST_TO_WAITING;
            break;
        }
        if (value == ANSWER_PLAYER_GONE) {
            Session_Command(WIRELESS_CMD_CLOSE, 0);
            task->state = STATE_PLAYER_GONE;
            break;
        }
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_HOST_CLOSE_FOR_JOB;
        break;
    case STATE_HOST_CLOSE_FOR_JOB:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            break;
        }
        Backdrop_Stop();
        LinkTitle_Stop();
        task->state = STATE_HOST_START_JOB;
        break;
    case STATE_HOST_START_JOB:
        if (Backdrop_IsOver() == 0 || LinkTitle_IsOver() == 0) {
            break;
        }
        LocalConnection_CloseScreen();
        Session_Command(WIRELESS_CMD_CONNECT, 0);
        task->isJobStarted = 1;
        task->connectionState = CONNECTION_READY;
        task->state = STATE_JOB;
        break;
    case STATE_PLAYER_GONE:
        LinkDialog_Show(WIRELESS_TEXT_CONNECT_FAILED, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_PLAYER_GONE_WAIT;
        break;
    case STATE_PLAYER_GONE_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        task->state = STATE_LIST_TO_WAITING;
        break;
    case STATE_JOB:
        if (task->isJobDone == 0) {
            break;
        }
        task->isJobStarted = 0;
        LocalConnection_OpenScreen();
        LinkIcon_MakeVisible();
        Backdrop_Start(0, 0, 0);
        LinkTitle_Start(2, 8);
        LocalConnection_ShowJob(task);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_FADE_IN_AFTER_JOB;
        break;
    case STATE_FADE_IN_AFTER_JOB:
        if (Screen_IsFading(SCREEN_SUB) != 1 && Screen_IsFading(SCREEN_MAIN) != 1) {
            task->state = STATE_DISCONNECT;
        }
        break;
    case STATE_DISCONNECT:
        LinkDialog_Show(WIRELESS_TEXT_PLEASE_WAIT, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_CLOSE_SESSION;
        break;
    case STATE_CLOSE_SESSION:
        if (LinkDialog_IsMoving() == 1) {
            break;
        }
        Session_Command(WIRELESS_CMD_CLOSE, 0);
        task->framesLeft = DISCONNECT_TIME;
        task->state = STATE_CLOSING_SESSION;
        break;
    case STATE_CLOSING_SESSION:
        if (task->framesLeft > 0) {
            task->framesLeft--;
            break;
        }
        if (Session_Test(WIRELESS_IS_CLOSED) == 0) {
            break;
        }
        LinkDialog_Close();
        task->state = STATE_SAVE_ROSTER;
        break;
    case STATE_ERROR:
        if (task->isJobStarted == 0) {
            LinkDialog_Close();
            task->state = STATE_SHOW_ERROR;
            break;
        }
        if (task->canShowError == 0) {
            break;
        }
        LinkDialog_Close();
        if (task->isJobStarted == 1) {
            task->state = STATE_OPEN_FOR_ERROR;
        } else {
            task->state = STATE_SHOW_ERROR;
        }
        break;
    case STATE_OPEN_FOR_ERROR:
        LocalConnection_OpenScreen();
        LinkIcon_MakeVisible();
        Backdrop_Start(0, 0, 0);
        LinkTitle_Start(2, 8);
        LocalConnection_ShowJob(task);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_FADE_IN_FOR_ERROR;
        break;
    case STATE_FADE_IN_FOR_ERROR:
        if (Screen_IsFading(SCREEN_SUB) != 1 && Screen_IsFading(SCREEN_MAIN) != 1) {
            task->state = STATE_SHOW_ERROR;
        }
        break;
    case STATE_SHOW_ERROR:
        LinkDialog_Show(WIRELESS_TEXT_CONNECTION_LOST, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_SHOW_ERROR_WAIT;
        break;
    case STATE_SHOW_ERROR_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        task->state = STATE_DISCONNECT;
        break;
    case STATE_SAVE_ROSTER:
        LinkIcon_MakeInvisible();
        FriendRoster_CloseGaps(gSaveData.friendRoster);
        if (FriendRoster_IsChanged(gSaveData.friendRoster) == 0) {
            task->state = STATE_FADE_OUT;
            break;
        }
        FriendRoster_ClearChanged(gSaveData.friendRoster);
        SaveDialog_Start(SAVE_DIALOG_SUB, 0, 6, 0);
        task->state = STATE_SAVING_ROSTER;
        break;
    case STATE_SAVING_ROSTER:
        task->saveResult = SaveDialog_GetResult();
        if (task->saveResult == SAVE_DIALOG_RUNNING) {
            break;
        }
        if (task->saveResult == SAVE_DIALOG_SAVED) {
            task->state = STATE_FADE_OUT;
        }
        break;
    case STATE_FADE_OUT:
        Session_SetMode(WIRELESS_MODE_NONE, 0);
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_CLOSE;
        break;
    case STATE_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            break;
        }
        Backdrop_Stop();
        LinkTitle_Stop();
        task->state = STATE_CLOSING;
        break;
    case STATE_CLOSING:
        if (Backdrop_IsOver() != 0 && LinkTitle_IsOver() != 0) {
            task->state = STATE_OVER;
        }
        break;
    case STATE_OVER:
        task->connectionState = CONNECTION_OVER;
        break;
    }

    if (Session_Test(WIRELESS_IS_CLOSED) != 0 || task->hasFailed != 0) {
        return;
    }
    if (Session_Test(WIRELESS_HAS_ERROR) == 1) {
        task->state = STATE_ERROR;
        task->hasFailed = 1;
        task->canShowError = 0;
        task->connectionState = CONNECTION_FAILED;
    }
    if (Session_Test(WIRELESS_IS_PARTNER_SILENT) != 1) {
        return;
    }
    task->state = STATE_ERROR;
    task->hasFailed = 1;
    task->canShowError = 0;
    task->connectionState = CONNECTION_FAILED;
}

/* 0x020D8A0C Draws name, game version and tamer points of the players found, dashes for the empty rows, and the title; only if the
 * list has changed. The answer is always -1. */
s32 LocalConnection_DrawPlayerList(LocalConnectionTask *task)
{
    FoundPlayer player;
    u16 pointsText[8];
    Box8 nameBox;
    Box8 versionBox;
    Box8 pointsBox;
    s32 count;
    s32 i;
    u16 tile;
    u16 *playerName;
    u16 *text;

    nameBox = gPlayerListNameBox;
    versionBox = gPlayerListVersionBox;
    pointsBox = gPlayerListPointsBox;
    /* an exit of its own for every test, as the ROM has it */
    if (task->listSprites == -1) {
        return -1;
    }
    if (task->listWindow == NO_WINDOW) {
        return -1;
    }
    if (task->titleWindow == NO_WINDOW) {
        return -1;
    }
    if (Session_Test(WIRELESS_PLAYERS_CHANGED) == 0) {
        return -1;
    }
    count = Session_CountPlayers();
    playerName = Video_AllocForFrame(NAME_BUFFER_SIZE);
    tile = 0;
    for (i = 0; i < count; i++) {
        if (Session_GetPlayer(i, &player) == 0) {
            break;
        }
        *Letters_FromUnicode(player.name.text, playerName, player.name.length) = LETTER_END;
        Window_DrawText(task->listWindow, nameBox.x, nameBox.y, nameBox.w, nameBox.h, playerName, tile, FONT_00, DRAW_WHITE);
        tile += nameBox.w * nameBox.h;
        nameBox.y += nameBox.h;
        if ((player.name.version & 0xf) == VERSION_DAWN) {
            text = Wireless_GetText(WIRELESS_TEXT_DAWN);
        } else if ((player.name.version & 0xf) == VERSION_DUSK) {
            text = Wireless_GetText(WIRELESS_TEXT_DUSK);
        } else {
            text = Wireless_GetText(WIRELESS_TEXT_NO_VERSION);
        }
        Window_DrawText(task->listWindow, versionBox.x, versionBox.y, versionBox.w, versionBox.h, text, tile, FONT_00, DRAW_WHITE);
        tile += versionBox.w * versionBox.h;
        versionBox.y += versionBox.h;
        *Text_FromNumber(player.tamerPoints, 6, pointsText, 0) = LETTER_END;
        Window_DrawText(task->listWindow, pointsBox.x, pointsBox.y, pointsBox.w, pointsBox.h, pointsText, tile, FONT_00,
                        DRAW_WHITE | DRAW_FIXED_WIDTH);
        tile += pointsBox.w * pointsBox.h;
        pointsBox.y += pointsBox.h;
    }
    for (; i < LIST_ROWS; i++) {
        text = Wireless_GetText(WIRELESS_TEXT_NO_NAME);
        Window_DrawText(task->listWindow, nameBox.x, nameBox.y, nameBox.w, nameBox.h, text, tile, FONT_00,
                        DRAW_WHITE | DRAW_FIXED_WIDTH);
        tile += nameBox.w * nameBox.h;
        nameBox.y += nameBox.h;
        text = Wireless_GetText(WIRELESS_TEXT_NO_VERSION);
        Window_DrawText(task->listWindow, versionBox.x, versionBox.y, versionBox.w, versionBox.h, text, tile, FONT_00,
                        DRAW_WHITE | DRAW_FIXED_WIDTH);
        tile += versionBox.w * versionBox.h;
        versionBox.y += versionBox.h;
        text = Wireless_GetText(WIRELESS_TEXT_NO_POINTS);
        Window_DrawText(task->listWindow, pointsBox.x, pointsBox.y, pointsBox.w, pointsBox.h, text, tile, FONT_00,
                        DRAW_WHITE | DRAW_FIXED_WIDTH);
        tile += pointsBox.w * pointsBox.h;
        pointsBox.y += pointsBox.h;
    }
    Window_DrawText(task->titleWindow, 0, 0, 32, 2, Wireless_GetText(WIRELESS_TEXT_SEARCHING), 0, FONT_B00,
                    DRAW_WHITE | DRAW_CENTERED);
    return -1;
}
