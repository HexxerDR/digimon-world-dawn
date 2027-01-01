/* Overlay 12, 0x022A4CA0-0x022AB6DC, 39 functions.
 * TradeScreen_: "Trade Digimon" and the Wireless Training of two consoles that are already connected (link_trade.c and the
 * training files, end_training.c and digimon_matching.c, start it). One task with four modes: trade, send off to train, bring
 * back (return the friend's Digimon), and the page that shows what the training brought.
 * FriendCodeTrade_: two functions for the script command stage.
 *
 * What the consoles send each other (Link_Send):
 *  - LINK_TAG_DIGIMON: the DigimonData of the Digimon that the player offers; with species -1 as long as the player has
 *    chosen none.
 *  - LINK_TAG_WORD: one word, LINK_WORD_: yes, go, cancelled, and for the question after a trade: another one or no more.
 * Both offers stand on the sub screen. The change is made when both have said yes and then both "go"; the second one must come
 * within 30 frames after the own one was sent, else the trade is cancelled. Each console makes the change in its own save data.
 *
 * Rules of the trade, as the code has them:
 *  - Not traded are: a DigiEgg out of Matching, a Digimon in the party, one that is the client of a running quest, a friend's
 *    Digimon that is here to train and an own one that is away (Trade_GetRefusal, SYSTEM_TEXT_NO_TRADE_).
 *  - Only Digimon are exchanged, one for one. The own Digimon is lost: the partner's record is written over it and keeps only its
 *    number, so no free place is needed.
 *  - Trade Bonus: at its first trade (DIGIMON_TRADED is not set yet) the highest HP and MP, the four values and the aptitude grow
 *    by a tenth, or by a fifth if the partner plays the other version. HP and MP are filled up.
 *  - The species counts as owned and as got from a friend. Link_RequestSave lets the connection screens save the game before they
 *    close.
 * Rules of the training:
 *  - Sent off: the same Digimon are refused (SYSTEM_TEXT_NO_SEND_). The own one stays in the save data but is marked DIGIMON_AWAY
 *    and leaves its farm. The partner's one gets a new record, marked DIGIMON_GUEST, with the player and the number it belongs to.
 *  - Brought back: only a guest of the connected player can be returned (SYSTEM_TEXT_NOT_THIS_PLAYER). The record that comes back
 *    is written over the own Digimon, and the guest is deleted.
 * If the connection breaks (Link_SetFailed, not when the partner only leaves), saveBackup is put back into the memory: the save
 * data as it was when the screen was opened or, if there was one, after the last trade that both players saved. Saved trades
 * stay. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/battle.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* TradeScreenTask.mode */
enum {
    TRADE_MODE_TRADE = 1,
    TRADE_MODE_SEND = 2,                /* send an own Digimon off to train */
    TRADE_MODE_BRING_BACK = 3,
    TRADE_MODE_RESULT = 4               /* show what the training brought */
};

/* TradeScreenTask.step. The functions for a step raise it by one of the next enum when they are done */
enum {
    STEP_START = 0,
    STEP_ASK_PARTNER = 1,
    STEP_SET_UP = 50,
    STEP_SHOW_BACKGROUNDS = 51,
    STEP_OPEN_LIST = 60,
    STEP_LIST_WAIT = 61,
    STEP_CHOOSE_FOR_TRADE = 100,
    STEP_CHOOSE_TO_SEND = 120,
    STEP_CHOOSE_TO_RETURN = 140,
    STEP_OFFER_TRADE = 200,
    STEP_OFFER_SENDING = 220,
    STEP_OFFER_RETURN = 240,
    STEP_SAVE = 300,                    /* nothing sets it: Link_RequestSave has taken its place */
    STEP_ASK_ANOTHER = 400,
    STEP_RETURNED = 500,
    STEP_RESULT_CONNECTION = 501,       /* nothing sets it */
    STEP_RESULT = 502,
    STEP_RESULT_FREE = 503,
    STEP_RESULT_END = 504,
    STEP_OLD_CLOSE = 600,               /* nothing sets these four */
    STEP_OLD_CLOSE_WAIT = 601,
    STEP_OLD_WAIT = 1000,
    STEP_OLD_WAITED = 1001,
    STEP_LEAVE = 1100,
    STEP_LEAVE_WAIT = 1101,
    STEP_LEFT = 1102,
    STEP_OLD_BROKEN = 1300,             /* nothing sets it */
    STEP_BROKEN = 1400,
    STEP_RESTORE = 1402,
    STEP_END = 9999,
    STEP_END_TASK = 10001
};

/* what the functions add to the step */
enum {
    CHOOSE_CHOSEN = 1,
    CHOOSE_LEAVE = 2,
    CHOOSE_AGAIN = 3,                   /* open the list again */
    OFFER_CHOOSE = 1,                   /* back to the list */
    OFFER_DONE = 2,
    SAVE_DONE = 1,
    SAVE_BROKEN = 2,
    ANOTHER_YES = 1,
    ANOTHER_NO = 2,
    STEP_FAILED = 9                     /* all but the saving: the connection is gone */
};

/* TradeScreenTask.state: these four end a step in every function when the connection is gone */
enum {
    STATE_GONE = 9000,
    STATE_GONE_TEXT = 9010,             /* the partner has left, the session itself has not failed */
    STATE_GONE_TEXT_WAIT = 9020,
    STATE_FAILED = 9999
};

/* TradeScreenTask.state in the three functions that let the player choose */
enum {
    CHOICE_SEND_NONE = 0,               /* tells the partner that nothing is offered */
    CHOICE_SEND_WAIT = 1,
    CHOICE_LIST = 5,
    CHOICE_TAKE = 10,
    CHOICE_CHECK = 11,
    CHOICE_REFUSED = 12,
    CHOICE_BACK = 20,
    CHOICE_ASK_LEAVE = 21,
    CHOICE_LEAVE_ANSWER = 22
};

/* TradeScreenTask.state in the three functions for the offer */
enum {
    OFFER_SHOW = 0,
    OFFER_SEND = 1,
    OFFER_SEND_WAIT = 2,
    OFFER_CURSOR = 10,                  /* TradeScreen_OnOfferCursor goes on */
    OFFER_ACCEPTED = 11,
    OFFER_BACK = 12,
    OFFER_CLOSE_INFO = 20,
    OFFER_ASK = 21,
    OFFER_ANSWER = 22,
    OFFER_LEAVE = 30,
    OFFER_SAY_YES = 50,
    OFFER_YES_WAIT = 51,
    OFFER_WAIT_FOR_YES = 52,
    OFFER_UNDER_WAY = 53,               /* "Trading..." */
    OFFER_TEXT = 54,                    /* only for the training */
    OFFER_TEXT_WAIT = 55,
    OFFER_SAY_GO = 60,
    OFFER_WAIT_FOR_GO = 61,
    OFFER_APPLY = 70,
    OFFER_CANCEL = 90,
    OFFER_CANCEL_WAIT = 91,
    OFFER_CANCELLED = 92
};

/* TradeScreenTask.state in TradeScreen_SaveTogether */
enum {
    SAVE_SAY_READY = 0,
    SAVE_WAIT_FOR_READY = 5,
    SAVE_START = 10,
    SAVE_WAIT = 11,
    SAVE_SAY_FAILED = 12,
    SAVE_AFTER_FAILED = 13,             /* nothing sets it */
    SAVE_SAY_SAVED = 20,
    SAVE_WAIT_FOR_SAVED = 21,
    SAVE_BOTH_SAVED = 30,
    SAVE_TEXT_BROKEN = 100,
    SAVE_RESTORE = 110
};

/* TradeScreenTask.state in TradeScreen_AskAnother */
enum {
    ANOTHER_ASK = 0,
    ANOTHER_ANSWER = 1,
    ANOTHER_SEND = 10,
    ANOTHER_SEND_WAIT = 11,
    ANOTHER_WAIT_FOR_PARTNER = 12,
    ANOTHER_BOTH_YES = 13,
    ANOTHER_ONE_NO = 20,
    ANOTHER_TEXT_WAIT = 21
};

/* TradeScreenTask.state in TradeScreen_ShowResult */
enum {
    RESULT_START = 0,
    RESULT_BUTTONS = 1,
    RESULT_OPEN_BEFORE = 10,
    RESULT_OPEN_AFTER = 11,
    RESULT_RESUME = 12,
    RESULT_STRENGTH = 13,               /* the page "Strength"; TradeScreen_OnResultCursor goes on */
    RESULT_STRENGTH_TO_EXP = 14,
    RESULT_STRENGTH_TO_END = 15,
    RESULT_EXP_OPEN = 20,
    RESULT_EXP_DRAW = 21,
    RESULT_EXP = 22,                    /* the page "EXP" */
    RESULT_EXP_TO_STRENGTH = 23,
    RESULT_EXP_TO_END = 24,
    RESULT_END = 9999
};

/* tags of Link_Send for this screen, and what TradeScreenTask.received then says */
enum {
    LINK_TAG_DIGIMON = 1,
    LINK_TAG_WORD = 2,

    RECEIVED_NO_DIGIMON = 0,            /* a record without a species: the partner offers nothing */
    RECEIVED_DIGIMON = 1,
    RECEIVED_WORD = 2
};

/* the words that LINK_TAG_WORD sends */
enum {
    LINK_WORD_CANCELLED = 0,
    LINK_WORD_YES = 1,
    LINK_WORD_GO = 2,                   /* the partner has said yes too */
    LINK_WORD_READY_TO_SAVE = 3,        /* 3 to 5 only in TradeScreen_SaveTogether */
    LINK_WORD_SAVED = 4,
    LINK_WORD_SAVE_FAILED = 5,
    LINK_WORD_ANOTHER = 6,
    LINK_WORD_NO_MORE = 8
};

/* places of the two cursors */
enum {
    OFFER_PLACE_OWN = 0,                /* a tap on the own Digimon goes back to the list */
    OFFER_PLACE_PARTNER = 1,
    OFFER_PLACE_OK = 2,

    BUTTON_STRENGTH = 0,
    BUTTON_EXP = 1,
    BUTTON_DONE = 2,
    BUTTONS = 3
};

/* OfferCursor.partnerCard */
enum {
    PARTNER_CARD_NOT_YET = 0,
    PARTNER_CARD_SHOWN = 1,
    PARTNER_CARD_EMPTY = 2
};

/* the two cards on the sub screen */
enum {
    CARD_OWN = 0,
    CARD_PARTNER = 1
};

/* system texts */
enum {
    SYSTEM_TEXT_ASK_TRADE = 0x64,           /* "Trade ... for ...?" */
    SYSTEM_TEXT_AWAITING = 0x65,            /* "Awaiting response" */
    SYSTEM_TEXT_TRADE_CANCELLED = 0x66,
    SYSTEM_TEXT_TRADING = 0x67,             /* "Trading..." */
    SYSTEM_TEXT_ASK_ANOTHER = 0x69,         /* "Trade another Digimon?" */
    SYSTEM_TEXT_ASK_LEAVE_TRADE = 0x6b,     /* "Exiting menu. OK to close connection?" */
    SYSTEM_TEXT_LINK_ERROR = 0x6c,
    SYSTEM_TEXT_ASK_SEND = 0x6e,            /* "Send ... off to train?" */
    SYSTEM_TEXT_AWAITING_TRAINING = 0x6f,
    SYSTEM_TEXT_TRAINING_CANCELLED = 0x70,
    SYSTEM_TEXT_WENT_TO_TRAIN = 0x72,       /* "... went to ...'s farm to train!" */
    SYSTEM_TEXT_ASK_LEAVE_TRAINING = 0x75,
    SYSTEM_TEXT_ASK_RETURN = 0x77,          /* "Return ... to ...?" */
    SYSTEM_TEXT_RETURNED = 0x7b,            /* "... returned from training!" */
    SYSTEM_TEXT_NOT_THIS_PLAYER = 0x88,     /* the Digimon does not belong to the connected player */
    SYSTEM_TEXT_NO_TRADE_EGG = 0x8a,        /* "You cannot trade ..." */
    SYSTEM_TEXT_NO_TRADE_PARTY = 0x8b,
    SYSTEM_TEXT_NO_TRADE_CLIENT = 0x8c,
    SYSTEM_TEXT_NO_TRADE_TRAINING = 0x8d,
    SYSTEM_TEXT_NO_SEND_EGG = 0x8f,         /* "You cannot send ..." */
    SYSTEM_TEXT_NO_SEND_PARTY = 0x90,
    SYSTEM_TEXT_NO_SEND_CLIENT = 0x91,
    SYSTEM_TEXT_NO_SEND_TRAINING = 0x92
};

/* numbers for Help_GetText and Text_GetMenuText */
enum {
    HELP_TEXT_YOUR_DIGIMON = 0x34,
    HELP_TEXT_FRIENDS_DIGIMON = 0x35,

    MENU_TEXT_EXP_LIST = 7,                 /* as in species_exp.c: the eight species, each with its number */
    MENU_TEXT_EXP = 8,                      /* "... EXP" */
    MENU_TEXT_UP_TO_LEVEL = 9               /* "Up to LV..." */
};

/* pictures of sprites and backgrounds */
enum {
    IMAGE_FAMILY_NAMES = 0x1d3,             /* sign and short name of each family */
    IMAGE_RESULT_BUTTONS = 0x218,           /* "Strength", "EXP", "Done", each dark and lit */

    BACKGROUND_EXP_SUMS = 0x5e,             /* only its upper left part, which is empty: the window has no visible frame */
    BACKGROUND_EXP_LIST = 0x62,             /* frames of many windows; here the blue grid at 47, 20 */
    BACKGROUND_CARDS = 0xba,                /* the frames: a card lit (row 27) and dark (32), "OK" lit and dark (row 37) */
    BACKGROUND_TRADE = 0xbc                 /* the pattern behind everything, on both screens */
};

/* animations of IMAGE_VALUE_ARROW and IMAGE_RESULT_BUTTONS */
enum {
    ARROW_UP = 0,
    ARROW_DOWN = 1,

    BUTTON_ANIM_STRENGTH = 0,               /* plus 1 = lit */
    BUTTON_ANIM_EXP = 2,
    BUTTON_ANIM_DONE = 4
};

/* the arrows beside the values of the result, in the order of gTradeScreenArrowPlaces */
enum {
    ARROW_ATTACK = 0,
    ARROW_DEFENSE = 1,
    ARROW_SPIRIT = 2,
    ARROW_SPEED = 3,
    ARROW_APTITUDE = 4,
    ARROW_HP = 5,
    ARROW_MP = 6,
    ARROW_LEVEL = 7,
    RESULT_ARROWS = 8
};

/* other numbers */
enum {
    SPECIES_FAMILIES = 8,
    EXP_VALUES = 9,
    TRADE_BONUS = 10,                       /* one part in ten */
    TRADE_BONUS_OTHER_VERSION = 5,          /* one part in five */
    GO_TIME = 30,                           /* frames in which the partner's LINK_WORD_GO must come */
    TRADING_TIME = 60,
    TRAINING_TEXT_TIME = 180,
    BROKEN_TEXT_TIME = 120,
    CANCELLED_TEXT_TIME = 60
};

/* ---- types ---- */

/* parameters of Background_CopyScreenSub, as in display.c */
typedef struct ScreenCopy {
    u8 bg;
    u16 firstTile;
    u16 palette;
    u16 x;
    u16 y;
    u16 srcX;
    u16 srcY;
    u16 width;
    u16 height;
    s32 src;            /* 0 = clear */
    u16 srcWidth;
    u16 srcHeight;
} ScreenCopy;

/* the files of one background, as in digimon_status.c */
typedef struct BgGraphics {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    void *palette;
    void *chars;
    void *screen;
} BgGraphics;

/* a written text, as in menu_panels.c */
typedef struct Text {
    s32 flags;          /* 0x00: DRAW_ */
    s16 bg;             /* 0x04 */
    s16 unused6;        /* 0x06: these two are not used here */
    s16 unused8;        /* 0x08 */
    s16 tile;           /* 0x0A */
    s16 font;           /* 0x0C: FONT_ */
    u8 padE[4];
    s16 width;          /* 0x12: 0 = not in use */
    s16 height;         /* 0x14 */
    u8 pad16[6];
    s32 buffer;         /* 0x1C */
    s32 map;            /* 0x20 */
    u8 pad24[4];
} Text;

/* the two cards of the offer: index CARD_ */
typedef struct TradeCards {
    s16 x[2];           /* 0x00: tiles */
    s16 y[2];           /* 0x04 */
    s16 palette[2];     /* 0x08: of the three signs */
    s16 characterPalette[2];    /* 0x0C */
    Text name[2];       /* 0x10 */
    Text level[2];      /* 0x60 */
    s32 levelSigns[2];  /* 0xB0: this and the next two: sprites, -1 = none */
    s32 stageSigns[2];  /* 0xB8 */
    s32 familySigns[2]; /* 0xC0 */
    s32 characters[2];  /* 0xC8: the figure as it walks on the map */
} TradeCards;

/* the pictures of the screen */
typedef struct TradeGraphics {
    BgGraphics mainBackground;      /* 0x00 */
    BgGraphics subBackground;       /* 0x18 */
    BgGraphics cardFrames;          /* 0x30 */
    TradeCards cards;               /* 0x48 */
    s32 buttons[BUTTONS];           /* 0x118: sprites of the result */
    s32 arrows[RESULT_ARROWS];      /* 0x124: the same */
} TradeGraphics;                    /* 0x144 */

/* the task */
typedef struct TradeScreenTask {
    u8 pad0[0x10];
    s32 onEnd;                      /* 0x10 */
    u8 pad14[8];
    TradeGraphics *graphics;        /* 0x1c */
    s32 *receivedWord;              /* 0x20: LINK_WORD_ of the partner */
    s32 *sentWord;                  /* 0x24 */
    DigimonData *partnerDigimon;    /* 0x28: what the partner offers; species -1 = nothing */
    DigimonData *offer;             /* 0x2c: copy of what the player offers, as it is sent: id 0, its number in ownerDigimonId */
    DigimonData *offerShown;        /* 0x30: always the same block as offer */
    DigimonData *before;            /* 0x34: for the result: the Digimon when it left */
    DigimonData *after;             /* 0x38: and when it came back */
    s32 resultCharacter;            /* 0x3c: its figure on the page "Strength" */
    void *saveBackup;               /* 0x40: gSaveData as it was at the opening of the screen or after the last saved trade */
    s32 isTraining;                 /* 0x44: set, but nothing reads it */
    s32 digimonId;                  /* 0x48: the chosen one */
    u16 *place;                     /* 0x4c: where the cursor stands: OFFER_PLACE_ or BUTTON_ */
    void *unusedBlockA;             /* 0x50: these two: 4 bytes each, only allocated and freed */
    void *unusedBlockB;             /* 0x54 */
    u16 step;                       /* 0x58: STEP_ */
    u16 state;                      /* 0x5a: within the step */
    s16 timer;                      /* 0x5c: frames */
    u8 pad5e[2];
    s32 received;                   /* 0x60: RECEIVED_, what came last */
    s8 expFrameMain;                /* 0x64: these four: slots of WindowGraphic_LoadMain and Sub, -1 = none */
    s8 sumFrameMain;                /* 0x65 */
    s8 expFrameSub;                 /* 0x66 */
    s8 sumFrameSub;                 /* 0x67 */
    u8 expWindowMain;               /* 0x68: the experience by family before the training */
    u8 sumWindowMain;               /* 0x69: its sum, what is missing for the next level, the highest level */
    u8 expWindowSub;                /* 0x6a: the same after the training */
    u8 sumWindowSub;                /* 0x6b */
    u8 mode;                        /* 0x6c: TRADE_MODE_ */
    u8 pad6d[3];
    s32 cursor;                     /* 0x70: -1 = none */
    s32 paletteCycleA;              /* 0x74: A and B run on the main screen, C and D on the sub screen, but */
    s32 paletteCycleB;              /* 0x78: TradeScreen_FreeScreen stops A and B on the sub screen, C and D on the main screen */
    s32 paletteCycleC;              /* 0x7c */
    s32 paletteCycleD;              /* 0x80 */
    DigimonListState list;          /* 0x84: page, order and place of the list, for the next time */
} TradeScreenTask;

/* CursorTask (cursor_dialogs.c) with what the cursor of the offer keeps in its userData */
typedef struct OfferCursor {
    u8 pad0[0x50];
    u8 partnerCard;                 /* 0x50: PARTNER_CARD_ */
} OfferCursor;

/* the same for the buttons of the result */
typedef struct ResultCursor {
    u8 pad0[0x50];
    s16 unusedWord;                 /* 0x50: set to 0, nothing reads it */
} ResultCursor;

/* record of Window_Get, as in species_exp.c */
typedef struct WindowRecord {
    u16 flags;                      /* WINDOW_ */
    u8 pad2[0xC];
    s16 x;                          /* 0x0e: tiles */
    s16 y;                          /* 0x10 */
    u8 pad12[0x1C];
    u8 titleSprite;                 /* 0x2e: sprites that Window_Close deletes with the window */
    u8 pad2f[3];
    u8 familySprites[8];            /* 0x32 */
} WindowRecord;

/* ---- the functions of this file ---- */

/* The second parameter of the functions for a step (`unused`) is always 0 and nothing reads it. */
void TradeScreen_OnEnd(void);
void TradeScreen_Task(void);
void TradeScreen_LoadFonts(void);
void TradeScreen_ReleaseFonts(void);
void TradeScreen_ClearVideo(void);
void TradeScreen_FreeScreen(TradeScreenTask *task);
void TradeScreen_ApplySending(DigimonData *own, DigimonData *received);
void TradeScreen_ApplyReturn(DigimonData *guest, DigimonData *received);
void TradeScreen_StartOfferCursor(TradeScreenTask *task);
void TradeScreen_EndOfferCursor(TradeScreenTask *task);
void TradeScreen_OnOfferCursor(s32 result, s32 place, OfferCursor *cursor);
void TradeScreen_OnResultCursor(s32 result, s32 place, void *cursor);
void TradeScreen_ShowCard(s32 card, DigimonData *digimon, s32 x, s32 y, u16 tile, s32 palette, u16 characterPalette);
void TradeScreen_ClearCard(s32 card);
void TradeScreen_ChooseForTrade(TradeScreenTask *task, s32 unused);
void TradeScreen_ChooseToSend(TradeScreenTask *task, s32 unused);
void TradeScreen_ChooseToReturn(TradeScreenTask *task, s32 unused);
void TradeScreen_OfferTrade(TradeScreenTask *task, s32 unused);
void TradeScreen_OfferSending(TradeScreenTask *task, s32 unused);
void TradeScreen_OfferReturn(TradeScreenTask *task, s32 unused);
void TradeScreen_SaveTogether(TradeScreenTask *task, s32 unused);
void TradeScreen_AskAnother(TradeScreenTask *task, s32 unused);
void TradeScreen_ShowResult(TradeScreenTask *task, s32 unused);
void TradeScreen_StartResultCursor(TradeScreenTask *task);
void TradeScreen_EndResultCursor(TradeScreenTask *task);
void TradeScreen_PauseResultCursor(TradeScreenTask *task);
void TradeScreen_ResumeResultCursor(TradeScreenTask *task);
void TradeScreen_LoadExpFrames(TradeScreenTask *task);
void TradeScreen_ReleaseExpFrames(TradeScreenTask *task);
void TradeScreen_OpenExpWindows(TradeScreenTask *task);
void TradeScreen_CloseExpWindows(TradeScreenTask *task);
void TradeScreen_DrawExp(s32 expWindow, s32 sumWindow, DigimonData *digimon);

/* ---- tables and variables ---- */

/* 0x022AB6DC areas of the offer: x, y, width, height */
const s16 gTradeScreenOfferAreas[12] = {
    32, 48, 152, 32,            /* the own card */
    32, 96, 152, 32,            /* the partner's card */
    104, 144, 56, 16            /* the button OK */
};

/* 0x022AB700 number of the task, -1 = none */
s32 gTradeScreenTaskId = -1;

/* 0x022AB704 x, y of the arrows beside the values of the result */
s16 gTradeScreenArrowPlaces[16] = {
    88, 70,                     /* attack */
    88, 86,                     /* defense */
    88, 102,                    /* spirit */
    88, 118,                    /* speed */
    88, 134,                    /* aptitude */
    60, 41,                     /* HP */
    116, 41,                    /* MP */
    123, 27                     /* level */
};

/* 0x022AB740 the address of the task, 0 = the screen is closed */
s32 gTradeScreenTask;

/* ---- functions: start and end ---- */

/* 0x022A4CA0 opens the screen for a trade: the task with its eleven blocks */
void TradeScreen_Start(void)
{
    TradeScreenTask *task;
    u8 *block;

    DebugText_StopAndClear();
    DebugText_Stop();
    task = Task_Create(TradeScreen_Task, 0x11D);
    task->onEnd = (u32)TradeScreen_OnEnd;
    gTradeScreenTaskId = Task_GetId(task);
    gTradeScreenTask = (s32)task;
    block = HeapAlloc(sizeof(TradeGraphics), 4);
    task->graphics = (TradeGraphics *)block;
    memset(block, 0, sizeof(TradeGraphics));
    task->graphics->cards.levelSigns[0] = -1;
    task->graphics->cards.levelSigns[1] = -1;
    task->graphics->cards.stageSigns[0] = -1;
    task->graphics->cards.stageSigns[1] = -1;
    task->graphics->cards.familySigns[0] = -1;
    task->graphics->cards.familySigns[1] = -1;
    task->graphics->cards.characters[0] = -1;
    task->graphics->cards.characters[1] = -1;
    block = HeapAlloc(4, 4);
    task->receivedWord = (s32 *)block;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block = HeapAlloc(4, 4);
    task->sentWord = (s32 *)block;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block = HeapAlloc(sizeof(DigimonData), 4);
    task->partnerDigimon = (DigimonData *)block;
    memset(block, 0, sizeof(DigimonData));
    task->partnerDigimon->species = SPECIES_NONE;
    block = HeapAlloc(sizeof(DigimonData), 4);
    task->offer = (DigimonData *)block;
    memset(block, -1, sizeof(DigimonData));
    task->offer->species = SPECIES_NONE;
    task->offerShown = task->offer;
    block = HeapAlloc(sizeof(DigimonData), 4);
    task->before = (DigimonData *)block;
    memset(block, 0, sizeof(DigimonData));
    task->before->species = SPECIES_NONE;
    block = HeapAlloc(sizeof(DigimonData), 4);
    task->after = (DigimonData *)block;
    memset(block, 0, sizeof(DigimonData));
    task->after->species = SPECIES_NONE;
    block = HeapAlloc(4, 4);
    task->place = (u16 *)block;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block = HeapAlloc(4, 4);
    task->unusedBlockA = block;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block = HeapAlloc(4, 4);
    task->unusedBlockB = block;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block = HeapAlloc(sizeof(SaveData), 4);
    task->saveBackup = block;
    memset(block, 0, sizeof(SaveData));
    task->step = STEP_START;
    task->timer = 0;
    task->received = 0;
    task->digimonId = 0;
    task->isTraining = 0;
    task->expFrameMain = -1;
    task->sumFrameMain = -1;
    task->expFrameSub = -1;
    task->sumFrameSub = -1;
    task->mode = TRADE_MODE_TRADE;
}

/* 0x022A51B4 the same for the Wireless Training; mode: TRAINING_ */
void TradeScreen_StartTraining(s32 mode)
{
    TradeScreenTask *task;
    u8 *block;

    DebugText_StopAndClear();
    DebugText_Stop();
    task = Task_Create(TradeScreen_Task, 0x11D);
    task->onEnd = (u32)TradeScreen_OnEnd;
    gTradeScreenTaskId = Task_GetId(task);
    gTradeScreenTask = (s32)task;
    block = HeapAlloc(sizeof(TradeGraphics), 4);
    task->graphics = (TradeGraphics *)block;
    memset(block, 0, sizeof(TradeGraphics));
    task->graphics->cards.levelSigns[0] = -1;
    task->graphics->cards.levelSigns[1] = -1;
    task->graphics->cards.stageSigns[0] = -1;
    task->graphics->cards.stageSigns[1] = -1;
    task->graphics->cards.familySigns[0] = -1;
    task->graphics->cards.familySigns[1] = -1;
    task->graphics->cards.characters[0] = -1;
    task->graphics->cards.characters[1] = -1;
    block = HeapAlloc(4, 4);
    task->receivedWord = (s32 *)block;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block = HeapAlloc(4, 4);
    task->sentWord = (s32 *)block;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block = HeapAlloc(sizeof(DigimonData), 4);
    task->partnerDigimon = (DigimonData *)block;
    memset(block, 0, sizeof(DigimonData));
    task->partnerDigimon->species = SPECIES_NONE;
    block = HeapAlloc(sizeof(DigimonData), 4);
    task->offer = (DigimonData *)block;
    memset(block, -1, sizeof(DigimonData));
    task->offer->species = SPECIES_NONE;
    task->offerShown = task->offer;
    block = HeapAlloc(sizeof(DigimonData), 4);
    task->before = (DigimonData *)block;
    memset(block, 0, sizeof(DigimonData));
    task->before->species = SPECIES_NONE;
    block = HeapAlloc(sizeof(DigimonData), 4);
    task->after = (DigimonData *)block;
    memset(block, 0, sizeof(DigimonData));
    task->after->species = SPECIES_NONE;
    block = HeapAlloc(4, 4);
    task->place = (u16 *)block;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block = HeapAlloc(4, 4);
    task->unusedBlockA = block;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block = HeapAlloc(4, 4);
    task->unusedBlockB = block;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block = HeapAlloc(sizeof(SaveData), 4);
    task->saveBackup = block;
    memset(block, 0, sizeof(SaveData));
    task->step = STEP_START;
    task->timer = 0;
    task->received = 0;
    task->digimonId = 0;
    task->isTraining = 1;
    task->expFrameMain = -1;
    task->sumFrameMain = -1;
    task->expFrameSub = -1;
    task->sumFrameSub = -1;
    if (mode == TRAINING_SEND) {
        task->mode = TRADE_MODE_SEND;
    } else if (mode == TRAINING_BRING_BACK) {
        task->mode = TRADE_MODE_BRING_BACK;
    } else if (mode == TRAINING_SHOW_RESULT) {
        task->mode = TRADE_MODE_RESULT;
    }
}

/* 0x022A56F4 1 = the job that the next function has started is over */
u8 FriendCodeTrade_IsOver(void)
{
    return LinkJob_IsOver() == 1;
}

/* 0x022A5710 two players who are near each other exchange their friend codes. This and the last function stand in the tables of
 * the script command stage (script_commands.c); they have nothing to do with the trade of Digimon */
void FriendCodeTrade_Start(void)
{
    LinkJob_Start(LINK_JOB_FRIEND_CODES, LINK_WITH_NEARBY);
}

/* 0x022A5724 onEnd of the task: frees its blocks, nothing is received any more */
void TradeScreen_OnEnd(void)
{
    TradeScreenTask *task = Task_GetCurrent();

    HeapFree(task->graphics);
    task->graphics = NULL;
    HeapFree(task->receivedWord);
    task->receivedWord = NULL;
    HeapFree(task->sentWord);
    task->sentWord = NULL;
    HeapFree(task->partnerDigimon);
    task->partnerDigimon = NULL;
    HeapFree(task->offer);
    task->offer = NULL;
    HeapFree(task->before);
    task->before = NULL;
    HeapFree(task->after);
    task->after = NULL;
    HeapFree(task->place);
    task->place = NULL;
    HeapFree(task->unusedBlockA);
    task->unusedBlockA = NULL;
    HeapFree(task->unusedBlockB);
    task->unusedBlockB = NULL;
    HeapFree(task->saveBackup);
    task->saveBackup = NULL;
    Link_SetReceiver(NULL);
    gTradeScreenTaskId = -1;
    gTradeScreenTask = 0;
}

/* 0x022A5914 takes everything away that is on the screens. Each palette cycle is stopped on the wrong screen: A and B were started
 * on the main screen, C and D on the sub screen */
void TradeScreen_FreeScreen(TradeScreenTask *task)
{
    DigimonList_Close();
    DigimonInfo_CloseMain();
    Dialog_Close();
    TradeScreen_EndOfferCursor(task);
    LinkIcon_HideMain();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Character_RemoveAllMain();
    Character_RemoveAllSub();
    Character_StopMain();
    Character_StopSub();
    Background_Free(&task->graphics->mainBackground);
    Background_Free(&task->graphics->subBackground);
    Background_Free(&task->graphics->cardFrames);
    PaletteCycle_StopSub(task->paletteCycleA);
    PaletteCycle_StopSub(task->paletteCycleB);
    PaletteCycle_StopMain(task->paletteCycleC);
    PaletteCycle_StopMain(task->paletteCycleD);
    TradeScreen_ReleaseFonts();
    TradeScreen_ClearVideo();
}

/* 0x022A5998 1 = there is no such screen (any more) */
u8 TradeScreen_IsClosed(void)
{
    return gTradeScreenTask == 0;
}

/* 0x022A59B8 called by the connection when something of the partner has arrived; tag: LINK_TAG_ */
void TradeScreen_OnReceive(s32 unused, s32 tag)
{
    TradeScreenTask *task = Task_GetById(gTradeScreenTaskId);
    void *data;

    if (task == NULL || tag == 0) {
        return;
    }
    switch (tag) {
    case LINK_TAG_DIGIMON:
        MI_CpuCopy8(Link_GetReceived(), task->partnerDigimon, sizeof(DigimonData));
        if (task->partnerDigimon->species == SPECIES_NONE) {
            task->received = RECEIVED_NO_DIGIMON;
        } else {
            task->received = RECEIVED_DIGIMON;
        }
        break;
    case LINK_TAG_WORD:
        data = Link_GetReceived();
        task->received = RECEIVED_WORD;
        MI_CpuCopy8(data, task->receivedWord, sizeof(s32));
        break;
    }
}

/* ---- functions: the task ---- */

/* 0x022A5A40 the task: does the step and, when its function has raised it, chooses the next one */
void TradeScreen_Task(void)
{
    TradeScreenTask *task = Task_GetCurrent();

    switch (task->step) {
    case STEP_START:
        Sound_PlayMusic(MUSIC_MENU);
        Overlay_Load(OVERLAY_OV06);
        memcpy(task->saveBackup, &gSaveData, sizeof(SaveData));
        Link_SetReceiver(TradeScreen_OnReceive);
        task->step = STEP_ASK_PARTNER;
        break;
    case STEP_ASK_PARTNER:
        Link_IsPartnerReady();          /* the answer is not used */
        task->step = STEP_SET_UP;
        break;
    case STEP_SET_UP:
        Screen_SetMode(9);
        Character_StartMain();
        Character_StartSub();
        Background_SetScrollMain(0, 0, 0);
        Background_SetScrollMain(1, 0, 0);
        Background_SetScrollMain(2, 0, 0);
        Background_SetScrollMain(3, 0, 0);
        Background_SetScrollSub(0, 0, 0);
        Background_SetScrollSub(1, 0, 0);
        Background_SetScrollSub(2, 0, 0);
        Background_SetScrollSub(3, 0, 0);
        Window_SetLayersMain(3, 2);
        Window_SetLayersSub(2, 1);
        TradeScreen_LoadFonts();
        task->step++;
        break;
    case STEP_SHOW_BACKGROUNDS:
        reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
        Background_LoadMain(&task->graphics->mainBackground, BACKGROUND_TRADE, 0, 0);
        Background_LoadSub(&task->graphics->subBackground, BACKGROUND_TRADE, 0, 0);
        task->paletteCycleA = PaletteCycle_StartMain(1, 12, 6, 1, PALETTE_ENDLESS);
        task->paletteCycleB = PaletteCycle_StartMain(17, 8, 6, 1, PALETTE_ENDLESS);
        task->paletteCycleC = PaletteCycle_StartSub(1, 12, 6, 1, PALETTE_ENDLESS);
        task->paletteCycleD = PaletteCycle_StartSub(17, 8, 6, 1, PALETTE_ENDLESS);
        if (task->mode == TRADE_MODE_RESULT) {
            MI_CpuCopy8(&((WirelessPair *)LinkTraining_GetResult())->digimon[0], task->before, sizeof(DigimonData));
            MI_CpuCopy8(&((WirelessPair *)LinkTraining_GetResult())->digimon[1], task->after, sizeof(DigimonData));
            task->step = STEP_RESULT;
        } else {
            LinkIcon_ShowMain(0, 15);
            task->list.pages = DIGIMON_LIST_EVERY_PAGE;
            task->list.page = DIGIMON_LIST_ALL;
            task->list.sort = DIGIMON_LIST_BY_PLACE;
            task->list.cursor = 0;
            task->list.top = 0;
            task->list.row = 0;
            task->list.marked = 0;
            task->step = STEP_OPEN_LIST;
            task->timer = 0;
        }
        break;
    case STEP_OPEN_LIST:
        if (task->timer++ < 2) {
            break;
        }
        DigimonList_Open(task->list, 10, 1, 0);
        DigimonInfo_OpenByIdMain(0, 10, DIGIMON_INFO_FULL);
        task->step++;
        task->timer = 0;
        break;
    case STEP_LIST_WAIT:
        if (task->timer++ < 4) {
            break;
        }
        task->state = 0;
        task->timer = 0;
        task->step = STEP_CHOOSE_FOR_TRADE;
        switch (task->mode) {
        case TRADE_MODE_TRADE:
            task->step = STEP_CHOOSE_FOR_TRADE;
            break;
        case TRADE_MODE_SEND:
            task->step = STEP_CHOOSE_TO_SEND;
            break;
        case TRADE_MODE_BRING_BACK:
            task->step = STEP_CHOOSE_TO_RETURN;
            break;
        case 0:
        case TRADE_MODE_RESULT:
            break;
        }
        break;
    case STEP_CHOOSE_FOR_TRADE:
        TradeScreen_ChooseForTrade(task, 0);
        break;
    case STEP_CHOOSE_FOR_TRADE + CHOOSE_CHOSEN:
        task->step = STEP_OFFER_TRADE;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_FOR_TRADE + CHOOSE_LEAVE:
        task->step = STEP_LEAVE;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_FOR_TRADE + CHOOSE_AGAIN:
        task->step = STEP_OPEN_LIST;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_FOR_TRADE + STEP_FAILED:
        task->step = STEP_BROKEN;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_TO_SEND:
        TradeScreen_ChooseToSend(task, 0);
        break;
    case STEP_CHOOSE_TO_SEND + CHOOSE_CHOSEN:
        task->step = STEP_OFFER_SENDING;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_TO_SEND + CHOOSE_LEAVE:
        task->step = STEP_LEAVE;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_TO_SEND + CHOOSE_AGAIN:
        task->step = STEP_OPEN_LIST;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_TO_SEND + STEP_FAILED:
        task->step = STEP_BROKEN;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_TO_RETURN:
        TradeScreen_ChooseToReturn(task, 0);
        break;
    case STEP_CHOOSE_TO_RETURN + CHOOSE_CHOSEN:
        task->step = STEP_OFFER_RETURN;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_TO_RETURN + CHOOSE_LEAVE:
        task->step = STEP_LEAVE;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_TO_RETURN + CHOOSE_AGAIN:
        task->step = STEP_OPEN_LIST;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_CHOOSE_TO_RETURN + STEP_FAILED:
        task->step = STEP_BROKEN;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_OFFER_TRADE:
        TradeScreen_OfferTrade(task, 0);
        break;
    case STEP_OFFER_TRADE + OFFER_CHOOSE:
        task->step = STEP_OPEN_LIST;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_OFFER_TRADE + OFFER_DONE:
        task->step = STEP_ASK_ANOTHER;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_OFFER_TRADE + STEP_FAILED:
        task->step = STEP_BROKEN;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_OFFER_SENDING:
        TradeScreen_OfferSending(task, 0);
        break;
    case STEP_OFFER_SENDING + OFFER_CHOOSE:
        task->step = STEP_OPEN_LIST;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_OFFER_SENDING + OFFER_DONE:
        task->step = STEP_LEAVE;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_OFFER_SENDING + STEP_FAILED:
        task->step = STEP_BROKEN;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_OFFER_RETURN:
        TradeScreen_OfferReturn(task, 0);
        break;
    case STEP_OFFER_RETURN + OFFER_CHOOSE:
        task->step = STEP_OPEN_LIST;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_OFFER_RETURN + OFFER_DONE:
        task->step = STEP_RETURNED;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_OFFER_RETURN + STEP_FAILED:
        task->step = STEP_BROKEN;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_SAVE:
        TradeScreen_SaveTogether(task, 0);
        break;
    case STEP_SAVE + SAVE_DONE:
        switch (task->mode) {
        case TRADE_MODE_TRADE:
            task->step = STEP_ASK_ANOTHER;
            break;
        case TRADE_MODE_SEND:
            task->step = STEP_LEAVE;
            break;
        case TRADE_MODE_BRING_BACK:
            task->step = STEP_RETURNED;
            break;
        }
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_SAVE + SAVE_BROKEN:
        task->step = STEP_END;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_ASK_ANOTHER:
        TradeScreen_AskAnother(task, 0);
        break;
    case STEP_ASK_ANOTHER + ANOTHER_YES:
        task->step = STEP_OPEN_LIST;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_ASK_ANOTHER + ANOTHER_NO:
        task->step = STEP_LEAVE;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_ASK_ANOTHER + STEP_FAILED:
        task->step = STEP_BROKEN;
        task->state = 0;
        task->timer = 0;
        break;
    case STEP_RETURNED:
        task->step = STEP_RESULT_FREE;
        break;
    case STEP_RESULT_CONNECTION:
        if (LinkStub_IsClosed() == 0) {
            break;
        }
        task->step++;
        break;
    case STEP_RESULT:
        TradeScreen_ShowResult(task, 0);
        break;
    case STEP_RESULT_FREE:
        TradeScreen_FreeScreen(task);
        task->step++;
        break;
    case STEP_RESULT_END:
        Task_End(task);
        break;
    case STEP_OLD_CLOSE:
        LinkStub_Close();
        task->step++;
        break;
    case STEP_OLD_CLOSE_WAIT:
        if (LinkStub_IsClosed() != 0) {
            task->step = STEP_END;
        }
        break;
    case STEP_OLD_WAIT:
        if (task->timer++ < 5) {
            break;
        }
        task->step++;
        break;
    case STEP_OLD_WAITED:
        task->timer = 0;
        task->step = STEP_END;
        break;
    case STEP_LEAVE:
        task->timer = 0;
        task->step++;
        break;
    case STEP_LEAVE_WAIT:
        if (task->timer++ < 10) {
            break;
        }
        TradeScreen_FreeScreen(task);
        task->timer = 0;
        task->step++;
        break;
    case STEP_LEFT:
        task->step = STEP_END;
        break;
    case STEP_OLD_BROKEN:
        DigimonList_Close();
        DigimonInfo_CloseMain();
        Dialog_Close();
        Character_RemoveAllMain();
        Character_RemoveAllSub();
        Character_StopMain();
        Character_StopSub();
        task->step = STEP_BROKEN;
        break;
    case STEP_BROKEN:
        TradeScreen_FreeScreen(task);
        task->step = STEP_RESTORE;
        break;
    case STEP_RESTORE:
        /* the mark for the failure is a flag of the save data: set it again */
        if (Link_HasFailed() == 1) {
            memcpy(&gSaveData, task->saveBackup, sizeof(SaveData));
            Link_SetFailed();
        }
        task->step = STEP_END;
        break;
    case STEP_END:
        TradeScreen_FreeScreen(task);
        task->step = STEP_END_TASK;
        break;
    case STEP_END_TASK:
        Task_End(task);
        task->step++;
        break;
    }
}

/* ---- functions: the change in the save data ---- */

/* 0x022A66D4 the trade in the own save data: writes the partner's Digimon over the own one, which keeps only its number, gives
 * the Trade Bonus if it has not had it yet, and asks for saving */
void TradeScreen_ApplyTrade(DigimonData *digimon, DigimonData *received)
{
    s32 id = digimon->id;
    s32 part;                   /* the values grow by one part in so many */
    s32 gain;
    s16 oldAptitude;

    MI_CpuCopy8(received, digimon, sizeof(*digimon));
    digimon->id = id;
    if (!(digimon->flags & DIGIMON_TRADED)) {
        part = TRADE_BONUS;
        if (((WirelessProfile *)LinkPartner_GetProfile())->received == 1) {
            if (Game_GetVersion() == VERSION_DUSK &&
                (((WirelessProfile *)LinkPartner_GetProfile())->version & 0xF) == VERSION_DAWN) {
                part = TRADE_BONUS_OTHER_VERSION;
            }
            if (Game_IsDawn() == 1 && (((WirelessProfile *)LinkPartner_GetProfile())->version & 0xF) == VERSION_DUSK) {
                part = TRADE_BONUS_OTHER_VERSION;
            }
        }
        digimon->hpMax += digimon->hpMax / part;
        if (digimon->hpMax >= MAX_HP_MP) {
            digimon->hpMax = MAX_HP_MP;
        }
        digimon->hp = digimon->hpMax;
        digimon->mpMax += digimon->mpMax / part;
        if (digimon->mpMax >= MAX_HP_MP) {
            digimon->mpMax = MAX_HP_MP;
        }
        digimon->mp = digimon->mpMax;
        digimon->stat[STAT_ATTACK] += (s16)(digimon->stat[STAT_ATTACK] / part);
        if (digimon->stat[STAT_ATTACK] >= MAX_STAT) {
            digimon->stat[STAT_ATTACK] = MAX_STAT;
        }
        digimon->stat[STAT_DEFENSE] += (s16)(digimon->stat[STAT_DEFENSE] / part);
        if (digimon->stat[STAT_DEFENSE] >= MAX_STAT) {
            digimon->stat[STAT_DEFENSE] = MAX_STAT;
        }
        digimon->stat[STAT_SPIRIT] += (s16)(digimon->stat[STAT_SPIRIT] / part);
        if (digimon->stat[STAT_SPIRIT] >= MAX_STAT) {
            digimon->stat[STAT_SPIRIT] = MAX_STAT;
        }
        digimon->stat[STAT_SPEED] += (s16)(digimon->stat[STAT_SPEED] / part);
        if (digimon->stat[STAT_SPEED] >= MAX_STAT) {
            digimon->stat[STAT_SPEED] = MAX_STAT;
        }
        oldAptitude = digimon->aptitude;
        gain = oldAptitude / part;
        digimon->aptitude += (s16)gain;
        if (digimon->aptitude >= MAX_LEVEL) {
            digimon->aptitude = MAX_LEVEL;
        }
        /* it stood at its highest level and can go on now */
        if (gain > 0 && digimon->level < MAX_LEVEL && digimon->level == oldAptitude) {
            digimon->expToNextLevel = Digimon_GetLevelExp(digimon, digimon->level);
        }
    }
    Digimon_AddFlags(digimon, DIGIMON_TRADED);
    Species_SetGotFromFriend(digimon->species);
    Species_SetOwned(digimon->species);
    Link_RequestSave();
}

/* 0x022A68E4 the partner's Digimon comes to train: it gets a new record as a guest; the own one is marked as away and leaves its
 * farm. The number of the new record is not tested; the check for a free place was made before the connection
 * (SendTrainingCheck_, digimon_matching.c) */
void TradeScreen_ApplySending(DigimonData *own, DigimonData *received)
{
    DigimonData *guest;
    s32 id;

    Species_SetGotFromFriend(received->species);
    guest = Digimon_GetByIndex(Digimon_Create(received->species));
    id = guest->id;
    memcpy(guest, received, sizeof(DigimonData));
    guest->id = id;
    *(s32 *)guest->ownerDigimonId = *(s32 *)received->ownerDigimonId;
    guest->ownerPlayerId = LinkPartner_GetPlayerId();
    Digimon_AddFlags(guest, DIGIMON_GUEST);
    Digimon_AddFlags(own, DIGIMON_AWAY);
    Farm_RemoveMember(own->id);
    Link_RequestSave();
}

/* 0x022A6954 the own Digimon comes back: the received record replaces the one that was marked as away; the partner's guest is
 * deleted */
void TradeScreen_ApplyReturn(DigimonData *guest, DigimonData *received)
{
    DigimonData *own = Digimon_Find(*(s32 *)received->ownerDigimonId);

    memcpy(own, received, sizeof(DigimonData));
    own->id = *(s32 *)received->ownerDigimonId;
    *(s32 *)own->ownerDigimonId = 0;
    own->ownerPlayerId = 0;
    Digimon_ClearFlags(own, DIGIMON_AWAY);
    Digimon_ClearFlags(own, DIGIMON_GUEST);
    Digimon_Delete(guest->id);
    Link_RequestSave();
}

/* ---- functions: fonts and video memory ---- */

/* 0x022A69B4 loads the fonts of both screens */
void TradeScreen_LoadFonts(void)
{
    Font_LoadMain(FONT_00, 0, 14);
    Font_LoadMain(FONT_DG, 1, 14);
    Font_LoadMain(FONT_S, 3, 14);
    Font_LoadMain(FONT_S2, 2, 14);
    Font_LoadSub(FONT_00, 4, 14);
    Font_LoadSub(FONT_DG, 5, 14);
    Font_LoadSub(FONT_S2, 6, 14);
    Font_LoadSub(FONT_B00, 7, 15);
    Font_LoadSub(FONT_S, 8, 15);
}

/* 0x022A6A4C releases them */
void TradeScreen_ReleaseFonts(void)
{
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_S2);
    Font_ReleaseSub(FONT_B00);
    Font_ReleaseSub(FONT_S);
}

/* 0x022A6A9C empties the video memory of both screens and switches its banks off */
void TradeScreen_ClearVideo(void)
{
    u16 *blend;

    MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    MIi_CpuClearFast(0, (void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    blend = (u16 *)REG_BLDCNT_ADDR;
    *blend = 0;
    blend[0x800] = 0;       /* the same register of the sub screen */
}

/* ---- functions: the cursor of the offer ---- */

/* 0x022A6B40 shows the offer: the own card, the frames, "Your Digimon", "Friend's Digimon", and makes the cursor. The partner's
 * card is drawn by the cursor when its record is there */
void TradeScreen_StartOfferCursor(TradeScreenTask *task)
{
    const s16 *areas = gTradeScreenOfferAreas;
    s32 i;
    s32 k;                      /* place in areas: four numbers each */
    OfferCursor *cursor;

    *(s16 *)task->place = OFFER_PLACE_OWN;
    task->cursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, *(s16 *)task->place, TradeScreen_OnOfferCursor);
    for (i = 0, k = 0; i < 3; i++, k += 4) {
        Cursor_AddRect(areas[k], areas[k + 1], areas[k + 2], areas[k + 3], 0, task->cursor);
    }
    cursor = Task_GetById(task->cursor);
    TradeScreen_ShowCard(CARD_OWN, task->offerShown, 7, 6, 0, 2, 0);
    Background_LoadPartSub(&task->graphics->cardFrames, BACKGROUND_CARDS, 1, 10, 4, 6, 0, 27, 24, 4, 64, 64);
    Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 4, 12, 0, 32, 24, 4, 64, 64);
    Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 12, 18, 8, 37, 8, 4, 64, 64);
    cursor->partnerCard = PARTNER_CARD_NOT_YET;
    Text_DrawLineSub(12, 4, Help_GetText(HELP_TEXT_YOUR_DIGIMON), FONT_B00, 56);
    Text_DrawLineSub(12, 10, Help_GetText(HELP_TEXT_FRIENDS_DIGIMON), FONT_B00, 88);
}

/* 0x022A6D28 takes all this away */
void TradeScreen_EndOfferCursor(TradeScreenTask *task)
{
    ScreenCopy copy;

    if (task->cursor != -1) {
        Cursor_End(task->cursor);
        task->cursor = -1;
    }
    TradeScreen_ClearCard(CARD_OWN);
    TradeScreen_ClearCard(CARD_PARTNER);
    Background_Free(&task->graphics->cardFrames);
    copy.bg = 1;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 4;
    copy.y = 6;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 24;
    copy.height = 4;
    copy.src = 0;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenSub(&copy);
    copy.x = 4;
    copy.y = 12;
    Background_CopyScreenSub(&copy);
    copy.x = 12;
    copy.y = 18;
    Background_CopyScreenSub(&copy);
    Window_ClearTextLayerSub(12, 4, 28, 2);
    Window_ClearTextLayerSub(12, 10, 28, 2);
}

/* 0x022A6E1C onStep of the cursor of the offer. Shows or removes the partner's card as the partner chooses. A place under the
 * cursor is framed, and the main screen shows the values of its Digimon. A or a tap: on the own card back to the list, on OK on
 * to the question, but only if the partner offers something. B goes back to the list */
void TradeScreen_OnOfferCursor(s32 result, s32 place, OfferCursor *cursor)
{
    s32 id;
    s32 changed;
    TradeScreenTask *task;
    DigimonData *digimon;
    u16 *current;

    task = Task_GetById(gTradeScreenTaskId);
    id = Task_GetId(cursor);
    changed = 0;
    /* the answers of these two are not used */
    Touch_GetX();
    Touch_GetY();
    if (result != -1) {
        current = task->place;
        if (*current != result) {
            *current = result;
            changed = 1;
        }
    }
    if (cursor->partnerCard == PARTNER_CARD_NOT_YET) {
        digimon = task->partnerDigimon;
        if (digimon->species != SPECIES_NONE) {
            TradeScreen_ShowCard(CARD_PARTNER, digimon, 7, 12, 20, 2, 1);
            cursor->partnerCard = PARTNER_CARD_SHOWN;
        } else {
            TradeScreen_ClearCard(CARD_PARTNER);
            cursor->partnerCard = PARTNER_CARD_EMPTY;
        }
    } else if (cursor->partnerCard == PARTNER_CARD_SHOWN) {
        if (task->received != RECEIVED_DIGIMON && task->partnerDigimon->species == SPECIES_NONE) {
            TradeScreen_ClearCard(CARD_PARTNER);
            if (*task->place == OFFER_PLACE_PARTNER) {
                DigimonInfo_ShowMain(0);
            }
            cursor->partnerCard = PARTNER_CARD_EMPTY;
        }
    } else if (cursor->partnerCard == PARTNER_CARD_EMPTY) {
        digimon = task->partnerDigimon;
        if (digimon->species != SPECIES_NONE) {
            TradeScreen_ShowCard(CARD_PARTNER, digimon, 7, 12, 20, 2, 1);
            if (*task->place == OFFER_PLACE_PARTNER) {
                DigimonInfo_ShowMain(task->partnerDigimon);
            }
            cursor->partnerCard = PARTNER_CARD_SHOWN;
        }
    }
    if (changed == 1) {
        switch (*task->place) {
        case OFFER_PLACE_OWN:
            DigimonInfo_ShowMain(task->offerShown);
            Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 4, 6, 0, 27, 24, 4, 64, 64);
            Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 4, 12, 0, 32, 24, 4, 64, 64);
            Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 12, 18, 8, 37, 8, 4, 64, 64);
            break;
        case OFFER_PLACE_PARTNER:
            if (cursor->partnerCard == PARTNER_CARD_SHOWN) {
                DigimonInfo_ShowMain(task->partnerDigimon);
            } else {
                DigimonInfo_ShowMain(0);
            }
            Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 4, 6, 0, 32, 24, 4, 64, 64);
            Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 4, 12, 0, 27, 24, 4, 64, 64);
            Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 12, 18, 8, 37, 8, 4, 64, 64);
            break;
        case OFFER_PLACE_OK:
            DigimonInfo_ShowMain(0);
            Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 4, 6, 0, 32, 24, 4, 64, 64);
            Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 4, 12, 0, 32, 24, 4, 64, 64);
            Background_ShowPartSub(&task->graphics->cardFrames, 1, 10, 12, 18, 0, 37, 8, 4, 64, 64);
            break;
        }
    }
    if ((Keys_Pressed() & KEY_A) || Cursor_TakeTap(id) != 0) {
        if (*task->place == OFFER_PLACE_OWN) {
            TradeScreen_EndOfferCursor(task);
            task->state += OFFER_BACK - OFFER_CURSOR;
            Window_ClearTextLayerSub(16, 4, 12, 2);
            Window_ClearTextLayerSub(16, 10, 12, 2);
        } else if (*task->place == OFFER_PLACE_OK && task->partnerDigimon->species != SPECIES_NONE) {
            TradeScreen_EndOfferCursor(task);
            task->state += OFFER_ACCEPTED - OFFER_CURSOR;
        }
    } else if (Keys_Pressed() & KEY_B) {
        TradeScreen_EndOfferCursor(task);
        task->state += OFFER_BACK - OFFER_CURSOR;
    }
}

/* ---- functions: the cursor of the result ---- */

/* 0x022A7358 makes the buttons "Strength", "EXP" and "Done" of the result and the cursor over them */
void TradeScreen_StartResultCursor(TradeScreenTask *task)
{
    s32 i;

    *(s16 *)task->place = BUTTON_STRENGTH;
    task->graphics->buttons[BUTTON_STRENGTH] =
        Sprite_CreateWithAnimSub(IMAGE_RESULT_BUTTONS, 56, 160, 9, 0, 0, 0, BUTTON_ANIM_STRENGTH + 1);
    task->graphics->buttons[BUTTON_EXP] =
        Sprite_CreateWithAnimSub(IMAGE_RESULT_BUTTONS, 120, 160, 9, 0, 0, 0, BUTTON_ANIM_EXP);
    task->graphics->buttons[BUTTON_DONE] =
        Sprite_CreateWithAnimSub(IMAGE_RESULT_BUTTONS, 184, 160, 9, 0, 0, 0, BUTTON_ANIM_DONE);
    *(s16 *)task->place = BUTTON_STRENGTH;
    task->cursor = Cursor_Create(0, *(s16 *)task->place, TradeScreen_OnResultCursor);
    for (i = 0; i < BUTTONS; i++) {
        Cursor_AddSprite((s16)task->graphics->buttons[i], 0, task->cursor);
    }
    ((ResultCursor *)Task_GetById(task->cursor))->unusedWord = 0;
}

/* 0x022A7478 takes them away */
void TradeScreen_EndResultCursor(TradeScreenTask *task)
{
    s32 i;

    if (task->cursor != -1) {
        Cursor_End(task->cursor);
        task->cursor = -1;
    }
    for (i = 0; i < BUTTONS; i++) {
        Sprite_DeleteSub(task->graphics->buttons[i]);
    }
}

/* 0x022A74C0 stops the cursor while the page changes */
void TradeScreen_PauseResultCursor(TradeScreenTask *task)
{
    Cursor_Pause(task->cursor);
}

/* 0x022A74D0 lets it go on */
void TradeScreen_ResumeResultCursor(TradeScreenTask *task)
{
    Cursor_Resume(task->cursor);
}

/* 0x022A74E0 onStep of this cursor: lights the button; A or a tap changes to the other page or ends the result */
void TradeScreen_OnResultCursor(s32 result, s32 place, void *cursor)
{
    s32 id;
    TradeScreenTask *task;
    s32 changed;
    u16 *current;

    task = Task_GetById(gTradeScreenTaskId);
    id = Task_GetId(cursor);
    changed = 0;
    if (result != -1) {
        current = task->place;
        if (*current != result) {
            changed = 1;
            *current = result;
        }
    }
    if (changed == 1) {
        switch (*task->place) {
        case BUTTON_STRENGTH:
            Sprite_SetAnimSub(task->graphics->buttons[BUTTON_STRENGTH], BUTTON_ANIM_STRENGTH + 1, ANIM_FOREVER);
            Sprite_SetAnimSub(task->graphics->buttons[BUTTON_EXP], BUTTON_ANIM_EXP, ANIM_FOREVER);
            Sprite_SetAnimSub(task->graphics->buttons[BUTTON_DONE], BUTTON_ANIM_DONE, ANIM_FOREVER);
            break;
        case BUTTON_EXP:
            Sprite_SetAnimSub(task->graphics->buttons[BUTTON_STRENGTH], BUTTON_ANIM_STRENGTH, ANIM_FOREVER);
            Sprite_SetAnimSub(task->graphics->buttons[BUTTON_EXP], BUTTON_ANIM_EXP + 1, ANIM_FOREVER);
            Sprite_SetAnimSub(task->graphics->buttons[BUTTON_DONE], BUTTON_ANIM_DONE, ANIM_FOREVER);
            break;
        case BUTTON_DONE:
            Sprite_SetAnimSub(task->graphics->buttons[BUTTON_STRENGTH], BUTTON_ANIM_STRENGTH, ANIM_FOREVER);
            Sprite_SetAnimSub(task->graphics->buttons[BUTTON_EXP], BUTTON_ANIM_EXP, ANIM_FOREVER);
            Sprite_SetAnimSub(task->graphics->buttons[BUTTON_DONE], BUTTON_ANIM_DONE + 1, ANIM_FOREVER);
            break;
        }
    }
    if ((Keys_Pressed() & KEY_A) == 0 && Cursor_TakeTap(id) == 0) {
        return;
    }
    switch (*task->place) {
    case BUTTON_STRENGTH:
        if (task->state == RESULT_EXP) {
            TradeScreen_PauseResultCursor(task);
            task->state += RESULT_EXP_TO_STRENGTH - RESULT_EXP;
        }
        break;
    case BUTTON_EXP:
        if (task->state == RESULT_STRENGTH) {
            TradeScreen_PauseResultCursor(task);
            task->state += RESULT_STRENGTH_TO_EXP - RESULT_STRENGTH;
        }
        break;
    case BUTTON_DONE:
        TradeScreen_EndResultCursor(task);
        task->state += RESULT_EXP_TO_END - RESULT_EXP;      /* or RESULT_STRENGTH_TO_END */
        break;
    }
}

/* ---- functions: the two cards ---- */

/* 0x022A76B4 draws one of the two cards: name, level, the signs of stage and family, the figure */
void TradeScreen_ShowCard(s32 card, DigimonData *digimon, s32 x, s32 y, u16 tile, s32 palette, u16 characterPalette)
{
    TradeScreenTask *task;
    Text *text;
    TradeCards *cards;
    u16 *name;
    u16 *level;
    s32 width;
    s32 characterY;
    s32 signY;
    s32 characterX;
    s32 signX;

    if (gTradeScreenTask == 0 || digimon == NULL) {
        return;
    }
    task = Task_GetById(gTradeScreenTaskId);
    cards = &task->graphics->cards;
    cards->x[card] = x;
    cards->y[card] = y;
    cards->palette[card] = palette;
    cards->characterPalette[card] = characterPalette;

    /* the name */
    if (cards->name[card].width != 0 && cards->name[card].height != 0) {
        Text_Free(&cards->name[card]);
        memset(&cards->name[card], 0, sizeof(Text));
    }
    text = &cards->name[card];
    name = Digimon_GetName(digimon);
    width = Text_GetLength(name);
    text->bg = 2;
    text->tile = tile + 1;
    text->font = FONT_DG;
    text->width = width;
    text->height = 2;
    text->buffer = (s32)Video_AllocForFrame(text->width * 64);
    text->map = (s32)Video_AllocForFrame(text->width * 4);
    text->flags = DRAW_SUB;
    Text_Init(text);
    Text_Draw(text, name, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(x + 3, y + 1, text);

    /* the signs of level and stage */
    if (cards->levelSigns[card] != -1) {
        Sprite_DeleteSub(cards->levelSigns[card]);
        cards->levelSigns[card] = -1;
    }
    characterY = y * 8 + 24;
    characterX = x * 8;
    signY = (s16)characterY;
    signX = (s16)(characterX + 112);
    cards->levelSigns[card] = Sprite_CreateSub(IMAGE_LEVEL, signX, signY, palette, 0);
    Sprite_SetOrderSub(cards->levelSigns[card], 0);
    Sprite_SetPrioritySub(cards->levelSigns[card], 0);

    if (cards->stageSigns[card] != -1) {
        Sprite_DeleteSub(cards->stageSigns[card]);
        cards->stageSigns[card] = -1;
    }
    cards->stageSigns[card] = Sprite_CreateSub(IMAGE_FAMILY_ICON, signX, signY, palette, 0);
    Sprite_SetAnimSub(cards->stageSigns[card], Stage_GetIconAnim(digimon->stage, 0), ANIM_FOREVER);
    Sprite_SetOrderSub(cards->stageSigns[card], 1);
    Sprite_SetPrioritySub(cards->stageSigns[card], 0);

    /* the level */
    if (cards->level[card].width != 0 && cards->level[card].height != 0) {
        Text_Free(&cards->level[card]);
        memset(&cards->level[card], 0, sizeof(Text));
    }
    text = &cards->level[card];
    level = Video_AllocForFrame(6);
    Text_FromNumber(digimon->level, 2, level, 0);
    width = Text_GetLength(level);
    text->bg = 2;
    text->tile = tile + 17;
    text->font = FONT_S2;
    text->width = width;
    text->height = 2;
    text->buffer = (s32)Video_AllocForFrame(text->width * 64);
    text->map = (s32)Video_AllocForFrame(text->width * 4);
    text->flags = DRAW_SUB | DRAW_FIXED_WIDTH;
    Text_Init(text);
    Text_Draw(text, level, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(x + 17, y + 2, text);

    /* the sign of the family and the figure */
    if (cards->familySigns[card] != -1) {
        Sprite_DeleteSub(cards->familySigns[card]);
        cards->familySigns[card] = -1;
    }
    cards->familySigns[card] = Family_CreateIconSub(digimon->family, signX, signY, palette, 0xFFFF);
    Sprite_SetPrioritySub(cards->familySigns[card], 0);

    if (cards->characters[card] != -1) {
        Character_RemoveSub(cards->characters[card]);
        cards->characters[card] = -1;
    }
    cards->characters[card] =
        Character_CreateSub(Species_GetCharacter(digimon->species), characterX, characterY, characterPalette);
    Character_SetMapPrioritySub(cards->characters[card], 0);
    Character_AddFlagsSub(cards->characters[card], CHARACTER_NO_SHADOW);
}

/* 0x022A7B0C takes one of the two cards away */
void TradeScreen_ClearCard(s32 card)
{
    TradeScreenTask *task;
    TradeCards *cards;
    ScreenCopy copy;

    if (gTradeScreenTask == 0) {
        return;
    }
    task = Task_GetById(gTradeScreenTaskId);
    cards = &task->graphics->cards;
    if (cards->name[card].width != 0 && cards->name[card].height != 0) {
        Text_Free(&cards->name[card]);
        memset(&cards->name[card], 0, sizeof(Text));
    }
    if (cards->level[card].width != 0 && cards->level[card].height != 0) {
        Text_Free(&cards->level[card]);
        memset(&cards->level[card], 0, sizeof(Text));
    }
    copy.bg = 2;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = cards->x[card];
    copy.y = cards->y[card];
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 24;
    copy.height = 4;
    copy.src = 0;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenSub(&copy);
    if (cards->levelSigns[card] != -1) {
        Sprite_DeleteSub(cards->levelSigns[card]);
        cards->levelSigns[card] = -1;
    }
    if (cards->stageSigns[card] != -1) {
        Sprite_DeleteSub(cards->stageSigns[card]);
        cards->stageSigns[card] = -1;
    }
    if (cards->familySigns[card] != -1) {
        Sprite_DeleteSub(cards->familySigns[card]);
        cards->familySigns[card] = -1;
    }
    if (cards->characters[card] != -1) {
        Character_RemoveSub(cards->characters[card]);
        cards->characters[card] = -1;
    }
}

/* ---- functions: the player chooses a Digimon ---- */

/* 0x022A7CB8 the player chooses a Digimon for the trade: first tells the partner that nothing is offered yet, then waits for the
 * list and refuses what cannot be traded. Going back asks whether to close the connection */
void TradeScreen_ChooseForTrade(TradeScreenTask *task, s32 unused)
{
    s32 answer;         /* first: LINK_ERROR_ */
    DigimonData *digimon;

    if (task->state < STATE_GONE) {
        answer = Link_GetErrors();
        if (answer != 0) {
            if (answer & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
        }
    }
    switch (task->state) {
    case CHOICE_SEND_NONE:
        if (Link_IsSending() == 1) {
            return;
        }
        memset(task->offer, 0, sizeof(DigimonData));
        task->offer->species = SPECIES_NONE;
        Link_Send(task->offer, sizeof(DigimonData), LINK_TAG_DIGIMON);
        task->state++;
        break;
    case CHOICE_SEND_WAIT:
        if (Link_IsSending() != 1) {
            task->state = CHOICE_LIST;
        }
        break;
    case CHOICE_LIST:
        answer = DigimonList_GetAnswer();
        if (answer == DIGIMON_LIST_CHOSEN) {
            task->state = CHOICE_TAKE;
            return;
        }
        if (answer == DIGIMON_LIST_BACK) {
            task->state = CHOICE_BACK;
        }
        break;
    case CHOICE_TAKE:
        digimon = DigimonList_GetDigimon();
        if (digimon != 0) {
            task->digimonId = digimon->id;
        }
        DigimonList_GetState(&task->list);
        DigimonList_Close();
        DigimonInfo_CloseMain();
        task->state++;
        break;
    case CHOICE_CHECK:
        switch (Trade_GetRefusal(Digimon_Find(task->digimonId))) {
        case REFUSAL_NONE:
            task->step += CHOOSE_CHOSEN;
            return;
        case REFUSAL_UNUSED:
            task->step += CHOOSE_CHOSEN;
            return;
        case REFUSAL_EGG:
            Dialog_OpenSystemText(SYSTEM_TEXT_NO_TRADE_EGG, 1, 10, 8, 10, DIALOG_NO_QUESTION);
            task->state++;
            return;
        case REFUSAL_IN_PARTY:
            Dialog_OpenSystemText(SYSTEM_TEXT_NO_TRADE_PARTY, 1, 10, 8, 10, DIALOG_NO_QUESTION);
            task->state++;
            return;
        case REFUSAL_CLIENT:
            Dialog_OpenSystemText(SYSTEM_TEXT_NO_TRADE_CLIENT, 1, 10, 8, 10, DIALOG_NO_QUESTION);
            task->state++;
            return;
        case REFUSAL_TRAINING:
            Dialog_OpenSystemText(SYSTEM_TEXT_NO_TRADE_TRAINING, 1, 10, 8, 10, DIALOG_NO_QUESTION);
            task->state++;
            return;
        case REFUSAL_UNKNOWN:
            OS_Terminate();
            return;
        }
        break;
    case CHOICE_REFUSED:
        if (Dialog_IsWindowMoving() == 1 || Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->step += CHOOSE_AGAIN;
        task->timer = 0;
        break;
    case CHOICE_BACK:
        DigimonList_Close();
        DigimonInfo_CloseMain();
        task->state++;
        break;
    case CHOICE_ASK_LEAVE:
        Dialog_OpenSystemText(SYSTEM_TEXT_ASK_LEAVE_TRADE, 1, 10, 8, 10, 0);
        task->state++;
        break;
    case CHOICE_LEAVE_ANSWER:
        switch (Dialog_GetAnswer()) {
        case ANSWER_YES:
            Dialog_Close();
            task->step += CHOOSE_LEAVE;
            task->timer = 0;
            return;
        case ANSWER_NO:
            Dialog_Close();
            task->step += CHOOSE_AGAIN;
            task->timer = 0;
            return;
        }
        break;
    case STATE_GONE:
        DigimonList_Close();
        DigimonInfo_CloseMain();
        Dialog_Close();
        if (Link_HasFailed() == 1) {
            task->state = STATE_FAILED;
        } else {
            task->state = STATE_GONE_TEXT;
        }
        break;
    case STATE_GONE_TEXT:
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_PLAYER_GONE), 1, 8, 10, DIALOG_NO_QUESTION);
        task->state = STATE_GONE_TEXT_WAIT;
        break;
    case STATE_GONE_TEXT_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_FAILED;
        break;
    case STATE_FAILED:
        task->step += STEP_FAILED;
        break;
    }
}

/* 0x022A8140 the same for the Digimon that goes off to train */
void TradeScreen_ChooseToSend(TradeScreenTask *task, s32 unused)
{
    s32 answer;         /* first: LINK_ERROR_ */
    DigimonData *digimon;

    if (task->state < STATE_GONE) {
        answer = Link_GetErrors();
        if (answer != 0) {
            if (answer & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
        }
    }
    switch (task->state) {
    case CHOICE_SEND_NONE:
        if (Link_IsSending() == 1) {
            return;
        }
        memset(task->offer, 0, sizeof(DigimonData));
        task->offer->species = SPECIES_NONE;
        Link_Send(task->offer, sizeof(DigimonData), LINK_TAG_DIGIMON);
        task->state++;
        break;
    case CHOICE_SEND_WAIT:
        if (Link_IsSending() != 1) {
            task->state = CHOICE_LIST;
        }
        break;
    case CHOICE_LIST:
        answer = DigimonList_GetAnswer();
        if (answer == DIGIMON_LIST_CHOSEN) {
            task->state = CHOICE_TAKE;
            return;
        }
        if (answer == DIGIMON_LIST_BACK) {
            task->state = CHOICE_BACK;
        }
        break;
    case CHOICE_TAKE:
        digimon = DigimonList_GetDigimon();
        if (digimon != 0) {
            task->digimonId = digimon->id;
        }
        DigimonList_GetState(&task->list);
        DigimonList_Close();
        DigimonInfo_CloseMain();
        task->state++;
        break;
    case CHOICE_CHECK:
        switch (Trade_GetRefusal(Digimon_Find(task->digimonId))) {
        case REFUSAL_NONE:
            task->step += CHOOSE_CHOSEN;
            return;
        case REFUSAL_UNUSED:
            task->step += CHOOSE_CHOSEN;
            return;
        case REFUSAL_EGG:
            Dialog_OpenSystemText(SYSTEM_TEXT_NO_SEND_EGG, 1, 10, 8, 10, DIALOG_NO_QUESTION);
            task->state++;
            return;
        case REFUSAL_IN_PARTY:
            Dialog_OpenSystemText(SYSTEM_TEXT_NO_SEND_PARTY, 1, 10, 8, 10, DIALOG_NO_QUESTION);
            task->state++;
            return;
        case REFUSAL_CLIENT:
            Dialog_OpenSystemText(SYSTEM_TEXT_NO_SEND_CLIENT, 1, 10, 8, 10, DIALOG_NO_QUESTION);
            task->state++;
            return;
        case REFUSAL_TRAINING:
            Dialog_OpenSystemText(SYSTEM_TEXT_NO_SEND_TRAINING, 1, 10, 8, 10, DIALOG_NO_QUESTION);
            task->state++;
            return;
        case REFUSAL_UNKNOWN:
            OS_Terminate();
            return;
        }
        break;
    case CHOICE_REFUSED:
        if (Dialog_IsWindowMoving() == 1 || Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->step += CHOOSE_AGAIN;
        task->timer = 0;
        break;
    case CHOICE_BACK:
        DigimonList_Close();
        DigimonInfo_CloseMain();
        task->state++;
        break;
    case CHOICE_ASK_LEAVE:
        Dialog_OpenSystemText(SYSTEM_TEXT_ASK_LEAVE_TRAINING, 1, 10, 8, 10, 0);
        task->state++;
        break;
    case CHOICE_LEAVE_ANSWER:
        switch (Dialog_GetAnswer()) {
        case ANSWER_YES:
            Dialog_Close();
            task->step += CHOOSE_LEAVE;
            task->timer = 0;
            return;
        case ANSWER_NO:
            Dialog_Close();
            task->step += CHOOSE_AGAIN;
            task->timer = 0;
            return;
        }
        break;
    case STATE_GONE:
        DigimonList_Close();
        DigimonInfo_CloseMain();
        Dialog_Close();
        if (Link_HasFailed() == 1) {
            task->state = STATE_FAILED;
        } else {
            task->state = STATE_GONE_TEXT;
        }
        break;
    case STATE_GONE_TEXT:
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_PLAYER_GONE), 1, 8, 10, DIALOG_NO_QUESTION);
        task->state = STATE_GONE_TEXT_WAIT;
        break;
    case STATE_GONE_TEXT_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_FAILED;
        break;
    case STATE_FAILED:
        task->step += STEP_FAILED;
        break;
    }
}

/* 0x022A85C8 the same for the guest that goes home: only one that belongs to the connected player is accepted */
void TradeScreen_ChooseToReturn(TradeScreenTask *task, s32 unused)
{
    s32 answer;         /* first: LINK_ERROR_ */
    DigimonData *digimon;

    if (task->state < STATE_GONE) {
        answer = Link_GetErrors();
        if (answer != 0) {
            if (answer & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
        }
    }
    switch (task->state) {
    case CHOICE_SEND_NONE:
        if (Link_IsSending() == 1) {
            return;
        }
        memset(task->offer, 0, sizeof(DigimonData));
        task->offer->species = SPECIES_NONE;
        Link_Send(task->offer, sizeof(DigimonData), LINK_TAG_DIGIMON);
        task->state++;
        break;
    case CHOICE_SEND_WAIT:
        if (Link_IsSending() != 1) {
            task->state = CHOICE_LIST;
        }
        break;
    case CHOICE_LIST:
        answer = DigimonList_GetAnswer();
        if (answer == DIGIMON_LIST_CHOSEN) {
            task->state = CHOICE_TAKE;
            return;
        }
        if (answer == DIGIMON_LIST_BACK) {
            task->state = CHOICE_BACK;
        }
        break;
    case CHOICE_TAKE:
        digimon = DigimonList_GetDigimon();
        if (digimon != 0) {
            task->digimonId = digimon->id;
        }
        DigimonList_GetState(&task->list);
        DigimonList_Close();
        DigimonInfo_CloseMain();
        task->state++;
        break;
    case CHOICE_CHECK:
        digimon = Digimon_Find(task->digimonId);
        if (digimon->ownerPlayerId != LinkPartner_GetPlayerId()) {
            Dialog_OpenSystemText(SYSTEM_TEXT_NOT_THIS_PLAYER, 1, 10, 8, 10, DIALOG_NO_QUESTION);
            task->state++;
            return;
        }
        task->step += CHOOSE_CHOSEN;
        break;
    case CHOICE_REFUSED:
        if (Dialog_IsWindowMoving() == 1 || Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->step += CHOOSE_AGAIN;
        task->timer = 0;
        break;
    case CHOICE_BACK:
        DigimonList_Close();
        DigimonInfo_CloseMain();
        task->state++;
        break;
    case CHOICE_ASK_LEAVE:
        Dialog_OpenSystemText(SYSTEM_TEXT_ASK_LEAVE_TRAINING, 1, 10, 8, 10, 0);
        task->state++;
        break;
    case CHOICE_LEAVE_ANSWER:
        switch (Dialog_GetAnswer()) {
        case ANSWER_YES:
            Dialog_Close();
            task->step += CHOOSE_LEAVE;
            task->timer = 0;
            return;
        case ANSWER_NO:
            Dialog_Close();
            task->step += CHOOSE_AGAIN;
            task->timer = 0;
            return;
        }
        break;
    case STATE_GONE:
        DigimonList_Close();
        DigimonInfo_CloseMain();
        Dialog_Close();
        if (Link_HasFailed() == 1) {
            task->state = STATE_FAILED;
        } else {
            task->state = STATE_GONE_TEXT;
        }
        break;
    case STATE_GONE_TEXT:
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_PLAYER_GONE), 1, 8, 10, DIALOG_NO_QUESTION);
        task->state = STATE_GONE_TEXT_WAIT;
        break;
    case STATE_GONE_TEXT_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_FAILED;
        break;
    case STATE_FAILED:
        task->step += STEP_FAILED;
        break;
    }
}

/* ---- functions: the offer ---- */

/* 0x022A8978 the offer: sends a copy of the chosen Digimon, lets both players look at both, asks "Trade ... for ...?", then
 * exchanges the words LINK_WORD_YES and LINK_WORD_GO and makes the trade. If the partner takes the offer back or this player
 * presses B while waiting, the trade is cancelled and the offer begins again */
void TradeScreen_OfferTrade(TradeScreenTask *task, s32 unused)
{
    s32 errors = Link_GetErrors();
    s32 notSending;
    DigimonData *digimon;

    switch (task->state) {
    case OFFER_SHOW:
        digimon = Digimon_Find(task->digimonId);
        MI_CpuCopy8(digimon, task->offer, sizeof(DigimonData));
        task->offer->id = 0;
        *(s32 *)task->offer->ownerDigimonId = digimon->id;
        DigimonInfo_OpenMain(task->offer, 10, DIGIMON_INFO_FULL);
        task->state++;
        return;
    case OFFER_SEND:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        Link_Send(task->offerShown, sizeof(DigimonData), LINK_TAG_DIGIMON);
        task->state++;
        return;
    case OFFER_SEND_WAIT:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        /* waits until the sending has begun, not until it is over */
        notSending = (Link_IsSending() == 0);
        if (notSending == 1) {
            return;
        }
        TradeScreen_StartOfferCursor(task);
        task->state = OFFER_CURSOR;
        return;
    case OFFER_CURSOR:
        if (errors == 0) {
            return;
        }
        if (errors & LINK_ERROR_BROKEN) {
            Link_SetFailed();
        }
        TradeScreen_EndOfferCursor(task);
        task->state = STATE_GONE;
        return;
    case OFFER_ACCEPTED:
        task->state = OFFER_CLOSE_INFO;
        return;
    case OFFER_BACK:
        DigimonInfo_CloseMain();
        task->state = OFFER_LEAVE;
        return;
    case OFFER_CLOSE_INFO:
        DigimonInfo_CloseMain();
        task->state++;
        return;
    case OFFER_ASK:
        TextInsert_SetText(0, Digimon_GetName(task->offerShown));
        TextInsert_SetText(1, Digimon_GetName(task->partnerDigimon));
        Dialog_OpenSystemText(SYSTEM_TEXT_ASK_TRADE, 1, 10, 8, 10, 0);
        task->state++;
        return;
    case OFFER_ANSWER:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (task->partnerDigimon->species == SPECIES_NONE) {
            Dialog_Close();
            task->state = OFFER_SHOW;
        }
        switch (Dialog_GetAnswer()) {
        case ANSWER_YES:
            Dialog_Close();
            task->state = OFFER_SAY_YES;
            return;
        case ANSWER_NO:
            Dialog_Close();
            task->state = OFFER_SHOW;
            return;
        }
        return;
    case OFFER_LEAVE:
        task->step++;               /* OFFER_CHOOSE */
        return;
    case OFFER_SAY_YES:
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_YES;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        Dialog_OpenSystemText(SYSTEM_TEXT_AWAITING, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        return;
    case OFFER_YES_WAIT:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        task->state++;
        return;
    case OFFER_WAIT_FOR_YES:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (task->partnerDigimon->species == SPECIES_NONE || (Keys_Pressed() & KEY_B)) {
            Dialog_Close();
            task->state = OFFER_CANCEL;
            return;
        }
        if (*task->receivedWord != LINK_WORD_YES) {
            return;
        }
        Dialog_OpenSystemText(SYSTEM_TEXT_TRADING, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        task->timer = 0;
        return;
    case OFFER_UNDER_WAY:
        if (task->timer++ <= TRADING_TIME) {
            return;
        }
        task->state = OFFER_SAY_GO;
        task->timer = 0;
        return;
    case OFFER_SAY_GO:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_GO;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        task->state++;
        task->timer = 0;
        return;
    case OFFER_WAIT_FOR_GO:
        if (*task->receivedWord == LINK_WORD_GO) {
            task->state = OFFER_APPLY;
            return;
        }
        if (task->timer++ < GO_TIME) {
            return;
        }
        task->state = OFFER_CANCEL;
        task->timer = 0;
        return;
    case OFFER_APPLY:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        TradeScreen_ApplyTrade(Digimon_Find(task->digimonId), task->partnerDigimon);
        Dialog_Close();
        task->step += OFFER_DONE;
        task->timer = 0;
        task->state = 0;
        return;
    case OFFER_CANCEL:
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_CANCELLED;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        Dialog_OpenSystemText(SYSTEM_TEXT_TRADE_CANCELLED, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        return;
    case OFFER_CANCEL_WAIT:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        if (!(Keys_Pressed() & KEY_A) && Touch_IsPressed() == 0) {
            return;
        }
        Dialog_Close();
        task->state++;
        return;
    case OFFER_CANCELLED:
        task->state = OFFER_SHOW;
        return;
    case STATE_GONE:
        DigimonList_Close();
        DigimonInfo_CloseMain();
        Dialog_Close();
        if (Link_HasFailed() == 1) {
            task->state = STATE_FAILED;
            return;
        }
        task->state = STATE_GONE_TEXT;
        return;
    case STATE_GONE_TEXT:
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_PLAYER_GONE), 1, 8, 10, DIALOG_NO_QUESTION);
        task->state = STATE_GONE_TEXT_WAIT;
        return;
    case STATE_GONE_TEXT_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_FAILED;
        return;
    case STATE_FAILED:
        task->step += STEP_FAILED;
        break;
    }
}

/* 0x022A9164 the same for sending off to train: "Send ... off to train?", then "... went to ...'s farm to train!" */
void TradeScreen_OfferSending(TradeScreenTask *task, s32 unused)
{
    s32 errors = Link_GetErrors();
    s32 notSending;
    DigimonData *digimon;

    switch (task->state) {
    case OFFER_SHOW:
        digimon = Digimon_Find(task->digimonId);
        MI_CpuCopy8(digimon, task->offer, sizeof(DigimonData));
        task->offer->id = 0;
        *(s32 *)task->offer->ownerDigimonId = digimon->id;
        DigimonInfo_OpenMain(task->offer, 10, DIGIMON_INFO_FULL);
        task->state++;
        return;
    case OFFER_SEND:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        Link_Send(task->offerShown, sizeof(DigimonData), LINK_TAG_DIGIMON);
        task->state++;
        return;
    case OFFER_SEND_WAIT:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        /* waits until the sending has begun, not until it is over */
        notSending = (Link_IsSending() == 0);
        if (notSending == 1) {
            return;
        }
        TradeScreen_StartOfferCursor(task);
        task->state = OFFER_CURSOR;
        return;
    case OFFER_CURSOR:
        if (errors == 0) {
            return;
        }
        if (errors & LINK_ERROR_BROKEN) {
            Link_SetFailed();
        }
        TradeScreen_EndOfferCursor(task);
        task->state = STATE_GONE;
        return;
    case OFFER_ACCEPTED:
        task->state = OFFER_CLOSE_INFO;
        return;
    case OFFER_BACK:
        DigimonInfo_CloseMain();
        task->state = OFFER_LEAVE;
        return;
    case OFFER_CLOSE_INFO:
        DigimonInfo_CloseMain();
        task->state++;
        return;
    case OFFER_ASK:
        TextInsert_SetText(0, Digimon_GetName(task->offerShown));
        Dialog_OpenSystemText(SYSTEM_TEXT_ASK_SEND, 1, 10, 8, 10, 0);
        task->state++;
        return;
    case OFFER_ANSWER:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (task->partnerDigimon->species == SPECIES_NONE) {
            Dialog_Close();
            task->state = OFFER_SHOW;
        }
        switch (Dialog_GetAnswer()) {
        case ANSWER_YES:
            Dialog_Close();
            task->state = OFFER_SAY_YES;
            return;
        case ANSWER_NO:
            Dialog_Close();
            task->state = OFFER_SHOW;
            return;
        }
        return;
    case OFFER_LEAVE:
        task->step++;               /* OFFER_CHOOSE */
        return;
    case OFFER_SAY_YES:
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_YES;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        Dialog_OpenSystemText(SYSTEM_TEXT_AWAITING_TRAINING, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        return;
    case OFFER_YES_WAIT:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        task->state++;
        return;
    case OFFER_WAIT_FOR_YES:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (task->partnerDigimon->species == SPECIES_NONE || (Keys_Pressed() & KEY_B)) {
            Dialog_Close();
            task->state = OFFER_CANCEL;
            return;
        }
        if (*task->receivedWord != LINK_WORD_YES) {
            return;
        }
        Dialog_OpenSystemText(SYSTEM_TEXT_TRADING, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        task->timer = 0;
        return;
    case OFFER_UNDER_WAY:
        if (task->timer++ <= TRADING_TIME) {
            return;
        }
        task->timer = 0;
        task->state++;
        return;
    case OFFER_TEXT:
        TextInsert_SetText(0, Digimon_GetName(task->offerShown));
        TextInsert_SetText(1, LinkPartner_GetName());
        Dialog_OpenSystemText(SYSTEM_TEXT_WENT_TO_TRAIN, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->timer = 0;
        task->state++;
        return;
    case OFFER_TEXT_WAIT:
        if (task->timer++ <= TRAINING_TEXT_TIME) {
            return;
        }
        task->timer = 0;
        task->state = OFFER_SAY_GO;
        return;
    case OFFER_SAY_GO:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_GO;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        task->state++;
        task->timer = 0;
        return;
    case OFFER_WAIT_FOR_GO:
        if (*task->receivedWord == LINK_WORD_GO) {
            task->state = OFFER_APPLY;
            return;
        }
        if (task->timer++ < GO_TIME) {
            return;
        }
        task->state = OFFER_CANCEL;
        task->timer = 0;
        return;
    case OFFER_APPLY:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        TradeScreen_ApplySending(Digimon_Find(task->digimonId), task->partnerDigimon);
        task->step += OFFER_DONE;
        task->timer = 0;
        task->state = 0;
        return;
    case OFFER_CANCEL:
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_CANCELLED;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        Dialog_OpenSystemText(SYSTEM_TEXT_TRAINING_CANCELLED, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        return;
    case OFFER_CANCEL_WAIT:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        if (!(Keys_Pressed() & KEY_A) && Touch_IsPressed() == 0) {
            return;
        }
        Dialog_Close();
        task->state++;
        return;
    case OFFER_CANCELLED:
        task->state = OFFER_SHOW;
        return;
    case STATE_GONE:
        DigimonList_Close();
        DigimonInfo_CloseMain();
        Dialog_Close();
        if (Link_HasFailed() == 1) {
            task->state = STATE_FAILED;
            return;
        }
        task->state = STATE_GONE_TEXT;
        return;
    case STATE_GONE_TEXT:
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_PLAYER_GONE), 1, 8, 10, DIALOG_NO_QUESTION);
        task->state = STATE_GONE_TEXT_WAIT;
        return;
    case STATE_GONE_TEXT_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_FAILED;
        return;
    case STATE_FAILED:
        task->step += STEP_FAILED;
        break;
    }
}

/* 0x022A99E4 the same for the return: "Return ... to ...?", then "... returned from training!". The guest is sent with the number
 * that its owner knows it by. Keeps the own Digimon as it was and as it came back for the page of the result
 * (LinkTraining_GetResult) */
void TradeScreen_OfferReturn(TradeScreenTask *task, s32 unused)
{
    s32 errors = Link_GetErrors();
    s32 notSending;
    DigimonData *digimon;

    switch (task->state) {
    case OFFER_SHOW:
        MI_CpuCopy8(Digimon_Find(task->digimonId), task->offer, sizeof(DigimonData));
        task->offer->id = 0;
        DigimonInfo_OpenMain(task->offer, 10, DIGIMON_INFO_FULL);
        task->state++;
        return;
    case OFFER_SEND:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        Link_Send(task->offerShown, sizeof(DigimonData), LINK_TAG_DIGIMON);
        task->state++;
        return;
    case OFFER_SEND_WAIT:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        /* waits until the sending has begun, not until it is over */
        notSending = (Link_IsSending() == 0);
        if (notSending == 1) {
            return;
        }
        TradeScreen_StartOfferCursor(task);
        task->state = OFFER_CURSOR;
        return;
    case OFFER_CURSOR:
        if (errors == 0) {
            return;
        }
        if (errors & LINK_ERROR_BROKEN) {
            Link_SetFailed();
        }
        TradeScreen_EndOfferCursor(task);
        task->state = STATE_GONE;
        return;
    case OFFER_ACCEPTED:
        task->state = OFFER_CLOSE_INFO;
        return;
    case OFFER_BACK:
        DigimonInfo_CloseMain();
        task->state = OFFER_LEAVE;
        return;
    case OFFER_CLOSE_INFO:
        DigimonInfo_CloseMain();
        task->state++;
        return;
    case OFFER_ASK:
        TextInsert_SetText(0, Digimon_GetName(task->offerShown));
        TextInsert_SetText(1, LinkPartner_GetName());
        Dialog_OpenSystemText(SYSTEM_TEXT_ASK_RETURN, 1, 10, 8, 10, 0);
        task->state++;
        return;
    case OFFER_ANSWER:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (task->partnerDigimon->species == SPECIES_NONE) {
            Dialog_Close();
            task->state = OFFER_SHOW;
        }
        switch (Dialog_GetAnswer()) {
        case ANSWER_YES:
            Dialog_Close();
            task->state = OFFER_SAY_YES;
            return;
        case ANSWER_NO:
            Dialog_Close();
            task->state = OFFER_SHOW;
            return;
        }
        return;
    case OFFER_LEAVE:
        task->step++;               /* OFFER_CHOOSE */
        return;
    case OFFER_SAY_YES:
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_YES;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        Dialog_OpenSystemText(SYSTEM_TEXT_AWAITING, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        return;
    case OFFER_YES_WAIT:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        task->state++;
        return;
    case OFFER_WAIT_FOR_YES:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (task->partnerDigimon->species == SPECIES_NONE || (Keys_Pressed() & KEY_B)) {
            Dialog_Close();
            task->state = OFFER_CANCEL;
            return;
        }
        if (*task->receivedWord != LINK_WORD_YES) {
            return;
        }
        Dialog_OpenSystemText(SYSTEM_TEXT_TRADING, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        task->timer = 0;
        return;
    case OFFER_UNDER_WAY:
        if (task->timer++ <= TRADING_TIME) {
            return;
        }
        task->timer = 0;
        task->state++;
        return;
    case OFFER_TEXT:
        TextInsert_SetText(0, Digimon_GetName(task->partnerDigimon));
        Dialog_OpenSystemText(SYSTEM_TEXT_RETURNED, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->timer = 0;
        task->state++;
        return;
    case OFFER_TEXT_WAIT:
        if (task->timer++ <= TRAINING_TEXT_TIME) {
            return;
        }
        task->timer = 0;
        task->state = OFFER_SAY_GO;
        return;
    case OFFER_SAY_GO:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_GO;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        task->state++;
        task->timer = 0;
        return;
    case OFFER_WAIT_FOR_GO:
        if (*task->receivedWord == LINK_WORD_GO) {
            task->state = OFFER_APPLY;
            return;
        }
        if (task->timer++ < GO_TIME) {
            return;
        }
        task->state = OFFER_CANCEL;
        task->timer = 0;
        return;
    case OFFER_APPLY:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        digimon = Digimon_Find(*(s32 *)task->partnerDigimon->ownerDigimonId);
        MI_CpuCopy8(digimon, &((WirelessPair *)LinkTraining_GetResult())->digimon[0], sizeof(DigimonData));
        ((WirelessPair *)LinkTraining_GetResult())->digimon[0].id = 0;
        digimon = task->partnerDigimon;
        MI_CpuCopy8(digimon, &((WirelessPair *)LinkTraining_GetResult())->digimon[1], sizeof(DigimonData));
        ((WirelessPair *)LinkTraining_GetResult())->digimon[1].id = 0;
        ((WirelessPair *)LinkTraining_GetResult())->received = 1;
        TradeScreen_ApplyReturn(Digimon_Find(task->digimonId), task->partnerDigimon);
        task->step += OFFER_DONE;
        task->timer = 0;
        task->state = 0;
        return;
    case OFFER_CANCEL:
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_CANCELLED;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        Dialog_OpenSystemText(SYSTEM_TEXT_TRAINING_CANCELLED, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        return;
    case OFFER_CANCEL_WAIT:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            task->state = STATE_GONE;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        if (!(Keys_Pressed() & KEY_A) && Touch_IsPressed() == 0) {
            return;
        }
        Dialog_Close();
        task->state++;
        return;
    case OFFER_CANCELLED:
        task->state = OFFER_SHOW;
        return;
    case STATE_GONE:
        DigimonList_Close();
        DigimonInfo_CloseMain();
        Dialog_Close();
        if (Link_HasFailed() == 1) {
            task->state = STATE_FAILED;
            return;
        }
        task->state = STATE_GONE_TEXT;
        return;
    case STATE_GONE_TEXT:
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_PLAYER_GONE), 1, 8, 10, DIALOG_NO_QUESTION);
        task->state = STATE_GONE_TEXT_WAIT;
        return;
    case STATE_GONE_TEXT_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_FAILED;
        return;
    case STATE_FAILED:
        task->step += STEP_FAILED;
        break;
    }
}

/* 0x022AA2BC saves on both consoles: each waits for the other's LINK_WORD_READY_TO_SAVE before and for its LINK_WORD_SAVED after
 * it. If one fails, the save data is put back as it was before this trade (saveBackup) and saved again; trades saved earlier
 * stay. Nothing sets the step for it. SAVE_SAY_FAILED sends its word again and again and never goes on */
void TradeScreen_SaveTogether(TradeScreenTask *task, s32 unused)
{
    s32 errors = Link_GetErrors();
    s32 result;         /* SAVE_DIALOG_, then the partner's word, then whether the session has failed */

    switch (task->state) {
    case SAVE_SAY_READY:
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_READY_TO_SAVE;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        task->state = SAVE_WAIT_FOR_READY;
        break;
    case SAVE_WAIT_FOR_READY:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            Dialog_Close();
            task->state = SAVE_TEXT_BROKEN;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        if (*task->receivedWord == LINK_WORD_READY_TO_SAVE) {
            task->state = SAVE_START;
            task->timer = 0;
            return;
        }
        if (task->received == RECEIVED_NO_DIGIMON || task->received == RECEIVED_WORD) {
            return;
        }
        Dialog_Close();
        task->state = SAVE_TEXT_BROKEN;
        break;
    case SAVE_START:
        SaveDialog_Start(SAVE_DIALOG_SUB | SAVE_DIALOG_NO_CONFIRM, 10, 8, 30);
        task->state++;
        break;
    case SAVE_WAIT:
        result = SaveDialog_GetResult();
        if (result == SAVE_DIALOG_RUNNING) {
            return;
        }
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            Dialog_Close();
            task->state = SAVE_TEXT_BROKEN;
            return;
        }
        if (result == SAVE_DIALOG_SAVED) {
            task->state = SAVE_SAY_SAVED;
            return;
        }
        if (result == SAVE_DIALOG_FAILED) {
            task->state = SAVE_SAY_FAILED;
        }
        break;
    case SAVE_SAY_FAILED:
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_SAVE_FAILED;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        break;
    case SAVE_AFTER_FAILED:
        Link_IsSending();
        break;
    case SAVE_SAY_SAVED:
        if (Link_IsSending() == 1) {
            return;
        }
        *task->sentWord = LINK_WORD_SAVED;
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        task->state = SAVE_WAIT_FOR_SAVED;
        break;
    case SAVE_WAIT_FOR_SAVED:
        if (errors != 0) {
            if (errors & LINK_ERROR_BROKEN) {
                Link_SetFailed();
            }
            Dialog_Close();
            task->state = SAVE_TEXT_BROKEN;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        result = *task->receivedWord;
        if (result == LINK_WORD_SAVED) {
            task->state = SAVE_BOTH_SAVED;
            task->timer = 0;
            return;
        }
        if (result == LINK_WORD_SAVE_FAILED) {
            Dialog_Close();
            task->state = SAVE_TEXT_BROKEN;
            return;
        }
        if (task->received == RECEIVED_NO_DIGIMON || task->received == RECEIVED_WORD) {
            return;
        }
        Dialog_Close();
        task->state = SAVE_TEXT_BROKEN;
        break;
    case SAVE_BOTH_SAVED:
        memcpy(task->saveBackup, &gSaveData, sizeof(SaveData));
        task->step += SAVE_DONE;
        task->state = 0;
        task->timer = 0;
        break;
    case SAVE_TEXT_BROKEN:
        if (task->mode == TRADE_MODE_TRADE) {
            Dialog_OpenSystemText(SYSTEM_TEXT_LINK_ERROR, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        }
        task->timer = 0;
        task->state = SAVE_RESTORE;
        break;
    case SAVE_RESTORE:
        if (task->timer++ < BROKEN_TEXT_TIME) {
            return;
        }
        Dialog_Close();
        result = Link_HasFailed();
        memcpy(&gSaveData, task->saveBackup, sizeof(SaveData));
        if (result != 0) {
            Link_SetFailed();
        }
        Link_RequestSave();
        task->step += SAVE_BROKEN;
        task->state = 0;
        task->timer = 0;
        break;
    }
}

/* 0x022AA6C8 after a trade: "Trade another Digimon?". Goes on only if both players say yes, else "Trade cancelled" for 60 frames
 * and the end */
void TradeScreen_AskAnother(TradeScreenTask *task, s32 unused)
{
    s32 errors = Link_GetErrors();

    switch (task->state) {
    case ANOTHER_ASK:
        Dialog_OpenSystemText(SYSTEM_TEXT_ASK_ANOTHER, 1, 10, 8, 10, 0);
        task->state++;
        break;
    case ANOTHER_ANSWER:
        if (errors != 0) {
            Link_SetFailed();
            task->state = STATE_FAILED;
            return;
        }
        switch (Dialog_GetAnswer()) {
        case ANSWER_YES:
            Dialog_Close();
            task->state = ANOTHER_SEND;
            task->timer = 0;
            *task->sentWord = LINK_WORD_ANOTHER;
            return;
        case ANSWER_NO:
            Dialog_Close();
            task->state = ANOTHER_SEND;
            task->timer = 0;
            *task->sentWord = LINK_WORD_NO_MORE;
            return;
        }
        break;
    case ANOTHER_SEND:
        if (Link_IsSending() == 1) {
            return;
        }
        Link_Send(task->sentWord, sizeof(s32), LINK_TAG_WORD);
        Dialog_OpenSystemText(SYSTEM_TEXT_AWAITING, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        break;
    case ANOTHER_SEND_WAIT:
        if (errors != 0) {
            Link_SetFailed();
            task->state = STATE_FAILED;
            return;
        }
        if (Link_IsSending() == 1) {
            return;
        }
        task->state++;
        break;
    case ANOTHER_WAIT_FOR_PARTNER:
        if (errors != 0) {
            Link_SetFailed();
            task->state = STATE_FAILED;
            return;
        }
        if (*task->receivedWord != LINK_WORD_ANOTHER && *task->receivedWord != LINK_WORD_NO_MORE) {
            return;
        }
        Dialog_Close();
        if (*task->sentWord == LINK_WORD_ANOTHER && *task->sentWord == *task->receivedWord) {
            task->state++;
            task->timer = 0;
            return;
        }
        task->state = ANOTHER_ONE_NO;
        task->timer = 0;
        break;
    case ANOTHER_BOTH_YES:
        task->step += ANOTHER_YES;
        break;
    case ANOTHER_ONE_NO:
        Dialog_OpenSystemText(SYSTEM_TEXT_TRADE_CANCELLED, 1, 10, 8, 10, DIALOG_NO_QUESTION);
        task->state++;
        task->timer = 0;
        break;
    case ANOTHER_TEXT_WAIT:
        if (task->timer++ < CANCELLED_TEXT_TIME) {
            return;
        }
        Dialog_Close();
        task->step += ANOTHER_NO;
        task->timer = 0;
        break;
    case STATE_FAILED:
        Dialog_Close();
        task->step += STEP_FAILED;
        break;
    }
}

/* ---- functions: the result of the training ---- */

/* 0x022AA9E4 what the training brought: the Digimon before it on the main screen, after it on the sub screen. Page "Strength":
 * all values, with an arrow up or down for each of eight that has changed; page "EXP": the experience by family */
void TradeScreen_ShowResult(TradeScreenTask *task, s32 unused)
{
    s32 i;                      /* the arrow */
    s32 k;                      /* its place in gTradeScreenArrowPlaces */

    switch (task->state) {
    case RESULT_START:
        Font_ReleaseSub(FONT_S);
        Window_SetLayersSub(3, 2);
        task->state++;
        task->timer = 0;
        break;
    case RESULT_BUTTONS:
        TradeScreen_StartResultCursor(task);
        TradeScreen_PauseResultCursor(task);
        Font_LoadSub(FONT_S, 9, 14);
        task->state = RESULT_OPEN_BEFORE;
        task->timer = 0;
        break;
    case RESULT_OPEN_BEFORE:
        if (task->timer++ < 4) {
            break;
        }
        DigimonInfo_OpenMain(task->before, 10, DIGIMON_INFO_FULL);
        task->state++;
        task->timer = 0;
        break;
    case RESULT_OPEN_AFTER:
        if (task->timer++ < 4) {
            break;
        }
        DigimonInfo_OpenSub(task->after, 10, DIGIMON_INFO_FULL);
        for (i = 0, k = 0; i < RESULT_ARROWS; k += 2, i++) {
            task->graphics->arrows[i] =
                Sprite_CreateSub(IMAGE_VALUE_ARROW, gTradeScreenArrowPlaces[k], gTradeScreenArrowPlaces[k + 1], 12, 0);
            if (i == ARROW_ATTACK) {
                if (task->after->stat[STAT_ATTACK] > task->before->stat[STAT_ATTACK]) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_UP, ANIM_FOREVER);
                } else if (task->after->stat[STAT_ATTACK] < task->before->stat[STAT_ATTACK]) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_DOWN, ANIM_FOREVER);
                } else {
                    Sprite_AddFlagsSub(task->graphics->arrows[i], SPRITE_HIDDEN);
                }
            } else if (i == ARROW_DEFENSE) {
                if (task->after->stat[STAT_DEFENSE] > task->before->stat[STAT_DEFENSE]) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_UP, ANIM_FOREVER);
                } else if (task->after->stat[STAT_DEFENSE] < task->before->stat[STAT_DEFENSE]) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_DOWN, ANIM_FOREVER);
                } else {
                    Sprite_AddFlagsSub(task->graphics->arrows[i], SPRITE_HIDDEN);
                }
            } else if (i == ARROW_SPIRIT) {
                if (task->after->stat[STAT_SPIRIT] > task->before->stat[STAT_SPIRIT]) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_UP, ANIM_FOREVER);
                } else if (task->after->stat[STAT_SPIRIT] < task->before->stat[STAT_SPIRIT]) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_DOWN, ANIM_FOREVER);
                } else {
                    Sprite_AddFlagsSub(task->graphics->arrows[i], SPRITE_HIDDEN);
                }
            } else if (i == ARROW_SPEED) {
                if (task->after->stat[STAT_SPEED] > task->before->stat[STAT_SPEED]) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_UP, ANIM_FOREVER);
                } else if (task->after->stat[STAT_SPEED] < task->before->stat[STAT_SPEED]) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_DOWN, ANIM_FOREVER);
                } else {
                    Sprite_AddFlagsSub(task->graphics->arrows[i], SPRITE_HIDDEN);
                }
            } else if (i == ARROW_APTITUDE) {
                if (task->after->aptitude > task->before->aptitude) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_UP, ANIM_FOREVER);
                } else if (task->after->aptitude < task->before->aptitude) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_DOWN, ANIM_FOREVER);
                } else {
                    Sprite_AddFlagsSub(task->graphics->arrows[i], SPRITE_HIDDEN);
                }
            } else if (i == ARROW_HP) {
                if (task->after->hpMax > task->before->hpMax) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_UP, ANIM_FOREVER);
                } else if (task->after->hpMax < task->before->hpMax) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_DOWN, ANIM_FOREVER);
                } else {
                    Sprite_AddFlagsSub(task->graphics->arrows[i], SPRITE_HIDDEN);
                }
            } else if (i == ARROW_MP) {
                if (task->after->mpMax > task->before->mpMax) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_UP, ANIM_FOREVER);
                } else if (task->after->mpMax < task->before->mpMax) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_DOWN, ANIM_FOREVER);
                } else {
                    Sprite_AddFlagsSub(task->graphics->arrows[i], SPRITE_HIDDEN);
                }
            } else if (i == ARROW_LEVEL) {
                if (task->after->level > task->before->level) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_UP, ANIM_FOREVER);
                } else if (task->after->level < task->before->level) {
                    Sprite_SetAnimSub(task->graphics->arrows[i], ARROW_DOWN, ANIM_FOREVER);
                } else {
                    Sprite_AddFlagsSub(task->graphics->arrows[i], SPRITE_HIDDEN);
                }
            }
        }
        task->resultCharacter = Character_CreateSub((u16)Species_GetCharacter(task->after->species), 128, 36, 1);
        Character_SetMapPrioritySub(task->resultCharacter, 0);
        Character_AddFlagsSub(task->resultCharacter, CHARACTER_NO_SHADOW);
        task->state++;
        task->timer = 0;
        break;
    case RESULT_RESUME:
        if (task->timer++ < 4) {
            break;
        }
        TradeScreen_ResumeResultCursor(task);
        task->state++;
        task->timer = 0;
        break;
    case RESULT_STRENGTH_TO_EXP:
        DigimonInfo_CloseMain();
        DigimonInfo_CloseSub();
        Character_RemoveSub(task->resultCharacter);
        for (i = 0; i < RESULT_ARROWS; i++) {
            Sprite_DeleteSub(task->graphics->arrows[i]);
        }
        task->state = RESULT_EXP_OPEN;
        break;
    case RESULT_STRENGTH_TO_END:
        DigimonInfo_CloseMain();
        DigimonInfo_CloseSub();
        task->state = RESULT_END;
        break;
    case RESULT_EXP_OPEN:
        TradeScreen_LoadExpFrames(task);
        TradeScreen_OpenExpWindows(task);
        task->state++;
        break;
    case RESULT_EXP_DRAW:
        TradeScreen_DrawExp(task->expWindowMain, task->sumWindowMain, task->before);
        TradeScreen_DrawExp(task->expWindowSub, task->sumWindowSub, task->after);
        TradeScreen_ResumeResultCursor(task);
        task->state++;
        break;
    case RESULT_EXP_TO_STRENGTH:
        TradeScreen_CloseExpWindows(task);
        TradeScreen_ReleaseExpFrames(task);
        task->state = RESULT_OPEN_BEFORE;
        break;
    case RESULT_EXP_TO_END:
        TradeScreen_CloseExpWindows(task);
        TradeScreen_ReleaseExpFrames(task);
        task->state = RESULT_END;
        break;
    case RESULT_END:
        Font_ReleaseSub(FONT_S);
        task->step++;
        break;
    }
}

/* 0x022AB0A4 loads the graphics of the four windows for the experience */
void TradeScreen_LoadExpFrames(TradeScreenTask *task)
{
    task->expFrameMain = WindowGraphic_LoadMain(BACKGROUND_EXP_LIST, -1, 7);
    task->sumFrameMain = WindowGraphic_LoadMain(BACKGROUND_EXP_SUMS, -1, 8);
    task->expFrameSub = WindowGraphic_LoadSub(BACKGROUND_EXP_LIST, -1, 6);
    task->sumFrameSub = WindowGraphic_LoadSub(BACKGROUND_EXP_SUMS, -1, 7);
}

/* 0x022AB100 releases them */
void TradeScreen_ReleaseExpFrames(TradeScreenTask *task)
{
    WindowGraphic_Release(task->expFrameMain);
    WindowGraphic_Release(task->sumFrameMain);
    WindowGraphic_Release(task->expFrameSub);
    WindowGraphic_Release(task->sumFrameSub);
}

/* 0x022AB12C opens these windows, two on each screen */
void TradeScreen_OpenExpWindows(TradeScreenTask *task)
{
    WindowDesc desc;

    desc.flags = 0;
    desc.x = 1;
    desc.y = 2;
    desc.graphic = task->expFrameMain;
    desc.graphicX = 47;
    desc.graphicY = 20;
    desc.width = 17;
    desc.height = 18;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = (s16)desc.width * (s16)desc.height;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->expWindowMain = Window_Open(&desc);

    desc.flags = 0;
    desc.x = 19;
    desc.y = 2;
    desc.graphic = task->sumFrameMain;
    desc.graphicX = 0;
    desc.graphicY = 0;
    desc.width = 14;
    desc.height = 17;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 84;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->sumWindowMain = Window_Open(&desc);

    desc.flags = WINDOW_SUB;
    desc.x = 1;
    desc.y = 2;
    desc.graphic = task->expFrameSub;
    desc.graphicX = 47;
    desc.graphicY = 20;
    desc.width = 17;
    desc.height = 18;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = (s16)desc.width * (s16)desc.height;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->expWindowSub = Window_Open(&desc);

    desc.flags = WINDOW_SUB;
    desc.x = 19;
    desc.y = 2;
    desc.graphic = task->sumFrameSub;
    desc.graphicX = 0;
    desc.graphicY = 0;
    desc.width = 14;
    desc.height = 17;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 84;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->sumWindowSub = Window_Open(&desc);
}

/* 0x022AB2E8 closes them */
void TradeScreen_CloseExpWindows(TradeScreenTask *task)
{
    if (task->expWindowMain != NO_WINDOW) {
        Window_Close(task->expWindowMain);
        task->expWindowMain = NO_WINDOW;
    }
    if (task->sumWindowMain != NO_WINDOW) {
        Window_Close(task->sumWindowMain);
        task->sumWindowMain = NO_WINDOW;
    }
    if (task->expWindowSub != NO_WINDOW) {
        Window_Close(task->expWindowSub);
        task->expWindowSub = NO_WINDOW;
    }
    if (task->sumWindowSub != NO_WINDOW) {
        Window_Close(task->sumWindowSub);
        task->sumWindowSub = NO_WINDOW;
    }
}

/* 0x022AB354 writes the experience of a Digimon into two windows: for each of the eight families in the first; in the second the
 * sum, what is missing for the next level and the highest level it can reach. As SpeciesExp_DrawSub (species_exp.c), but this one
 * has no dashes at the highest level */
void TradeScreen_DrawExp(s32 expWindow, s32 sumWindow, DigimonData *digimon)
{
    WindowRecord *window;
    s32 i;
    s32 offset;                 /* of the sign of a family from the first one, in pixels */
    s32 sum;
    s32 y;

    window = Window_Get(expWindow);
    Window_Get(sumWindow);
    TextInsert_SetNumber(0, digimon->exp[0], 6);
    TextInsert_SetNumber(1, digimon->exp[1], 6);
    TextInsert_SetNumber(2, digimon->exp[2], 6);
    TextInsert_SetNumber(3, digimon->exp[3], 6);
    TextInsert_SetNumber(4, digimon->exp[4], 6);
    TextInsert_SetNumber(5, digimon->exp[5], 6);
    TextInsert_SetNumber(6, digimon->exp[6], 6);
    TextInsert_SetNumber(7, digimon->exp[7], 6);
    Window_DrawText(expWindow, 3, 1, 13, 16, Text_GetMenuText(MENU_TEXT_EXP_LIST), 0, FONT_00, DRAW_WHITE | DRAW_RIGHT);
    if (window->flags & WINDOW_SUB) {
        window->titleSprite = Sprite_CreateWithAnimSub(IMAGE_EXP_TITLES, (s16)(window->x * 8 + 144),
                                                       (s16)(window->y * 8 + 16), 6, 0, 0x80, 2, 0);
        for (i = 0, offset = 0; i < SPECIES_FAMILIES; i++, offset += 16) {
            y = window->y * 8 + 24;
            window->familySprites[i] = Sprite_CreateWithAnimSub(IMAGE_FAMILY_NAMES, (s16)(window->x + 16),
                                                                (s16)(y + offset), 7, 0, 0, 0, i);
        }
    } else {
        s32 offsetMain;         /* the same two for the main screen: the ROM keeps them in other registers */
        s32 k;

        window->titleSprite = Sprite_CreateWithAnimMain(IMAGE_EXP_TITLES, (s16)(window->x * 8 + 144),
                                                        (s16)(window->y * 8 + 16), 6, 0, 0x80, 2, 0);
        for (k = 0, offsetMain = 0; k < SPECIES_FAMILIES; k++, offsetMain += 16) {
            y = window->y * 8 + 24;
            window->familySprites[k] = Sprite_CreateWithAnimMain(IMAGE_FAMILY_NAMES, (s16)(window->x + 16),
                                                                 (s16)(y + offsetMain), 7, 0, 0, 0, k);
        }
    }
    sum = 0;
    for (i = 0; i < EXP_VALUES; i++) {
        sum += digimon->exp[i];
    }
    TextInsert_SetNumber(0, sum, 6);
    Window_DrawText(sumWindow, 3, 3, 9, 2, Text_GetMenuText(MENU_TEXT_EXP), 0, FONT_00, DRAW_WHITE | DRAW_RIGHT);
    TextInsert_SetNumber(0, digimon->expToNextLevel, 6);
    Window_DrawText(sumWindow, 3, 9, 9, 2, Text_GetMenuText(MENU_TEXT_EXP), 18, FONT_00, DRAW_WHITE | DRAW_RIGHT);
    TextInsert_SetNumber(0, digimon->aptitude, 2);
    Window_DrawText(sumWindow, 3, 15, 9, 2, Text_GetMenuText(MENU_TEXT_UP_TO_LEVEL), 36, FONT_00,
                    DRAW_WHITE | DRAW_RIGHT);
}
