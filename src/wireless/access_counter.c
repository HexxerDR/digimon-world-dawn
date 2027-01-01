/* arm9 0x020E7614-0x020E8B70, 7 functions: the "access counter" (so its text calls it), where the player chooses what to do with
 * another console. First the connection, wireless communications or Nintendo WFC, then battle, matching, trade or training. What is
 * chosen stands on the main screen (link_title.c), and LinkJob_Start does it.
 * Names are read from the code; a name that is not proven has "guess" in its comment. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* AccessCounterTask.state */
enum {
    STATE_START = 0,
    STATE_WAIT_FADE_IN = 1,

    STATE_MAIN_OPEN = 1000,             /* the first menu */
    STATE_MAIN_COMES = 1001,
    STATE_MAIN = 1002,
    STATE_MAIN_ASK_QUIT = 1003,
    STATE_MAIN_ANSWER_QUIT = 1004,
    STATE_MAIN_GOES = 1005,

    STATE_LOCAL_OPEN = 2000,            /* the menu for wireless communications */
    STATE_LOCAL_COMES = 2001,
    STATE_LOCAL = 2002,
    STATE_LOCAL_REFUSE = 2003,
    STATE_LOCAL_REFUSED = 2004,
    STATE_LOCAL_GOES = 2005,
    STATE_LOCAL_ASK = 2010,
    STATE_LOCAL_ANSWER = 2011,

    STATE_WIFI_OPEN = 3000,             /* the menu for Nintendo WFC */
    STATE_WIFI_COMES = 3001,
    STATE_WIFI = 3002,
    STATE_WIFI_REFUSE = 3003,
    STATE_WIFI_REFUSED = 3004,
    STATE_WIFI_GOES = 3005,
    STATE_WIFI_ASK = 3010,
    STATE_WIFI_ANSWER = 3011,

    STATE_FADE_OUT = 4000,
    STATE_WAIT_FADE_OUT = 4001,
    STATE_FREE = 4002,
    STATE_START_JOB = 5000,
    STATE_JOB = 5001,
    STATE_END = 6000
};

/* The menus. The first sprites of each group are the rows, then follow the back button and the OK button. */
enum {
    ROW_QUIT = -1,                      /* back out of the menu */

    MAIN_LOCAL = 0,
    MAIN_WIFI = 1,
    MAIN_COUNT = 2,
    MAIN_SPRITE_BACK = 2,
    MAIN_SPRITE_OK = 3,
    MAIN_SPRITE_COUNT = 4,

    LOCAL_BATTLE = 0,
    LOCAL_MATCHING = 1,
    LOCAL_TRADE = 2,
    LOCAL_TRAINING = 3,                 /* send a Digimon out, or end the training that runs */
    LOCAL_COUNT = 4,
    LOCAL_SPRITE_BACK = 4,
    LOCAL_SPRITE_OK = 5,
    LOCAL_SPRITE_COUNT = 6,

    WIFI_BATTLE = 0,                    /* with a friend */
    WIFI_MATCHING_FRIEND = 1,
    WIFI_MATCHING_ANYBODY = 2,
    WIFI_COUNT = 3,
    WIFI_SPRITE_BACK = 3,
    WIFI_SPRITE_OK = 4,
    WIFI_SPRITE_COUNT = 5
};

/* Labels and variables of the three sprite scripts */
enum {
    LABEL_COME = 0,
    LABEL_CHOOSE = 10,                  /* plus the row with the cursor */
    LABEL_ACCEPT = 20,                  /* plus the row: it goes up, the others leave */
    LABEL_LEAVE = 30,

    VAR_ANIM = 0,                       /* the animation that a row has now */
    VAR_TRAINING_RUNS = 1               /* SpriteGroup_SetVar, for the picture of LOCAL_TRAINING */
};

/* The rows in pixels: they come from the left, stand in the middle and leave to the right or, when chosen, to the top */
enum {
    ROW_LEFT_X = -128,
    ROW_X = 128,
    ROW_RIGHT_X = 384,
    ROW_TOP_Y = -32
};

/* Animations of IMAGE_ROWS, the words of the rows. The one behind each is for the row with the cursor. */
enum {
    IMAGE_ROWS = 0x262,

    ANIM_LOCAL = 0,
    ANIM_WIFI = 2,
    ANIM_BATTLE = 4,
    ANIM_MATCHING = 6,
    ANIM_TRADE = 8,
    ANIM_SEND_TO_TRAINING = 10,
    ANIM_END_TRAINING = 12,
    ANIM_WIFI_BATTLE = 14,
    ANIM_MATCHING_FRIEND = 16,
    ANIM_MATCHING_ANYBODY = 18,
    WITH_CURSOR = 1                     /* added to them */
};

enum {
    NO_TEXT = -1                        /* beside WIRELESS_TEXT_... */
};

/* ---- types ---- */

/* the task AccessCounter_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 trainingRuns;           /* 0x1c: a Digimon is out for Wireless Training or a guest is here */
    s32 state;                  /* 0x20: STATE_ */
    s32 mainSprites;            /* 0x24: SpriteGroup of the first menu, -1 = none */
    s32 mainRow;                /* 0x28: MAIN_ or ROW_QUIT */
    s32 subSprites;             /* 0x2c: SpriteGroup of the second menu */
    s32 subRow;                 /* 0x30: LOCAL_ or WIFI_, ROW_QUIT */
    s32 isLocal;                /* 0x34: the second menu is that for wireless communications */
    s32 refusal;                /* 0x38: text that says why the row cannot be chosen, NO_TEXT = it can */
    s8 helpGraphic;             /* 0x3c: slot, -1 = none */
    u8 helpWindow;              /* 0x3d: opened by AccessCounter_OpenHelpLine */
    u8 pad3e[2];
    s32 helpText;               /* 0x40: text that the window shall show, NO_TEXT = none */
    s32 shownText;              /* 0x44: and the one it shows */
    s32 job;                    /* 0x48: LINK_JOB_ */
    s32 partner;                /* 0x4c: LINK_WITH_ */
} AccessCounterTask;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void AccessCounter_Init(AccessCounterTask *task);
void AccessCounter_OnEnd(void);
s32 AccessCounter_HasDigimonToTrade(void);
s32 AccessCounter_HasDigimonToSend(void);
void AccessCounter_Task(void);

/* ---- tables and variables ---- */

/* The help texts of the rows */
/* 0x0212FCF8 */
u16 gAccessCounterMainHelp[MAIN_COUNT] = {
    WIRELESS_TEXT_HELP_LOCAL,
    WIRELESS_TEXT_HELP_WIFI
};
/* 0x0212FCFC */
u16 gAccessCounterWifiHelp[WIFI_COUNT] = {
    WIRELESS_TEXT_HELP_WIFI_BATTLE,
    WIRELESS_TEXT_HELP_MATCHING_FRIEND,
    WIRELESS_TEXT_HELP_MATCHING_ANYBODY
};
/* 0x0212FD02 AccessCounter_Init sets the last one */
u16 gAccessCounterLocalHelp[LOCAL_COUNT] = {
    WIRELESS_TEXT_HELP_BATTLE,
    WIRELESS_TEXT_HELP_MATCHING,
    WIRELESS_TEXT_HELP_TRADE,
    WIRELESS_TEXT_HELP_SEND_TO_TRAINING
};

/* The sprites of the menus */
/* 0x0212FD0A */
SpriteEntry gAccessCounterMainSprites[MAIN_SPRITE_COUNT] = {
    { IMAGE_ROWS, ROW_LEFT_X, 64, 0, 0, 0, 2, ANIM_LOCAL, ANIM_FOREVER, 0 },
    { IMAGE_ROWS, ROW_LEFT_X, 96, 0, 0, 0, 2, ANIM_WIFI, ANIM_FOREVER, 0 },
    { IMAGE_END, 16, 192, 2, 0, 0, 2, 0, ANIM_FOREVER, 0 },
    { IMAGE_CONFIRM, 56, 192, 2, 0, 0, 2, 0, ANIM_FOREVER, 0 },
};

/* 0x0212FD4A */
SpriteEntry gAccessCounterWifiSprites[WIFI_SPRITE_COUNT] = {
    { IMAGE_ROWS, ROW_LEFT_X, 40, 0, 0, 0, 2, ANIM_WIFI_BATTLE, ANIM_FOREVER, 0 },
    { IMAGE_ROWS, ROW_LEFT_X, 72, 0, 0, 0, 2, ANIM_MATCHING_FRIEND, ANIM_FOREVER, 0 },
    { IMAGE_ROWS, ROW_LEFT_X, 104, 0, 0, 0, 2, ANIM_MATCHING_ANYBODY, ANIM_FOREVER, 0 },
    { IMAGE_BACK, 16, 192, 2, 0, 0, 2, 0, ANIM_FOREVER, 0 },
    { IMAGE_CONFIRM, 56, 192, 2, 0, 0, 2, 0, ANIM_FOREVER, 0 },
};

/* 0x0212FD9A */
SpriteEntry gAccessCounterLocalSprites[LOCAL_SPRITE_COUNT] = {
    { IMAGE_ROWS, ROW_LEFT_X, 32, 0, 0, 0, 2, ANIM_BATTLE, ANIM_FOREVER, 0 },
    { IMAGE_ROWS, ROW_LEFT_X, 64, 0, 0, 0, 2, ANIM_MATCHING, ANIM_FOREVER, 0 },
    { IMAGE_ROWS, ROW_LEFT_X, 96, 0, 0, 0, 2, ANIM_TRADE, ANIM_FOREVER, 0 },
    { IMAGE_ROWS, ROW_LEFT_X, 128, 0, 0, 0, 2, ANIM_SEND_TO_TRAINING, ANIM_FOREVER, 0 },
    { IMAGE_BACK, 16, 192, 2, 0, 0, 2, 0, ANIM_FOREVER, 0 },
    { IMAGE_CONFIRM, 56, 192, 2, 0, 0, 2, 0, ANIM_FOREVER, 0 },
};

/* The scripts that move them, commands SPRITE_CMD_ with the labels LABEL_. LABEL_CHOOSE + row gives this row the animation with the
 * cursor and all others the one without it; a row that has the right animation already is left alone. */
/* 0x0212FDFC aligned(4): the script stands two bytes behind the end of the table before it (0x0212FDFA), while all others follow
 * without a gap, and AccessCounter_Task, which reads it, loads helpWindow again for the call of Window_FillText */
s16 gAccessCounterMainScript[116] __attribute__((aligned(4))) = {
    SPRITE_CMD_LABEL, LABEL_COME,
    SPRITE_CMD_MOVE_X, MAIN_LOCAL, ROW_X, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, MAIN_WIFI, ROW_X, MOVE_STEPS_OF_8, 4,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_CHOOSE + MAIN_LOCAL,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, MAIN_LOCAL,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_LOCAL + WITH_CURSOR,
    SPRITE_CMD_SET_ANIM, MAIN_LOCAL, ANIM_LOCAL + WITH_CURSOR, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, MAIN_WIFI,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_WIFI,
    SPRITE_CMD_SET_ANIM, MAIN_WIFI, ANIM_WIFI, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_CHOOSE + MAIN_WIFI,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, MAIN_LOCAL,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_LOCAL,
    SPRITE_CMD_SET_ANIM, MAIN_LOCAL, ANIM_LOCAL, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, MAIN_WIFI,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_WIFI + WITH_CURSOR,
    SPRITE_CMD_SET_ANIM, MAIN_WIFI, ANIM_WIFI + WITH_CURSOR, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_ACCEPT + MAIN_LOCAL,
    SPRITE_CMD_MOVE_Y, MAIN_LOCAL, ROW_TOP_Y, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, MAIN_WIFI, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_ACCEPT + MAIN_WIFI,
    SPRITE_CMD_MOVE_X, MAIN_LOCAL, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_Y, MAIN_WIFI, ROW_TOP_Y, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_LEAVE,
    SPRITE_CMD_MOVE_X, MAIN_LOCAL, ROW_RIGHT_X, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, MAIN_WIFI, ROW_RIGHT_X, MOVE_STEPS_OF_8, 4,
    SPRITE_CMD_STOP,
    SPRITE_CMD_END,
    SPRITE_CMD_NOTHING,
};

/* 0x0212FEE4 */
s16 gAccessCounterWifiScript[226] = {
    SPRITE_CMD_LABEL, LABEL_COME,
    SPRITE_CMD_MOVE_X, WIFI_BATTLE, ROW_X, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, WIFI_MATCHING_FRIEND, ROW_X, MOVE_STEPS_OF_8, 4,
    SPRITE_CMD_MOVE_X, WIFI_MATCHING_ANYBODY, ROW_X, MOVE_STEPS_OF_8, 8,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_CHOOSE + WIFI_BATTLE,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, WIFI_BATTLE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_WIFI_BATTLE + WITH_CURSOR,
    SPRITE_CMD_SET_ANIM, WIFI_BATTLE, ANIM_WIFI_BATTLE + WITH_CURSOR, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, WIFI_MATCHING_FRIEND,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_MATCHING_FRIEND,
    SPRITE_CMD_SET_ANIM, WIFI_MATCHING_FRIEND, ANIM_MATCHING_FRIEND, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, WIFI_MATCHING_ANYBODY,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_MATCHING_ANYBODY,
    SPRITE_CMD_SET_ANIM, WIFI_MATCHING_ANYBODY, ANIM_MATCHING_ANYBODY, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_CHOOSE + WIFI_MATCHING_FRIEND,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, WIFI_BATTLE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_WIFI_BATTLE,
    SPRITE_CMD_SET_ANIM, WIFI_BATTLE, ANIM_WIFI_BATTLE, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, WIFI_MATCHING_FRIEND,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_MATCHING_FRIEND + WITH_CURSOR,
    SPRITE_CMD_SET_ANIM, WIFI_MATCHING_FRIEND, ANIM_MATCHING_FRIEND + WITH_CURSOR, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, WIFI_MATCHING_ANYBODY,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_MATCHING_ANYBODY,
    SPRITE_CMD_SET_ANIM, WIFI_MATCHING_ANYBODY, ANIM_MATCHING_ANYBODY, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_CHOOSE + WIFI_MATCHING_ANYBODY,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, WIFI_BATTLE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_WIFI_BATTLE,
    SPRITE_CMD_SET_ANIM, WIFI_BATTLE, ANIM_WIFI_BATTLE, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, WIFI_MATCHING_FRIEND,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_MATCHING_FRIEND,
    SPRITE_CMD_SET_ANIM, WIFI_MATCHING_FRIEND, ANIM_MATCHING_FRIEND, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, WIFI_MATCHING_ANYBODY,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_MATCHING_ANYBODY + WITH_CURSOR,
    SPRITE_CMD_SET_ANIM, WIFI_MATCHING_ANYBODY, ANIM_MATCHING_ANYBODY + WITH_CURSOR, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_ACCEPT + WIFI_BATTLE,
    SPRITE_CMD_MOVE_Y, WIFI_BATTLE, ROW_TOP_Y, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, WIFI_MATCHING_FRIEND, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_X, WIFI_MATCHING_ANYBODY, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_ACCEPT + WIFI_MATCHING_FRIEND,
    SPRITE_CMD_MOVE_X, WIFI_BATTLE, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_Y, WIFI_MATCHING_FRIEND, ROW_TOP_Y, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, WIFI_MATCHING_ANYBODY, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_ACCEPT + WIFI_MATCHING_ANYBODY,
    SPRITE_CMD_MOVE_X, WIFI_BATTLE, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_X, WIFI_MATCHING_FRIEND, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_Y, WIFI_MATCHING_ANYBODY, ROW_TOP_Y, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_LEAVE,
    SPRITE_CMD_MOVE_X, WIFI_BATTLE, ROW_RIGHT_X, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, WIFI_MATCHING_FRIEND, ROW_RIGHT_X, MOVE_STEPS_OF_8, 4,
    SPRITE_CMD_MOVE_X, WIFI_MATCHING_ANYBODY, ROW_RIGHT_X, MOVE_STEPS_OF_8, 8,
    SPRITE_CMD_STOP,
    SPRITE_CMD_END,
};

/* 0x021300A8 The row LOCAL_TRAINING has two pairs of words, by VAR_TRAINING_RUNS */
s16 gAccessCounterLocalScript[478] = {
    SPRITE_CMD_LABEL, LABEL_COME,
    SPRITE_CMD_MOVE_X, LOCAL_BATTLE, ROW_X, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, LOCAL_MATCHING, ROW_X, MOVE_STEPS_OF_8, 4,
    SPRITE_CMD_MOVE_X, LOCAL_TRADE, ROW_X, MOVE_STEPS_OF_8, 8,
    SPRITE_CMD_MOVE_X, LOCAL_TRAINING, ROW_X, MOVE_STEPS_OF_8, 12,
    SPRITE_CMD_IF, SPRITE_IF_EQUAL, VAR_TRAINING_RUNS, 0,
    SPRITE_CMD_SET_ANIM, LOCAL_TRAINING, ANIM_SEND_TO_TRAINING, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_IF, SPRITE_IF_EQUAL, VAR_TRAINING_RUNS, 1,
    SPRITE_CMD_SET_ANIM, LOCAL_TRAINING, ANIM_END_TRAINING, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_CHOOSE + LOCAL_BATTLE,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_BATTLE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_BATTLE + WITH_CURSOR,
    SPRITE_CMD_SET_ANIM, LOCAL_BATTLE, ANIM_BATTLE + WITH_CURSOR, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_MATCHING,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_MATCHING,
    SPRITE_CMD_SET_ANIM, LOCAL_MATCHING, ANIM_MATCHING, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_TRADE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_TRADE,
    SPRITE_CMD_SET_ANIM, LOCAL_TRADE, ANIM_TRADE, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_TRAINING,
    SPRITE_CMD_IF, SPRITE_IF_EQUAL, VAR_TRAINING_RUNS, 0,
        SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_SEND_TO_TRAINING,
        SPRITE_CMD_SET_ANIM, LOCAL_TRAINING, ANIM_SEND_TO_TRAINING, ANIM_FOREVER, -1, -1,
        SPRITE_CMD_END_IF,
    SPRITE_CMD_ELSE_IF, SPRITE_IF_EQUAL, VAR_TRAINING_RUNS, 1,
        SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_END_TRAINING,
        SPRITE_CMD_SET_ANIM, LOCAL_TRAINING, ANIM_END_TRAINING, ANIM_FOREVER, -1, -1,
        SPRITE_CMD_END_IF,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_CHOOSE + LOCAL_MATCHING,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_BATTLE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_BATTLE,
    SPRITE_CMD_SET_ANIM, LOCAL_BATTLE, ANIM_BATTLE, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_MATCHING,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_MATCHING + WITH_CURSOR,
    SPRITE_CMD_SET_ANIM, LOCAL_MATCHING, ANIM_MATCHING + WITH_CURSOR, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_TRADE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_TRADE,
    SPRITE_CMD_SET_ANIM, LOCAL_TRADE, ANIM_TRADE, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_TRAINING,
    SPRITE_CMD_IF, SPRITE_IF_EQUAL, VAR_TRAINING_RUNS, 0,
        SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_SEND_TO_TRAINING,
        SPRITE_CMD_SET_ANIM, LOCAL_TRAINING, ANIM_SEND_TO_TRAINING, ANIM_FOREVER, -1, -1,
        SPRITE_CMD_END_IF,
    SPRITE_CMD_ELSE_IF, SPRITE_IF_EQUAL, VAR_TRAINING_RUNS, 1,
        SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_END_TRAINING,
        SPRITE_CMD_SET_ANIM, LOCAL_TRAINING, ANIM_END_TRAINING, ANIM_FOREVER, -1, -1,
        SPRITE_CMD_END_IF,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_CHOOSE + LOCAL_TRADE,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_BATTLE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_BATTLE,
    SPRITE_CMD_SET_ANIM, LOCAL_BATTLE, ANIM_BATTLE, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_MATCHING,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_MATCHING,
    SPRITE_CMD_SET_ANIM, LOCAL_MATCHING, ANIM_MATCHING, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_TRADE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_TRADE + WITH_CURSOR,
    SPRITE_CMD_SET_ANIM, LOCAL_TRADE, ANIM_TRADE + WITH_CURSOR, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_TRAINING,
    SPRITE_CMD_IF, SPRITE_IF_EQUAL, VAR_TRAINING_RUNS, 0,
        SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_SEND_TO_TRAINING,
        SPRITE_CMD_SET_ANIM, LOCAL_TRAINING, ANIM_SEND_TO_TRAINING, ANIM_FOREVER, -1, -1,
        SPRITE_CMD_END_IF,
    SPRITE_CMD_ELSE_IF, SPRITE_IF_EQUAL, VAR_TRAINING_RUNS, 1,
        SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_END_TRAINING,
        SPRITE_CMD_SET_ANIM, LOCAL_TRAINING, ANIM_END_TRAINING, ANIM_FOREVER, -1, -1,
        SPRITE_CMD_END_IF,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_CHOOSE + LOCAL_TRAINING,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_BATTLE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_BATTLE,
    SPRITE_CMD_SET_ANIM, LOCAL_BATTLE, ANIM_BATTLE, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_MATCHING,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_MATCHING,
    SPRITE_CMD_SET_ANIM, LOCAL_MATCHING, ANIM_MATCHING, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_TRADE,
    SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_TRADE,
    SPRITE_CMD_SET_ANIM, LOCAL_TRADE, ANIM_TRADE, ANIM_FOREVER, -1, -1,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_GET_ANIM, VAR_ANIM, LOCAL_TRAINING,
    SPRITE_CMD_IF, SPRITE_IF_EQUAL, VAR_TRAINING_RUNS, 0,
        SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_SEND_TO_TRAINING + WITH_CURSOR,
        SPRITE_CMD_SET_ANIM, LOCAL_TRAINING, ANIM_SEND_TO_TRAINING + WITH_CURSOR, ANIM_FOREVER, -1, -1,
        SPRITE_CMD_END_IF,
    SPRITE_CMD_ELSE_IF, SPRITE_IF_EQUAL, VAR_TRAINING_RUNS, 1,
        SPRITE_CMD_IF, SPRITE_IF_NOT_EQUAL, VAR_ANIM, ANIM_END_TRAINING + WITH_CURSOR,
        SPRITE_CMD_SET_ANIM, LOCAL_TRAINING, ANIM_END_TRAINING + WITH_CURSOR, ANIM_FOREVER, -1, -1,
        SPRITE_CMD_END_IF,
    SPRITE_CMD_END_IF,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_ACCEPT + LOCAL_BATTLE,
    SPRITE_CMD_MOVE_Y, LOCAL_BATTLE, ROW_TOP_Y, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, LOCAL_MATCHING, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_X, LOCAL_TRADE, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_X, LOCAL_TRAINING, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_ACCEPT + LOCAL_MATCHING,
    SPRITE_CMD_MOVE_X, LOCAL_BATTLE, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_Y, LOCAL_MATCHING, ROW_TOP_Y, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, LOCAL_TRADE, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_X, LOCAL_TRAINING, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_ACCEPT + LOCAL_TRADE,
    SPRITE_CMD_MOVE_X, LOCAL_BATTLE, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_X, LOCAL_MATCHING, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_Y, LOCAL_TRADE, ROW_TOP_Y, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, LOCAL_TRAINING, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_ACCEPT + LOCAL_TRAINING,
    SPRITE_CMD_MOVE_X, LOCAL_BATTLE, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_X, LOCAL_MATCHING, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_X, LOCAL_TRADE, ROW_RIGHT_X, MOVE_STEPS_OF_16, 0,
    SPRITE_CMD_MOVE_Y, LOCAL_TRAINING, ROW_TOP_Y, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_STOP,

    SPRITE_CMD_LABEL, LABEL_LEAVE,
    SPRITE_CMD_MOVE_X, LOCAL_BATTLE, ROW_RIGHT_X, MOVE_STEPS_OF_8, 0,
    SPRITE_CMD_MOVE_X, LOCAL_MATCHING, ROW_RIGHT_X, MOVE_STEPS_OF_8, 4,
    SPRITE_CMD_MOVE_X, LOCAL_TRADE, ROW_RIGHT_X, MOVE_STEPS_OF_8, 8,
    SPRITE_CMD_MOVE_X, LOCAL_TRAINING, ROW_RIGHT_X, MOVE_STEPS_OF_8, 12,
    SPRITE_CMD_STOP,
    SPRITE_CMD_END,
    SPRITE_CMD_NOTHING,
};

/* 0x021FA8DC number of the task, 0 = not running */
u32 gAccessCounterTask;

/* ---- functions ---- */

/* 0x020E7614 opens the access counter */
void AccessCounter_Start(void)
{
    AccessCounterTask *task;

    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(11);
    Window_SetLayersSub(0, 1);
    task = Task_Create(AccessCounter_Task, 0x110);
    task->onEnd = AccessCounter_OnEnd;
    task->mainSprites = -1;
    task->mainRow = ROW_QUIT;
    task->subSprites = -1;
    task->subRow = ROW_QUIT;
    task->trainingRuns = 0;
    task->helpGraphic = -1;
    task->helpWindow = NO_WINDOW;
    task->helpText = NO_TEXT;
    task->shownText = NO_TEXT;
    task->refusal = NO_TEXT;
    AccessCounter_Init(task);
    gAccessCounterTask = Task_GetId(task);
}

/* 0x020E76A4 has the player left it? */
s32 AccessCounter_IsClosed(void)
{
    return gAccessCounterTask == 0;
}

/* 0x020E76C0 chooses the help text of the last row, sets up dialogs and help window, starts the music */
void AccessCounter_Init(AccessCounterTask *task)
{
    task->state = STATE_START;
    task->trainingRuns = (Digimon_IsAnyInTraining() != 0);
    if (task->trainingRuns == 1) {
        gAccessCounterLocalHelp[LOCAL_TRAINING] = WIRELESS_TEXT_HELP_END_TRAINING;
    } else {
        gAccessCounterLocalHelp[LOCAL_TRAINING] = WIRELESS_TEXT_HELP_SEND_TO_TRAINING;
    }
    LinkDialog_SetStyle(1, 3, 11);
    LinkDialog_SetTextTable(LINK_TEXTS_WIRELESS);
    AccessCounter_OpenHelpLine(task);
    Sound_PlayMusic(MUSIC_MENU);
}

/* 0x020E772C end function of the task */
void AccessCounter_OnEnd(void)
{
    Task_GetCurrent();
    Sound_StopMusic();
    Screen_ClearMain();
    Screen_ClearSub();
    gAccessCounterTask = 0;
}

/* 0x020E7754 is there a Digimon outside the party that is neither in training nor on a quest nor a DigiEgg? */
s32 AccessCounter_HasDigimonToTrade(void)
{
    s32 i;
    s32 count = 0;
    DigimonData *digimon = gSaveData.digimon;

    for (i = 0; i < MAX_DIGIMON; i++, digimon++) {
        if (digimon->id != 0 && Digimon_GetPlace(digimon->id) != DIGIMON_IN_PARTY &&
            (Digimon_GetFlags(digimon) &
             (DIGIMON_GUEST | DIGIMON_AWAY | DIGIMON_QUEST_CLIENT | DIGIMON_MATCHING_EGG)) == 0) {
            count++;
        }
    }
    return count > 0;
}

/* 0x020E77B0 is there one that can go out for training? The same condition. */
s32 AccessCounter_HasDigimonToSend(void)
{
    return AccessCounter_HasDigimonToTrade();
}

/* 0x020E77BC the task: the first menu, the second menu for the connection chosen, then the job. Pen and keys work the same in all
 * three menus: a touch moves the cursor to a row, a touch of the row with the cursor, the OK button or A accept it */
void AccessCounter_Task(void)
{
    AccessCounterTask *task = Task_GetCurrent();
    s32 row;                    /* where the cursor goes */
    s32 back = 0;
    s32 ok = 0;
    s32 touched;                /* x of the pen, then the sprite under it */
    s32 answer;
    s32 y;

    switch (task->state) {
    case STATE_START:
        Font_LoadSub(FONT_00, -1, 15);
        Backdrop_Start(0, 0, 0);
        LinkTitle_Start(7, 7);
        task->mainRow = 0;
        task->subRow = 0;
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_WAIT_FADE_IN;
        break;
    case STATE_WAIT_FADE_IN:
        if (Screen_IsFading(SCREEN_SUB) != 1 && Screen_IsFading(SCREEN_MAIN) != 1) {
            task->state = STATE_MAIN_OPEN;
        }
        break;

    /* the first menu */
    case STATE_MAIN_OPEN:
        if (task->mainRow < 0 || task->mainRow >= MAIN_COUNT) {
            task->mainRow = 0;
        }
        task->mainSprites = SpriteGroup_Create(gAccessCounterMainSprites, MAIN_SPRITE_COUNT, 0, GROUP_SCREEN_SUB);
        SpriteGroup_SetScript(task->mainSprites, gAccessCounterMainScript);
        SpriteGroup_RunLabel(task->mainSprites, LABEL_COME);
        task->state = STATE_MAIN_COMES;
        break;
    case STATE_MAIN_COMES:
        if (SpriteGroup_IsBusy(task->mainSprites, -1, GROUP_BUSY_X) == 1) {
            break;
        }
        task->state = STATE_MAIN;
        SpriteGroup_RunLabel(task->mainSprites, task->mainRow + LABEL_CHOOSE);
        task->helpText = gAccessCounterMainHelp[task->mainRow];
        /* fall through */
    case STATE_MAIN:
        row = task->mainRow;
        if (Touch_IsHeld() != 0) {
            touched = Touch_GetX();
            y = Touch_GetY();
            touched = SpriteGroup_FindAt(task->mainSprites, -1, touched, y);
            if (Touch_IsPressed() != 0) {
                switch (touched) {
                case MAIN_LOCAL:
                    if (row == MAIN_LOCAL && row == task->mainRow) {
                        ok = 1;
                    }
                    break;
                case MAIN_WIFI:
                    if (row == MAIN_WIFI && row == task->mainRow) {
                        ok = 1;
                    }
                    break;
                case MAIN_SPRITE_OK:
                    ok = 1;
                    break;
                case MAIN_SPRITE_BACK:
                    Sound_PlayEffect(SOUND_CONFIRM);
                    back = 1;
                    break;
                }
            }
            if (ok == 0 && back == 0) {
                switch (touched) {
                case MAIN_LOCAL:
                    row = MAIN_LOCAL;
                    break;
                case MAIN_WIFI:
                    row = MAIN_WIFI;
                    break;
                }
            }
        } else if (Keys_RepeatedUntilEnd(KEY_UP, task->mainRow == 0) != 0) {
            row = (task->mainRow + MAIN_COUNT - 1) % MAIN_COUNT;
        } else if (Keys_RepeatedUntilEnd(KEY_DOWN, task->mainRow == MAIN_COUNT - 1) != 0) {
            row = (task->mainRow + MAIN_COUNT + 1) % MAIN_COUNT;
        } else if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            back = 1;
        } else if (Keys_Pressed() & KEY_A) {
            ok = 1;
        }
        if (ok != 0) {
            if (task->mainRow >= MAIN_COUNT) {
                task->mainRow = MAIN_COUNT;
            } else if (task->mainRow <= 0) {
                task->mainRow = 0;
            }
            Sound_PlayEffect(SOUND_CONFIRM);
            SpriteGroup_RunLabel(task->mainSprites, task->mainRow + LABEL_ACCEPT);
            SpriteGroup_Hide(task->mainSprites, MAIN_SPRITE_BACK);
            SpriteGroup_Hide(task->mainSprites, MAIN_SPRITE_OK);
            task->helpText = NO_TEXT;
            task->state = STATE_MAIN_GOES;
        } else if (back != 0) {
            task->helpText = NO_TEXT;
            task->state = STATE_MAIN_ASK_QUIT;
        } else if (row != task->mainRow) {
            Sound_PlayEffect(SOUND_CURSOR);
            SpriteGroup_RunLabel(task->mainSprites, row + LABEL_CHOOSE);
            task->mainRow = row;
            task->helpText = gAccessCounterMainHelp[row];
        }
        break;
    case STATE_MAIN_ASK_QUIT:
        SpriteGroup_Hide(task->mainSprites, MAIN_SPRITE_BACK);
        SpriteGroup_Hide(task->mainSprites, MAIN_SPRITE_OK);
        LinkDialog_Show(WIRELESS_TEXT_ASK_QUIT, ANSWER_NO);
        task->state = STATE_MAIN_ANSWER_QUIT;
        break;
    case STATE_MAIN_ANSWER_QUIT:
        if (LinkDialog_IsMoving() == 1) {
            break;
        }
        answer = LinkDialog_GetAnswer(1);
        if (answer == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        if (answer == ANSWER_NO) {
            SpriteGroup_Show(task->mainSprites, MAIN_SPRITE_BACK);
            SpriteGroup_Show(task->mainSprites, MAIN_SPRITE_OK);
            task->helpText = gAccessCounterMainHelp[task->mainRow];
            task->state = STATE_MAIN;
        } else {
            SpriteGroup_RunLabel(task->mainSprites, LABEL_LEAVE);
            task->mainRow = ROW_QUIT;
            task->state = STATE_MAIN_GOES;
        }
        break;
    case STATE_MAIN_GOES:
        if (SpriteGroup_IsBusy(task->mainSprites, -1, GROUP_BUSY_X | GROUP_BUSY_Y) == 1) {
            break;
        }
        SpriteGroup_Delete(task->mainSprites);
        task->mainSprites = -1;
        switch (task->mainRow) {
        case ROW_QUIT:
        default:
            task->state = STATE_FADE_OUT;
            break;
        case MAIN_LOCAL:
            LinkTitle_ShowConnection(LINK_TITLE_LOCAL);
            task->isLocal = 1;
            task->subRow = 0;
            task->state = STATE_LOCAL_OPEN;
            break;
        case MAIN_WIFI:
            LinkTitle_ShowConnection(LINK_TITLE_WIFI);
            task->isLocal = 0;
            task->subRow = 0;
            task->state = STATE_WIFI_OPEN;
            break;
        }
        break;

    /* the menu for wireless communications */
    case STATE_LOCAL_OPEN:
        if (task->subRow < 0 || task->subRow >= LOCAL_COUNT) {
            task->subRow = 0;
        }
        task->subSprites = SpriteGroup_Create(gAccessCounterLocalSprites, LOCAL_SPRITE_COUNT, 0, GROUP_SCREEN_SUB);
        SpriteGroup_SetScript(task->subSprites, gAccessCounterLocalScript);
        SpriteGroup_SetVar(task->subSprites, VAR_TRAINING_RUNS, task->trainingRuns == 1);
        SpriteGroup_RunLabel(task->subSprites, LABEL_COME);
        task->state = STATE_LOCAL_COMES;
        break;
    case STATE_LOCAL_COMES:
        if (SpriteGroup_IsBusy(task->subSprites, -1, GROUP_BUSY_X) == 1) {
            break;
        }
        task->state = STATE_LOCAL;
        SpriteGroup_RunLabel(task->subSprites, task->subRow + LABEL_CHOOSE);
        task->helpText = gAccessCounterLocalHelp[task->subRow];
        /* fall through */
    case STATE_LOCAL:
        row = task->subRow;
        if (Touch_IsHeld() != 0) {
            touched = Touch_GetX();
            y = Touch_GetY();
            touched = SpriteGroup_FindAt(task->subSprites, -1, touched, y);
            if (Touch_IsPressed() != 0) {
                switch (touched) {
                case LOCAL_BATTLE:
                    if (row == LOCAL_BATTLE && row == task->subRow) {
                        ok = 1;
                    }
                    break;
                case LOCAL_MATCHING:
                    if (row == LOCAL_MATCHING && row == task->subRow) {
                        ok = 1;
                    }
                    break;
                case LOCAL_TRADE:
                    if (row == LOCAL_TRADE && row == task->subRow) {
                        ok = 1;
                    }
                    break;
                case LOCAL_TRAINING:
                    if (row == LOCAL_TRAINING && row == task->subRow) {
                        ok = 1;
                    }
                    break;
                case LOCAL_SPRITE_OK:
                    ok = 1;
                    break;
                case LOCAL_SPRITE_BACK:
                    Sound_PlayEffect(SOUND_CONFIRM);
                    back = 1;
                    break;
                }
            }
            if (ok == 0 && back == 0) {
                switch (touched) {
                case LOCAL_BATTLE:
                    row = LOCAL_BATTLE;
                    break;
                case LOCAL_MATCHING:
                    row = LOCAL_MATCHING;
                    break;
                case LOCAL_TRADE:
                    row = LOCAL_TRADE;
                    break;
                case LOCAL_TRAINING:
                    row = LOCAL_TRAINING;
                    break;
                }
            }
        } else if (Keys_RepeatedUntilEnd(KEY_UP, task->subRow == 0) != 0) {
            row = (task->subRow + LOCAL_COUNT - 1) % LOCAL_COUNT;
        } else if (Keys_RepeatedUntilEnd(KEY_DOWN, task->subRow == LOCAL_COUNT - 1) != 0) {
            row = (task->subRow + LOCAL_COUNT + 1) % LOCAL_COUNT;
        } else if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            back = 1;
        } else if (Keys_Pressed() & KEY_A) {
            ok = 1;
        }
        if (ok != 0) {
            if (task->subRow >= LOCAL_COUNT) {
                task->subRow = LOCAL_COUNT;
            } else if (task->subRow <= 0) {
                task->subRow = 0;
            }
            task->refusal = NO_TEXT;
            if (task->subRow == LOCAL_MATCHING) {
                if (Farm_HasAnyDigimon() == 0) {
                    task->refusal = WIRELESS_TEXT_NO_FARM_DIGIMON;
                }
            } else if (task->subRow == LOCAL_TRADE) {
                if (AccessCounter_HasDigimonToTrade() == 0) {
                    task->refusal = WIRELESS_TEXT_NONE_FOR_TRADE;
                }
            } else if (task->subRow == LOCAL_TRAINING && task->trainingRuns == 0) {
                if (Digimon_CountOwned() == MAX_DIGIMON) {
                    task->refusal = WIRELESS_TEXT_TOO_MANY_DIGIMON;
                } else if (AccessCounter_HasDigimonToSend() == 0) {
                    task->refusal = WIRELESS_TEXT_NONE_FOR_TRAINING;
                }
            }
            if (task->refusal != NO_TEXT) {
                SpriteGroup_Hide(task->subSprites, LOCAL_SPRITE_BACK);
                SpriteGroup_Hide(task->subSprites, LOCAL_SPRITE_OK);
                task->helpText = NO_TEXT;
                task->state = STATE_LOCAL_REFUSE;
                break;
            }
            Sound_PlayEffect(SOUND_CONFIRM);
            SpriteGroup_RunLabel(task->subSprites, task->subRow + LABEL_ACCEPT);
            SpriteGroup_Hide(task->subSprites, LOCAL_SPRITE_BACK);
            SpriteGroup_Hide(task->subSprites, LOCAL_SPRITE_OK);
            task->helpText = NO_TEXT;
            task->state = STATE_LOCAL_GOES;
        } else if (back != 0) {
            LinkTitle_Hide();
            SpriteGroup_RunLabel(task->subSprites, LABEL_LEAVE);
            SpriteGroup_Hide(task->subSprites, LOCAL_SPRITE_BACK);
            SpriteGroup_Hide(task->subSprites, LOCAL_SPRITE_OK);
            task->subRow = ROW_QUIT;
            task->helpText = NO_TEXT;
            task->state = STATE_LOCAL_GOES;
        } else if (row != task->subRow) {
            Sound_PlayEffect(SOUND_CURSOR);
            SpriteGroup_RunLabel(task->subSprites, row + LABEL_CHOOSE);
            task->subRow = row;
            task->helpText = gAccessCounterLocalHelp[row];
        }
        break;
    case STATE_LOCAL_REFUSE:
        Sound_PlayEffect(SOUND_ERROR);
        LinkDialog_Show(task->refusal, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_LOCAL_REFUSED;
        break;
    case STATE_LOCAL_REFUSED:
        if (LinkDialog_GetAnswer(1) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        SpriteGroup_Show(task->subSprites, LOCAL_SPRITE_BACK);
        SpriteGroup_Show(task->subSprites, LOCAL_SPRITE_OK);
        task->helpText = gAccessCounterLocalHelp[task->subRow];
        task->state = STATE_LOCAL;
        break;
    case STATE_LOCAL_GOES:
        if (SpriteGroup_IsBusy(task->subSprites, -1, GROUP_BUSY_X | GROUP_BUSY_Y) == 1) {
            break;
        }
        SpriteGroup_Delete(task->subSprites);
        task->subSprites = -1;
        switch (task->subRow) {
        case ROW_QUIT:
        default:
            task->state = STATE_MAIN_OPEN;
            break;
        case LOCAL_BATTLE:
            LinkTitle_ShowJob(LINK_TITLE_BATTLE);
            task->state = STATE_LOCAL_ASK;
            break;
        case LOCAL_MATCHING:
            LinkTitle_ShowJob(LINK_TITLE_MATCHING);
            task->state = STATE_LOCAL_ASK;
            break;
        case LOCAL_TRADE:
            LinkTitle_ShowJob(LINK_TITLE_TRADE);
            task->state = STATE_LOCAL_ASK;
            break;
        case LOCAL_TRAINING:
            LinkTitle_ShowJob(task->trainingRuns == 0 ? LINK_TITLE_SEND_TO_TRAINING : LINK_TITLE_END_TRAINING);
            task->state = STATE_LOCAL_ASK;
            break;
        }
        break;
    case STATE_LOCAL_ASK:
        LinkDialog_Show(WIRELESS_TEXT_ASK_CORRECT, ANSWER_NO);
        task->state = STATE_LOCAL_ANSWER;
        break;
    case STATE_LOCAL_ANSWER:
        if (LinkDialog_IsMoving() == 1) {
            break;
        }
        answer = LinkDialog_GetAnswer(1);
        if (answer == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        if (answer != ANSWER_NO) {
            task->state = STATE_FADE_OUT;
            break;
        }
        LinkTitle_HideJob();
        task->shownText = NO_TEXT;
        task->state = STATE_LOCAL_OPEN;
        break;

    /* the menu for Nintendo WFC */
    case STATE_WIFI_OPEN:
        if (task->subRow < 0 || task->subRow >= WIFI_COUNT) {
            task->subRow = 0;
        }
        task->subSprites = SpriteGroup_Create(gAccessCounterWifiSprites, WIFI_SPRITE_COUNT, 0, GROUP_SCREEN_SUB);
        SpriteGroup_SetScript(task->subSprites, gAccessCounterWifiScript);
        SpriteGroup_RunLabel(task->subSprites, LABEL_COME);
        task->state = STATE_WIFI_COMES;
        break;
    case STATE_WIFI_COMES:
        if (SpriteGroup_IsBusy(task->subSprites, -1, GROUP_BUSY_X) == 1) {
            break;
        }
        task->state = STATE_WIFI;
        SpriteGroup_RunLabel(task->subSprites, task->subRow + LABEL_CHOOSE);
        task->helpText = gAccessCounterWifiHelp[task->subRow];
        /* fall through */
    case STATE_WIFI:
        row = task->subRow;
        if (Touch_IsHeld() != 0) {
            touched = Touch_GetX();
            y = Touch_GetY();
            touched = SpriteGroup_FindAt(task->subSprites, -1, touched, y);
            if (Touch_IsPressed() != 0) {
                switch (touched) {
                case WIFI_BATTLE:
                    if (row == WIFI_BATTLE && row == task->subRow) {
                        ok = 1;
                    }
                    break;
                case WIFI_MATCHING_FRIEND:
                    if (row == WIFI_MATCHING_FRIEND && row == task->subRow) {
                        ok = 1;
                    }
                    break;
                case WIFI_MATCHING_ANYBODY:
                    if (row == WIFI_MATCHING_ANYBODY && row == task->subRow) {
                        ok = 1;
                    }
                    break;
                case WIFI_SPRITE_OK:
                    ok = 1;
                    break;
                case WIFI_SPRITE_BACK:
                    Sound_PlayEffect(SOUND_CONFIRM);
                    back = 1;
                    break;
                }
            }
            if (ok == 0 && back == 0) {
                switch (touched) {
                case WIFI_BATTLE:
                    row = WIFI_BATTLE;
                    break;
                case WIFI_MATCHING_FRIEND:
                    row = WIFI_MATCHING_FRIEND;
                    break;
                case WIFI_MATCHING_ANYBODY:
                    row = WIFI_MATCHING_ANYBODY;
                    break;
                }
            }
        } else if (Keys_RepeatedUntilEnd(KEY_UP, task->subRow == 0) != 0) {
            row = (task->subRow + WIFI_COUNT - 1) % WIFI_COUNT;
        } else if (Keys_RepeatedUntilEnd(KEY_DOWN, task->subRow == WIFI_COUNT - 1) != 0) {
            row = (task->subRow + WIFI_COUNT + 1) % WIFI_COUNT;
        } else if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            back = 1;
        } else if (Keys_Pressed() & KEY_A) {
            ok = 1;
        }
        if (ok != 0) {
            if (task->subRow >= WIFI_COUNT) {
                task->subRow = WIFI_COUNT;
            } else if (task->subRow <= 0) {
                task->subRow = 0;
            }
            task->refusal = NO_TEXT;
            if (task->subRow != WIFI_BATTLE && Farm_HasAnyDigimon() == 0) {
                task->refusal = WIRELESS_TEXT_NO_FARM_DIGIMON;
            }
            if (task->refusal != NO_TEXT) {
                SpriteGroup_Hide(task->subSprites, WIFI_SPRITE_BACK);
                SpriteGroup_Hide(task->subSprites, WIFI_SPRITE_OK);
                task->helpText = NO_TEXT;
                task->state = STATE_WIFI_REFUSE;
                break;
            }
            Sound_PlayEffect(SOUND_CONFIRM);
            SpriteGroup_RunLabel(task->subSprites, task->subRow + LABEL_ACCEPT);
            SpriteGroup_Hide(task->subSprites, WIFI_SPRITE_BACK);
            SpriteGroup_Hide(task->subSprites, WIFI_SPRITE_OK);
            task->helpText = NO_TEXT;
            task->state = STATE_WIFI_GOES;
        } else if (back != 0) {
            LinkTitle_Hide();
            SpriteGroup_RunLabel(task->subSprites, LABEL_LEAVE);
            SpriteGroup_Hide(task->subSprites, WIFI_SPRITE_BACK);
            SpriteGroup_Hide(task->subSprites, WIFI_SPRITE_OK);
            task->subRow = ROW_QUIT;
            task->helpText = NO_TEXT;
            task->state = STATE_WIFI_GOES;
        } else if (row != task->subRow) {
            Sound_PlayEffect(SOUND_CURSOR);
            SpriteGroup_RunLabel(task->subSprites, row + LABEL_CHOOSE);
            task->subRow = row;
            task->helpText = gAccessCounterWifiHelp[row];
        }
        break;
    case STATE_WIFI_REFUSE:
        Sound_PlayEffect(SOUND_ERROR);
        LinkDialog_Show(task->refusal, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_WIFI_REFUSED;
        break;
    case STATE_WIFI_REFUSED:
        if (LinkDialog_GetAnswer(1) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        /* A mistake of the original: it shows the sprites 4 and 5 as in the other menu, though this one has its buttons in 3 and 4,
         * so the back button stays hidden */
        SpriteGroup_Show(task->subSprites, LOCAL_SPRITE_BACK);
        SpriteGroup_Show(task->subSprites, LOCAL_SPRITE_OK);
        task->helpText = gAccessCounterWifiHelp[task->subRow];
        task->state = STATE_WIFI;
        break;
    case STATE_WIFI_GOES:
        if (SpriteGroup_IsBusy(task->subSprites, -1, GROUP_BUSY_X | GROUP_BUSY_Y) == 1) {
            break;
        }
        SpriteGroup_Delete(task->subSprites);
        task->subSprites = -1;
        switch (task->subRow) {
        case ROW_QUIT:
        default:
            task->state = STATE_MAIN_OPEN;
            break;
        case WIFI_BATTLE:
            LinkTitle_ShowJob(LINK_TITLE_WIFI_BATTLE);
            task->state = STATE_WIFI_ASK;
            break;
        case WIFI_MATCHING_FRIEND:
            LinkTitle_ShowJob(LINK_TITLE_MATCHING_FRIEND);
            task->state = STATE_WIFI_ASK;
            break;
        case WIFI_MATCHING_ANYBODY:
            LinkTitle_ShowJob(LINK_TITLE_MATCHING_ANYBODY);
            task->state = STATE_WIFI_ASK;
            break;
        }
        break;
    case STATE_WIFI_ASK:
        LinkDialog_Show(WIRELESS_TEXT_ASK_CORRECT, ANSWER_NO);
        task->state = STATE_WIFI_ANSWER;
        break;
    case STATE_WIFI_ANSWER:
        if (LinkDialog_IsMoving() == 1) {
            break;
        }
        answer = LinkDialog_GetAnswer(1);
        if (answer == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        if (answer != ANSWER_NO) {
            task->state = STATE_FADE_OUT;
            break;
        }
        LinkTitle_HideJob();
        task->shownText = NO_TEXT;
        task->state = STATE_WIFI_OPEN;
        break;

    /* everything is chosen, or the player quits */
    case STATE_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_WAIT_FADE_OUT;
        break;
    case STATE_WAIT_FADE_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            break;
        }
        LinkTitle_Stop();
        Backdrop_Stop();
        task->state = STATE_FREE;
        break;
    case STATE_FREE:
        if (Backdrop_IsOver() == 0 || LinkTitle_IsOver() == 0) {
            break;
        }
        AccessCounter_FreePanels(task);
        Font_ReleaseSub(FONT_00);
        if (task->mainRow != ROW_QUIT) {
            task->state = STATE_START_JOB;
        } else {
            task->state = STATE_END;
        }
        break;
    case STATE_START_JOB:
        task->job = LINK_JOB_FRIEND_CODES;     /* no menu here leads to it */
        task->partner = LINK_WITH_NEARBY;
        if (task->isLocal == 1) {
            if (task->subRow == LOCAL_BATTLE) {
                task->job = LINK_JOB_BATTLE;
                task->partner = LINK_WITH_NEARBY;
            } else if (task->subRow == LOCAL_MATCHING) {
                task->job = LINK_JOB_MATCHING;
                task->partner = LINK_WITH_NEARBY;
            } else if (task->subRow == LOCAL_TRADE) {
                task->job = LINK_JOB_TRADE;
                task->partner = LINK_WITH_NEARBY;
            } else if (task->subRow == LOCAL_TRAINING) {
                task->job = task->trainingRuns == 0 ? LINK_JOB_SEND_TO_TRAINING : LINK_JOB_END_TRAINING;
                task->partner = LINK_WITH_NEARBY;
            }
        } else {
            if (task->subRow == WIFI_BATTLE) {
                task->job = LINK_JOB_BATTLE;
                task->partner = LINK_WITH_FRIEND;
            } else if (task->subRow == WIFI_MATCHING_FRIEND) {
                task->job = LINK_JOB_MATCHING;
                task->partner = LINK_WITH_FRIEND;
            } else if (task->subRow == WIFI_MATCHING_ANYBODY) {
                task->job = LINK_JOB_MATCHING;
                task->partner = LINK_WITH_ANYBODY;
            }
        }
        LinkJob_Start(task->job, task->partner);
        task->state = STATE_JOB;
        break;
    case STATE_JOB:
        if (LinkJob_IsOver() != 0) {
            task->state = STATE_END;
        }
        break;
    case STATE_END:
        Task_End(Task_GetCurrent());
        break;
    }

    /* the help window follows helpText */
    if (task->helpWindow == NO_WINDOW || task->helpText == task->shownText) {
        return;
    }
    Window_FillText(task->helpWindow, 1, 2, 30, 2, WINDOW_FILL);
    if (task->helpText >= 0) {
        Window_DrawText(task->helpWindow, 1, 2, 30, 2, Wireless_GetText(task->helpText), 0, FONT_00,
                        DRAW_WHITE | DRAW_CENTERED);
    }
    Window_Redraw(task->helpWindow);
    task->shownText = task->helpText;
}
