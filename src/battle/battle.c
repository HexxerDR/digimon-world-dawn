/* Overlay 2, file 02227E20: the battle task, 132 functions 0x02227E20-0x022483E0. Needs -ipa file: the ROM reaches the own data
 * through the start of its section.
 * Battle_Task runs the battle, one step per frame; BattleTask.state says where it stands. What a command does is worked out in
 * battle_action.c, what the enemies do is chosen in enemy_ai.c.
 * Prefixes: Battle_ and BattleUnit_ rules and data; BattleVideo_, BattleSubScreen_, BattleCamera_, PanelBars_ the two screens;
 * TurnCard_ the cards of the turn order; BattleStats_, FrontPanel_ HP and MP on the screen; BattleLink_ the wireless battle;
 * CommandMenu_ the menus of the player; MoveInfo_, TargetFrame_, TargetGauge_, NeighborBonuses_, YesNoWindows_ what they show;
 * BattleScript_ the list of what the display does after a command; FormationChange_ the reserve comes in when the front has fallen;
 * BattleEnd_ and LinkBattleEnd_ the results.
 * Names read from the code; a name that is not proven has "guess" in its comment. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/battle.h"
#include "shared/battle_work.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

typedef struct XY {
    s16 x;
    s16 y;
} XY;

/* what Font_GetMain gives: the Graphic of windows.c, only the members used here */
typedef struct FontWidth {
    u8 pad0[2];
    u16 id;             /* 0x02: guess, by its use in TextListSetup.font */
    u8 pad4[0xa];
    u16 width;          /* 0x0e: of a letter, pixels */
} FontWidth;

/* BattleTask.state */
enum {
    BATTLE_STATE_INIT = 0,
    BATTLE_STATE_OPENING = 1,
    BATTLE_STATE_SEED_RANDOM = 2,
    BATTLE_STATE_BUFFS = 3,             /* a turn begins here */
    BATTLE_STATE_AILMENTS = 4,
    BATTLE_STATE_COMMAND = 5,           /* the player chooses */
    BATTLE_STATE_SEND_COMMAND = 6,      /* waits until the partner has it */
    BATTLE_STATE_GET_COMMAND = 7,       /* the partner chooses */
    BATTLE_STATE_ENEMY_COMMAND = 8,
    BATTLE_STATE_PARTNER_MOVES = 9,     /* shows the new place of a unit of the partner */
    BATTLE_STATE_WAIT_PARTNER_SHOWN = 10,       /* the partner does the same with ours */
    BATTLE_STATE_RESOLVE = 11,
    BATTLE_STATE_WRITE_SCRIPT = 12,
    BATTLE_STATE_RUN_SCRIPT = 13,
    BATTLE_STATE_FORMATION = 14,        /* the front has fallen: the reserve comes in */
    BATTLE_STATE_NEXT_TURN = 15,
    BATTLE_STATE_END = 16,
    BATTLE_STATE_LINK_END = 17,
    BATTLE_STATE_CLOSE = 18,
    BATTLE_STATE_BROKEN_OFF = 19,       /* the connection was lost */
    BATTLE_STATE_TEST = 20              /* choice of an encounter, only when started with isTest */
};

/* BattleTask.toSend. The number that goes over the air, and so the one in BattleTask.received of the partner, is another one from
   LINK_SEND_SHOWN on */
enum {
    LINK_SEND_NOTHING = 0,
    LINK_SEND_RANDOM_TABLE = 1,         /* arrives as 1 */
    LINK_SEND_COMMAND = 2,              /* arrives as 2 */
    LINK_SEND_REMATCH_ANSWER = 3,       /* arrives as 3 */
    LINK_SEND_SHOWN = 4,                /* arrives as 4: the change of place has been shown */
    LINK_SEND_READY = 5,                /* arrives as 8 */
    LINK_SEND_GOT_TABLE = 6,            /* arrives as 5 */
    LINK_SEND_GOT_COMMAND = 7,          /* arrives as 6 */
    LINK_SEND_GOT_SHOWN = 8             /* arrives as 7 */
};

/* gBattleLinkMessage and BattleTask.received */
enum {
    LINK_GOT_NOTHING = 0,
    LINK_GOT_RANDOM_TABLE = 1,
    LINK_GOT_COMMAND = 2,
    LINK_GOT_REMATCH_ANSWER = 3,
    LINK_GOT_SHOWN = 4,
    LINK_GOT_TABLE_ANSWER = 5,          /* the partner has the random table */
    LINK_GOT_COMMAND_ANSWER = 6,
    LINK_GOT_SHOWN_ANSWER = 7,
    LINK_GOT_READY = 8                  /* sets BattleTask.partnerReady instead of received */
};

/* BattleTask.step in Battle_PlayOpening, the main screen. From OPENING_AIMS to OPENING_NEXT_ENEMY once for each picture of an enemy */
enum {
    OPENING_FADES_IN = 0,
    OPENING_SEEN = 1,
    OPENING_SCAN_STARTS = 2,
    OPENING_FRAME_OPENS = 3,            /* the frame of the scan, from the middle */
    OPENING_AIMS = 4,
    OPENING_SCANS = 5,                  /* the picture flashes, name and three digits come in */
    OPENING_DIGITS_ROLL = 6,            /* ... and at the end show the scan percentage */
    OPENING_NEXT_ENEMY = 7,             /* the camera goes on */
    OPENING_CAMERA_MOVES = 8,
    OPENING_FRAME_CLOSES = 9,
    OPENING_FIRST_TURN = 10,
    OPENING_LAST_FRAMES = 11,
    OPENING_WAITS_FOR_SUB = 12
};

/* BattleTask.subStep in Battle_PlayOpening, the sub screen */
enum {
    OPENING_SUB_TURNS_IN = 0,           /* the picture of BG3 */
    OPENING_SUB_STANDS = 1,
    OPENING_SUB_FOLDS_BG0 = 2,          /* the other pictures fold away */
    OPENING_SUB_FOLDS_BG1 = 3,
    OPENING_SUB_TURNS_OUT = 4,
    OPENING_SUB_WAITS_FOR_SCAN = 5,
    OPENING_SUB_CARDS_FALL = 6,         /* those of the first five turns */
    OPENING_SUB_FIRST_CARD = 7,         /* the first one goes on down; the background folds open */
    OPENING_SUB_CARD_ARRIVES = 8,       /* it comes in on the main screen, and the five turns after it get the cards */
    OPENING_SUB_DONE = 9
};

/* Battle.cameraMode */
enum {
    CAMERA_SWAYS = 0,                   /* slowly from one edge to the other */
    CAMERA_FREE = 1,                    /* pen or cross */
    CAMERA_MOVES = 2,                   /* for cameraFrames frames, then it stands */
    CAMERA_STANDS = 3
};

/* Battle.barsAction */
enum {
    BARS_STAND = 0,
    BARS_OPEN = 1,
    BARS_CLOSE = 2
};

/* Battle.barsKind: which bars with panels come in, see PanelBars_Update */
enum {
    BARS_OWN = 0,
    BARS_OWN_AND_ENEMIES = 1,
    BARS_OWN_AND_RESERVE = 2,           /* closing takes away only the bar of the reserve */
    BARS_CLOSE_OWN_AND_RESERVE = 3,     /* only for closing: both bars */
    BARS_ENEMIES = 4,
    BARS_OWN_AND_ENEMIES_BEHIND = 5,    /* as 1, but the own panels have priority 1 and stand a tile lower */
    BARS_ALL_OWN = 6                    /* as 2, but closing takes away both bars */
};

/* Battle.cardsChange */
enum {
    CARDS_STAY = 0,
    CARDS_REBUILD = 1,                  /* the speed of a unit or the formation has changed */
    CARDS_REMOVE_FALLEN = 2
};

/* Battle.patternState: the two moving patterns of the sub screen */
enum {
    PATTERN_MOVES = 0,
    PATTERN_AT_START = 1,
    PATTERN_OFF = 2
};

/* TurnCard.flags; the panels of battle_panels.c have the same ones */
enum {
    CARD_USED = 1,
    CARD_MOVING = 2,
    CARD_DELETE_AT_END = 4,             /* of the movement */
    CARD_NO_LEVEL = 8,                  /* until the end of the movement the name and the level are not moved along */
    CARD_DRAWN = 0x10,                  /* drawn in this frame, so the parts need no update */
    CARD_CHANGED = 0x20,
    CARD_ENEMY = 0x80                   /* no MP gauge */
};

/* TurnCard.pos */
enum {
    CARD_FRAME = 0,
    CARD_HP_NUMBER = 1,
    CARD_HP = 2,
    CARD_MP_NUMBER = 3,
    CARD_MP = 4,
    CARD_ICON = 5,
    CARD_FACE = 6,
    CARD_LEVEL = 7,
    CARD_NAME = 8,
    CARD_PARTS = 9
};

/* FrontPanel.flags */
enum {
    FRONT_PANEL_LOADED = 1,             /* texts and gauges are prepared; FrontPanels_Show takes it away */
    FRONT_PANEL_SHOWN = 2
};

/* First parameter of TurnCard_MoveCurrent and TurnCard_MoveNext: what happens at the end of the movement */
enum {
    CARD_MOVE_AND_STAY = 0,
    CARD_MOVE_AND_DELETE = 1,
    CARD_MOVE_WITHOUT_LEVEL = 2
};

/* Queued sprites of the battle. Those of the sub screen begin with 0x80 */
enum {
    SPRITE_CURSOR = 0,                  /* beside the line of the move menu and the item menu */
    SPRITE_CARD_FRAME = 1,
    SPRITE_CARD_FACE = 2,
    SPRITE_CARD_ICON = 3,
    SPRITE_CARD_LEVEL = 4,              /* the letters "Lv" */
    SPRITE_CARD_BACK = 0x1d,            /* an orange plate; goes with the card of the unit whose turn it is */
    SPRITE_MENU_TITLE = 0x1e,
    SPRITE_MENU_COMMANDS = 0x1f,        /* five, MENU_ATTACK to MENU_FLEE */
    SPRITE_OK_BUTTON = 0x24,
    SPRITE_BACK_BUTTON = 0x25,
    SPRITE_RESERVE_BUTTON = 0x26,       /* to the swap with the reserve, as the key X */
    SPRITE_LIST_BACK = 0x27,            /* behind the lines of the move menu and the item menu */
    SPRITE_INFO_BACK = 0x28,            /* beside it, behind cost, power and range */
    SPRITE_ARROW_UP = 0x29,             /* there are more lines above */
    SPRITE_ARROW_DOWN = 0x2a,
    SPRITE_MESSAGE = 0x2b,
    SPRITE_NUMBERS = 0x2c,              /* four groups of five */
    /* the next four begin at the same place; they never stand at the same time as numbers */
    SPRITE_ITEM_ICONS = 0x2c,           /* three */
    SPRITE_INFO_LABELS = 0x2c,          /* two */
    SPRITE_NEIGHBOR_BONUSES = 0x2c,     /* four */
    SPRITE_TARGET_GAUGES = 0x2c,        /* one for each enemy */
    SPRITE_SCAN_FRAME = 0x31,           /* two */
    SPRITE_SCAN_TITLE = 0x33,
    SPRITE_SCAN_PERCENT = 0x34,
    SPRITE_NEXT_TITLE = 0x80,           /* "NEXT DIGIMON", over the cards of the next turns */
    SPRITE_NEXT_FRAMES = 0x81,          /* five */
    SPRITE_NEXT_FACES = 0x86,
    SPRITE_NEXT_ICONS = 0x8b,
    SPRITE_ENEMY_ICONS = 0x90,          /* by unit - BATTLE_FIRST_ENEMY */
    SPRITE_FRONT_FRAMES = 0x95,         /* three */
    SPRITE_FRONT_ICONS = 0x98,
    SPRITE_MOVE_INFO = 0x9b,            /* four; 0xa7 behind the elements goes with them */
    SPRITE_ELEMENTS = 0x9f,             /* eight, by ELEMENT_... */
    SPRITE_MOVE_INFO_BACK = 0xa7,
    SPRITE_SUB_END = 0xa8,
    NO_SPRITE = 0xff
};

/* Images of these sprites, first parameter of QueuedSprite_Create. Those of the main menu and the buttons have the bright form behind the
   normal one */
enum {
    BATTLE_IMAGE_MENU_TITLE = 0x06,
    BATTLE_IMAGE_ATTACK = 0x08,
    BATTLE_IMAGE_RESERVE = 0x0a,
    BATTLE_IMAGE_ITEM = 0x0c,
    BATTLE_IMAGE_FLEE = 0x0e,
    BATTLE_IMAGE_OK = 0x10,
    BATTLE_IMAGE_BACK = 0x12,
    BATTLE_IMAGE_PLACE = 0x14,
    BATTLE_IMAGE_FINISH = 0x16,         /* the OK button of FormationChange_Run */
    BATTLE_IMAGE_GUARD = 0x18,
    BATTLE_IMAGE_CURSOR = 0x1a,
    BATTLE_IMAGE_ARROW_UP = 0x1c,
    BATTLE_IMAGE_ARROW_DOWN = 0x1e,
    BATTLE_IMAGE_DIGITS = 0x20,         /* damage, by animation */
    BATTLE_IMAGE_HEALED_DIGITS = 0x22,
    BATTLE_IMAGE_TARGET_GAUGE = 0x24,
    BATTLE_IMAGE_CARD_BACK = 0x26,
    BATTLE_IMAGE_OWN_CARD = 0x28,       /* the unit whose turn it is */
    BATTLE_IMAGE_ENEMY_CARD = 0x2a,
    BATTLE_IMAGE_NEXT_OWN_CARD = 0x2c,
    BATTLE_IMAGE_NEXT_ENEMY_CARD = 0x2e,
    BATTLE_IMAGE_NEXT_TITLE = 0x3c,
    BATTLE_IMAGE_MOVES_BACK = 0x40,
    BATTLE_IMAGE_INFO_BACK = 0x42,
    BATTLE_IMAGE_ITEMS_BACK = 0x44,
    BATTLE_IMAGE_MESSAGE = 0x46,
    BATTLE_IMAGE_SYSTEM_MESSAGE = 0x48, /* won, lost, fled ... and the change of the formation */
    BATTLE_IMAGE_LEVEL_UP = 0x84,
    BATTLE_IMAGE_LABEL_LOWER = 0x8e,
    BATTLE_IMAGE_LABEL_UPPER = 0x90,
    BATTLE_IMAGE_ELEMENT = 0x91,
    BATTLE_IMAGE_RESULT_OK = 0x95,
    BATTLE_IMAGE_RESULT_FRAME = 0x96,
    BATTLE_IMAGE_RESULT_TITLES = 0x97,
    BATTLE_IMAGE_SCAN = 0xa0,
    BATTLE_IMAGE_LEVEL_ARROW = 0x167,
    BATTLE_IMAGE_COST = 0x18b,
    BATTLE_IMAGE_POWER = 0x18c,
    BATTLE_IMAGE_RANGE = 0x18d,
    BATTLE_IMAGE_LINK_OK = 0x21d
};

/* Planes for BattleVideo_SetBlendMain and its Sub partner */
enum {
    PLANE_BG0 = 1,
    PLANE_BG1 = 2,
    PLANE_BG2 = 4,
    PLANE_BG3 = 8,
    PLANE_SPRITES = 0x10,
    PLANE_BACK_COLOR = 0x20
};

enum {
    TURNS = 200,                        /* length of Battle.turns */
    NEXT_CARDS = 5,
    TURN_CARD_SIZE = 0x220,             /* sizeof(TurnCard); that itself is unsigned and gives other bytes */
    RANDOM_VALUES = 30,
    BATTLE_ITEM_KINDS = 57,
    BATTLE_SOUNDS = 10,
    FRONT_UNITS = 3,                    /* places of Battle.formation that fight; the other three are the reserve */
    SIDE_UNITS = 6,
    NO_UNIT = -1,
    NO_SOUND = -1,
    MESSAGE_MOVE_NAME = 0x47,           /* Battle_ShowMessage: the second parameter is a move */
    BATTLE_WORDS = 10000,               /* BattleNumber_Create: from here on the value is one of the 37 words */
    ANIM_FIRST_AILMENT = 9,             /* of the icon on a card; before it come the families */
    GAUGE_FRAMES = 30,
    TEST_ENCOUNTERS = 376,
    TEST_ITEM = 133,                    /* in the bag of a test battle */
    ITEM_NOT_IN_BATTLE_A = 131,         /* these two stacks of the bag are not taken along */
    ITEM_NOT_IN_BATTLE_B = 132,
    ENEMIES = 5,                        /* of a battle, at most; Battle.formation has six places for them */
    MUSIC_TEST = 0x10,
    MUSIC_LOST = 0x22,
    PIXEL = 0x10000,                    /* 16.16 */
    NO_TOUCH = 0xffff,                  /* in a place of the pen */
    FULL_SCALE = 0x100,                 /* Background_RotateScaleSub: natural size */
    OPENING_SCALE = 0x500,              /* the turning picture of the opening begins with it */
    EFFECT_SCAN = 0x3f0,                /* EffectScript_Play */
    ANIM_NO_DIGIT = 13,                 /* of BATTLE_IMAGE_DIGITS */
    SOUND_OPENING = 0x24,
    SOUND_DIGITS_ROLL = 0x29,
    SOUND_DIGITS_STOP = 0x2a,
    OWN_BAR_PALETTE = 11,               /* PanelBars_Update */
    OTHER_BAR_PALETTE = 12,             /* bars of the reserve and the enemies, when they stand beside the own one */
    BAR_TILES_LOADED = 1,               /* Battle.barsLoaded */
    RESERVE_BAR_TILES_LOADED = 2,
    QUEUED_SPRITE_SHOWN = 2,            /* QueuedSprite.flags */
    CAMERA_BATTLE_Y = 60,               /* height at which the camera sees the enemies */
    PALETTE_ROW = 16,                   /* colours */
    NO_PICTURE = 0xffff,                /* Species_GetBattleSprite */
    SPECIES_NO_SHADOW = 517,
    LINK_COMMAND_SIZE = 14,             /* bytes of Battle.cmd that go over the air */
    LINK_FRIENDSHIP = 100,              /* of all units of a wireless battle */
    UNIT_MOVES = 7,                     /* UnitCore.moves, DigimonData.moves */
    LEARNED_MOVES = 4,                  /* the first ones count from a level on */
    ENEMY_MOVES = 5,
    TURN_TIME = 200000                  /* divided by the speed: the time from one turn to the next */
};

/* The script for the display */
enum {
    ACTION_TARGETS = 5,                 /* BattleResult.targets, .hits: picks of a move of several hits */
    HITS_PER_TARGET = 12,               /* BattleResult.hits */
    COUNTER_UNITS = 6,                  /* BattleResult.counterUnits */
    ENEMY_PLACES = 6,                   /* Battle.animatedEnemies, .fallingEnemies, .returningEnemies; -1 = free */
    NUMBER_SPRITES = 5,                 /* at most, for one number or word */
    FULL_LIGHT = 31                     /* of a colour part, for SCRIPT_FLASH */
};

/* BattleMenus.command: the lines of the command menu. Bit 1 << command of gLockedBattleCommands locks one */
enum {
    MENU_ATTACK = 0,                    /* the moves of the unit */
    MENU_PLACE = 1,                     /* to another column, or swap with the reserve */
    MENU_ITEM = 2,
    MENU_GUARD = 3,
    MENU_FLEE = 4,
    MENU_COMMANDS = 5
};

/* What the player has done in this frame of a menu */
enum {
    PLAYER_WAITS = 0,
    PLAYER_CONFIRMS = 1,                /* A, L, the OK button or a tap on what is already chosen */
    PLAYER_GOES_BACK = 2,               /* B or the back button */
    PLAYER_WANTS_RESERVE = 3,           /* X or the button for the swap, only while choosing a column */
    PLAYER_FINISHES = 4                 /* X or the OK button, only in FormationChange_Run */
};

/* BattleTask.step in CommandMenu_Run. While Battle.menuFrames runs down a step waits for its sprites and bars */
enum {
    MENU_STEP_OPEN = 0,
    MENU_STEP_SLIDES_IN = 1,
    MENU_STEP_COMMANDS = 2,             /* the player chooses one of the five commands */
    MENU_STEP_MOVES = 3,                /* ... a move */
    MENU_STEP_TARGET_OPEN = 4,
    MENU_STEP_TARGET = 5,               /* ... the target of a move or an item */
    MENU_STEP_LIST_CLOSED = 6,          /* back to MENU_STEP_COMMANDS */
    MENU_STEP_TARGET_TO_MOVES = 7,
    MENU_STEP_MOVES_BACK = 8,
    MENU_STEP_TARGET_DONE = 9,
    MENU_STEP_PLACE_OPEN = 10,
    MENU_STEP_PLACE = 11,               /* ... a free column */
    MENU_STEP_PLACE_RAISED = 12,        /* the panel of the unit is lifted ... */
    MENU_STEP_PLACE_ACROSS = 13,        /* ... goes to its new column ... */
    MENU_STEP_PLACE_LOWERED = 14,       /* ... and is put down */
    MENU_STEP_PLACE_CARDS = 15,         /* waits until the cards of the next turns are right again */
    MENU_STEP_RESERVE_OPEN = 16,
    MENU_STEP_RESERVE_OPEN_BARS = 17,
    MENU_STEP_RESERVE_FRONT = 18,       /* ... the unit of the front that goes out */
    MENU_STEP_RESERVE_BACK_START = 19,
    MENU_STEP_RESERVE_BACK = 20,        /* ... the unit of the reserve that comes in */
    MENU_STEP_RESERVE_ACROSS = 21,
    MENU_STEP_RESERVE_ASK = 22,         /* the question, with Yes and No */
    MENU_STEP_RESERVE_ASK_OPEN = 23,
    MENU_STEP_RESERVE_ASK_OPENED = 24,
    MENU_STEP_RESERVE_ANSWER = 25,
    MENU_STEP_RESERVE_ANSWERED = 26,
    MENU_STEP_RESERVE_UNDO_ACROSS = 27, /* No: the two panels go back */
    MENU_STEP_RESERVE_UNDONE = 28,
    MENU_STEP_PLACE_CLOSE = 29,
    MENU_STEP_PLACE_TO_COMMANDS = 30,
    MENU_STEP_RESERVE_CLOSE = 31,
    MENU_STEP_RESERVE_TO_PLACE = 32,
    MENU_STEP_RESERVE_DONE = 33,        /* Yes: the turn is used up */
    MENU_STEP_ITEMS_OPEN = 34,
    MENU_STEP_ITEMS = 35,               /* ... an item */
    MENU_STEP_TARGET_TO_ITEMS = 36,
    MENU_STEP_ITEMS_BACK = 37,
    MENU_STEP_ITEMS_CLOSED = 38,
    MENU_STEP_FLEE = 39,
    MENU_STEP_GUARD_OPEN = 40,
    MENU_STEP_GUARD = 41,               /* ... the columns to be guarded */
    MENU_STEP_GUARD_CLOSE = 42,
    MENU_STEP_GUARD_TO_COMMANDS = 43,
    MENU_STEP_GUARD_DONE = 44,
    MENU_STEP_GUARD_FINISH = 45,
    MENU_STEP_BLINK = 46,               /* the chosen sprite blinks, then BattleTask.nextStep */
    MENU_STEP_FINISH = 47               /* the command stands in Battle.cmd */
};

/* Battle.targetFrameMode */
enum {
    TARGET_RANGE_FIXED = 0,             /* blue frame, the player can not shift it */
    TARGET_RANGE_SHIFTS = 1,            /* red frame */
    TARGET_RANGE_NONE = 2               /* no target is being chosen */
};

/* Battle.yesNoAnswer, 0 = not answered yet. Not the numbers of ANSWER_YES and ANSWER_NO */
enum {
    YES_CHOSEN = 1,
    NO_CHOSEN = 2
};

enum {
    MENU_ROWS = 3,                      /* lines of a list on screen */
    TEXT_LINES = 24,                    /* Battle.texts: from here on those of these lines */
    TEXT_SIZE = 0x28,                   /* sizeof(BattleText); that word itself, or &texts[j + TEXT_LINES], gives other bytes */
    TARGETING_PICKS = 0x700,            /* in BattleMoveSlot.targeting: how often a target is chosen */
    BLINK_FRAMES = 12,
    BLINK_COLORS = 0x9E0,               /* the palette row a button blinks with */
    OWN_UNITS = 6,                      /* Battle.formationList: first the front, then the reserve */
    BATTLE_TEXTS = 56,                  /* Battle.texts */
    RESULT_TEXTS = 18,                  /* first text of the rewards in Battle.texts, behind three for each own unit */
    QUEUED_SPRITES = 256,               /* numbers a queued sprite can have */
    HIT_CARD_COLORS = 0x980,           /* the palette row of cards whose unit would be hit */
    BLINK_DOWN = 0x80                   /* in blinkUp, blinkDown and targetPulse: it is on its way back */
};

/* YesNoWindow.mode; 0 = stands still */
enum {
    WINDOW_OPENS = 1,
    WINDOW_CLOSES = 2
};

/* TargetGauge.active */
enum {
    TARGET_GAUGE_SHOWN = 1,
    TARGET_GAUGE_NEW = 2                /* made in this frame, stands right already */
};

/* BattleTask.step in BattleLink_ShowPartnerMove */
enum {
    PARTNER_STEP_CARD_LEAVES = 0,
    PARTNER_STEP_OPEN_BAR = 1,
    PARTNER_STEP_LIFTED = 2,            /* the panel leaves its row ... */
    PARTNER_STEP_ACROSS = 3,            /* ... goes to its new column ... */
    PARTNER_STEP_PUT_BACK = 4,          /* ... and returns into the row */
    PARTNER_STEP_MOVED = 5,             /* picture, bonuses and turn order for the new column */
    PARTNER_STEP_CLOSE_BAR = 6,
    PARTNER_STEP_REPORT = 7,
    PARTNER_STEP_WAIT_ANSWER = 8
};

/* Texts of file 0 of the texts that the battle shows */
enum {
    MESSAGE_LOST = 0,                   /* "party is wiped out..." */
    MESSAGE_FLEE_TRIES = 1,             /* "... tried to flee"; the next three add a dot each */
    MESSAGE_FLEE_DOT_1 = 2,
    MESSAGE_FLEE_DOT_2 = 3,
    MESSAGE_FLEE_DOT_3 = 4,
    MESSAGE_FLEE_FAILED = 5,
    MESSAGE_FLED = 6,
    MESSAGE_ENEMY_FLEES = 8,
    MESSAGE_WILD = 9,                   /* 9 to 0xd: see COMMAND_WILD to COMMAND_CONFUSED */
    MESSAGE_DISOBEYS = 0xa,
    MESSAGE_PARALYZED = 0xb,
    MESSAGE_CONFUSED = 0xc,
    MESSAGE_ASLEEP = 0xd,
    MESSAGE_CHANGE = 0x13,              /* "Change with an available Digimon" */
    TEXT_STOCK = 0x37,                  /* "Stock", over the number of an item */
    TEXT_NO_POWER = 0x38,               /* a dash in place of the power */
    MESSAGE_GUARD = 0x44,
    MESSAGE_BOSS_CHANGE = 0x45,
    MESSAGE_SURRENDER = 0x46
};

/* Commands of Battle.script, the list for the display: BattleScript_Write writes it, BattleScript_Run runs it. Behind each command stand
   its parameters. 0x21, 0x3a and 0x3b do not exist. BattleScript_Write never writes those with (-): the ones for pictures, backgrounds
   and fades have no writer in this file. "colour" = three parameters blue, green, red (0 to 0x1f), "fade" = frames between two steps,
   size of a step */
enum {
    SCRIPT_BEGIN = 0,                   /* side that acts, 0 = own */
    SCRIPT_END = 1,                     /* side */
    SCRIPT_MESSAGE = 2,                 /* MESSAGE_..., parameter (the move for MESSAGE_MOVE_NAME) */
    SCRIPT_EFFECT = 3,                  /* unit, position mask of the targets, 1 = on the other side than the unit, number of the
                                           effect; the first and the third are not read */
    SCRIPT_SOUND = 4,                   /* sound */
    SCRIPT_NUMBER = 5,                  /* unit, value: damage, or WORD_..., or below 0: -(n + 1) shows n as healed */
    SCRIPT_SHAKE = 6,                   /* unit */
    SCRIPT_FLASH = 7,                   /* unit, blue, green, red (0 to 0x1f) */
    SCRIPT_ENEMY_ANIM = 8,              /* unit, ENEMY_ANIM_..., rounds */
    SCRIPT_CAMERA = 9,                  /* x, y of the point that comes into the middle, frames */
    SCRIPT_ENEMY_FALLS = 0xa,           /* unit: its picture fades out */
    SCRIPT_ENEMY_RETURNS = 0xb,         /* unit: and in again */
    SCRIPT_OPEN_BARS = 0xc,             /* BARS_... */
    SCRIPT_CLOSE_BARS = 0xd,            /* BARS_... */
    SCRIPT_SHOW_STATS = 0xe,            /* unit, mode: BattleStats_Show and the icon of the ailment */
    SCRIPT_SHOW_HP = 0xf,               /* (-) unit, mode, change: BattleStats_ShowHp */
    SCRIPT_SHOW_MP = 0x10,              /* unit, mode, change: BattleStats_ShowMp */
    SCRIPT_ADD_HP = 0x11,               /* unit, change: in the unit itself */
    SCRIPT_ADD_MP = 0x12,               /* unit, change */
    SCRIPT_REMOVE_FALLEN = 0x13,        /* takes the cards of fallen units out of the turn order */
    SCRIPT_REBUILD_CARDS = 0x14,        /* the turn order has changed */
    SCRIPT_LOAD_LAYER_MAIN = 0x15,      /* (-) picture, background, x and y in tiles, palette */
    SCRIPT_LOAD_LAYER_SUB = 0x16,       /* (-) the same */
    SCRIPT_FREE_LAYER_MAIN = 0x17,      /* (-) picture (not read), background */
    SCRIPT_FREE_LAYER_SUB = 0x18,       /* (-) the same */
    SCRIPT_CREATE_SPRITE = 0x19,        /* (-) image, queued sprite, x, y (both -1 = beside the panel of the unit that acts), palette */
    SCRIPT_DELETE_SPRITE = 0x1a,        /* (-) queued sprite */
    SCRIPT_SPRITE_ANIM = 0x1b,          /* (-) queued sprite, animation */
    SCRIPT_CREATE_ACTOR = 0x1c,         /* (-) x, y: picture of the unit that acts on the sub screen */
    SCRIPT_CREATE_ACTOR_HERE = 0x1d,    /* (-) x, y: the same without the exception for SPECIES_LOW_ACTOR */
    SCRIPT_DELETE_ACTOR = 0x1e,         /* (-) */
    SCRIPT_FADE_IN_ACTOR = 0x1f,        /* (-) colour, fade */
    SCRIPT_FADE_OUT_ACTOR = 0x20,       /* (-) colour, fade */
    SCRIPT_ACTOR_ANIM = 0x22,           /* (-) animation, played once */
    SCRIPT_DELETE_ENEMIES = 0x23,       /* (-) their pictures */
    SCRIPT_CREATE_ENEMIES = 0x24,       /* (-) again, those that still have HP on the screen */
    SCRIPT_SCROLL_LAYER_MAIN = 0x25,    /* (-) background, x, y */
    SCRIPT_SCROLL_LAYER_SUB = 0x26,     /* (-) the same */
    SCRIPT_PLACE_SPRITE = 0x27,         /* (-) queued sprite, x, y */
    SCRIPT_MOVE_LAYER_MAIN = 0x28,      /* (-) background, x and y per frame in 1/256 pixels, frames, frames before it begins */
    SCRIPT_MOVE_LAYER_SUB = 0x29,       /* (-) the same */
    SCRIPT_MOVE_SPRITE = 0x2a,          /* (-) queued sprite, then the same */
    SCRIPT_LAYER_ORDER_MAIN = 0x2b,     /* (-) priorities of the four backgrounds */
    SCRIPT_LAYER_ORDER_SUB = 0x2c,      /* (-) the same */
    SCRIPT_SPRITE_PRIORITY = 0x2d,      /* (-) queued sprite, priority */
    SCRIPT_FADE_IN_LAYER_MAIN = 0x2e,   /* (-) background, colour, fade */
    SCRIPT_FADE_IN_LAYER_SUB = 0x2f,    /* (-) the same */
    SCRIPT_FADE_OUT_LAYER_MAIN = 0x30,  /* (-) the same */
    SCRIPT_FADE_OUT_LAYER_SUB = 0x31,   /* (-) the same */
    SCRIPT_FADE_IN_MAIN = 0x32,         /* (-) 0 = black, else white; frames: the whole screen */
    SCRIPT_FADE_OUT_MAIN = 0x33,        /* (-) the same */
    SCRIPT_FADE_IN_SUB = 0x34,          /* (-) the same */
    SCRIPT_FADE_OUT_SUB = 0x35,         /* (-) the same */
    SCRIPT_CLOSE_SUB_SCREEN = 0x36,     /* (-) these four free the sub screen for the pictures of a move and bring it back */
    SCRIPT_SUB_SCREEN_MODE = 0x37,      /* (-) */
    SCRIPT_LOAD_SUB_SCREEN = 0x38,      /* (-) */
    SCRIPT_RESTORE_SUB_SCREEN = 0x39,   /* (-) */
    SCRIPT_LOCK_PALETTES_SUB = 0x3c,    /* (-) */
    SCRIPT_UNLOCK_PALETTES_SUB = 0x3d,  /* (-) */
    SCRIPT_HIDE_LAYERS_SUB = 0x3e,      /* (-) mask */
    SCRIPT_SHOW_LAYERS_SUB = 0x3f,      /* (-) mask */
    SCRIPT_SCREEN_SWAP = 0x40,          /* (-) BattleVideo_SetScreenSwap */
    SCRIPT_EFFECT_IN_PLACE = 0x41,      /* (-) number of the effect: at its own place, no matter where the targets are */
    SCRIPT_WAIT = 0x42,                 /* frames */
    SCRIPT_WAIT_ENEMY_ANIMS = 0x43,     /* (-) until all SCRIPT_ENEMY_ANIM are over */
    SCRIPT_WAIT_EFFECT = 0x44,          /* until the effect is over */
    SCRIPT_WAIT_MOVIE = 0x45,           /* (-) until Battle_IsMovieRoundDone */
    SCRIPT_CHANGE_STATS = 0x46          /* unit, change of HP, of MP, ailment (AILMENT_..., AILMENT_STAYS): in gBattleShownStats */
};

/* Parameters of these commands */
enum {
    ENEMY_ANIM_ATTACK = 1,
    ENEMY_ANIM_HIT = 2,
    AILMENT_STAYS = 0x80,
    SOUND_CHANGE = 9,                   /* a boss changes its form; also: a level-up screen opens */
    SOUND_TARGET = 0xd,                 /* not in the script: the player has shifted the target */
    SOUND_CARD_MOVES = 0xe,             /* neither: the cards of the turn order ... */
    SOUND_CARD_STOPS = 0x2c,            /* ... are where they belong */
    SOUND_HIT = 0x12,
    SOUND_FALLS = 0x26,                 /* not in the script, but with it: a unit has no HP left */
    SOUND_RETURNS = 0x27,               /* ... the picture of an enemy comes; also when the scan frame opens at the start */
    SOUND_FLED = 0x2f,
    WORD_MISS = BATTLE_WORDS,
    WORD_CRITICAL = BATTLE_WORDS + 1,
    WORD_STUN = BATTLE_WORDS + 2,
    WORD_DRAIN = BATTLE_WORDS + 3,
    WORD_COUNTER = BATTLE_WORDS + 4,
    WORD_BUFFS = BATTLE_WORDS + 5,      /* plus BUFF_... */
    WORD_AILMENTS = BATTLE_WORDS + 32   /* plus AILMENT_... */
};

/* What a command of the script says to BattleScript_Run */
enum {
    SCRIPT_GOES_ON = 0,                 /* the next command in the same frame */
    SCRIPT_PAUSES = 1,                  /* until the next frame */
    SCRIPT_IS_OVER = 2
};

/* Numbers of BattleScript_Run and its helpers */
enum {
    MESSAGE_FRAMES = 75,
    NUMBER_FRAMES = 30,                 /* damage, "Miss", "Critical": half a pixel per frame */
    WORD_FRAMES = 60,                   /* the other words: a quarter of a pixel */
    SHAKE_FRAMES = 30,
    FLASH_FRAMES = 30,
    FALL_FRAMES = 40,
    COLUMN_WIDTH = 48,                  /* pixels */
    SHAKE_PICTURE_ONLY = 0x80,          /* in BattleShake.id: a further part of a big enemy, which has no panel and no icon */
    PALETTE_EXTENDED = 0x80,            /* in the palette of SCRIPT_LOAD_LAYER_SUB: one of the extended palettes */
    NO_FADE = 0xff,                     /* no palette effect runs; also: no picture, no palette in the lists of the script's layers */
    SPECIES_LOW_ACTOR = 0x19f,          /* Digimon whose picture needs its own place on the sub screen */
    COLOR_BLACK = 0,
    COLOR_WHITE = 0x7fff
};

/* BattleTask.step in FormationChange_Run */
enum {
    FORMATION_STEP_OPEN = 0,
    FORMATION_STEP_MESSAGE = 1,
    FORMATION_STEP_OPEN_BARS = 2,
    FORMATION_STEP_FRONT = 3,           /* the player chooses the unit of the front that goes out, or finishes */
    FORMATION_STEP_RESERVE_START = 4,
    FORMATION_STEP_RESERVE = 5,         /* ... the unit of the reserve that comes in */
    FORMATION_STEP_ACROSS = 6,          /* the two panels change their places */
    FORMATION_STEP_SWAP = 7,
    FORMATION_STEP_ASK = 8,             /* Yes or No */
    FORMATION_STEP_ASK_OPEN = 9,
    FORMATION_STEP_ASK_OPENED = 10,
    FORMATION_STEP_ANSWER = 11,
    FORMATION_STEP_ANSWERED = 12,
    FORMATION_STEP_TO_FRONT = 13,
    FORMATION_STEP_BLINK = 14,          /* the chosen button blinks, then BattleTask.nextStep */
    FORMATION_STEP_FINISH = 15          /* waits for the cards of the turn order */
};

/* BattleTask.step in Battle_NextTurn, 1 and 2 are not used */
enum {
    TURN_STEP_CARD_LEAVES = 0,
    TURN_STEP_NEW_CARDS = 3,
    TURN_STEP_WAIT = 4
};

/* Battle.cardsStep in TurnCards_Rebuild and TurnCards_RemoveFallen */
enum {
    CARDS_STEP_OUT = 0,
    CARDS_STEP_IN = 1,
    CARDS_STEP_WAIT = 2,
    CARDS_STEP_DONE = 0xff
};

/* BattleTask.step in BattleEnd_Run */
enum {
    BATTLE_END_START = 0,
    BATTLE_END_LOAD_MAP = 1,
    BATTLE_END_SHOW = 2,
    BATTLE_END_WAIT = 3,
    BATTLE_END_COUNT = 4,               /* the EXP run down */
    BATTLE_END_LEVEL_UP = 5,
    BATTLE_END_NEXT_LEVEL_UP = 6,       /* one screen after the other */
    BATTLE_END_FREE = 7,
    BATTLE_END_FADE_OUT = 8,            /* lost or fled: no result screen */
    BATTLE_END_FREE_ALL = 9
};

/* BattleTask.step in LinkBattleEnd_Run */
enum {
    LINK_END_FADE_OUT = 0,
    LINK_END_FREE_BATTLE = 1,
    LINK_END_SHOW = 2,
    LINK_END_WAIT = 3,
    LINK_END_SEND_READY = 4,
    LINK_END_SENDING = 5,
    LINK_END_WAIT_PARTNER = 6,
    LINK_END_CONFIRM = 7,
    LINK_END_ASK = 8,                   /* another battle? */
    LINK_END_WAIT_ANSWER = 9,           /* of the partner */
    LINK_END_SHOW_ANSWER = 10,
    LINK_END_CLOSE = 11,
    LINK_END_FREE = 12,
    LINK_END_BROKEN = 13,               /* the connection was lost on this screen */
    LINK_END_BROKEN_CLOSE = 14
};

/* Battle.ownRematchAnswer and partnerRematchAnswer, 0 = not answered yet */
enum {
    REMATCH_YES = 1,
    REMATCH_NO = 2
};

/* Queued sprites of the result screens. All sprites of the battle are gone by then, so the numbers begin at 0 again */
enum {
    SPRITE_EXP_TITLE = 0,
    SPRITE_LINK_OK = 0,
    SPRITE_EXP_ICONS = 1,               /* five */
    SPRITE_MONEY_TITLE = 6,
    SPRITE_ITEMS_TITLE = 8,
    SPRITE_REWARD_ICONS = 9,            /* five */
    SPRITE_RESULT_OK = 0xe,
    SPRITE_LEVEL_UP_ARROW = 0xf,        /* from the old values to the new ones */
    SPRITE_RAISED_SIGNS = 0x10,         /* six: HP, MP, attack, defense, spirit, speed */
    SPRITE_RESULT_FRAMES = 0x80,        /* six, on the sub screen */
    SPRITE_LEVEL_UP_SIGNS = 0x86        /* six */
};

/* Texts, sounds, music and poses of these screens */
enum {
    TEXT_NEW_MOVE = 0x39,               /* "Learned a new skill!" */
    TEXT_TAMER_POINTS = 0x3a,
    TEXT_RESULT = 0x3b,
    TEXT_WIN = 0x3c,
    TEXT_LOSE = 0x3d,
    SYSTEM_TEXT_ASK_REMATCH = 0xba,     /* "Battle this player again?" */
    SYSTEM_TEXT_WAITING = 0xbb,
    SYSTEM_TEXT_REMATCH = 0xbc,         /* "Battle accepted!" */
    SYSTEM_TEXT_NO_REMATCH = 0xbd,
    SOUND_EXP_COUNTS = 0x32,            /* until Sound_StopEffect */
    SOUND_LEVEL_UP = 0x33
};

/* Which bars BattleScript_Write has opened and not closed yet */
enum {
    OWN_BAR_OPEN = 1,
    ENEMY_BAR_OPEN = 2
};

/* QueuedSprite of queued_sprites.c, only the fields used here; from QueuedSprite_Find */
typedef struct QueuedSprite {
    u32 flags;      /* 0x00: bit 1 = it is shown */
    u8 otherFields[0xC];
    u16 palette;    /* 0x10 */
    u8 paletteRow[2];
    Split32 x;      /* 0x14 */
    Split32 y;      /* 0x18 */
} QueuedSprite;

/* Picture of an enemy, from BattleSprite_Get: BattleSprite of battle_sprites.c, only the fields used here; there it has 0x64 bytes */
typedef struct EnemyPic {
    Split32 x;      /* 0x00 */
    Split32 y;      /* 0x04 */
    u8 pad8[0x30];
    u16 palette;    /* 0x38: number of its palette */
} EnemyPic;

/* Character of characters.c, only the fields used here: a Digimon on the result screen */
typedef struct Character {
    u8 pad0[0x7A];
    s16 pose;       /* 0x7A: number of its animation */
    u8 pad7C[8];
    s16 priority;   /* 0x84 */
} Character;

typedef struct CardPos {
    Split32 x;
    Split32 y;
} CardPos;

/* Card of the turn order on screen, 0x220 bytes: gCurrentTurnCard for the unit whose turn it is (main screen), gNextTurnCards for the
   next five (sub screen). The same object as BattlePanel of battle_panels.c, whose functions get it */
typedef struct TurnCard {
    union {
        u8 flags;       /* 0x000: CARD_USED to CARD_ENEMY */
        struct {        /* TurnCard_MoveCurrent writes it as single bits: the ROM hands the stored byte on (and r0, r1, #0xff) */
            u8 used : 1;            /* CARD_USED */
            u8 moving : 1;          /* CARD_MOVING */
            u8 deleteAtEnd : 1;     /* CARD_DELETE_AT_END */
            u8 noLevel : 1;         /* CARD_NO_LEVEL */
        } bits;
    };
    s8 unit;            /* 0x001 */
    u8 pad2[2];
    u8 size;            /* 0x004 */
    u8 frameSprite;     /* 0x005: queued sprites, NO_SPRITE = none */
    u8 iconSprite;      /* 0x006: family or ailment */
    u8 faceSprite;      /* 0x007 */
    s32 name;           /* 0x008: SpriteText */
    BattleText texts[3];        /* 0x00C: HP, MP, level; only gCurrentTurnCard has them */
    BattleGauge hp;     /* 0x084 */
    BattleGauge mp;     /* 0x128 */
    u16 moveFrames;     /* 0x1CC: frames left */
    u16 moveWait;       /* 0x1CE: frames until the movement begins */
    CardPos pos[9];     /* 0x1D0: by part, CARD_FRAME to CARD_NAME */
    s32 speedX;         /* 0x218: per frame, 16.16 */
    s32 speedY;         /* 0x21C */
} TurnCard;

/* MoveTargeting of battle_work.h with the byte at 0x12 as a bit field: BattleUnit_Fill loads it as one in the ROM */
typedef struct MoveRecord {
    u16 id;
    s16 mpCost;             /* 0x02 */
    u8 element;             /* 0x04: ELEMENT_..., from 8 on it has no icon */
    u8 kind;                /* 0x05: MOVE_ATTACK, MOVE_STATUS, MOVE_SUPPORT */
    u8 effectType;          /* 0x06: MOVE_EFFECT_...; with 1 to 4 the value is shown */
    u8 isPercent;
    s16 value;              /* 0x08 */
    u8 padA[6];
    union {
        struct {
            u32 otherBits : 31;
            u32 fixed : 1;  /* the range can not be shifted */
        } b;
        struct {
            u16 scope : 16; /* 0x10: CommandMenu_Run loads the word and takes the lower half */
            u8 count : 8;   /* 0x12: how many targets are picked */
            u8 range;       /* 0x13 */
        } w;
    } t;                    /* 0x10 */
} MoveRecord;

/* Parameter block of Background_CopyScreenMain and its Sub partner; ScreenCopy of windows.c. All in tiles */
typedef struct ScreenCopy {
    u8 bg;          /* 0x00 */
    u8 pad1;
    u16 firstTile;  /* 0x02 */
    u16 palette;    /* 0x04 */
    s16 x;          /* 0x06 */
    s16 y;          /* 0x08 */
    s16 srcX;       /* 0x0A */
    s16 srcY;       /* 0x0C */
    s16 width;      /* 0x0E */
    s16 height;     /* 0x10 */
    u8 pad12[2];
    void *src;      /* 0x14 */
    u16 srcWidth;   /* 0x18 */
    u16 srcHeight;  /* 0x1A */
} ScreenCopy;

/* Parameter block of Video_QueueCopy; VramRequest of display.c */
typedef struct VramRequest {
    s32 flags;
    s32 src;
    void *dst;
    s32 dstTile;    /* these two are not set here */
    s32 rowSize;
    u16 size;
    u16 pad16;
} VramRequest;

/* Work area of the battle task (0x118 bytes, made by Battle_Start), handed to the steps */
typedef struct BattleTask {
    u8 pad0[0x1C];
    u8 state;       /* 0x1C: BATTLE_STATE_... */
    u8 step;        /* 0x1D: step inside the state */
    u8 subStep;     /* 0x1E: the opening: second row of steps, for the sub screen */
    u8 nextStep;    /* 0x1F: the menu goes there when the chosen sprite has blinked */
    u8 turnHead;    /* 0x20: the turn that is going on, index into Battle.turns */
    u8 pad21[3];
    s16 *pc;        /* 0x24: next word of Battle.script */
    s16 wait;       /* 0x28: frames until the script goes on */
    u8 toSend;      /* 0x2A: LINK_SEND_... */
    u8 received;    /* 0x2B: LINK_GOT_... */
    u8 pad2C;
    u8 linkBroken;  /* 0x2D: 2 = the connection was lost */
    u8 brokeAtRematch;  /* 0x2E: 1 = it was lost at step 8 or later of the end of a link battle; read by nothing */
    u8 partnerReady;    /* 0x2F: LINK_GOT_READY has come */
    u8 pad30[0x10];
    s32 testEncounter;  /* 0x40: BATTLE_STATE_TEST: number of the encounter */
    u8 isTest;      /* 0x44 */
    u8 pad45[3];
    s32 frames;     /* 0x48: frames until the next step */
    s32 subFrames;  /* 0x4C: the same for subStep */
} BattleTask;

/* HP, MP and ailment of a unit as far as the player has seen them */
typedef struct ShownStat {
    s32 hp;         /* 0x00 */
    s32 mp;         /* 0x04 */
    u8 ailment;     /* 0x08 */
} ShownStat;

/* The picture of a move's range: two colours for each column, and the texts beside the menu */
enum {
    ELEMENTS = 8,                       /* ELEMENT_... */
    RANGE_ORANGE = 0x31F,               /* is hit, the range can be shifted */
    RANGE_DARK_ORANGE = 0x115F,
    RANGE_BLUE = 0x7F46,                /* is hit, the range is fixed */
    RANGE_DARK_BLUE = 0x7D00,
    RANGE_DARK_GREY = 0x1CE7,           /* is not hit */
    RANGE_GREY = 0x4E73,
    RANGE_FIRST_COLOR = 6,              /* of its palette row; the colours before it come from the file */
    TEXT_INFO_SUB = 1,                  /* Battle.texts: from here on those of the sub screen */
    TEXT_INFO_SUB_END = 22,
    TEXT_INFO_MAIN = 22                 /* two for the main screen */
};

/* One line of a command menu */
typedef struct MenuLine {
    u16 text[35];
} MenuLine;

/* The fields of Battle (battle_work.h) that the command menus use: menuFields[] and menuFieldsB[] there */
typedef struct BattleMenus {
    u8 pad0[0x5768];
    u8 moveLines;           /* 0x5768: lines of the move menu */
    u8 itemCount;           /* 0x5769 */
    u8 itemLines;           /* 0x576A: lines of the item menu */
    u8 pad576B;
    MenuLine lines[BATTLE_ITEM_KINDS];      /* 0x576C */
    u8 pad6702[2];
    u16 *lineTexts[BATTLE_ITEM_KINDS];      /* 0x6704: goes to TextListSetup.texts */
    u16 lineIds[BATTLE_ITEM_KINDS];         /* 0x67E8: move or item of the line */
    u8 pad685A[2];
    s32 list;               /* 0x685C: from TextList_Create */
    s8 command;             /* 0x6860: line of the main menu */
    s8 line;                /* 0x6861: line of the menu below it */
    u8 targets[5];          /* 0x6862: position mask per pick */
    u8 pick;                /* 0x6867: number of the pick */
    u8 picks;               /* 0x6868 */
    u8 pad6869[0x25];
    u8 ownPositions;        /* 0x688E: columns of the own front when the menu opened */
    u8 newPosition;         /* 0x688F: column to which the unit moves */
    u8 freePositions;       /* 0x6890 */
    u8 pad6891;
    u8 row;                 /* 0x6892: line of the menu on screen */
    u8 scroll;              /* 0x6893: first line on screen */
    u8 blinkUp;             /* 0x6894: arrows */
    u8 blinkDown;           /* 0x6895 */
} BattleMenus;

#define MENUS ((BattleMenus *)gBattle)

/* From Item_GetRecord, for a used item */
typedef struct ItemRecord {
    u8 pad0[8];
    u16 script;         /* 0x08: number of the animation script, halved */
} ItemRecord;

/* From Window_Get; Window of windows.c */
typedef struct Window {
    u8 pad0[0x12];
    s16 width;          /* 0x12 */
    s16 height;         /* 0x14 */
    u8 pad16[0xA];
    u16 *frame;         /* 0x20 */
    u8 pad24[5];
    u8 graphic;         /* 0x29 */
    s16 graphicX;       /* 0x2A */
    s16 graphicY;       /* 0x2C */
} Window;

/* From Graphic_Get, 0x2c bytes; Graphic of windows.c */
typedef struct Graphic {
    u8 pad0[6];
    s16 tile;           /* 0x06 */
    u8 pad8[2];
    s16 palette;        /* 0x0A */
    u8 padC[0x1C];
    u8 *screen;         /* 0x28 */
} Graphic;

/* Side of a link battle, goes to Battle.linkChild */
typedef enum {
    LINK_ROLE_HOST,
    LINK_ROLE_CHILD
} LinkRole;

/* functions of this file (the others stand in the shared headers) */
void Battle_Task(void);
void BattleVideo_ApplyScreenSwap(void);
void BattleVideo_ApplySubMode(void);
void BattleVideo_ApplyBlendMain(void);
void BattleVideo_ApplyBlendSub(void);
void BattleVideo_ApplyAlphaSub(void);
void BattleVideo_ApplyNoBlendMain(void);
void BattleVideo_ApplyNoBlendSub(void);
void Battle_FindNeighborBonuses(s8 *columns);
void Battle_ApplyNeighborBonuses(s32 side);
void Battle_GetUnitsByColumn(s32 side, s8 *columns);
void Battle_StartScreens(BattleTask *task);
void Battle_LoadGraphics(BattleTask *task);
void Battle_CreateEnemySprites(BattleTask *task);
s32 BattleUnit_Assign(u8 unitIndex); /* u8, because the ROM cuts the parameter down to 8 bits; so with those marked below */
void BattleUnit_Fill(u8 unitIndex);
void Battle_ComputeTurnWaits(s32 reset);
void Battle_PickNextTurn(BattleTurn *out);
void Battle_RecomputeTurns(BattleTask *task);
void BattleVideo_SetScreenSwap(s32 value);
void BattleVideo_SetSubMode(u8 unused, u8 mode);
void BattleVideo_SetBlendMain(s32 planes1, s32 planes2, s32 weight1, s32 weight2);
void BattleVideo_SetBlendSub(s32 planes1, s32 planes2, s32 weight1, s32 weight2);
void BattleVideo_SetAlphaSub(s32 weight1, s32 weight2);
void BattleVideo_ClearBlendMain(void);
void BattleVideo_ClearBlendSub(void);
void BattleSubScreen_LoadOpening(void);
void BattleSubScreen_Close(void);
void BattleSubScreen_LoadLayers(void);
void BattleSubScreen_RestoreSprites(void);
void BattleCamera_Update(void);
void PanelBars_Update(void);
u16 BattleNumber_Create(s32 value, s16 x, s16 y, u8 centered);
void Battle_CopyTextTemplate(TextTemplate *src, BattleText *dst);
void Battle_ShowMessage(u8 kind, u16 arg); /* kind: 8 bits in the ROM; arg: loaded as 16 */
void Battle_CloseMessage(void);
void Battle_UpdateSounds(void);
BOOL Battle_QueueSound(s16 sound, u16 delay); /* delay: 16 bits in the ROM */
void TurnCards_Update(void);
void TurnCards_Init(void);
void TurnCards_Free(void);
void TurnCard_SetCurrentUnit(s8 unit);
s32 TurnCard_GetNextUnit(u8 index);
void TurnCard_SetNextUnit(u8 index, s8 unit);
void TurnCard_RedrawCurrent(s32 iconOnly);
void TurnCard_RedrawNext(u8 index, s32 iconOnly);
void TurnCard_CreateCurrent(s32 x, s32 y);
void TurnCard_CreateNext(u8 index, s16 x, s16 y);
void TurnCard_DeleteCurrent(void);
void TurnCard_DeleteNext(u8 index);
void TurnCard_MoveCurrent(s32 mode, Split32 speedX, Split32 speedY, u16 frames, u16 wait);
void TurnCard_MoveNext(s32 mode, u8 index, Split32 speedX, Split32 speedY, u16 frames, u16 wait);
s32 TurnCard_IsNextStill(u8 index);
void TurnCard_SetNextPalette(u8 index, u16 palette, u16 row);
void BattleStats_Show(s8 unitIndex, u8 mode); /* mode of these three: 8 bits in the ROM */
void BattleStats_ShowHp(s8 unitIndex, u8 mode, s32 delta);
void BattleStats_ShowMp(s8 unitIndex, u8 mode, s32 delta);
void FrontPanels_Init(void);
void FrontPanels_Free(void);
void FrontPanels_Update(void);
void FrontPanel_InitGauges(FrontPanel *panel);
void FrontPanel_DrawValue(void *text, u16 value, u16 max);
void FrontPanels_Show(void);
void FrontPanels_Hide(void);
void BattleLink_HandleMessage(BattleTask *task);
void BattleLink_SendNext(BattleTask *task);
void Battle_Init(BattleTask *task);
void Battle_PlayOpening(BattleTask *task);
void Battle_SeedRandTable(BattleTask *task);
void CommandMenu_SlideIn(Split32 speedX, Split32 speedY, s32 selected, s16 delay);
void CommandMenu_SlideOut(Split32 speedX, Split32 speedY, s32 selected, s16 delay, s16 step);
void CommandMenu_Run(BattleTask *task);
void MoveInfo_ColorRange(u16 move); /* u16 in these four and MoveInfo_ShowItem: the ROM loads it without sign, also from an s16 field */
void MoveInfo_DrawMain(u16 move);
void MoveInfo_ColorItemRange(u16 item, u8 unused);
void MoveInfo_DrawItemMain(u16 count);
void MoveInfo_ClearMain(void);
void MoveInfo_ShowMove(u16 move);
void MoveInfo_ShowItem(u16 item);
void MoveInfo_Hide(void);
void NeighborBonuses_Draw(s8 unit);
void NeighborBonuses_Delete(void);
void TargetFrame_Draw(u32 lowerMask, u32 upperMask);
void TargetFrame_Clear(void);
void TargetFrame_Pulse(u32 mask, s32 turn);
BOOL YesNoWindows_Update(void);
void YesNoWindows_OnCursor(s32 row);
void TargetGauges_Update(void);
void TargetGauges_Create(void);
void TargetGauges_Delete(void);
void TargetGauge_Place(TargetGauge *gauge);
BOOL BattleLink_ShowPartnerMove(BattleTask *task);
void BattleScript_Write(void);
BOOL BattleScript_Run(BattleTask *task);
void BattleScript_UpdateMessage(void);
void BattleScript_UpdateNumbers(void);
void BattleScript_UpdateShakes(void);
void BattleScript_UpdateFlashes(void);
void BattleScript_UpdateEnemyAnims(void);
void BattleScript_UpdateCamera(void);
void BattleScript_UpdateFalling(void);
void BattleScript_UpdateReturning(void);
void BattleScript_UpdateLayers(void);
BOOL Battle_CheckEnd(s32 mode);
BOOL Battle_IsFrontFallen(void);
void FormationChange_Run(BattleTask *task);
void Battle_NextTurn(BattleTask *task);
void TurnCards_Rebuild(BattleTask *task);
void TurnCards_RemoveFallen(BattleTask *task);
void BattleEnd_Run(BattleTask *task);
void BattleEnd_ShowLevelUp(s32 id);
void Battle_SaveResults(void);
void Battle_FreeAll(void);
void LinkBattleEnd_Run(BattleTask *task);
void BattleEnd_FadeOut(BattleTask *task);

/* A wireless battle against another player, or not */
static inline BOOL IsLinkBattle(void) {
    return (BattleSetup_GetFlags() & BATTLE_FLAG_LINK) ? TRUE : FALSE;
}

static inline BOOL IsLocalBattle(void) {
    return (BattleSetup_GetFlags() & BATTLE_FLAG_LINK) ? FALSE : TRUE;
}

/* A flag of the battle is set, or is not set */
static inline BOOL HasBattleFlag(u8 flag) {
    return (BattleSetup_GetFlags() & flag) != 0;
}

static inline BOOL LacksBattleFlag(u8 flag) {
    return (BattleSetup_GetFlags() & flag) == 0;
}

static inline BattleUnit *GetUnit(s32 i) {
    return &gBattle->units[i];
}

static inline UnitCore *GetCore(BattleUnit *unit) {
    return &unit->core;
}

static inline BOOL IsSpecies(const BattleUnit *unit, s32 species) {
    return unit->core.species == species;
}

/* Own data. The compiler sorts all objects of the file by size; the sort is not stable, so the order of the definitions here,
   together with the tables inside the functions, gives the order in the ROM. */
/* 0x02256AC1: 1 = in this frame all cards get their icon anew (the gauges of changed units then stay as they are) */
u8 gTurnCardsIconsDue;
/* 0x02257828 */
Battle gBattleWork;
/* 0x02256B68 */
TurnCard gCurrentTurnCard;              /* of the unit whose turn it is, main screen */
/* 0x02256AD8 */
ShownStat gBattleShownStats[12];        /* by unit */
/* 0x02256AC0 */
u8 gFormationChangeColumn;              /* last column that was picked */
/* 0x02256D88 */
TurnCard gNextTurnCards[5];             /* of the next turns, sub screen */
/* 0x02256AC4 */
s32 gBattleLinkMessage;                 /* LINK_GOT_...: what has come from the partner, 0 once it is dealt with */
/* 0x0225ECFC */
u8 gFirstNextUnits[5];                  /* the units of the first five cards, until the opening has shown them */
/* 0x02256AC8 */
XY gBattleOpeningScroll[4];             /* of the four backgrounds of the sub screen; nothing writes it */
/* 0x022546C0 */
Quad16 gLowerRowAreas[5] = {
    { 8, 136, 55, 184 }, { 56, 136, 103, 184 }, { 104, 136, 151, 184 }, { 152, 136, 199, 184 },
    { 200, 136, 247, 184 },
};
/* 0x022545DC */
XY gNextCardStartPlaces[5] = {
    { 0, 128 }, { 0, 96 }, { 0, 64 }, { 0, 32 }, { 0, 0 },
};
/* 0x02254462 */
s16 gEnemyCameraX[5] = {
    0, 16, 108, 200, 216,
};
/* 0x022549D0 */
WindowDesc gYesNoWindowDescs[2] = {
    { WINDOW_NO_TEXT, 0, 6, 2, 0, { 0 }, 0, 0, 10, 4, 0, 0, 0, 0, 0, 0, 0 },
    { WINDOW_NO_TEXT, 0, 16, 2, 0, { 0 }, 10, 0, 10, 4, 0, 0, 0, 0, 0, 0, 0 },
};
/* 0x022546E8 */
XY gBattlePanelPlaces[10] = {
    { 8, 240 }, { 56, 240 }, { 104, 240 }, { 152, 240 }, { 200, 240 }, { 8, 0 }, { 56, 0 }, { 104, 0 },
    { 152, 0 }, { 200, 0 },
};
/* 0x022544E0 */
s16 gTurnCardRestY[6] = {
    224, 176, 128, 96, 64, 32,
};
/* 0x02254B0C */
s32 gBattleSubBackgrounds[76] = {
    25, 25, 25, 27, 27, 27, 29, 29, 29, 31, 31, 31, 35, 35, 35, 37, 37, 37, 39,
    39, 39, 41, 41, 41, 43, 43, 43, 45, 45, 45, 47, 47, 47, 49, 49, 49, 51, 51,
    51, 53, 53, 53, 55, 55, 55, 57, 59, 59, 59, 61, 61, 61, 65, 65, 65, 67, 67,
    67, 69, 69, 69, 71, 71, 71, 73, 75, 77, 77, 77, 79, 79, 79, 81, 83, 85, 87,
};
/* 0x02254650 */
Rect16 gYesNoGraphicParts[4] = {
    { 0, 0, 10, 4 }, { 0, 4, 10, 4 }, { 10, 0, 10, 4 }, { 10, 4, 10, 4 },
};
/* 0x0225454C */
u16 gElementIconImages[8] = {
    166, 167, 161, 168, 163, 165, 164, 162,
};
/* 0x022545A0 */
XY gEnemyIconPlaces[5] = {
    { 149, 167 }, { 167, 167 }, { 183, 167 }, { 201, 167 }, { 219, 167 },
};
/* 0x02254710 */
TextTemplate gFrontPanelNameText[1] = {
    { 0, 0, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
};
/* 0x02254698 */
Quad16 gUpperRowAreas[5] = {
    { 8, 80, 55, 128 }, { 56, 80, 103, 128 }, { 104, 80, 151, 128 }, { 152, 80, 199, 128 },
    { 200, 80, 247, 128 },
};
/* 0x0225473C */
TextTemplate gNewMovesText[1] = {
    { 3, 21, 128, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 25, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
};
/* 0x02254440 */
Battle *gBattle = &gBattleWork;
/* 0x02251710 */
const u8 gBattleLinkNoData[4] = { 0, 0, 0, 0 }; /* .rodata: the block that the link battle sends when only the number counts */

/* 0x02227E20 receiver of the wireless battle, called when something has come from the partner: keeps only its number */
void BattleLink_OnReceive(s32 version, s32 message) {
    gBattleLinkMessage = message;
}

/* 0x02227E30 clears both screens and starts the battle task; isTest: the choice of an encounter comes first */
void Battle_Start(u8 isTest) {
    BattleTask *task;

    Screen_ClearVideoMain();
    Screen_ClearVideoSub();
    task = Task_Create(Battle_Task, 0x118);
    task->isTest = isTest;
    task->state = BATTLE_STATE_INIT;
    task->step = 0;
    gTurnCardsIconsDue = 0;
    if (!IsLinkBattle()) {
        return;
    }
    Link_SetReceiver(BattleLink_OnReceive);
    gBattleLinkMessage = LINK_GOT_NOTHING;
    task->toSend = LINK_SEND_NOTHING;
    task->received = LINK_GOT_NOTHING;
    task->partnerReady = 0;
    Battle_SetResult(BATTLE_RUNNING);
    task->linkBroken = 0;
    task->brokeAtRematch = 0;
}

/* 0x02227EC0 the task of the battle, one step per frame. A turn goes through these states:
   BUFFS         Battle_TickBuff for the unit; when a change of speed ends, the turn order is made anew
   AILMENTS      Battle_TickAilment; Battle_StatusActionOverride can put a command in place of a choice (asleep, disobeys, ...)
   COMMAND       own unit: the player chooses; ENEMY_COMMAND: AI_ChooseAction after 20 frames
   RESOLVE       bonuses of the neighbours (enemies get them only in a wireless battle), then Battle_ResolveAction works out all
                 results at once
   WRITE_SCRIPT, RUN_SCRIPT  the results become a command list, which is then shown
   then Battle_CheckEnd decides whether the battle is over. A lost battle costs every own Digimon 15 friendship. If it goes on, FORMATION
   brings in the reserve when Battle_IsFrontFallen asks for it, else NEXT_TURN follows; the next turn begins with SEED_RANDOM.
   Wireless battle: only the commands travel. Both consoles have the same random values (Battle_SeedRandTable) and work the results out
   for themselves; units 0 to 5 of the partner are 6 to 11 here. A lost connection ends the battle from the states without a choice of
   the player */
void Battle_Task(void) {
    BattleTask *task;
    BattleUnit *own;
    BattleStat *stat;
    s32 i;
    s32 j;
    s32 slot;
    s32 v;
    s32 command;
    u16 k;

    task = Task_GetCurrent();
    if (IsLinkBattle()) {
        if (task->linkBroken == 0) {
            if (Link_GetErrors()) {
                Link_SetFailed();
                if (task->state == BATTLE_STATE_SEED_RANDOM || task->state == BATTLE_STATE_BUFFS
                    || task->state == BATTLE_STATE_AILMENTS || task->state == BATTLE_STATE_SEND_COMMAND
                    || task->state == BATTLE_STATE_GET_COMMAND || task->state == BATTLE_STATE_WAIT_PARTNER_SHOWN
                    || task->state == BATTLE_STATE_RESOLVE || task->state == BATTLE_STATE_WRITE_SCRIPT) {
                    task->linkBroken = 2;
                    task->state = BATTLE_STATE_BROKEN_OFF;
                    task->step = 0;
                } else if (task->state == BATTLE_STATE_PARTNER_MOVES) {
                    if (task->step == PARTNER_STEP_WAIT_ANSWER) {
                        task->linkBroken = 2;
                        task->state = BATTLE_STATE_BROKEN_OFF;
                        task->step = 0;
                    }
                } else if (task->state == BATTLE_STATE_LINK_END) {
                    if (task->step >= LINK_END_SEND_READY && task->step < LINK_END_FREE) {
                        task->linkBroken = 2;
                        task->brokeAtRematch = (task->step >= LINK_END_ASK) ? 1 : 0;
                        task->step = LINK_END_BROKEN;
                    }
                }
            }
            if (task->linkBroken == 0) {
                BattleLink_HandleMessage(task);
            }
        }
    }

    for (i = 0; i < BATTLE_UNITS; i++) {
        gBattle->statsStarted[i] = 0;
    }

    switch (task->state) {
    case BATTLE_STATE_INIT:
        if (IsLinkBattle() && !Link_IsPartnerReady()) {
            break;
        }
        Battle_Init(task);
        break;

    case BATTLE_STATE_OPENING:
        Battle_PlayOpening(task);
        break;

    case BATTLE_STATE_SEED_RANDOM:
        Battle_SeedRandTable(task);
        break;

    case BATTLE_STATE_BUFFS: {
        u8 endedBuff = Battle_TickBuff(gBattle, gBattle->turns[task->turnHead].unit);

        if (endedBuff != BUFF_NONE && (endedBuff == BUFF_SPEED_UP || endedBuff == BUFF_SPEED_DOWN)) {
            gBattle->cardsChange = CARDS_REBUILD;
            gBattle->cardsStep = 0;
        }
        task->state = BATTLE_STATE_AILMENTS;
        break;
    }

    case BATTLE_STATE_AILMENTS: {
        Battle *b;
        BattleCmd *cmd;
        u8 ailment;

        if (gBattle->cardsChange != CARDS_STAY) {
            break;
        }
        gBattle->targetSide = 1;
        Battle_TickAilment(gBattle, gBattle->turns[task->turnHead].unit);
        b = gBattle;
        slot = b->turns[task->turnHead].unit;
        ailment = gBattle->units[slot].core.ailment;
        if (ailment != AILMENT_NONE) {
            gBattleShownStats[slot].ailment = ailment;
            BattleStats_Show(b->turns[task->turnHead].unit, 0);
        } else {
            gBattleShownStats[slot].ailment = AILMENT_NONE;
            BattleStats_Show(b->turns[task->turnHead].unit, 0);
        }
        stat = BattlePanel_GetStat(gBattle->turns[task->turnHead].unit);
        stat->ailment = gBattleShownStats[gBattle->turns[task->turnHead].unit].ailment;
        gTurnCardsIconsDue = 1;
        command = Battle_StatusActionOverride(gBattle, gBattle->turns[task->turnHead].unit);
        if (command == 0) {
            if (gBattle->turns[task->turnHead].unit < BATTLE_FIRST_ENEMY) {
                task->state = BATTLE_STATE_COMMAND;
                task->step = 0;
                break;
            }
            if (IsLocalBattle()) {
                task->state = BATTLE_STATE_ENEMY_COMMAND;
                task->frames = 20;
            } else {
                task->state = BATTLE_STATE_GET_COMMAND;
                task->step = 0;
            }
            break;
        }
        b = gBattle;
        cmd = &b->cmd;
        cmd->unit = b->turns[task->turnHead].unit;
        cmd->move = (u16)command;
        if (IsLocalBattle()) {
            task->state = BATTLE_STATE_RESOLVE;
            break;
        }
        if (gBattle->turns[task->turnHead].unit < BATTLE_FIRST_ENEMY) {
            task->toSend = LINK_SEND_COMMAND;
            task->state = BATTLE_STATE_SEND_COMMAND;
        } else {
            task->state = BATTLE_STATE_GET_COMMAND;
            task->step = 0;
        }
        break;
    }

    case BATTLE_STATE_COMMAND:
        CommandMenu_Run(task);
        break;

    case BATTLE_STATE_SEND_COMMAND:
        if (task->received != LINK_GOT_COMMAND_ANSWER) {
            break;
        }
        task->toSend = LINK_SEND_NOTHING;
        task->received = LINK_GOT_NOTHING;
        if (gBattle->cmd.newPositions[0] == 0) {
            task->state = BATTLE_STATE_RESOLVE;
        } else {
            task->state = BATTLE_STATE_WAIT_PARTNER_SHOWN;
            task->step = 0;
        }
        break;

    case BATTLE_STATE_GET_COMMAND:
        if (task->step == 0) {
            if (task->received == LINK_GOT_COMMAND) {
                task->toSend = LINK_SEND_GOT_COMMAND;
                task->step++;
            }
            break;
        }
        if (task->step == 1 && task->toSend == LINK_SEND_NOTHING && !Link_IsSending()) {
            gBattle->cmd.unit += BATTLE_FIRST_ENEMY;
            if (gBattle->cmd.newPositions[0] == 0) {
                task->state = BATTLE_STATE_RESOLVE;
            } else {
                task->state = BATTLE_STATE_PARTNER_MOVES;
                task->step = 0;
            }
        }
        break;

    case BATTLE_STATE_ENEMY_COMMAND:
        if (task->frames > 0) {
            task->frames--;
            break;
        }
        AI_ChooseAction(gBattle, gBattle->turns[task->turnHead].unit);
        task->state = BATTLE_STATE_RESOLVE;
        break;

    case BATTLE_STATE_PARTNER_MOVES:
        if (BattleLink_ShowPartnerMove(task) != 0) {
            task->state = BATTLE_STATE_RESOLVE;
        }
        break;

    case BATTLE_STATE_WAIT_PARTNER_SHOWN:
        if (task->step == 0) {
            if (task->received == LINK_GOT_SHOWN) {
                task->toSend = LINK_SEND_GOT_SHOWN;
                task->step++;
            }
            break;
        }
        if (task->step == 1 && task->toSend == LINK_SEND_NOTHING && !Link_IsSending()) {
            task->toSend = LINK_SEND_NOTHING;
            task->received = LINK_GOT_NOTHING;
            task->state = BATTLE_STATE_RESOLVE;
        }
        break;

    case BATTLE_STATE_RESOLVE: {
        s8 columns[BATTLE_COLUMNS];
        BattleUnit *unit;
        u16 k;

        gBattle->unusedFlag = 0;
        TurnCard_DeleteCurrent();
        QueuedSprite_Delete(SPRITE_CARD_BACK);
        Battle_GetUnitsByColumn(0, columns);
        Battle_FindNeighborBonuses(columns);
        Battle_ApplyNeighborBonuses(0);
        if (IsLinkBattle()) {
            Battle_GetUnitsByColumn(1, columns);
            Battle_FindNeighborBonuses(columns);
            Battle_ApplyNeighborBonuses(1);
        }
        unit = gBattle->units;
        for (k = 0; k < BATTLE_UNITS; unit++, k++) {
            gBattleShownStats[k].hp = gBattle->units[k].core.hp;
            gBattleShownStats[k].mp = gBattle->units[k].core.mp;
            gBattleShownStats[k].ailment = gBattle->units[k].core.ailment;
            if (unit->slot != NO_UNIT) {
                BattleStats_Show(k, 0);
                ((BattleStat *)BattlePanel_GetStat(k))->ailment = gBattleShownStats[k].ailment;
            }
        }
        Battle_ResolveAction(gBattle, gBattle->turns[task->turnHead].unit);
        gBattle->cameraMode = CAMERA_STANDS;
        task->state++;
    }
    /* fall through */
    case BATTLE_STATE_WRITE_SCRIPT:
        BattleScript_Write();
        task->pc = gBattle->script;
        task->wait = 0;
        task->state++;
        break;

    case BATTLE_STATE_RUN_SCRIPT: {
        u16 k;
        BattleUnit *unit;

        if (BattleScript_Run(task) == 0) {
            break;
        }
        unit = gBattle->units;
        for (k = 0; k < BATTLE_UNITS; unit++, k++) {
            if (unit->slot != NO_UNIT) {
                gBattleShownStats[k].hp = gBattle->units[k].core.hp;
                gBattleShownStats[k].mp = gBattle->units[k].core.mp;
                /* it has been revived */
                if (gBattle->units[k].core.hp > 0 && gBattle->units[k].core.ailment == AILMENT_DEATH) {
                    gBattle->units[k].core.ailment = AILMENT_NONE;
                }
                gBattleShownStats[k].ailment = gBattle->units[k].core.ailment;
                BattleStats_Show(k, 0);
            }
        }
        gBattle->cmd.newPositions[0] = 0;
        if (Battle_CheckEnd(0)) {
            if (IsLocalBattle()) {
                task->state = BATTLE_STATE_END;
                task->step = 0;
                task->frames = 60;
                if (gBattle->result != BATTLE_LOST) {
                    break;
                }
                own = gBattle->units;
                for (k = 0; k < SIDE_UNITS; own++, k++) {
                    if (own->id != 0) {
                        Digimon_LowerFriendship(own->id, 15);
                    }
                }
                BattleSetup_SetMusic(MUSIC_LOST);
            } else {
                task->state = BATTLE_STATE_LINK_END;
                task->step = 0;
            }
        } else {
            if (Battle_IsFrontFallen()) {
                task->state = BATTLE_STATE_FORMATION;
                task->step = 0;
            } else {
                task->state = BATTLE_STATE_NEXT_TURN;
                task->step = 0;
            }
            gBattle->cameraMode = CAMERA_SWAYS;
        }
        break;
    }

    case BATTLE_STATE_FORMATION:
        FormationChange_Run(task);
        break;

    case BATTLE_STATE_NEXT_TURN:
        if (gBattle->cardsChange == CARDS_STAY) {
            Battle_NextTurn(task);
        }
        break;

    case BATTLE_STATE_END:
        BattleEnd_Run(task);
        break;

    case BATTLE_STATE_LINK_END:
        LinkBattleEnd_Run(task);
        break;

    case BATTLE_STATE_CLOSE:
        if (task->isTest == 1) {
            DebugText_Stop();
            DebugText_Start(LAYER_SUB_BG3);
            Game_AllowReset();
            Game_Restart();
        } else if (IsLocalBattle()) {
            Battle_SetResult(BATTLE_ENDED);
        } else {
            Battle_SetResult((task->linkBroken == 0) ? BATTLE_ENDED : BATTLE_BROKEN_OFF);
            Link_RequestSave();
        }
        Task_End(Task_GetCurrent());
        BattleSetup_SetRandomEncounter(0);
        break;

    case BATTLE_STATE_BROKEN_OFF:
        BattleEnd_FadeOut(task);
        break;

    case BATTLE_STATE_TEST:
        /* A starts the encounter with the first four Digimon, without their traits, in random columns; SELECT ends */
        if (Keys_Pressed() & KEY_A) {
            s8 columns[BATTLE_COLUMNS];
            s32 *enemies;
            u16 place;

            Encounter_ChooseEnemies(task->testEncounter, 0);
            enemies = BattleSetup_GetEnemies();
            for (i = 0; i < BATTLE_COLUMNS; i++) {
                gBattle->enemyIds[i] = *enemies++;
            }
            Script_DoNothing(0);
            {
                s32 party[10] = {0};
                DigimonData *digimon;
                s32 n;

                for (n = 0; n < 4; n++) {
                    digimon = Digimon_GetByIndex(n);
                    place = Random_Below(BATTLE_COLUMNS);
                    for (;;) {
                        if (party[place] == 0) {
                            break;
                        }
                        place++;
                        if (place >= BATTLE_COLUMNS) {
                            place = 0;
                        }
                    }
                    party[place] = digimon->id;
                    digimon->traits[0] = digimon->traits[1] = digimon->traits[2] = digimon->traits[3] = NO_TRAIT;
                }
                Party_SetAll(party);
            }
            gBattle->items[0].id = TEST_ITEM;
            gBattle->items[0].count = BAG_STACK_MAX;
            for (i = 0; i < BATTLE_UNITS; i++) {
                if (BattleUnit_Assign((u8)i)) {
                    BattleUnit_Fill((u8)i);
                }
            }
            {
                s32 count = 0;
                s32 i;
                BattleUnit *unit = gBattle->units;

                for (i = 0; i <= BATTLE_LAST_OWN; unit++, i++) {
                    if (unit->slot != NO_UNIT) {
                        gBattle->formation[0][count] = i;
                        count++;
                    }
                }
            }
            {
                s32 i;
                BattleUnit *unit = &gBattle->units[BATTLE_FIRST_ENEMY];
                s32 count = 0;

                for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; unit++, i++) {
                    if (unit->slot != NO_UNIT) {
                        gBattle->formation[1][count] = i;
                        count++;
                    }
                }
            }
            BattleSetup_SetMusic(MUSIC_TEST);
            Sound_PlayMusic(BattleSetup_GetMusic());
            Battle_GetUnitsByColumn(0, columns);
            Battle_FindNeighborBonuses(columns);
            Battle_ApplyNeighborBonuses(0);
            Battle_ComputeTurnWaits(1);
            for (i = 0; i < TURNS; i++) {
                Battle_PickNextTurn(&gBattle->turns[i]);
            }
            Battle_StartScreens(task);
            Battle_LoadGraphics(task);
            Battle_CreateEnemySprites(task);
            task->state = BATTLE_STATE_OPENING;
            task->step = 0;
        } else if (Keys_Pressed() & KEY_SELECT) {
            Task_End(Task_GetCurrent());
        } else {
            if (Keys_Pressed() & (KEY_RIGHT | KEY_DOWN)) {
                task->testEncounter++;
            }
            if (Keys_Pressed() & (KEY_LEFT | KEY_UP)) {
                task->testEncounter--;
            }
            if (task->testEncounter < 0) {
                task->testEncounter = TEST_ENCOUNTERS - 1;
            } else if (task->testEncounter >= TEST_ENCOUNTERS) {
                task->testEncounter = 0;
            }
        }
        DebugText_SetColor(7);
        DebugText_Printf(4, 9, "Encount No: %d", task->testEncounter);
        break;
    }

    BattleCamera_Update();
    TargetGauges_Update();
    if (gBattle->barsAction) {
        PanelBars_Update();
    }
    if (gBattle->cardsChange == CARDS_REBUILD) {
        TurnCards_Rebuild(task);
    } else if (gBattle->cardsChange == CARDS_REMOVE_FALLEN) {
        TurnCards_RemoveFallen(task);
    }
    Battle_UpdateSounds();
    TurnCards_Update();
    FrontPanels_Update();
    QueuedSprite_UpdateAll();
    if (IsLinkBattle() && task->linkBroken == 0) {
        BattleLink_SendNext(task);
    }
}

/* 0x02228C70 the whole battle, for the other overlays */
void *Battle_Get(void) {
    return &gBattleWork;
}

/* 0x02228C7C random number from 0 to count - 1: the next value of the ring randTbl modulo count. The ring has 30 values and is filled
   anew before every turn (Battle_SeedRandTable); the values repeat only when one turn needs more than 30 */
s32 BattleRand(s32 count) {
    s32 r = gBattle->randTbl[gBattle->randIdx++] % count;

    if (gBattle->randIdx >= RANDOM_VALUES) {
        gBattle->randIdx = 0;
    }
    return r;
}

/* 0x02228CD0 loads the three files of a picture (Background_GetFiles): colours, tiles, screen */
void BattleLayer_Load(s32 graphic, void *layer) {
    BattleLayer *l = layer;
    char *const *files = Background_GetFiles(graphic);

    l->res[0] = File_LoadPalette(&l->out[0], files[0]);
    l->res[1] = File_LoadChars(&l->out[1], files[1]);
    l->res[2] = File_LoadScreen(&l->out[2], files[2]);
}

/* 0x02228D14 frees the three files that BattleLayer_Load has loaded; the pointers stay */
void BattleLayer_Release(void *layer) {
    BattleLayer *l = layer;
    void *p;

    p = l->res[0];
    if (p != NULL) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, p);
    p = l->res[1];
    if (p != NULL) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, p);
    p = l->res[2];
    if (p != NULL) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, p);
}

/* 0x02228D84 puts Battle.screenSwap into bit 15 of POWCNT1. The Apply functions run in the vertical blank; the Set functions
   from BattleVideo_SetScreenSwap on ask for them */
void BattleVideo_ApplyScreenSwap(void) {
    reg_GX_POWCNT = (gBattle->screenSwap << 15) | (reg_GX_POWCNT & ~POWCNT_MAIN_ON_TOP);
}

/* 0x02228DB4 graphics mode and BG3 of the sub screen after Battle.subMode: 1 = mode 3 (BG3 can turn, for the opening), 0 and 2 = mode 0
   with two different settings of BG3. The mask 0x43 keeps the priority and the mosaic bit */
void BattleVideo_ApplySubMode(void) {
    enum {
        TILES_AT_4000 = 4,
        COLORS_256 = 0x80,
        SIZE_256 = 0x4000       /* of a background that can turn */
    };
    u8 mode = gBattle->subMode;

    if (mode == 0) {
        GXS_SetGraphicsMode(0);
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | TILES_AT_4000;
    } else if (mode == 1) {
        GXS_SetGraphicsMode(3);
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | TILES_AT_4000 | SIZE_256;
    } else if (mode == 2) {
        GXS_SetGraphicsMode(0);
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | TILES_AT_4000 | COLORS_256;
    }
}

/* 0x02228E4C blending of the main screen */
void BattleVideo_ApplyBlendMain(void) {
    Battle *b = gBattle;

    G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, b->blendMain[0], b->blendMain[1], b->blendMain[2], b->blendMain[3]);
}

/* 0x02228E84 blending of the sub screen */
void BattleVideo_ApplyBlendSub(void) {
    Battle *b = gBattle;
    G2x_SetBlendAlpha_(REG_DB_BLDCNT_ADDR, b->blendSub[0], b->blendSub[1], b->blendSub[2], b->blendSub[3]);
}

/* 0x02228EBC only the two weights of the sub screen's blending */
void BattleVideo_ApplyAlphaSub(void) {
    reg_G2S_DB_BLDALPHA = gBattle->blendSub[2] | (gBattle->blendSub[3] << 8);
}

/* 0x02228EE8 no blending on the main screen */
void BattleVideo_ApplyNoBlendMain(void) {
    reg_G2_BLDCNT = 0;
}

/* 0x02228EFC no blending on the sub screen */
void BattleVideo_ApplyNoBlendSub(void) {
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x02228F10 what each unit of a side gets from its neighbours: the effect and value of the trait at 0x2C of the species that lives in the
   column to the left and to the right. columns: from Battle_GetUnitsByColumn. The value is asked for with base 0, so a trait that
   gives a percentage gives nothing here */
void Battle_FindNeighborBonuses(s8 *columns) {
    long i;

    for (i = 0; i < BATTLE_COLUMNS; i++) {
        gBattle->neighborBonuses[i][0].effect = gBattle->neighborBonuses[i][1].effect = 0;
        gBattle->neighborBonuses[i][0].value = gBattle->neighborBonuses[i][1].value = 0;
        if (columns[i] == NO_UNIT) {
            continue;
        }
        if (i > 0 && columns[i - 1] != NO_UNIT) {
            UnitCore *left = &gBattle->units[columns[i - 1]].core;

            if (left->hp > 0) {
                u8 *species = Species_GetRecord(left->species);

                gBattle->neighborBonuses[i][0].effect = Trait_GetEffect(species[0x2C]);
                gBattle->neighborBonuses[i][0].value = Trait_GetValue(species[0x2C], 0);
            }
        }
        if (i < BATTLE_COLUMNS - 1 && columns[i + 1] != NO_UNIT) {
            UnitCore *right = &gBattle->units[columns[i + 1]].core;

            if (right->hp > 0) {
                u8 *species = Species_GetRecord(right->species);

                gBattle->neighborBonuses[i][1].effect = Trait_GetEffect(species[0x2C]);
                gBattle->neighborBonuses[i][1].value = Trait_GetValue(species[0x2C], 0);
            }
        }
    }
}

/* 0x0222907C puts the bonuses of Battle_FindNeighborBonuses into the units of a side (0 = own, 1 = enemies): stats[..][STAT_FORMATION] of
   attack, defense, spirit and speed becomes 0 for all six, then the front gets both values added. The row is the effect - 1
   (TRAIT_ATTACK is row 0); nothing checks that it is below 4 */
void Battle_ApplyNeighborBonuses(s32 side) {
    s32 i;
    s32 j;
    s8 first = (side == 0) ? 0 : BATTLE_FIRST_ENEMY;

    for (i = 0; i < SIDE_UNITS; i++) {
        if (gBattle->units[first + i].slot != NO_UNIT) {
            UnitCore *core = &gBattle->units[first + i].core;

            for (j = 0; j <= STAT_SPEED; j++) {
                core->stats[j][STAT_FORMATION] = 0;
            }
        }
    }
    for (i = 0; i < FRONT_UNITS; i++) {
        s8 index = gBattle->formation[side][i];

        if (index != NO_UNIT) {
            BattleUnit *unit = &gBattle->units[index];
            UnitCore *core = &unit->core;

            for (j = 0; j < BATTLE_COLUMNS; j++) {
                if (unit->position & (POSITION_FIRST >> j)) {
                    u8 effect = gBattle->neighborBonuses[j][0].effect;

                    if (effect != 0) {
                        core->stats[effect - 1][STAT_FORMATION] += gBattle->neighborBonuses[j][0].value;
                    }
                    effect = gBattle->neighborBonuses[j][1].effect;
                    if (effect != 0) {
                        core->stats[effect - 1][STAT_FORMATION] += gBattle->neighborBonuses[j][1].value;
                    }
                    break;
                }
            }
        }
    }
}

/* 0x022291E8 fills columns[5] with the units of the front of a side that have HP left, NO_UNIT = nobody stands there */
void Battle_GetUnitsByColumn(s32 side, s8 *columns) {
    s32 i;
    s32 j;

    for (i = 0; i < BATTLE_COLUMNS; i++) {
        columns[i] = NO_UNIT;
    }
    for (i = 0; i < FRONT_UNITS; i++) {
        s8 index = gBattle->formation[side][i];

        if (index != NO_UNIT) {
            BattleUnit *unit = &gBattle->units[index];

            if (unit->core.hp > 0) {
                for (j = 0; j < BATTLE_COLUMNS; j++) {
                    if (unit->position & (POSITION_FIRST >> j)) {
                        columns[j] = index;
                        break;
                    }
                }
            }
        }
    }
}

/* 0x0222928C from here to 0x02229304: entries for the other overlays, each one jumps to the function of the same meaning in arm9 */
void BattleSprites_UpdateAll(void) {
    QueuedSprite_UpdateAll();
}

/* 0x02229298 jumps to arm9 0x02058B74 */
void BattleSprites_InitAll(void) {
    QueuedSprite_InitAll();
}

/* 0x022292A4 jumps to arm9 0x020592D4 */
void Battle_UpdatePanels(void) {
    BattlePanel_UpdateAll();
}

/* 0x022292B0 jumps to arm9 0x0205967C */
void Battle_InitPanels(void) {
    BattlePanel_InitAll();
}

/* 0x022292BC jumps to arm9 0x02059724 */
void Battle_FreePanelTexts(void) {
    BattlePanel_FreeTexts();
}

/* 0x022292C8 jumps to arm9 0x02059914: gives a unit a place for its panel */
void Battle_ReservePanel(s8 unit) {
    BattlePanel_Reserve(unit);
}

/* 0x022292D4 jumps to arm9 0x02059940: makes the panel, x and y in pixels */
void Battle_CreatePanel(s8 unit, s16 x, s16 y) {
    BattlePanel_Create(unit, x, y);
}

/* 0x022292E0 jumps to arm9 0x02059E38 */
void Battle_DeletePanel(s8 unit) {
    BattlePanel_Delete(unit);
}

/* 0x022292EC jumps to arm9 0x02059E9C */
void Battle_SetPanelPos(s8 unit, s16 x, s16 y) {
    BattlePanel_SetPos(unit, x, y);
}

/* 0x022292F8 jumps to arm9 0x0205A1D4 */
void Battle_SetPanelPriority(s8 unit, u16 priority) {
    BattlePanel_SetPriority(unit, priority);
}

/* 0x02229304 jumps to arm9 0x0205A238: the values of one of the player's Digimon, HP and MP run there from the old ones */
void Battle_SetPanelStat(s8 unit, s32 digimonId, s16 oldHp, s16 oldMp) {
    BattlePanel_SetStat(unit, digimonId, oldHp, oldMp);
}

/* 0x02229310 starts the background of the battle, the pictures of the enemies, the effects, and the fonts of both screens; the camera may
   go as far as the background is larger than the screen, and stands */
void Battle_StartScreens(BattleTask *task) {
    BattleBg_Start();
    BattleSprite_Init();
    BattleSprite_Start(0, -1);
    BattleSprite_Start(-1, 640);
    BattleBg_Show(BattleSetup_GetBackground(), 135, CAMERA_BATTLE_Y);
    BgEffect_Init();
    EffectSprite_Init();
    EffectScript_Init();
    TextList_InitAll();
    DebugText_Stop();
    /* BG0 of the sub screen: tiles at 0x18000, screen at 0x3000, 512 pixels wide */
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4618;
    Font_LoadMain(FONT_00, 1, 10);
    Font_LoadMain(FONT_DG, 2, 16);
    Font_LoadMain(FONT_S, 3, 16);
    Font_LoadMain(FONT_S2, 4, 16);
    Font_LoadSub(FONT_00, 5, 12);
    Font_LoadSub(FONT_DG, 6, 14);
    Font_LoadSub(FONT_S, 7, 14);
    Font_LoadSub(FONT_S2, 8, 14);
    Font_LoadSub(FONT_DG, 9, 16);
    Font_LoadSub(FONT_S, 10, 16);
    Font_LoadSub(FONT_S2, 11, 16);
    gBattle->cameraMaxX = gBattleBgScroll.backWidth * 8 - SCREEN_WIDTH;
    gBattle->cameraMaxY = gBattleBgScroll.backHeight * 8 - SCREEN_HEIGHT;
    gBattle->cameraMode = CAMERA_STANDS;
    gBattle->cameraGoesRight = 1;
}

/* 0x02229488 loads the pictures of Battle.layers that the main screen needs, the sub screen of the opening, the cards and the front panels.
   Tiles in video memory get only [7] and [4]; the bars [2] and [3] get theirs while they are open (PanelBars_Update) */
void Battle_LoadGraphics(BattleTask *task) {
    Battle *battle;
    BattleLayer *bg;
    u32 colors;

    Window_SetLayersMain(1, 1);
    BattleLayer_Load(1, &gBattle->layers[0]);
    BattleLayer_Load(2, &gBattle->layers[1]);
    BattleLayer_Load(0, &gBattle->layers[2]);
    BattleLayer_Load(7, &gBattle->layers[3]);
    BattleLayer_Load(12, &gBattle->layers[7]);
    bg = &gBattle->layers[7];
    bg->tile = Video_LoadCharsMain(1, NEW_TILES, bg->out[1]);
    BattleLayer_Load(10, &gBattle->layers[4]);
    battle = gBattle;
    bg = &battle->layers[4];
    bg->tile = Video_LoadCharsMain(1, NEW_TILES, bg->out[1]);
    colors = Palette_GetSize(battle->layers[4].res[0], bg->out[0]) / sizeof(u16);
    Palette_LoadMain(15 * PALETTE_ROW, colors, bg->out[0]->data);
    Background_SetScrollMain(1, 0, 0);
    Background_SetPrioritiesMain(2, 0, 1, 3);
    BattleSubScreen_LoadOpening();
    TurnCards_Init();
    FrontPanels_Init();
}

/* 0x022295D0 makes the pictures and icons of the enemies, counts every species as met and points the camera at the first enemy. An enemy
   of several parts has all its pictures, but only the first part gets an icon and is counted; its pictures are shown at once.
   Then the first turns go to the cards: the reserve (units 3 to 5) is left out, turnHead skips it */
void Battle_CreateEnemySprites(BattleTask *task) {
    s32 i;
    s32 k;
    u8 withShadow;
    u16 column;
    BattleUnit *enemy;
    s32 pictures;
    s32 picture;
    BOOL isLink;
    BattleTurn *turn;
    s32 j;

    withShadow = gBattle->isMultiEnemy == 0;
    pictures = 0;
    enemy = &gBattle->units[BATTLE_FIRST_ENEMY];
    for (i = BATTLE_FIRST_ENEMY; i < BATTLE_UNITS; i++, enemy++) {
        if (enemy->slot != NO_UNIT) {
            for (k = 0; k < BATTLE_COLUMNS; k++) {
                if (enemy->position == (POSITION_FIRST >> k)) {
                    column = k;
                    break;
                }
            }
            if (IsSpecies(enemy, SPECIES_NO_SHADOW)) {
                withShadow = 0;
            }
            picture = Species_GetBattleSprite(enemy->core.species);
            if (picture != NO_PICTURE) {
                BattleSprite_Create(picture, -1, -1, pictures, pictures, column, gBattle->isMultiEnemy, withShadow, BATTLE_SPRITE_MAIN);
                BattleSprite_SetAnim(pictures, 0, ANIM_FOREVER, BATTLE_SPRITE_MAIN);
                if (gBattle->isMultiEnemy != 1 || enemy->id == MultiEnemy_GetFirstPart(enemy->id)) {
                    QueuedSprite_Create(Species_GetBattleIcon(enemy->core.species),
                                        gEnemyIconPlaces[column].x - 8, gEnemyIconPlaces[column].y,
                                        i - BATTLE_FIRST_ENEMY, 0, i + (SPRITE_ENEMY_ICONS - BATTLE_FIRST_ENEMY));
                    if ((i - BATTLE_FIRST_ENEMY) & 1) {
                        QueuedSprite_SetOrder(i + (SPRITE_ENEMY_ICONS - BATTLE_FIRST_ENEMY), 1);
                    }
                    SpeciesCount_AddMet(enemy->core.species, 1);
                } else {
                    BattleSprite_ClearFlags(pictures, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
                }
                pictures = (u8)(pictures + 1);
            }
        }
    }
    enemy = &gBattle->units[BATTLE_FIRST_ENEMY];
    for (i = 0; i < SIDE_UNITS; i++, enemy++) {
        if (enemy->slot != NO_UNIT &&
            (gBattle->isMultiEnemy == 0 || (gBattle->isMultiEnemy == 1 && enemy->id == MultiEnemy_GetFirstPart(enemy->id)))) {
            for (k = 0; k < BATTLE_COLUMNS; k++) {
                if (enemy->position & (POSITION_FIRST >> k)) {
                    break;
                }
            }
            break;
        }
    }
    BattleBg_SetScroll(gEnemyCameraX[k], CAMERA_BATTLE_Y);
    if (gBattle->isMultiEnemy == 1) {
        pictures = 1;
    }
    gBattle->enemyPictures = pictures;
    task->turnHead = 0;
    turn = &gBattle->turns[0];
    for (i = 0; i < TURNS; i++, turn++) {
        if (!(turn->unit > FRONT_UNITS - 1 && turn->unit < BATTLE_FIRST_ENEMY)) {
            TurnCard_SetCurrentUnit(turn->unit);
            break;
        }
        task->turnHead++;
    }
    /* begins with the entry of the current unit: the first card moves over to the main screen when the turn begins */
    for (j = 0; j < NEXT_CARDS; j++, turn++) {
        if (!(turn->unit > FRONT_UNITS - 1 && turn->unit < BATTLE_FIRST_ENEMY)) {
            TurnCard_SetNextUnit(j, turn->unit);
            gFirstNextUnits[j] = turn->unit;
        } else {
            j--;
        }
    }
    QueuedSprite_Create(BATTLE_IMAGE_NEXT_TITLE, -104, 128, 15, 0, SPRITE_NEXT_TITLE);
    BattleVideo_SetBlendMain(PLANE_BG1, PLANE_BG3 | PLANE_SPRITES | PLANE_BACK_COLOR, 31, 6);
    QueuedSprite_Create(BATTLE_IMAGE_COST, 120, 48, 5, 0, SPRITE_MOVE_INFO);
    QueuedSprite_Create(BATTLE_IMAGE_POWER, 188, 48, 5, 0, SPRITE_MOVE_INFO + 1);
    QueuedSprite_Create(BATTLE_IMAGE_RANGE, 120, 64, 5, 0, SPRITE_MOVE_INFO + 2);
    QueuedSprite_Create(BATTLE_IMAGE_ELEMENT, 186, 64, 5, 0, SPRITE_MOVE_INFO + 3);
    for (i = 0; i < 8; i++) {
        QueuedSprite_Create(gElementIconImages[i], 224, 64, 6, 0, i + SPRITE_ELEMENTS);
    }
    QueuedSprite_Create(IMAGE_BAG_ITEM, 120, 16, 4, 0, SPRITE_MOVE_INFO_BACK);
    isLink = (BattleSetup_GetFlags() & BATTLE_FLAG_LINK) != 0;
    if (isLink) {
        LinkIcon_ShowSub(7, 15);
    }
}

/* 0x02229A48 looks who takes the place unitIndex of Battle.units and enters slot, id and position; 0 = the place stays empty.
   Own side: the Digimon of the party in their order, 0 to 5, in a wireless battle or with BATTLE_FLAG_ACTIVE_ONLY only 0 to 2. The first
   five places of the party are the columns of the front; a Digimon behind them gets the column 2 + (number - 3).
   Enemies: enemyIds by column, or the three Digimon of the other player */
s32 BattleUnit_Assign(u8 unitIndex) {
    BattleUnit *unit = &gBattle->units[unitIndex];
    u8 source = 0;      /* 1 = party, 2 = enemies, 3 = the other player */
    s32 *ids;
    s32 j;
    u8 n;

    if (unitIndex <= BATTLE_LAST_OWN) {
        if ((HasBattleFlag(BATTLE_FLAG_LINK) || HasBattleFlag(BATTLE_FLAG_ACTIVE_ONLY)) && unitIndex <= FRONT_UNITS - 1) {
            source = 1;
        } else if (LacksBattleFlag(BATTLE_FLAG_LINK) && LacksBattleFlag(BATTLE_FLAG_ACTIVE_ONLY)) {
            source = 1;
        }
    } else {
        if (HasBattleFlag(BATTLE_FLAG_LINK) && unitIndex <= BATTLE_FIRST_ENEMY + FRONT_UNITS - 1) {
            source = 3;
        } else {
            source = 2;
        }
    }
    if (source == 1) {
        ids = Party_GetIds();
        n = 0;
        for (j = 0; j < PARTY_SIZE; j++, ids++) {
            if (*ids != 0) {
                if (unitIndex == n) {
                    unit->slot = n;
                    unit->id = *ids;
                    if (j < BATTLE_COLUMNS) {
                        unit->position = POSITION_FIRST >> j;
                    } else {
                        unit->position = (POSITION_FIRST >> 2) >> (n - FRONT_UNITS);
                    }
                    return 1;
                }
                n++;
            }
        }
    } else if (source == 2) {
        n = BATTLE_FIRST_ENEMY;
        if (LacksBattleFlag(BATTLE_FLAG_LINK)) {
            for (j = 0; j < BATTLE_COLUMNS; j++) {
                s32 id = gBattle->enemyIds[j];

                if (id != -1 && id != 0xFFFF) {
                    if (unitIndex == n) {
                        unit->slot = unitIndex;
                        unit->id = gBattle->enemyIds[j];
                        unit->position = POSITION_FIRST >> j;
                        return 1;
                    }
                    n++;
                }
            }
        }
    } else if (source == 3) {
        ids = LinkOpponent_GetFormation();
        n = BATTLE_FIRST_ENEMY;
        for (j = 0; j < BATTLE_COLUMNS; j++, ids++) {
            if (*ids != 0) {
                if (unitIndex == n) {
                    unit->slot = n;
                    unit->id = *ids;
                    unit->position = POSITION_FIRST >> j;
                    return 1;
                }
                n++;
            }
        }
    }
    unit->slot = NO_UNIT;
    return 0;
}

/* 0x02229C90 fills the values of a unit that BattleUnit_Assign has entered.
   Attack, defense, spirit, speed, evasion and the resistances: the value of the Digimon or enemy + the bonus of traits and equipment
   (StatBonus_); accuracy is the bonus alone. Buffs and neighbours are kept apart from these in the other columns of stats.
   Wireless battle: HP, MP and the four values * percent / 100 after the handicap of the side, HP and MP full, friendship 100 for all.
   Enemies: speed * (100 + r) / 100, r = 0 to 10 below 100 speed, else 0 to 4 (at least 1); friendship 50 to 89 at random.
   Moves of the own side: the four that the species learns count only from their level on (learnLevels), then the three others, then the
   move of the species; enemies have their five moves without a look at the level */
void BattleUnit_Fill(u8 unitIndex) {
    static s32 sHandicapPercents[4] = {
        100, 90, 70, 50,
    };
    BattleUnit *unit;
    UnitCore *core;
    DigimonData *digimon;
    Species *species;
    EnemyData *enemy;
    MoveRecord *move;
    s32 percent;
    s32 value;
    s32 enemySpecies;
    s32 i;
    u8 n;
    s8 statIndex;

    unit = &gBattle->units[unitIndex];
    core = &unit->core;
    core->flags = 0;

    if ((u32)unitIndex <= BATTLE_LAST_OWN) {
        digimon = Digimon_Find(unit->id);
        species = Species_GetRecord(digimon->species);
        core->species = digimon->species;
        core->family = digimon->family;
        core->level = digimon->level;
        core->hp = digimon->hp;
        core->shownHp = digimon->hp;
        core->maxHp = digimon->hpMax;
        core->mp = digimon->mp;
        core->maxMp = digimon->mpMax;
        core->stats[STAT_ATTACK][STAT_BASE] = digimon->stat[STAT_ATTACK];
        core->stats[STAT_ATTACK][STAT_BASE] += StatBonus_GetAttack(OWNER_PLAYER, unit->id);
        core->stats[STAT_DEFENSE][STAT_BASE] = digimon->stat[STAT_DEFENSE];
        core->stats[STAT_DEFENSE][STAT_BASE] += StatBonus_GetDefense(OWNER_PLAYER, unit->id);
        core->stats[STAT_SPIRIT][STAT_BASE] = digimon->stat[STAT_SPIRIT];
        core->stats[STAT_SPIRIT][STAT_BASE] += StatBonus_GetSpirit(OWNER_PLAYER, unit->id);
        core->stats[STAT_SPEED][STAT_BASE] = digimon->stat[STAT_SPEED];
        core->stats[STAT_SPEED][STAT_BASE] += StatBonus_GetSpeed(OWNER_PLAYER, unit->id);
        if (IsLinkBattle()) {
            percent = sHandicapPercents[LinkBattle_GetHandicap(0)];
            core->shownHp = core->hp = core->maxHp = core->maxHp * percent / 100;
            core->mp = core->maxMp = core->maxMp * percent / 100;
            core->stats[STAT_ATTACK][STAT_BASE] = core->stats[STAT_ATTACK][STAT_BASE] * percent / 100;
            core->stats[STAT_DEFENSE][STAT_BASE] = core->stats[STAT_DEFENSE][STAT_BASE] * percent / 100;
            core->stats[STAT_SPIRIT][STAT_BASE] = core->stats[STAT_SPIRIT][STAT_BASE] * percent / 100;
            core->stats[STAT_SPEED][STAT_BASE] = core->stats[STAT_SPEED][STAT_BASE] * percent / 100;
        }
        core->stats[STAT_ACCURACY][STAT_BASE] = 0;
        core->stats[STAT_ACCURACY][STAT_BASE] += StatBonus_GetAccuracy(OWNER_PLAYER, unit->id);
        core->stats[STAT_EVADE][STAT_BASE] = digimon->evasion;
        core->stats[STAT_EVADE][STAT_BASE] += StatBonus_GetEvade(OWNER_PLAYER, unit->id);
        if (IsLinkBattle()) {
            core->friendship = LINK_FRIENDSHIP;
        } else {
            core->friendship = digimon->friendship;
        }
        core->critBonus = StatBonus_GetCritical(OWNER_PLAYER, unit->id);
        core->flatDamage = StatBonus_GetDamage(OWNER_PLAYER, unit->id);
        for (i = 0; i < 8; i++) {
            core->stats[STAT_RESIST + i][STAT_BASE] = digimon->resist[i];
            core->stats[STAT_RESIST + i][STAT_BASE] += StatBonus_GetElementResist(OWNER_PLAYER, unit->id, i);
        }
        for (i = 0; i < 6; i++) {
            core->ailmentResist[i] = StatBonus_GetAilmentResist(OWNER_PLAYER, unit->id, i);
        }
        n = 0;
        for (i = 0; i < UNIT_MOVES; i++) {
            move = Move_GetRecord(digimon->moves[i]);
            if (move != NULL) {
                if ((i < LEARNED_MOVES && species->learnLevels[i] <= core->level) || i >= LEARNED_MOVES) {
                    core->moves[n].id = digimon->moves[i];
                    if (move->mpCost <= core->mp) {
                        core->moves[n].noMp = 0;
                    } else {
                        core->moves[n].noMp = 1;
                    }
                    core->moves[n].targeting = move->t.w.range;
                    core->moves[n].targeting |= move->t.w.count << 8;
                    if (move->t.b.fixed == 0) {
                        core->moves[n].targeting |= TARGETING_MOVABLE;
                    } else {
                        core->moves[n].targeting &= ~TARGETING_MOVABLE;
                    }
                    n++;
                }
            }
        }
        move = Move_GetRecord(species->ownMove);
        if (move != NULL) {
            core->moves[n].id = species->ownMove;
            if (move->mpCost <= core->mp) {
                core->moves[n].noMp = 0;
            } else {
                core->moves[n].noMp = 1;
            }
            core->moves[n].targeting = move->t.w.range;
            core->moves[n].targeting |= move->t.w.count << 8;
            if (move->t.b.fixed == 0) {
                core->moves[n].targeting |= TARGETING_MOVABLE;
            } else {
                core->moves[n].targeting &= ~TARGETING_MOVABLE;
            }
            n++;
        }
        for (i = n; i < UNIT_MOVES; i++) {
            core->moves[i].noMp = 1;
            core->moves[i].id = -1;
        }
        core->elements = species->elements;
        core->ailment = AILMENT_NONE;
        core->ailmentTurns = 0;
        core->buff = BUFF_NONE;
        core->buffTurns = 0;
        for (i = 0; i < 4; i++) {
            core->traits[i] = digimon->traits[i];
        }
        core->unusedC4 = 0;
    } else if (IsLocalBattle()) {
        enemy = Enemy_GetRecord(unit->id);
        core->species = enemy->species;
        if (gBattle->isMultiEnemy == 1) {
            enemySpecies = enemy->species;
            if (enemySpecies == MultiEnemy_GetFirstPart(enemySpecies)) {
                Species_Register(enemySpecies);
            }
        } else {
            Species_Register(enemy->species);
        }
        core->family = enemy->family;
        core->level = enemy->level;
        core->hp = core->maxHp = enemy->hp;
        core->mp = core->maxMp = enemy->mp;
        core->stats[STAT_ATTACK][STAT_BASE] = enemy->attack;
        core->stats[STAT_ATTACK][STAT_BASE] += StatBonus_GetAttack(OWNER_ENEMY, unit->id);
        core->stats[STAT_DEFENSE][STAT_BASE] = enemy->defense;
        core->stats[STAT_DEFENSE][STAT_BASE] += StatBonus_GetDefense(OWNER_ENEMY, unit->id);
        core->stats[STAT_SPIRIT][STAT_BASE] = enemy->spirit;
        core->stats[STAT_SPIRIT][STAT_BASE] += StatBonus_GetSpirit(OWNER_ENEMY, unit->id);
        core->stats[STAT_SPEED][STAT_BASE] = enemy->speed;
        core->stats[STAT_SPEED][STAT_BASE] += StatBonus_GetSpeed(OWNER_ENEMY, unit->id);
        if (core->stats[STAT_SPEED][STAT_BASE] < 100) {
            value = Random_BelowSigned(11);
        } else {
            value = Random_BelowSigned(5);
        }
        core->stats[STAT_SPEED][STAT_BASE] +=
            core->stats[STAT_SPEED][STAT_BASE] * (value + 100) / 100 - core->stats[STAT_SPEED][STAT_BASE];
        if (core->stats[STAT_SPEED][STAT_BASE] <= 0) {
            core->stats[STAT_SPEED][STAT_BASE] = 1;
        }
        core->stats[STAT_ACCURACY][STAT_BASE] = 0;
        core->stats[STAT_ACCURACY][STAT_BASE] += StatBonus_GetAccuracy(OWNER_ENEMY, unit->id);
        core->stats[STAT_EVADE][STAT_BASE] = enemy->evade;
        core->stats[STAT_EVADE][STAT_BASE] += StatBonus_GetEvade(OWNER_ENEMY, unit->id);
        core->friendship = Random_Below(40) + 50;
        core->critBonus = StatBonus_GetCritical(OWNER_ENEMY, unit->id);
        core->flatDamage = StatBonus_GetDamage(OWNER_ENEMY, unit->id);
        for (i = 0; i < 8; i++) {
            core->stats[STAT_RESIST + i][STAT_BASE] = enemy->resist[i];
            core->stats[STAT_RESIST + i][STAT_BASE] += StatBonus_GetElementResist(OWNER_ENEMY, unit->id, i);
        }
        for (i = 0; i < 6; i++) {
            core->ailmentResist[i] = StatBonus_GetAilmentResist(OWNER_ENEMY, unit->id, i);
        }
        for (i = 0; i <= ENEMY_MOVES - 1; i++) {
            core->moves[i].noMp = 1;
            if (enemy->moves[i] != NO_MOVE && enemy->moves[i] != -1) {
                move = Move_GetRecord(enemy->moves[i]);
                core->moves[i].id = enemy->moves[i];
                core->moves[i].noMp = 0;
                core->moves[i].targeting = move->t.w.range;
                core->moves[i].targeting |= move->t.w.count << 8;
                if (move->t.b.fixed == 0) {
                    core->moves[i].targeting |= TARGETING_MOVABLE;
                } else {
                    core->moves[i].targeting &= ~TARGETING_MOVABLE;
                }
            }
        }
        core->ailment = AILMENT_NONE;
        core->ailmentTurns = 0;
        core->buff = BUFF_NONE;
        core->buffTurns = 0;
        core->elements = enemy->elements;
        for (i = 0; i < 4; i++) {
            core->traits[i] = enemy->traits[i];
        }
        core->unusedC4 = 0;
    } else {
        digimon = LinkOpponent_GetDigimon((s8)(unitIndex - BATTLE_FIRST_ENEMY));
        species = Species_GetRecord(digimon->species);
        core->species = digimon->species;
        core->family = digimon->family;
        core->level = digimon->level;
        core->hp = digimon->hp;
        core->maxHp = digimon->hpMax;
        core->mp = digimon->mp;
        core->maxMp = digimon->mpMax;
        core->stats[STAT_ATTACK][STAT_BASE] = digimon->stat[STAT_ATTACK];
        core->stats[STAT_ATTACK][STAT_BASE] += StatBonus_GetAttack(OWNER_OPPONENT, unit->id);
        core->stats[STAT_DEFENSE][STAT_BASE] = digimon->stat[STAT_DEFENSE];
        core->stats[STAT_DEFENSE][STAT_BASE] += StatBonus_GetDefense(OWNER_OPPONENT, unit->id);
        core->stats[STAT_SPIRIT][STAT_BASE] = digimon->stat[STAT_SPIRIT];
        core->stats[STAT_SPIRIT][STAT_BASE] += StatBonus_GetSpirit(OWNER_OPPONENT, unit->id);
        core->stats[STAT_SPEED][STAT_BASE] = digimon->stat[STAT_SPEED];
        core->stats[STAT_SPEED][STAT_BASE] += StatBonus_GetSpeed(OWNER_OPPONENT, unit->id);
        percent = sHandicapPercents[LinkBattle_GetHandicap(1)];
        value = core->maxHp * percent / 100;
        core->maxHp = value;
        core->hp = value;
        value = core->maxMp * percent / 100;
        core->maxMp = value;
        core->mp = value;
        core->stats[STAT_ATTACK][STAT_BASE] = core->stats[STAT_ATTACK][STAT_BASE] * percent / 100;
        core->stats[STAT_DEFENSE][STAT_BASE] = core->stats[STAT_DEFENSE][STAT_BASE] * percent / 100;
        core->stats[STAT_SPIRIT][STAT_BASE] = core->stats[STAT_SPIRIT][STAT_BASE] * percent / 100;
        core->stats[STAT_SPEED][STAT_BASE] = core->stats[STAT_SPEED][STAT_BASE] * percent / 100;
        core->stats[STAT_ACCURACY][STAT_BASE] = 0;
        core->stats[STAT_ACCURACY][STAT_BASE] += StatBonus_GetAccuracy(OWNER_OPPONENT, unit->id);
        core->stats[STAT_EVADE][STAT_BASE] = digimon->evasion;
        core->stats[STAT_EVADE][STAT_BASE] += StatBonus_GetEvade(OWNER_OPPONENT, unit->id);
        if (IsLinkBattle()) {
            core->friendship = LINK_FRIENDSHIP;
        } else {
            core->friendship = digimon->friendship;
        }
        core->critBonus = StatBonus_GetCritical(OWNER_OPPONENT, unit->id);
        core->flatDamage = StatBonus_GetDamage(OWNER_OPPONENT, unit->id);
        for (i = 0; i < 8; i++) {
            core->stats[STAT_RESIST + i][STAT_BASE] = digimon->resist[i];
            core->stats[STAT_RESIST + i][STAT_BASE] += StatBonus_GetElementResist(OWNER_OPPONENT, unit->id, i);
        }
        for (i = 0; i < 6; i++) {
            core->ailmentResist[i] = StatBonus_GetAilmentResist(OWNER_OPPONENT, unit->id, i);
        }
        n = 0;
        for (i = 0; i < UNIT_MOVES; i++) {
            move = Move_GetRecord(digimon->moves[i]);
            if (move != NULL) {
                if ((i < LEARNED_MOVES && species->learnLevels[i] <= core->level) || i >= LEARNED_MOVES) {
                    core->moves[n].id = digimon->moves[i];
                    if (move->mpCost <= core->mp) {
                        core->moves[n].noMp = 0;
                    } else {
                        core->moves[n].noMp = 1;
                    }
                    core->moves[n].targeting = move->t.w.range;
                    core->moves[n].targeting |= move->t.w.count << 8;
                    if (move->t.b.fixed == 0) {
                        core->moves[n].targeting |= TARGETING_MOVABLE;
                    } else {
                        core->moves[n].targeting &= ~TARGETING_MOVABLE;
                    }
                    n++;
                }
            }
        }
        move = Move_GetRecord(species->ownMove);
        if (move != NULL) {
            core->moves[n].id = species->ownMove;
            if (move->mpCost <= core->mp) {
                core->moves[n].noMp = 0;
            } else {
                core->moves[n].noMp = 1;
            }
            core->moves[n].targeting = move->t.w.range;
            core->moves[n].targeting |= move->t.w.count << 8;
            if (move->t.b.fixed == 0) {
                core->moves[n].targeting |= TARGETING_MOVABLE;
            } else {
                core->moves[n].targeting &= ~TARGETING_MOVABLE;
            }
            n++;
        }
        for (i = n; i < UNIT_MOVES; i++) {
            core->moves[i].noMp = 1;
            core->moves[i].id = -1;
        }
        core->ailment = AILMENT_NONE;
        core->ailmentTurns = 0;
        core->buff = BUFF_NONE;
        core->buffTurns = 0;
        core->elements = species->elements;
        for (i = 0; i < 4; i++) {
            core->traits[i] = digimon->traits[i];
        }
        core->unusedC4 = 0;
    }

    statIndex = unitIndex;
    gBattleShownStats[unitIndex].hp = gBattle->units[unitIndex].core.hp;
    gBattleShownStats[unitIndex].mp = gBattle->units[unitIndex].core.mp;
    gBattleShownStats[unitIndex].ailment = gBattle->units[unitIndex].core.ailment;
    BattleStats_Show(statIndex, 0);
    BattleStats_Show(statIndex, 0);
    ((BattleStat *)BattlePanel_GetStat(statIndex))->lastHp = gBattleShownStats[unitIndex].hp;
}

/* 0x0222A8C8 the turn order: UnitCore.turnWait, the time from one turn of a unit to its next one.
   speed = the three columns of stats[STAT_SPEED] added up, at least 1. min and max: slowest and fastest of all units, fallen ones too.
   Normally turnWait = TURN_TIME / speed. If the fastest is five times as fast as the slowest or more, all speeds are first pressed
   together, so that it becomes about five times: k = min * 4000 / (max - min), turnWait = TURN_TIME / (min + (speed - min) * k / 1000),
   all divisions cut off.
   reset 1 (start of the battle): turnCounter = turnWait, so everybody first waits once; 0: the counters stay */
void Battle_ComputeTurnWaits(s32 reset) {
    s32 max = 0;
    s32 i;
    s32 k;
    s32 min = 10000;
    s32 speed;
    BattleUnit *unit;

    for (i = 0; i <= BATTLE_LAST_ENEMY; i++) {
        BattleUnit *other = &gBattle->units[i];

        if (other->slot != NO_UNIT) {
            speed = other->core.stats[STAT_SPEED][STAT_BASE] +
                    other->core.stats[STAT_SPEED][STAT_BUFF] +
                    other->core.stats[STAT_SPEED][STAT_FORMATION];
            if (speed <= 0) {
                speed = 1;
            }
            if (speed < min) {
                min = speed;
            }
            if (max < speed) {
                max = speed;
            }
        }
    }
    unit = gBattle->units;
    if (min * 5 <= max) {
        k = min * 4000 / (max - min);
        for (i = 0; i <= BATTLE_LAST_ENEMY; unit++, i++) {
            if (unit->slot != NO_UNIT) {
                s32 d;

                speed = unit->core.stats[STAT_SPEED][STAT_BASE] +
                        unit->core.stats[STAT_SPEED][STAT_BUFF] +
                        unit->core.stats[STAT_SPEED][STAT_FORMATION];
                if (speed <= 0) {
                    speed = 1;
                }
                d = speed - min;
                unit->core.turnWait = TURN_TIME / (speed - (d - d * k / 1000));
                if (reset == 1) {
                    unit->core.turnCounter = unit->core.turnWait;
                }
            }
        }
    } else {
        for (i = 0; i <= BATTLE_LAST_ENEMY; unit++, i++) {
            if (unit->slot != NO_UNIT) {
                speed = unit->core.stats[STAT_SPEED][STAT_BASE] +
                        unit->core.stats[STAT_SPEED][STAT_BUFF] +
                        unit->core.stats[STAT_SPEED][STAT_FORMATION];
                if (speed <= 0) {
                    speed = 1;
                }
                unit->core.turnWait = TURN_TIME / speed;
                if (reset == 1) {
                    unit->core.turnCounter = unit->core.turnWait;
                }
            }
        }
    }
}

/* 0x0222AA58 the next turn goes to the unit with the smallest turnCounter; the turn is noted in out and turnWait is added to the counter.
   With equal counters the first in the order wins: units 0 to 11, for the child of a wireless battle 6 to 11 and then 0 to 5, so that both
   consoles agree. The others get 1 more until nobody has the same counter. The first six in that order get turns even when they have
   fallen, the last six only with HP */
void Battle_PickNextTurn(BattleTurn *out) {
    s8 order[BATTLE_UNITS];
    s32 i;
    u32 min = 0xFFFFFFFF;
    u8 best;
    u32 equal;

    if (IsLocalBattle()) {
        for (i = 0; i < BATTLE_UNITS; i++) {
            order[i] = i;
        }
    } else if (gBattle->linkChild == 0) {
        for (i = 0; i < BATTLE_UNITS; i++) {
            order[i] = i;
        }
    } else {
        for (i = BATTLE_FIRST_ENEMY; i < BATTLE_UNITS; i++) {
            order[i - BATTLE_FIRST_ENEMY] = i;
        }
        for (i = 0; i <= BATTLE_LAST_OWN; i++) {
            order[i + SIDE_UNITS] = i;
        }
    }
    for (i = 0; i < BATTLE_UNITS; i++) {
        if (gBattle->units[order[i]].slot != NO_UNIT) {
            UnitCore *core = &gBattle->units[order[i]].core;

            if ((i < SIDE_UNITS || core->hp != 0) && (u32)core->turnCounter < min) {
                min = core->turnCounter;
                best = order[i];
            }
        }
    }
restart:    /* a do/while (equal > 1) around the loop gives other bytes */
    equal = 0;
    for (i = 0; i < BATTLE_UNITS; i++) {
        if (gBattle->units[order[i]].slot != NO_UNIT) {
            UnitCore *core = &gBattle->units[order[i]].core;

            if (core->turnCounter == min) {
                if (best != order[i]) {
                    core->turnCounter++;
                }
                equal++;
            }
        }
        if (equal > 1) {
            goto restart;
        }
    }
    out->unit = best;
    out->time = min;
    {
        UnitCore *core = &gBattle->units[best].core;

        core->turnCounter += core->turnWait;
    }
}

/* 0x0222AC3C makes the turn order anew after a change of speed: takes back the 199 turns behind the current one (turnCounter - turnWait for
   each), works out the waits and picks them again. The current turn stays */
void Battle_RecomputeTurns(BattleTask *task) {
    s32 i;
    u8 index;
    BattleTurn *turn;
    UnitCore *core;

    index = task->turnHead + 1;
    if (index >= TURNS) {
        index = 0;
    }
    turn = &gBattle->turns[index];
    for (i = 1; i < TURNS; i++) {
        core = &gBattle->units[turn->unit].core;
        turn++;
        core->turnCounter -= core->turnWait;
        index++;
        if (index >= TURNS) {
            index = 0;
            turn = gBattle->turns;
        }
    }
    Battle_ComputeTurnWaits(0);
    index = task->turnHead + 1;
    if (index >= TURNS) {
        index = 0;
    }
    for (i = 1; i < TURNS; i++) {
        Battle_PickNextTurn(&gBattle->turns[index]);
        index++;
        if (index >= TURNS) {
            index = 0;
        }
    }
}

/* 0x0222AD28 1 = the main screen is the upper one */
void BattleVideo_SetScreenSwap(s32 value) {
    gBattle->screenSwap = value;
    VBlank_Call(BattleVideo_ApplyScreenSwap);
}

/* 0x0222AD50 mode: see BattleVideo_ApplySubMode */
void BattleVideo_SetSubMode(u8 unused, u8 mode) {
    gBattle->unusedSubMode = unused;
    gBattle->subMode = mode;
    VBlank_Call(BattleVideo_ApplySubMode);
}

/* 0x0222AD84 blending on the main screen: the planes in front (PLANE_...), those behind them, and the weight of each, 0 to 16 */
void BattleVideo_SetBlendMain(s32 planes1, s32 planes2, s32 weight1, s32 weight2) {
    gBattle->blendMain[0] = planes1;
    gBattle->blendMain[1] = planes2;
    gBattle->blendMain[2] = weight1;
    gBattle->blendMain[3] = weight2;
    VBlank_Call(BattleVideo_ApplyBlendMain);
}

/* 0x0222ADD0 the same for the sub screen */
void BattleVideo_SetBlendSub(s32 planes1, s32 planes2, s32 weight1, s32 weight2) {
    gBattle->blendSub[0] = planes1;
    gBattle->blendSub[1] = planes2;
    gBattle->blendSub[2] = weight1;
    gBattle->blendSub[3] = weight2;
    VBlank_Call(BattleVideo_ApplyBlendSub);
}

/* 0x0222AE1C changes only the weights on the sub screen */
void BattleVideo_SetAlphaSub(s32 weight1, s32 weight2) {
    gBattle->blendSub[2] = weight1;
    gBattle->blendSub[3] = weight2;
    VBlank_Call(BattleVideo_ApplyAlphaSub);
}

/* 0x0222AE50 ends the blending on the main screen */
void BattleVideo_ClearBlendMain(void) {
    VBlank_Call(BattleVideo_ApplyNoBlendMain);
}

/* 0x0222AE64 ends the blending on the sub screen */
void BattleVideo_ClearBlendSub(void) {
    VBlank_Call(BattleVideo_ApplyNoBlendSub);
}

/* 0x0222AE78 the four backgrounds of the sub screen for the opening. BG3 is the picture that turns in and blends (graphic 8 in a random
   encounter, else 9); 0 and 1 are the moving patterns, 2 the frame. gBattleOpeningScroll, their positions, is read here only and nothing
   writes it: all 0.
   Here and in BattleSubScreen_LoadLayers the counter must be long, as the parameters of the functions at 0x0204A984 and 0x0204A368 are:
   with s32 (int) the compiler takes other registers */
void BattleSubScreen_LoadOpening(void) {
    static s32 sOpeningGraphics[4] = {
        15, 17, 13, 8,
    };
    static XY sOpeningSizes[4] = {
        { 17, 32 }, { 32, 8 }, { 32, 24 }, { 32, 32 },
    };
    static u16 sOpeningPalettes[4] = {
        0, 1, 2, 0,
    };
    static XY sOpeningPlaces[4] = {
        { 14, 0 }, { 0, 16 }, { 0, 0 }, { 0, 0 },
    };
    ScreenCopy copy;
    VramRequest request;
    long i;
    u16 firstColor = 0;
    u32 colors;
    BattleLayer *bg;

    for (i = 0; i < 4; i++) {
        Background_FillSub(i, 0, 0, 32, 32, 0);
        bg = &gBattle->subLayers[i];
        if (i < 3) {
            BattleLayer_Load(sOpeningGraphics[i], bg);
            bg->tile = Video_LoadCharsSub(i, NEW_TILES, bg->out[1]);
            colors = Palette_GetSize(bg->res[0], bg->out[0]) / sizeof(u16);
            Palette_LoadSub(firstColor, colors, bg->out[0]->data);
        } else {
            if (BattleSetup_IsRandomEncounter() == 0) {
                BattleLayer_Load(9, bg);
            } else {
                BattleLayer_Load(8, bg);
            }
            request.src = bg->out[1]->charData;
            request.dst = G2S_GetBG3CharPtr();
            request.size = bg->out[1]->charSize;
            Video_QueueCopy(&request);
            bg->tile = 0;
            Palette_LoadSub(sOpeningPalettes[i] * PALETTE_COLORS + COLORS_BG_EXT, PALETTE_COLORS, bg->out[0]->data);
            Background_SetAffineScrollSub(0, 32);
            Background_SetAffineCenterSub(128, 128);
            Background_RotateScaleSub(OPENING_SCALE, 0);
            BattleVideo_SetBlendSub(PLANE_BG3, PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_SPRITES | PLANE_BACK_COLOR, 0, 16);
        }
        if (i >= 2) {
            copy.bg = i;
            copy.firstTile = bg->tile;
            copy.palette = sOpeningPalettes[i];
            copy.x = sOpeningPlaces[i].x;
            copy.y = sOpeningPlaces[i].y;
            copy.srcX = copy.srcY = 0;
            copy.width = sOpeningSizes[i].x;
            copy.height = sOpeningSizes[i].y;
            copy.src = &bg->out[2]->data;
            copy.srcWidth = bg->out[2]->width / 8;
            copy.srcHeight = bg->out[2]->height / 8;
            Background_CopyScreenSub(&copy);
        }
        Background_SetScrollSub(i, gBattleOpeningScroll[i].x, gBattleOpeningScroll[i].y);
        firstColor += colors;
    }
    Background_SetPrioritiesSub(1, 2, 3, 0);
    BattleVideo_SetSubMode(3, 1);
}

/* 0x0222B0F0 empties the sub screen for something else: backgrounds, cards, front panels, sprites 0x80 to 0xA7, fonts, patterns.
   enemyIconsShown keeps which icons were there, for BattleSubScreen_RestoreSprites */
void BattleSubScreen_Close(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i >= 2) {
            Video_FreeTilesSub((u8)i, gBattle->subLayers[i].tile);
        }
        Background_FillSub(i, 0, 0, 32, 32, 0);
    }
    for (i = NEXT_CARDS - 1; i >= 0; i--) {
        TurnCard_DeleteNext((u8)i);
    }
    FrontPanels_Hide();
    gBattle->enemyIconsShown = 0;
    for (i = 0; i < BATTLE_COLUMNS; i++) {
        QueuedSprite *icon = QueuedSprite_Find(i + SPRITE_ENEMY_ICONS);

        if (icon != NULL && (icon->flags & QUEUED_SPRITE_SHOWN)) {
            gBattle->enemyIconsShown |= 1 << i;
        }
    }
    for (i = SPRITE_NEXT_TITLE; i < SPRITE_SUB_END; i++) {
        QueuedSprite_Delete(i);
    }
    Font_ReleaseSlotSub(5);
    Font_ReleaseSlotSub(6);
    Font_ReleaseSlotSub(7);
    Font_ReleaseSlotSub(8);
    Font_ReleaseSlotSub(9);
    Font_ReleaseSlotSub(10);
    Font_ReleaseSlotSub(11);
    gBattle->patternState = PATTERN_OFF;
}

/* 0x0222B234 loads the fonts and the four backgrounds of the sub screen for the running battle; BG3 goes with the background of the battle
   (gBattleSubBackgrounds) */
void BattleSubScreen_LoadLayers(void) {
    static s32 sSubLayerGraphics[4] = {
        15, 17, 13, 25,
    };
    static XY sSubLayerSizes[4] = {
        { 17, 32 }, { 32, 8 }, { 32, 24 }, { 17, 32 },
    };
    static u16 sSubLayerPalettes[4] = {
        0, 1, 2, 3,
    };
    static XY sSubLayerPlaces[4] = {
        { 14, 0 }, { 0, 16 }, { 0, 0 }, { 14, 0 },
    };
    ScreenCopy copy;
    long i;
    u16 firstColor;
    u32 colors;
    BattleLayer *bg;

    Font_LoadSub(FONT_00, 5, 12);
    Font_LoadSub(FONT_DG, 6, 14);
    Font_LoadSub(FONT_S, 7, 14);
    Font_LoadSub(FONT_S2, 8, 14);
    Font_LoadSub(FONT_DG, 9, 16);
    Font_LoadSub(FONT_S, 10, 16);
    Font_LoadSub(FONT_S2, 11, 16);
    firstColor = 0;
    for (i = 0; i < 4; i++) {
        Background_FillSub(i, 0, 0, 32, 32, 0);
        bg = &gBattle->subLayers[i];
        if (i <= 2) {
            BattleLayer_Load(sSubLayerGraphics[i], bg);
        } else {
            BattleLayer_Load(gBattleSubBackgrounds[BattleSetup_GetBackground()], bg);
        }
        bg->tile = Video_LoadCharsSub(i, NEW_TILES, bg->out[1]);
        colors = Palette_GetSize(bg->res[0], bg->out[0]) / sizeof(u16);
        Palette_LoadSub(firstColor, colors, bg->out[0]->data);
        copy.bg = i;
        copy.firstTile = bg->tile;
        copy.palette = sSubLayerPalettes[i];
        copy.x = sSubLayerPlaces[i].x;
        copy.y = sSubLayerPlaces[i].y;
        copy.srcX = copy.srcY = 0;
        copy.width = sSubLayerSizes[i].x;
        copy.height = sSubLayerSizes[i].y;
        copy.src = &bg->out[2]->data;
        copy.srcWidth = bg->out[2]->width / 8;
        copy.srcHeight = bg->out[2]->height / 8;
        Background_CopyScreenSub(&copy);
        Background_SetScrollSub(i, 0, 0);
        firstColor += colors;
    }
    Background_SetPrioritiesSub(1, 2, 3, 0);
}

/* 0x0222B454 puts back on the sub screen what BattleSubScreen_Close has taken away: front panels, the five next cards at their places,
   the enemy icons that were shown, the sprites of the move info (hidden), the patterns */
void BattleSubScreen_RestoreSprites(void) {
    static XY sNextCardRestPlaces[5] = {
        { 0, 176 }, { 0, 128 }, { 0, 96 }, { 0, 64 }, { 0, 32 },
    };
    u8 n;
    s32 i;
    s32 k;
    u8 column;
    BattleUnit *enemy;

    FrontPanels_Show();
    for (i = 0; i < NEXT_CARDS; i++) {
        TurnCard_CreateNext(i, sNextCardRestPlaces[i].x, sNextCardRestPlaces[i].y);
    }
    QueuedSprite_Create(BATTLE_IMAGE_NEXT_TITLE, 8, 128, 15, 0, SPRITE_NEXT_TITLE);
    QueuedSprite_Show(SPRITE_NEXT_TITLE);
    n = 0;
    enemy = &gBattle->units[BATTLE_FIRST_ENEMY];
    for (i = BATTLE_FIRST_ENEMY; i < BATTLE_UNITS; i++, enemy++) {
        if (enemy->slot != NO_UNIT) {
            for (k = 0; k < BATTLE_COLUMNS; k++) {
                if (enemy->position == (POSITION_FIRST >> k)) {
                    column = k;
                    break;
                }
            }
            if (gBattle->enemyIconsShown & (1 << n)) {
                QueuedSprite_Create(Species_GetBattleIcon(enemy->core.species),
                                    gEnemyIconPlaces[column].x - 8, gEnemyIconPlaces[column].y,
                                    i - BATTLE_FIRST_ENEMY, 0, i + (SPRITE_ENEMY_ICONS - BATTLE_FIRST_ENEMY));
                QueuedSprite_Show(i + (SPRITE_ENEMY_ICONS - BATTLE_FIRST_ENEMY));
                if ((i - BATTLE_FIRST_ENEMY) & 1) {
                    QueuedSprite_SetOrder(i + (SPRITE_ENEMY_ICONS - BATTLE_FIRST_ENEMY), 1);
                }
            }
            n++;
        }
    }
    QueuedSprite_Create(BATTLE_IMAGE_COST, 120, 48, 5, 0, SPRITE_MOVE_INFO);
    QueuedSprite_Create(BATTLE_IMAGE_POWER, 188, 48, 5, 0, SPRITE_MOVE_INFO + 1);
    QueuedSprite_Create(BATTLE_IMAGE_RANGE, 120, 64, 5, 0, SPRITE_MOVE_INFO + 2);
    QueuedSprite_Create(BATTLE_IMAGE_ELEMENT, 186, 64, 5, 0, SPRITE_MOVE_INFO + 3);
    for (i = 0; i < 8; i++) {
        QueuedSprite_Create(gElementIconImages[i], 224, 64, 6, 0, i + SPRITE_ELEMENTS);
    }
    QueuedSprite_Create(IMAGE_BAG_ITEM, 120, 16, 4, 0, SPRITE_MOVE_INFO_BACK);
    gBattle->patternState = PATTERN_MOVES;
}

/* 0x0222B6C0 the camera of the battle, once per frame: moves the background of the main screen, never over its edges.
   CAMERA_SWAYS half a pixel per frame to the right edge, then back; CAMERA_FREE two pixels while the pen is held outside of the middle
   (x 120 to 135, y 90 to 101) or the cross is; CAMERA_MOVES with cameraSpeedX and Y for cameraFrames frames, then it stands.
   Also moves the two patterns of the sub screen: BG0 a quarter of a pixel down, BG1 one pixel to the side */
void BattleCamera_Update(void) {
    Battle *battle;
    Split32 newX;
    Split32 newY;
    Split32 moveX;
    Split32 moveY;
    u32 touchX;
    u32 touchY;
    s32 speedX;
    s32 speedY;
    u8 goesRight;

    battle = gBattle;
    switch (battle->cameraMode) {
    case CAMERA_SWAYS:
        goesRight = battle->cameraGoesRight;
        if (goesRight == 1 && battle->cameraMaxX <= gBattleBgScroll.backX.h.hi) {
            battle->cameraGoesRight = 0;
        } else if (goesRight == 0 && gBattleBgScroll.backX.h.hi <= 0) {
            battle->cameraGoesRight = 1;
        }
        gBattle->cameraSpeedX.w = (gBattle->cameraGoesRight == 1) ? PIXEL / 2 : -PIXEL / 2;
        break;
    case CAMERA_FREE:
        battle->cameraSpeedY.w = 0;
        gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w;
        if (Touch_IsHeld() == 0) {
            touchX = NO_TOUCH;
            touchY = touchX;
        } else {
            touchX = Touch_GetX();
            touchY = Touch_GetY();
        }
        if (touchX < 120 || (Keys_Held() & KEY_LEFT) != 0) {
            gBattle->cameraSpeedX.h.hi = -2;
        } else if ((touchX != NO_TOUCH && touchX >= 136) || (Keys_Held() & KEY_RIGHT) != 0) {
            gBattle->cameraSpeedX.h.hi = 2;
        }
        if (touchY < 90 || (Keys_Held() & KEY_UP) != 0) {
            gBattle->cameraSpeedY.h.hi = -2;
        } else if ((touchY != NO_TOUCH && touchY >= 102) || (Keys_Held() & KEY_DOWN) != 0) {
            gBattle->cameraSpeedY.h.hi = 2;
        }
        break;
    case CAMERA_MOVES:
        if (battle->cameraFrames == 0) {
            battle->cameraSpeedY.w = 0;
            gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w;
            gBattle->cameraMode = CAMERA_STANDS;
        } else {
            battle->cameraFrames--;
        }
        break;
    case CAMERA_STANDS:
        battle->cameraSpeedY.w = 0;
        gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w;
        break;
    }
    battle = gBattle;
    speedX = battle->cameraSpeedX.w;
    speedY = battle->cameraSpeedY.w;
    newX.w = gBattleBgScroll.backX.w + speedX;
    newY.w = gBattleBgScroll.backY.w + speedY;
    if (newX.h.hi < 0 || battle->cameraMaxX < newX.h.hi) {
        moveX.w = 0;
    } else {
        moveX.w = speedX;
    }
    if (newY.h.hi < 0 || battle->cameraMaxY < newY.h.hi) {
        moveY.w = 0;
    } else {
        moveY.w = speedY;
    }
    BattleBg_AddScroll(moveX, moveY);
    if (gBattle->targetFrameFollows == 1) {
        Background_SetScrollMain(0, gBattleBgScroll.backX.h.hi - moveX.h.hi, gBattleBgScroll.backY.h.hi - moveY.h.hi);
    }
    battle = gBattle;
    if (battle->patternState == PATTERN_MOVES) {
        battle->patternY.w += PIXEL / 4;
        Background_SetScrollSub(0, 0, gBattle->patternY.h.hi);
        gBattle->patternX.w += PIXEL;
        Background_SetScrollSub(1, gBattle->patternX.h.hi, 0);
    } else if (battle->patternState == PATTERN_AT_START) {
        Background_SetScrollSub(0, 0, 0);
        Background_SetScrollSub(1, 0, 0);
    }
}

/* 0x0222BA48 while barsAction is set: opens or closes the bars with the panels of the units on BG1 of the main screen, one step per
   frame.
   Below the bar of the own front (layers[2]), over it that of the reserve (layers[3]); above, from the upper edge, the bar of the enemies.
   barsKind says which of them (BARS_). Steps 1 to 7 bring in front and enemies, 8 to 15 push the front up and bring in the reserve;
   closing runs the same way back. At step 0 of closing the tiles are free again. Closing BARS_OWN_AND_RESERVE takes away only the reserve:
   it ends at step 7, where the bar of the front stands */
void PanelBars_Update(void) {
    u8 action;
    s32 own;            /* what the three bars do: 0 or BARS_OPEN, BARS_CLOSE */
    BattleLayer *bar;
    u8 reserve;
    u8 enemies;         /* the code also asks for 3, which is never set */
    u8 ownPalette;
    u8 reservePalette;
    u8 enemyPalette;
    BattleLayer *reserveBar;
    s32 i;
    s32 j;
    s8 index;
    BattleUnit *unit;
    u8 column;
    s8 rows;
    ScreenCopy copy;
    Split32 ownInX;
    Split32 ownInY;
    Split32 enemiesOutY;
    Split32 enemiesInY;
    Split32 reserveOutY;
    Split32 reserveInY;
    Split32 ownOutY;
    Split32 ownDownY;
    Split32 ownUpY;
    Split32 enemiesOutX;
    Split32 enemiesInX;
    Split32 reserveOutX;
    Split32 reserveInX;
    Split32 ownOutX;
    Split32 ownDownX;
    Split32 ownUpX;
    s16 y;

    action = gBattle->barsAction;
    bar = &gBattle->layers[2];
    reserveBar = &gBattle->layers[3];
    if (action == BARS_CLOSE && gBattle->barsStep == 0) {
        Video_FreeTilesMain(1, bar->tile);
        Background_FillMain(1, 0, 0, 32, 32, 0);
        gBattle->barsAction = BARS_STAND;
        gBattle->barsLoaded = 0;
        return;
    }

    enemies = 0;
    reserve = 0;
    own = enemies;
    switch (gBattle->barsKind) {
    case BARS_OWN:
        if (action == BARS_OPEN) {
            reservePalette = enemyPalette = OWN_BAR_PALETTE;
            own = BARS_OPEN;
            ownPalette = enemyPalette;
        } else if (action == BARS_CLOSE) {
            reservePalette = enemyPalette = OWN_BAR_PALETTE;
            own = BARS_CLOSE;
            ownPalette = enemyPalette;
        }
        break;
    case BARS_OWN_AND_ENEMIES:
        if (action == BARS_OPEN) {
            enemies = BARS_OPEN;
            reservePalette = OWN_BAR_PALETTE;
            own = enemies;
            ownPalette = reservePalette;
            enemyPalette = OTHER_BAR_PALETTE;
        } else if (action == BARS_CLOSE) {
            enemies = BARS_CLOSE;
            reservePalette = OWN_BAR_PALETTE;
            own = enemies;
            ownPalette = reservePalette;
            enemyPalette = OTHER_BAR_PALETTE;
        }
        break;
    case BARS_OWN_AND_RESERVE:
        if (action == BARS_OPEN) {
            reserve = BARS_OPEN;
            enemyPalette = OTHER_BAR_PALETTE;
            own = reserve;
            reservePalette = enemyPalette;
            ownPalette = OWN_BAR_PALETTE;
        } else if (action == BARS_CLOSE) {
            reserve = BARS_CLOSE;
            enemyPalette = OTHER_BAR_PALETTE;
            own = reserve;
            reservePalette = enemyPalette;
            ownPalette = OWN_BAR_PALETTE;
        }
        break;
    case BARS_CLOSE_OWN_AND_RESERVE:
        reserve = BARS_CLOSE;
        enemyPalette = OTHER_BAR_PALETTE;
        own = reserve;
        reservePalette = enemyPalette;
        ownPalette = OWN_BAR_PALETTE;
        break;
    case BARS_ENEMIES:
        if (action == BARS_OPEN) {
            reservePalette = enemyPalette = OTHER_BAR_PALETTE;
            ownPalette = enemyPalette;
            enemies = BARS_OPEN;
        } else if (action == BARS_CLOSE) {
            reservePalette = enemyPalette = OTHER_BAR_PALETTE;
            ownPalette = enemyPalette;
            enemies = BARS_CLOSE;
        }
        break;
    case BARS_OWN_AND_ENEMIES_BEHIND:
        if (action == BARS_OPEN) {
            enemyPalette = OWN_BAR_PALETTE;
            own = BARS_OPEN;
            enemies = own;
            reservePalette = enemyPalette;
            ownPalette = enemyPalette;
        } else if (action == BARS_CLOSE) {
            enemyPalette = OWN_BAR_PALETTE;
            own = BARS_CLOSE;
            enemies = own;
            reservePalette = enemyPalette;
            ownPalette = enemyPalette;
        }
        break;
    case BARS_ALL_OWN:
        if (action == BARS_OPEN) {
            reserve = BARS_OPEN;
            enemyPalette = OTHER_BAR_PALETTE;
            own = reserve;
            reservePalette = enemyPalette;
            ownPalette = OWN_BAR_PALETTE;
        } else {
            reserve = BARS_CLOSE;
            enemyPalette = OTHER_BAR_PALETTE;
            own = reserve;
            reservePalette = enemyPalette;
            ownPalette = OWN_BAR_PALETTE;
        }
        break;
    }

    if (action == BARS_OPEN && gBattle->barsStep == 1) {
        Background_SetScrollMain(1, 0, 0);
        if (!(gBattle->barsLoaded & BAR_TILES_LOADED)) {
            bar->tile = Video_LoadCharsMain(1, NEW_TILES, bar->out[1]);
            gBattle->barsLoaded |= BAR_TILES_LOADED;
        }
        if (!(gBattle->barsLoaded & RESERVE_BAR_TILES_LOADED)) {
            reserveBar->tile = Video_LoadCharsMain(1, NEW_TILES, reserveBar->out[1]);
            gBattle->barsLoaded |= RESERVE_BAR_TILES_LOADED;
        }
    }

    if (own != 0) {
        if (own == BARS_OPEN && gBattle->barsStep == 1) {
            Palette_LoadMain(ownPalette * PALETTE_ROW, PALETTE_ROW, bar->out[0]->data);
            ownInY.w = 0;
            ownInX.w = 0;
            ownInY.h.hi = -8;
            for (i = 0; i < FRONT_UNITS; i++) {
                index = gBattle->formation[0][i];
                if (index == NO_UNIT) {
                    continue;
                }
                unit = &gBattle->units[index];
                if (unit->slot == NO_UNIT) {
                    continue;
                }
                for (j = 0; j < BATTLE_COLUMNS; j++) {
                    if (unit->position == (POSITION_FIRST >> j)) {
                        column = j;
                        break;
                    }
                }
                BattlePanel_Reserve(unit->slot);
                if (gBattle->barsKind == BARS_OWN_AND_ENEMIES || gBattle->barsKind == BARS_ALL_OWN) {
                    y = gBattlePanelPlaces[column].y - 8;
                } else {
                    y = gBattlePanelPlaces[column].y;
                }
                BattlePanel_Create(unit->slot, gBattlePanelPlaces[column].x, y);
                BattlePanel_Move(0, unit->slot, ownInX, ownInY, 7, 0);
                if (gBattle->barsKind == BARS_OWN || gBattle->barsKind == BARS_OWN_AND_ENEMIES_BEHIND ||
                    gBattle->barsKind == BARS_ALL_OWN || gBattle->barsKind == BARS_OWN_AND_RESERVE) {
                    BattlePanel_SetPriority(index, 1);
                } else {
                    BattlePanel_SetPriority(index, 0);
                }
            }
        }
        if (own == BARS_OPEN && gBattle->barsStep == 8) {
            ownUpY.w = 0;
            ownUpX.w = 0;
            ownUpY.h.hi = -8;
            for (i = 0; i < FRONT_UNITS; i++) {
                index = gBattle->formation[0][i];
                if (index != NO_UNIT && BattlePanel_FindSlot(index) != -1) {
                    BattlePanel_Move(0, index, ownUpX, ownUpY, 7, 0);
                    BattlePanel_SetPriority(index, 1);
                }
            }
        }
        if (own == BARS_CLOSE && gBattle->barsStep == 15) {
            ownDownY.w = 0;
            ownDownX.w = 0;
            ownDownY.h.hi = 8;
            for (i = 0; i < FRONT_UNITS; i++) {
                index = gBattle->formation[0][i];
                if (index != NO_UNIT && BattlePanel_FindSlot(index) != -1) {
                    BattlePanel_Move(0, index, ownDownX, ownDownY, 7, 0);
                }
            }
        }
        if (own == BARS_CLOSE && gBattle->barsStep == 7) {
            ownOutY.w = 0;
            ownOutX.w = 0;
            ownOutY.h.hi = 8;
            for (i = 0; i < FRONT_UNITS; i++) {
                index = gBattle->formation[0][i];
                if (index != NO_UNIT && BattlePanel_FindSlot(index) != -1) {
                    BattlePanel_Move(1, index, ownOutX, ownOutY, 7, 1);
                }
            }
        }
        Background_FillMain(1, 0, 9, 32, 15, 0);
        rows = gBattle->barsStep;
        if (own == BARS_OPEN) {
            if (gBattle->barsStep > 14) {
                rows = 14;
            }
        } else if (own == BARS_CLOSE) {
            if (rows >= 8) {
                rows -= 2;
            }
        }
        copy.bg = 1;
        copy.firstTile = bar->tile;
        copy.palette = ownPalette;
        copy.x = 0;
        if (gBattle->barsKind == BARS_OWN_AND_ENEMIES || gBattle->barsKind == BARS_OWN_AND_RESERVE ||
            gBattle->barsKind == BARS_ALL_OWN || gBattle->barsKind == BARS_CLOSE_OWN_AND_RESERVE) {
            copy.y = SCREEN_TILES_Y - 1 - rows;
        } else {
            copy.y = SCREEN_TILES_Y - rows;
        }
        copy.srcX = copy.srcY = 0;
        copy.width = 32;
        rows = gBattle->barsStep;
        if (gBattle->barsStep > 6) {
            rows = 6;
        }
        copy.height = rows;
        copy.src = &bar->out[2]->data;
        copy.srcWidth = copy.srcHeight = 32;
        Background_CopyScreenMain(&copy);
    }

    if (reserve != 0) {
        if (reserve == BARS_OPEN && gBattle->barsStep == 8) {
            Palette_LoadMain(reservePalette * PALETTE_ROW, PALETTE_ROW, reserveBar->out[0]->data);
            reserveInY.w = 0;
            reserveInX.w = 0;
            reserveInY.h.hi = -8;
            for (i = FRONT_UNITS; i < SIDE_UNITS; i++) {
                index = gBattle->formation[0][i];
                if (index == NO_UNIT) {
                    continue;
                }
                unit = &gBattle->units[index];
                if (unit->slot == NO_UNIT) {
                    continue;
                }
                for (j = 0; j < BATTLE_COLUMNS; j++) {
                    if (unit->position == (POSITION_FIRST >> j)) {
                        column = j;
                        break;
                    }
                }
                BattlePanel_Reserve(unit->slot);
                BattlePanel_Create(unit->slot, gBattlePanelPlaces[column].x, gBattlePanelPlaces[column].y);
                BattlePanel_Move(0, unit->slot, reserveInX, reserveInY, 7, 0);
                BattlePanel_SetPriority(index, 1);
            }
        }
        if (reserve == BARS_CLOSE && gBattle->barsStep == 15) {
            reserveOutY.w = 0;
            reserveOutX.w = 0;
            reserveOutY.h.hi = 8;
            for (i = FRONT_UNITS; i < SIDE_UNITS; i++) {
                index = gBattle->formation[0][i];
                if (index != NO_UNIT && BattlePanel_FindSlot(index) != -1) {
                    BattlePanel_Move(1, index, reserveOutX, reserveOutY, 7, 0);
                }
            }
        }
        if (own == BARS_OPEN) {
            rows = gBattle->barsStep - 8;
        } else if (own == BARS_CLOSE) {
            rows = gBattle->barsStep - 9;
        }
        rows -= 3;
        if (rows > 0) {
            copy.bg = 1;
            copy.firstTile = reserveBar->tile;
            copy.palette = reservePalette;
            copy.x = 3;
            copy.y = SCREEN_TILES_Y - 1 - rows;
            copy.srcX = copy.srcY = 0;
            copy.width = 28;
            if (rows > 4) {
                rows = 4;
            }
            copy.height = rows;
            copy.src = &reserveBar->out[2]->data;
            copy.srcWidth = copy.srcHeight = 32;
            Background_CopyScreenMain(&copy);
        }
    }

    if (enemies != 0) {
        if (enemies == BARS_OPEN && (gBattle->barsStep == 2 || gBattle->barsStep == 15)) {
            Palette_LoadMain(enemyPalette * PALETTE_ROW, PALETTE_ROW, bar->out[0]->data);
            enemiesInY.w = 0;
            enemiesInX.w = 0;
            enemiesInY.h.hi = 8;
            for (i = 0; i < SIDE_UNITS; i++) {
                index = gBattle->formation[1][i];
                if (index == NO_UNIT) {
                    continue;
                }
                unit = &gBattle->units[index];
                if (unit->slot == NO_UNIT || unit->core.maxHp <= 0) {
                    continue;
                }
                for (j = 0; j < BATTLE_COLUMNS; j++) {
                    if (unit->position == (POSITION_FIRST >> j)) {
                        column = j;
                        break;
                    }
                }
                BattlePanel_Reserve(unit->slot);
                BattlePanel_Create(unit->slot, gBattlePanelPlaces[column + BATTLE_COLUMNS].x,
                                   gBattlePanelPlaces[column + BATTLE_COLUMNS].y);
                BattlePanel_Move(0, unit->slot, enemiesInX, enemiesInY, 6, 1);
                BattlePanel_SetPriority(index, gBattle->barsKind == BARS_ENEMIES);
            }
        }
        if ((enemies == BARS_CLOSE && gBattle->barsStep == 7) || (enemies == 3 && gBattle->barsStep == 8)) {
            enemiesOutY.w = 0;
            enemiesOutX.w = 0;
            enemiesOutY.h.hi = -8;
            for (i = 0; i < SIDE_UNITS; i++) {
                index = gBattle->formation[1][i];
                if (index != NO_UNIT && BattlePanel_FindSlot(index) != -1) {
                    BattlePanel_Move(1, index, enemiesOutX, enemiesOutY, 6, 0);
                }
            }
        }
        Background_FillMain(1, 0, 0, 32, 7, 0);
        rows = (s8)gBattle->barsStep;
        if (enemies == BARS_OPEN) {
            if (rows >= 8) {
                rows = 16 - rows;
            }
        } else if (enemies == BARS_CLOSE || enemies == 3) {
            if (rows >= 8) {
                rows = 14 - rows;
            }
        }
        if (rows >= 2) {
            copy.bg = 1;
            copy.firstTile = bar->tile;
            copy.palette = enemyPalette;
            copy.x = 0;
            copy.y = 0;
            copy.srcX = 0;
            copy.srcY = 6 - (rows - 1);
            copy.width = 32;
            copy.height = rows - 1;
            copy.src = &bar->out[2]->data;
            copy.srcWidth = copy.srcHeight = 32;
            Background_CopyScreenMain(&copy);
        }
    }

    if (gBattle->barsAction == BARS_OPEN) {
        gBattle->barsStep++;
        if (gBattle->barsKind == BARS_OWN_AND_RESERVE || gBattle->barsKind == BARS_ALL_OWN) {
            if (gBattle->barsStep >= 16) {
                gBattle->barsStep = 15;
                gBattle->barsAction = BARS_STAND;
            }
        } else if (gBattle->barsStep >= 8) {
            gBattle->barsStep = 7;
            gBattle->barsAction = BARS_STAND;
        }
    } else if (gBattle->barsAction == BARS_CLOSE) {
        gBattle->barsStep--;
        if (gBattle->barsKind == BARS_OWN_AND_RESERVE && gBattle->barsStep <= 8) {
            gBattle->barsStep = 7;
            gBattle->barsAction = BARS_STAND;
            Video_FreeTilesMain(1, reserveBar->tile);
            gBattle->barsLoaded &= ~RESERVE_BAR_TILES_LOADED;
        }
    }
}

/* 0x0222C934 shows a number of up to four digits over a unit as queued sprites; answers the number of the first one. Four numbers can
   stand at once (SPRITE_NUMBERS, five sprites each); one more would take the five sprites behind them without a look whether they are
   free. Values below 0 get digits of another picture (BATTLE_IMAGE_HEALED_DIGITS) and are given one too low: value -8 shows 7.
   From BATTLE_WORDS on it is one of the 37 words, with its sound. centered 0: x = the last digit, else the middle */
u16 BattleNumber_Create(s32 value, s16 x, s16 y, u8 centered) {
    /* the 37 words that can stand in place of a number: picture, sound (-1 = none), palette */
    static u16 sBattleWordImages[37] = {
        74, 76, 78, 80, 82, 84, 86, 88, 90, 92, 94, 96, 98, 100, 102, 104, 106, 108, 110,
        112, 114, 116, 118, 120, 122, 124, 126, 128, 130, 138, 139, 140, 133, 134, 135, 136, 137,
    };
    static s16 sBattleWordSounds[37] = {
        131, 53, 46, 46, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46,
        45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 46, 46, 46, 46,
    };
    static u16 sBattleWordPalettes[37] = {
        13, 13, 15, 13, 13, 15, 15, 15, 15, 15, 15, 15, 15, 3, 3, 3, 3, 3, 3,
        3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    };
    s32 i;
    u16 divisor;
    s32 image;
    u16 sprite;
    u16 first;
    u8 *digit;
    u8 digits[4];       /* [0] = the ones */
    s32 k;
    u8 isNegative = 0;
    s32 count;

    if (value < 0) {
        isNegative = 1;
        if (value < 0) {
            value = -value;
        }
        value = (s16)(value - 1);
    }
    if (value < BATTLE_WORDS) {
        count = 0;
        divisor = 1000;
        for (i = 4; i > 0; i--) {
            digits[i - 1] = value / divisor;
            value = (s16)(value % divisor);
            if (digits[i - 1] != 0 && count == 0) {
                count = (u8)i;
            }
            if (digits[i - 1] == 0 && i == 1 && count == 0) {
                count = 1;
            }
            divisor /= 10;
        }
    } else {
        count = 1;
    }
    first = SPRITE_NUMBERS;
    for (k = 0; k < 4; k++) {
        if (QueuedSprite_Find(first) == 0) {
            break;
        }
        first += 5;
    }
    if (centered == 0) {
        x -= (count - 1) * 10;
    } else {
        x -= (count - 1) * 5;
    }
    sprite = first;
    if (value < BATTLE_WORDS) {
        image = isNegative ? BATTLE_IMAGE_HEALED_DIGITS : BATTLE_IMAGE_DIGITS;
        /* a plain loop over count gives other registers */
        if (count > 0) {
            digit = &digits[count];
            do {
                QueuedSprite_Create(image, x, y, 15, 0, sprite);
                QueuedSprite_Show(sprite);
                QueuedSprite_SetAnim(sprite, digit[-1]);
                QueuedSprite_SetPriority(sprite, 0);
                QueuedSprite_SetOrder(sprite, 10);
                x += 10;
                sprite++;
                digit--;
                count--;
            } while (count > 0);
        }
    } else {
        value -= BATTLE_WORDS;
        QueuedSprite_Create(sBattleWordImages[value], x, y, sBattleWordPalettes[value], 0, first);
        QueuedSprite_Show(first);
        if (sBattleWordSounds[value] >= 0) {
            Battle_QueueSound(sBattleWordSounds[value], 0);
        }
    }
    return first;
}

/* 0x0222CB8C takes over from a template what the texts need; colours, palette and priorities stay */
void Battle_CopyTextTemplate(TextTemplate *src, BattleText *dst) {
    dst->bg = src->bg;
    dst->tile = src->tile;
    dst->font = src->font;
    dst->width = src->width;
    dst->height = src->height;
    dst->buffer = src->buffer;
    dst->map = src->map;
    dst->flags = src->flags;
}

/* 0x0222CBD0 shows a message in the middle of the main screen: text kind of file 0, or for MESSAGE_MOVE_NAME the name of the move arg.
   The first texts (0 to 8, 0x13) get a frame of their own.
   Gives the bytes of the ROM only with the alignment on Battle.texts, which is a guess: see the comment there. The same plain C also
   matches this function's twin in Digimon World DS. */
void Battle_ShowMessage(u8 kind, u16 arg) {
    u16 frame;
    Battle *battle;
    void *letters;
    BattleText *text;

    Background_SetScrollMain(1, 0, 0);
    Background_FillMain(1, 0, 2, 32, 4, 0);
    if (kind == MESSAGE_MOVE_NAME) {
        letters = Move_GetName(arg);
    } else {
        TextFile_OpenAndLoad(0);
        letters = Text_Expand(TextFile_GetText(kind));
    }
    battle = gBattle;
    text = &battle->texts[0];
    Text_Free(text);
    text->bg = 1;
    text->tile = TEXT_NEW_TILES;
    text->font = FONT_00;
    text->width = 14;
    text->height = 4;
    text->buffer = -1;
    text->map = -1;
    battle->texts[0].flags = DRAW_WHITE | DRAW_CENTERED;
    Text_Init(text);
    Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(9, 2, text);
    if (kind <= MESSAGE_ENEMY_FLEES || kind == MESSAGE_CHANGE) {
        frame = BATTLE_IMAGE_SYSTEM_MESSAGE;
    } else {
        frame = BATTLE_IMAGE_MESSAGE;
    }
    QueuedSprite_Create(frame, 128, 40, 15, 0, SPRITE_MESSAGE);
    QueuedSprite_Show(SPRITE_MESSAGE);
    QueuedSprite_SetPriority(SPRITE_MESSAGE, 2);
    gBattle->messageOpen = 1;
}

/* 0x0222CD38 takes the message away */
void Battle_CloseMessage(void) {
    Background_FillMain(1, 0, 2, 32, 4, 0);
    Text_Free(&gBattle->texts[0]);
    QueuedSprite_Delete(SPRITE_MESSAGE);
    gBattle->messageOpen = 0;
}

/* 0x0222CD9C plays the sounds of Battle_QueueSound whose delay (frames) is over */
void Battle_UpdateSounds(void) {
    s32 i;
    BattleSound *entry = gBattle->soundQueue;

    for (i = 0; i < BATTLE_SOUNDS; entry++, i++) {
        if (entry->sound != NO_SOUND) {
            if (entry->delay != 0) {
                entry->delay--;
            } else {
                Sound_PlayEffect(entry->sound);
                entry->sound = NO_SOUND;
            }
        }
    }
}

/* 0x0222CDF8 plays a sound after delay frames; FALSE = all ten places are taken, the sound is lost */
BOOL Battle_QueueSound(s16 sound, u16 delay) {
    s32 i;
    BattleSound *entry = gBattle->soundQueue;

    for (i = 0; i < BATTLE_SOUNDS; entry++, i++) {
        if (entry->sound == NO_SOUND) {
            entry->sound = sound;
            entry->delay = delay;
            return TRUE;
        }
    }
    return FALSE;
}

/* 0x0222CE4C every frame: the panels, then the six cards of the turn order. A moving card first waits moveWait frames, then goes by its
   speed for moveFrames frames; at the end it stands or is deleted. A card whose unit has changed is drawn again, all others only follow
   their position.
   Here, in TurnCards_Init and in TurnCards_Free the pointer to a card is made from its distance in bytes: &gNextTurnCards[i - 1] gives
   other bytes */
void TurnCards_Update(void) {
    s32 i;
    TurnCard *card;

    BattlePanel_UpdateAll();
    for (i = 0; i < 1 + NEXT_CARDS; i++) {
        if (i == 0) {
            card = &gCurrentTurnCard;
        } else if (i < 1 + NEXT_CARDS) {
            card = (TurnCard *)((u8 *)gNextTurnCards + (i - 1) * TURN_CARD_SIZE);
        }
        if (card->flags & CARD_CHANGED) {
            if (BattlePanel_TakeChanged(card->unit) == 0) {
                BattlePanel_MarkChanged(card->unit);
            }
            card->flags &= ~CARD_CHANGED;
        }
        if (card->flags & CARD_USED) {
            if (card->flags & CARD_MOVING) {
                if (card->moveWait != 0) {
                    card->moveWait--;
                } else if (card->moveFrames != 0) {
                    card->pos[CARD_FRAME].x.w += card->speedX;
                    card->pos[CARD_FRAME].y.w += card->speedY;
                    QueuedSprite_SetPos(card->frameSprite, card->pos[CARD_FRAME].x.h.hi, card->pos[CARD_FRAME].y.h.hi);
                    card->pos[CARD_HP].x.w += card->speedX;
                    card->pos[CARD_HP].y.w += card->speedY;
                    card->pos[CARD_MP].x.w += card->speedX;
                    card->pos[CARD_MP].y.w += card->speedY;
                    if (card->iconSprite != NO_SPRITE) {
                        card->pos[CARD_ICON].x.w += card->speedX;
                        card->pos[CARD_ICON].y.w += card->speedY;
                        QueuedSprite_SetPos(card->iconSprite, card->pos[CARD_ICON].x.h.hi, card->pos[CARD_ICON].y.h.hi);
                    }
                    card->pos[CARD_FACE].x.w += card->speedX;
                    card->pos[CARD_FACE].y.w += card->speedY;
                    QueuedSprite_SetPos(card->faceSprite, card->pos[CARD_FACE].x.h.hi, card->pos[CARD_FACE].y.h.hi);
                    if (i < 1 + NEXT_CARDS) {
                        card->pos[CARD_NAME].x.w += card->speedX;
                        card->pos[CARD_NAME].y.w += card->speedY;
                    }
                    if (i == 0) {
                        card->pos[CARD_HP_NUMBER].x.w += card->speedX;
                        card->pos[CARD_HP_NUMBER].y.w += card->speedY;
                        card->pos[CARD_MP_NUMBER].x.w += card->speedX;
                        card->pos[CARD_MP_NUMBER].y.w += card->speedY;
                        card->pos[CARD_LEVEL].x.w += card->speedX;
                        card->pos[CARD_LEVEL].y.w += card->speedY;
                        QueuedSprite_SetPos(SPRITE_CARD_LEVEL, card->pos[CARD_LEVEL].x.h.hi - 24, card->pos[CARD_LEVEL].y.h.hi + 8);
                    }
                    card->moveFrames--;
                    if (card->moveFrames == 0) {
                        card->flags &= ~(CARD_MOVING | CARD_NO_LEVEL);
                        if (card->flags & CARD_DELETE_AT_END) {
                            if (i == 0) {
                                TurnCard_DeleteCurrent();
                            } else if (i < 1 + NEXT_CARDS) {
                                TurnCard_DeleteNext(i - 1);
                            }
                        }
                    }
                }
            }
            if (card->flags & CARD_USED) {
                if (i == 0) {
                    if (BattlePanel_TakeChanged(card->unit) == 1 || gTurnCardsIconsDue != 0) {
                        TurnCard_RedrawCurrent(gTurnCardsIconsDue);
                    }
                } else if (i < 1 + NEXT_CARDS) {
                    if (BattlePanel_TakeChanged(card->unit) == 1 || gTurnCardsIconsDue != 0) {
                        TurnCard_RedrawNext(i - 1, gTurnCardsIconsDue);
                    }
                }
                if ((card->flags & CARD_DRAWN) == 0) {
                    Gauge_MoveSprites(&card->hp, card->pos[CARD_HP].x.h.hi, card->pos[CARD_HP].y.h.hi);
                    if (card->unit <= BATTLE_LAST_OWN) {
                        Gauge_MoveSprites(&card->mp, card->pos[CARD_MP].x.h.hi, card->pos[CARD_MP].y.h.hi);
                    }
                    if ((card->flags & CARD_NO_LEVEL) == 0) {
                        SpriteText_SetPosition(card->name, card->pos[CARD_NAME].x, card->pos[CARD_NAME].y);
                    }
                    if (i == 0 && card->unit <= BATTLE_LAST_OWN) {
                        Text_UpdateSprites(&card->texts[0], card->pos[CARD_HP_NUMBER].x.h.hi,
                                           card->pos[CARD_HP_NUMBER].y.h.hi);
                        Text_UpdateSprites(&card->texts[1], card->pos[CARD_MP_NUMBER].x.h.hi,
                                           card->pos[CARD_MP_NUMBER].y.h.hi);
                    }
                    if (i == 0 && (card->flags & CARD_NO_LEVEL) == 0) {
                        Text_UpdateSprites(&card->texts[2], card->pos[CARD_LEVEL].x.h.hi, card->pos[CARD_LEVEL].y.h.hi);
                    }
                } else {
                    card->flags &= ~CARD_DRAWN;
                }
            }
        }
    }
    gTurnCardsIconsDue = 0;
}

/* 0x0222D24C prepares the panels and the six cards: gauges for the next five (the first card gets its own from
   BattlePanel_InitGauges), texts for HP, MP and level for the first one */
void TurnCards_Init(void) {
    s32 i;
    TurnCard *card;
    BattleGauge *mpGauge;
    FontWidth *font;

    BattlePanel_InitAll();
    for (i = 0; i < 1 + NEXT_CARDS; i++) {
        if (i == 0) {
            card = &gCurrentTurnCard;
        } else if (i < 1 + NEXT_CARDS) {
            card = (TurnCard *)((u8 *)gNextTurnCards + (i - 1) * TURN_CARD_SIZE);
        }
        card->flags = 0;
        if (i > 0) {
            card->hp.kind = 0;
            card->hp.bg = BG_SPRITES;
            card->hp.tile = TEXT_NEW_TILES;
            card->hp.palette = 1;
            card->hp.width = 4;
            card->hp.backColor = card->hp.value = card->hp.value2 = 0;
            card->hp.max = 1;
            card->hp.objPriority = card->hp.priority = 0;
            if (i == 0 || i >= 1 + NEXT_CARDS) {
                Gauge_InitMain(&card->hp);
            } else {
                Gauge_InitSub(&card->hp);
            }
            mpGauge = &card->mp;
            mpGauge->kind = 1;
            mpGauge->bg = BG_SPRITES;
            mpGauge->tile = TEXT_NEW_TILES;
            mpGauge->palette = 1;
            mpGauge->width = 4;
            mpGauge->backColor = mpGauge->value = mpGauge->value2 = 0;
            mpGauge->max = 1;
            mpGauge->objPriority = mpGauge->priority = 0;
            if (i == 0 || i >= 1 + NEXT_CARDS) {
                Gauge_InitMain(mpGauge);
            } else {
                Gauge_InitSub(mpGauge);
            }
        }
        if (i == 0) {
            font = Font_GetMain(FONT_S);
            card->texts[0].bg = BG_SPRITES;
            card->texts[0].palette = 0;
            card->texts[0].tile = TEXT_NEW_TILES;
            card->texts[0].font = FONT_S;
            card->texts[0].width = (font->width * 10 + 8) / 8;
            card->texts[0].height = 1;
            card->texts[0].buffer = card->texts[0].map = -1;
            card->texts[0].priority = card->texts[0].objPriority = 0;
            card->texts[0].flags = DRAW_FIXED_WIDTH;
            Text_Init(&card->texts[0]);
            card->texts[1].bg = BG_SPRITES;
            card->texts[1].palette = 0;
            card->texts[1].tile = TEXT_NEW_TILES;
            card->texts[1].font = FONT_S;
            card->texts[1].width = (font->width * 10 + 8) / 8;
            card->texts[1].height = 1;
            card->texts[1].buffer = card->texts[1].map = -1;
            card->texts[1].priority = card->texts[1].objPriority = 0;
            card->texts[1].flags = DRAW_FIXED_WIDTH;
            Text_Init(&card->texts[1]);
            font = Font_GetMain(FONT_S2);
            card->texts[2].bg = BG_SPRITES;
            card->texts[2].palette = 0;
            card->texts[2].tile = TEXT_NEW_TILES;
            card->texts[2].font = FONT_S2;
            card->texts[2].width = (font->width * 2 + 8) / 8;
            card->texts[2].height = 1;
            card->texts[2].buffer = card->texts[2].map = -1;
            card->texts[2].priority = card->texts[2].objPriority = 0;
            card->texts[2].flags = DRAW_FIXED_WIDTH;
            Text_Init(&card->texts[2]);
        }
    }
}

/* 0x0222D4D8 frees what TurnCards_Init has made */
void TurnCards_Free(void) {
    s32 i;
    TurnCard *card;

    BattlePanel_FreeTexts();
    for (i = 0; i < 1 + NEXT_CARDS; i++) {
        if (i == 0) {
            card = &gCurrentTurnCard;
        } else if (i < 1 + NEXT_CARDS) {
            card = (TurnCard *)((u8 *)gNextTurnCards + (i - 1) * TURN_CARD_SIZE);
        }
        if (i > 0) {
            Gauge_Free(&card->hp);
            Gauge_Free(&card->mp);
        }
        if (i == 0) {
            Text_Free(&card->texts[0]);
            Text_Free(&card->texts[1]);
            Text_Free(&card->texts[2]);
        }
    }
}

/* 0x0222D55C the unit whose turn it is, for the next TurnCard_CreateCurrent */
void TurnCard_SetCurrentUnit(s8 unit) {
    gCurrentTurnCard.unit = unit;
    gCurrentTurnCard.iconSprite = NO_SPRITE;
}

/* 0x0222D574 */
s32 TurnCard_GetNextUnit(u8 index) {
    TurnCard *card = &gNextTurnCards[index];

    return card->unit;
}

/* 0x0222D58C the same as TurnCard_SetCurrentUnit for one of the next five cards */
void TurnCard_SetNextUnit(u8 index, s8 unit) {
    TurnCard *card = &gNextTurnCards[index];

    card->unit = unit;
    card->iconSprite = NO_SPRITE;
}

/* 0x0222D5AC draws the changing parts of the first card again: the gauges with the shown HP and MP (not with iconOnly), and the icon.
   The icon is the ailment, or the family without one (and with AILMENT_STUN) */
void TurnCard_RedrawCurrent(s32 iconOnly) {
    TurnCard *card = &gCurrentTurnCard;
    BattleStat *stat = BattlePanel_GetStat(gCurrentTurnCard.unit);
    u8 family;

    if (iconOnly == 0) {
        card->hp.value = stat->shownHp;
        Gauge_UpdateSprites(&card->hp);
        if (card->unit <= BATTLE_LAST_OWN) {
            card->mp.value = stat->shownMp;
            Gauge_UpdateSprites(&card->mp);
        }
        card->flags |= CARD_DRAWN;
    }
    if (card->unit <= BATTLE_LAST_OWN) {
        family = ((DigimonData *)Digimon_Find(stat->id))->family;
    } else if (IsLocalBattle()) {
        family = ((EnemyData *)Enemy_GetRecord(stat->id))->family;
    } else {
        family = ((DigimonData *)LinkOpponent_FindDigimon(stat->id))->family;
    }
    if (stat->ailment == AILMENT_NONE || stat->ailment == AILMENT_STUN) {
        QueuedSprite_SetAnim(card->iconSprite, family);
    } else {
        QueuedSprite_SetAnim(card->iconSprite, stat->ailment + ANIM_FIRST_AILMENT);
    }
}

/* 0x0222D690 the same as TurnCard_RedrawCurrent for one of the next five cards */
void TurnCard_RedrawNext(u8 index, s32 iconOnly) {
    TurnCard *card = &gNextTurnCards[index];
    BattleStat *stat = BattlePanel_GetStat(card->unit);
    u8 family;

    if (iconOnly == 0) {
        card->hp.value = stat->shownHp;
        Gauge_UpdateSprites(&card->hp);
        if (card->unit <= BATTLE_LAST_OWN) {
            card->mp.value = stat->shownMp;
            Gauge_UpdateSprites(&card->mp);
        }
        card->flags |= CARD_DRAWN;
    }
    if (card->unit <= BATTLE_LAST_OWN) {
        family = ((DigimonData *)Digimon_Find(stat->id))->family;
    } else if (IsLocalBattle()) {
        family = ((EnemyData *)Enemy_GetRecord(stat->id))->family;
    } else {
        family = ((DigimonData *)LinkOpponent_FindDigimon(stat->id))->family;
    }
    if (stat->ailment == AILMENT_NONE || stat->ailment == AILMENT_STUN) {
        QueuedSprite_SetAnim(card->iconSprite, family);
    } else {
        QueuedSprite_SetAnim(card->iconSprite, stat->ailment + ANIM_FIRST_AILMENT);
    }
}

/* 0x0222D774 makes the card of the unit whose turn it is, on the main screen: frame, face, icon, name, level and HP; own units also the
   numbers and MP. The unit comes from TurnCard_SetCurrentUnit. The text of the highest values is made but not shown, and the letters of
   the name are counted for nothing */
void TurnCard_CreateCurrent(s32 x, s32 y) {
    BOOL enemy;
    u16 face;
    s32 frame;
    BattleStat *stat;
    TurnCard *card = &gCurrentTurnCard;
    u16 *name;
    u16 *letters;
    u8 family;
    u16 maxText[6];
    s32 i;
    u16 text[6];
    u8 *record;     /* DigimonData or EnemyData */

    stat = BattlePanel_GetStat(gCurrentTurnCard.unit);
    gCurrentTurnCard.size = 1;
    gCurrentTurnCard.flags = 0;
    BattlePanel_SetStartPos(card, x, y);
    gCurrentTurnCard.frameSprite = SPRITE_CARD_FRAME;
    if (gCurrentTurnCard.frameSprite != NO_SPRITE) {
        QueuedSprite_Delete(card->frameSprite);
    }
    if (card->unit <= BATTLE_LAST_OWN) {
        frame = BATTLE_IMAGE_OWN_CARD;
        record = Digimon_Find(stat->id);
        name = Digimon_GetNameById(stat->id);
        letters = name;
        face = Species_GetFace(((DigimonData *)record)->species);
        family = ((DigimonData *)record)->family;
        enemy = FALSE;
    } else {
        BOOL isLocal = (BattleSetup_GetFlags() & BATTLE_FLAG_LINK) == 0;

        if (isLocal) {
            frame = BATTLE_IMAGE_ENEMY_CARD;
            enemy = TRUE;
            record = Enemy_GetRecord(stat->id);
            name = Species_GetName(stat->id);
            letters = name;
            face = Species_GetFace(((EnemyData *)record)->species);
            family = ((EnemyData *)record)->family;
        } else {
            frame = BATTLE_IMAGE_ENEMY_CARD;
            enemy = TRUE;
            record = LinkOpponent_FindDigimon(stat->id);
            name = (u16 *)((DigimonData *)record)->name;
            letters = name;
            face = Species_GetFace(((DigimonData *)record)->species);
            family = ((DigimonData *)record)->family;
        }
    }
    QueuedSprite_Create(frame, card->pos[CARD_FRAME].x.h.hi, card->pos[CARD_FRAME].y.h.hi, 2, 0, card->frameSprite);
    QueuedSprite_Show(card->frameSprite);
    QueuedSprite_SetOrder(card->frameSprite, 10);
    if (card->unit <= BATTLE_LAST_OWN) {
        Text_FromNumber(stat->shownHp, 4, text, 0);
        text[5] = 0;
        text[4] = 0;
        Text_FromNumber(stat->maxHp, 4, maxText, 0);
        card->pos[CARD_HP_NUMBER].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 53;
        card->pos[CARD_HP_NUMBER].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 23;
        Text_Redraw(&card->texts[0], text);
        Text_ShowAsSprites(&card->texts[0], card->pos[CARD_HP_NUMBER].x.h.hi, card->pos[CARD_HP_NUMBER].y.h.hi);
    }
    if (enemy == 1) {
        card->flags |= CARD_ENEMY;
    }
    BattlePanel_InitGauges(card, 4);
    if (card->unit <= BATTLE_LAST_OWN) {
        card->pos[CARD_HP].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 64;
        card->pos[CARD_HP].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 32;
    } else {
        card->pos[CARD_HP].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 64;
        card->pos[CARD_HP].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 24;
    }
    card->hp.value = stat->shownHp;
    card->hp.value2 = stat->maxHp;
    card->hp.max = stat->maxHp;
    card->hp.x = card->pos[CARD_HP].x.h.hi;
    card->hp.y = card->pos[CARD_HP].y.h.hi;
    Gauge_UpdateSprites(&card->hp);
    if (card->unit <= BATTLE_LAST_OWN) {
        Text_FromNumber(stat->shownMp, 4, text, 0);
        text[5] = 0;
        text[4] = 0;
        Text_FromNumber(stat->maxMp, 4, maxText, 0);
        card->pos[CARD_MP_NUMBER].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 53;
        card->pos[CARD_MP_NUMBER].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 7;
        Text_Redraw(&card->texts[1], text);
        Text_ShowAsSprites(&card->texts[1], card->pos[CARD_MP_NUMBER].x.h.hi, card->pos[CARD_MP_NUMBER].y.h.hi);
        card->pos[CARD_MP].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 64;
        card->pos[CARD_MP].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 16;
        card->mp.value = stat->shownMp;
        card->mp.value2 = stat->maxMp;
        card->mp.max = stat->maxMp;
        card->mp.x = card->pos[CARD_MP].x.h.hi;
        card->mp.y = card->pos[CARD_MP].y.h.hi;
        Gauge_UpdateSprites(&card->mp);
    }
    card->iconSprite = SPRITE_CARD_ICON;
    card->pos[CARD_ICON].x.h.hi = card->pos[CARD_FRAME].x.h.hi;
    card->pos[CARD_ICON].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 16;
    QueuedSprite_Create(IMAGE_FAMILY_ICON, card->pos[CARD_ICON].x.h.hi, card->pos[CARD_ICON].y.h.hi, 4, 0, card->iconSprite);
    QueuedSprite_Show(card->iconSprite);
    if (stat->ailment == AILMENT_NONE || stat->ailment == AILMENT_STUN) {
        QueuedSprite_SetAnim(card->iconSprite, family);
    } else {
        QueuedSprite_SetAnim(card->iconSprite, stat->ailment + ANIM_FIRST_AILMENT);
    }
    QueuedSprite_SetOrder(card->iconSprite, 10);
    card->faceSprite = SPRITE_CARD_FACE;
    card->pos[CARD_FACE].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 16;
    card->pos[CARD_FACE].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 32;
    QueuedSprite_Create(face, card->pos[CARD_FACE].x.h.hi, card->pos[CARD_FACE].y.h.hi, 5, 0, card->faceSprite);
    QueuedSprite_Show(card->faceSprite);
    QueuedSprite_SetOrder(card->faceSprite, 10);
    Text_FromNumber(stat->level, 2, text, 0);
    card->pos[CARD_LEVEL].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 8;
    card->pos[CARD_LEVEL].y.h.hi = card->pos[CARD_FRAME].y.h.hi + 4;
    Text_Redraw(&card->texts[2], text);
    Text_ShowAsSprites(&card->texts[2], card->pos[CARD_LEVEL].x.h.hi, card->pos[CARD_LEVEL].y.h.hi);
    QueuedSprite_Create(IMAGE_LEVEL, card->pos[CARD_LEVEL].x.h.hi - 24, card->pos[CARD_LEVEL].y.h.hi + 8, 4, 0,
                        SPRITE_CARD_LEVEL);
    QueuedSprite_Show(SPRITE_CARD_LEVEL);
    QueuedSprite_SetOrder(SPRITE_CARD_LEVEL, 10);
    for (i = 0; i < 8; i++) {
        u16 letter = *letters;

        letters++;
        if (letter == LETTER_END) {
            break;
        }
    }
    card->pos[CARD_NAME].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 24;
    card->pos[CARD_NAME].y.h.hi = card->pos[CARD_FRAME].y.h.hi;
    card->name = SpriteText_CreateMain(name, card->pos[CARD_NAME].x.h.hi, card->pos[CARD_NAME].y.h.hi, 0, 0, 0, 1, 0);
    card->pos[CARD_NAME].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 84 - SpriteText_GetWidth(card->name);
    SpriteText_SetPosition(card->name, card->pos[CARD_NAME].x, card->pos[CARD_NAME].y);
    card->flags |= CARD_DRAWN | CARD_USED;
}

/* 0x0222DCE0 makes one of the next five cards on the sub screen: frame, face, icon, name and HP, own units also MP; no numbers.
   The unit comes from TurnCard_SetNextUnit */
void TurnCard_CreateNext(u8 index, s16 x, s16 y) {
    u16 face;
    s32 frame;
    BattleStat *stat;
    TurnCard *card = &gNextTurnCards[index];
    u16 *letters;
    u8 family;
    u16 *name;
    u8 *record;     /* DigimonData or EnemyData */
    s32 i;
    s32 sprite;

    stat = BattlePanel_GetStat(card->unit);
    card->size = 1;
    card->flags = 0;
    BattlePanel_SetStartPos(card, x, y);
    sprite = index + SPRITE_NEXT_FRAMES;
    card->frameSprite = sprite;
    if ((sprite & 0xFF) != NO_SPRITE) {
        QueuedSprite_Delete(sprite & 0xFF);
    }
    if (card->unit <= BATTLE_LAST_OWN) {
        frame = BATTLE_IMAGE_NEXT_OWN_CARD;
        record = Digimon_Find(stat->id);
        name = Digimon_GetNameById(stat->id);
        letters = name;
        face = Species_GetFace(((DigimonData *)record)->species);
        family = ((DigimonData *)record)->family;
    } else {
        BOOL isLocal = (BattleSetup_GetFlags() & BATTLE_FLAG_LINK) == 0;

        if (isLocal) {
            frame = BATTLE_IMAGE_NEXT_ENEMY_CARD;
            record = Enemy_GetRecord(stat->id);
            name = Species_GetName(stat->id);
            letters = name;
            face = Species_GetFace(((EnemyData *)record)->species);
            family = ((EnemyData *)record)->family;
        } else {
            frame = BATTLE_IMAGE_NEXT_ENEMY_CARD;
            record = LinkOpponent_FindDigimon(stat->id);
            name = (u16 *)((DigimonData *)record)->name;
            letters = name;
            face = Species_GetFace(((DigimonData *)record)->species);
            family = ((DigimonData *)record)->family;
        }
    }
    QueuedSprite_CreateNow(frame, card->pos[CARD_FRAME].x.h.hi, card->pos[CARD_FRAME].y.h.hi, 7, 0, card->frameSprite);
    QueuedSprite_Show(card->frameSprite);
    Sprite_CopyPaletteSub(card->frameSprite - 0x80, 8);
    if (card->unit <= BATTLE_LAST_OWN) {
        card->pos[CARD_HP].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 64;
        card->pos[CARD_HP].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 32;
    } else {
        card->pos[CARD_HP].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 64;
        card->pos[CARD_HP].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 24;
    }
    card->hp.value = stat->shownHp;
    card->hp.value2 = stat->maxHp;
    card->hp.max = stat->maxHp;
    card->hp.x = card->pos[CARD_HP].x.h.hi;
    card->hp.y = card->pos[CARD_HP].y.h.hi;
    Gauge_UpdateSprites(&card->hp);
    if (card->unit <= BATTLE_LAST_OWN) {
        card->pos[CARD_MP].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 64;
        card->pos[CARD_MP].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 24;
        card->mp.value = stat->shownMp;
        card->mp.value2 = stat->maxMp;
        card->mp.max = stat->maxMp;
        card->mp.x = card->pos[CARD_MP].x.h.hi;
        card->mp.y = card->pos[CARD_MP].y.h.hi;
        Gauge_UpdateSprites(&card->mp);
    }
    card->iconSprite = index + SPRITE_NEXT_ICONS;
    card->pos[CARD_ICON].x.h.hi = card->pos[CARD_FRAME].x.h.hi;
    card->pos[CARD_ICON].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 16;
    QueuedSprite_CreateNow(IMAGE_FAMILY_ICON, card->pos[CARD_ICON].x.h.hi, card->pos[CARD_ICON].y.h.hi, 9, 0,
                           card->iconSprite);
    QueuedSprite_Show(card->iconSprite);
    if (stat->ailment == AILMENT_NONE || stat->ailment == AILMENT_STUN) {
        QueuedSprite_SetAnim(card->iconSprite, family);
    } else {
        QueuedSprite_SetAnim(card->iconSprite, stat->ailment + ANIM_FIRST_AILMENT);
    }
    card->faceSprite = index + SPRITE_NEXT_FACES;
    card->pos[CARD_FACE].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 16;
    card->pos[CARD_FACE].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 32;
    QueuedSprite_CreateNow(face, card->pos[CARD_FACE].x.h.hi, card->pos[CARD_FACE].y.h.hi, index + 10, 0, card->faceSprite);
    QueuedSprite_Show(card->faceSprite);
    for (i = 0; i < 8; i++) {
        if (*letters++ == LETTER_END) {
            break;
        }
    }
    card->pos[CARD_NAME].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 32;
    card->pos[CARD_NAME].y.h.hi = card->pos[CARD_FRAME].y.h.hi - 16;
    card->name = SpriteText_CreateSub(name, card->pos[CARD_NAME].x.h.hi, card->pos[CARD_NAME].y.h.hi, 0, 0, 0, 1, 1);
    card->pos[CARD_NAME].x.h.hi = card->pos[CARD_FRAME].x.h.hi + 94 - SpriteText_GetWidth(card->name);
    SpriteText_SetPosition(card->name, card->pos[CARD_NAME].x, card->pos[CARD_NAME].y);
    card->flags = CARD_DRAWN | CARD_USED;
}

/* 0x0222E09C */
void TurnCard_DeleteCurrent(void) {
    TurnCard *card = &gCurrentTurnCard;

    if (!(gCurrentTurnCard.flags & CARD_USED)) {
        return;
    }
    QueuedSprite_Delete(SPRITE_CARD_LEVEL);
    QueuedSprite_Delete(card->faceSprite);
    QueuedSprite_Delete(card->iconSprite);
    QueuedSprite_Delete(card->frameSprite);
    SpriteText_DeleteMain(card->name);
    BattlePanel_FreeGauges(card);
    card->frameSprite = NO_SPRITE;
    card->iconSprite = NO_SPRITE;
    card->flags &= ~CARD_USED;
}

/* 0x0222E108 deletes one of the next five cards; the gauges stay for the next one */
void TurnCard_DeleteNext(u8 index) {
    TurnCard *card = &gNextTurnCards[index];

    if (!(gNextTurnCards[index].flags & CARD_USED)) {
        return;
    }
    QueuedSprite_Delete(card->faceSprite);
    QueuedSprite_Delete(card->iconSprite);
    QueuedSprite_Delete(card->frameSprite);
    SpriteText_DeleteSub(card->name);
    card->flags &= ~CARD_USED;
}

/* 0x0222E15C moves the first card from the next frame on: by the speed (pixels per frame, 16.16) for frames frames, after wait frames.
   mode: CARD_MOVE_... */
void TurnCard_MoveCurrent(s32 mode, Split32 speedX, Split32 speedY, u16 frames, u16 wait) {
    TurnCard *card = &gCurrentTurnCard;

    gCurrentTurnCard.speedX = speedX.w;
    gCurrentTurnCard.speedY = speedY.w;
    gCurrentTurnCard.moveFrames = frames;
    gCurrentTurnCard.moveWait = wait;
    gCurrentTurnCard.bits.moving = 1;
    if (mode == CARD_MOVE_AND_DELETE) {
        card->bits.deleteAtEnd = 1;
    } else if (mode == CARD_MOVE_WITHOUT_LEVEL) {
        card->bits.noLevel = 1;
    }
}

/* 0x0222E1E0 the same for one of the next five cards; without CARD_MOVE_WITHOUT_LEVEL.
   The index of the functions splits it at 0x0222E1E4: the first instruction only pushes parameters */
void TurnCard_MoveNext(s32 mode, u8 index, Split32 speedX, Split32 speedY, u16 frames, u16 wait) {
    TurnCard *card = &gNextTurnCards[index];

    card->speedX = speedX.w;
    card->speedY = speedY.w;
    card->moveFrames = frames;
    card->moveWait = wait;
    gNextTurnCards[index].flags |= CARD_MOVING;
    if (mode == CARD_MOVE_AND_DELETE) {
        card->flags |= CARD_DELETE_AT_END;
    }
}

/* 0x0222E248 whether the card has finished its movement */
s32 TurnCard_IsNextStill(u8 index) {
    return (gNextTurnCards[index].flags & CARD_MOVING) == 0;
}

/* 0x0222E26C other colours for the frame of the card */
void TurnCard_SetNextPalette(u8 index, u16 palette, u16 row) {
    TurnCard *card = &gNextTurnCards[index];

    QueuedSprite_SetPalette(card->frameSprite, palette, row);
}

/* 0x0222E28C lets the gauges of a unit run to the values in gBattleShownStats within 30 frames, HP and MP at once, and takes over the
   ailment. AILMENT_DEATH there sets the HP to 0, also in the unit itself. mode 2: the gauges only move when no HP are left.
   All parts of an enemy that consists of several take the values of its first part */
void BattleStats_Show(s8 unitIndex, u8 mode) {
    BattleUnit *unit;
    UnitCore *core;
    BattleStat *stat;
    ShownStat *shown;
    s32 i;

    stat = BattlePanel_GetStat(unitIndex);
    unit = &gBattle->units[unitIndex];
    shown = &gBattleShownStats[unitIndex];
    core = &unit->core;

    if (MultiEnemy_CountParts(core->species) >= 2) {
        s32 firstPart = MultiEnemy_GetFirstPart(core->species);

        unitIndex = BATTLE_FIRST_ENEMY;
        unit = &gBattle->units[BATTLE_FIRST_ENEMY];
        for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; unit++, unitIndex++, i++) {
            if (unit->core.species == firstPart) {
                break;
            }
        }
        if (i == BATTLE_UNITS) {
            return;
        }
        shown = &gBattleShownStats[unitIndex];
        core = &unit->core;
    }
    stat->shownAilment = stat->ailment;
    stat->ailment = shown->ailment;
    if (stat->ailment == AILMENT_DEATH) {
        stat->ailment = AILMENT_NONE;
        core->hp = shown->hp = 0;
        stat->hp = 0;
    }
    if (shown->hp > 0 && mode == 2) {
        return;
    }
    if (shown->hp < 0) {
        shown->hp = 0;
    }
    if (shown->hp > core->maxHp) {
        shown->hp = core->maxHp;
    }
    if (shown->mp < 0) {
        shown->mp = 0;
    }
    if (shown->mp > core->maxMp) {
        shown->mp = core->maxMp;
    }
    if (shown->hp != stat->hp) {
        stat->lastHp = stat->hp;
        stat->shownHp = stat->hp;
        stat->hp = shown->hp;
        stat->maxHp = core->maxHp;
    }
    if (shown->mp != stat->mp) {
        stat->shownMp = stat->mp;
        stat->mp = shown->mp;
        stat->maxMp = core->maxMp;
    }
    stat->level = core->level;
    stat->id = unit->id;
    if (stat->shownHp == stat->hp) {
        stat->hpFrames = 0;
    } else {
        stat->hpFrames = GAUGE_FRAMES;
        stat->hpMoving.w = 0;
        stat->hpMoving.h.hi = stat->shownHp;
        stat->hpStep.h.hi = stat->hp - stat->shownHp;
        stat->hpStep.w = stat->hpStep.w / stat->hpFrames;
    }
    if (stat->shownMp == stat->mp) {
        stat->mpFrames = 0;
    } else {
        stat->mpFrames = GAUGE_FRAMES;
        stat->mpMoving.w = 0;
        stat->mpMoving.h.hi = stat->shownMp;
        stat->mpStep.h.hi = stat->mp - stat->shownMp;
        stat->mpStep.w = stat->mpStep.w / stat->mpFrames;
    }
}

/* 0x0222E4C0 the same for a hit or a cure: HP and MP from gBattleShownStats. A second call in the same frame only changes the goal,
   not the start (Battle.statsStarted). mode 0: the ailment too. delta is not used, but the three calls in BattleScript_Run hand it
   over */
void BattleStats_ShowHp(s8 unitIndex, u8 mode, s32 delta) {
    BattleUnit *unit;
    UnitCore *core;
    BattleStat *stat;
    ShownStat *shown;
    s32 i;

    stat = BattlePanel_GetStat(unitIndex);
    unit = &gBattle->units[unitIndex];
    shown = &gBattleShownStats[unitIndex];
    core = &unit->core;

    if (MultiEnemy_CountParts(core->species) >= 2) {
        s32 firstPart = MultiEnemy_GetFirstPart(core->species);

        unitIndex = BATTLE_FIRST_ENEMY;
        unit = &gBattle->units[BATTLE_FIRST_ENEMY];
        for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; unit++, unitIndex++, i++) {
            if (unit->core.species == firstPart) {
                break;
            }
        }
        if (i == BATTLE_UNITS) {
            return;
        }
        shown = &gBattleShownStats[unitIndex];
        core = &unit->core;
    }
    if (gBattle->statsStarted[unitIndex] == 0) {
        stat->lastHp = stat->hp;
        stat->shownHp = shown->hp;
        gBattle->statsStarted[unitIndex] = 1;
    }
    stat->hp = shown->hp;
    stat->maxHp = core->maxHp;
    if (stat->hp < 0) {
        stat->hp = 0;
    }
    if (core->maxHp < stat->hp) {
        stat->hp = core->maxHp;
    }
    stat->shownMp = stat->mp;
    stat->mp = shown->mp;
    stat->maxMp = core->maxMp;
    if (mode == 0) {
        stat->shownAilment = stat->ailment;
        stat->ailment = shown->ailment;
        if (stat->ailment == AILMENT_DEATH) {
            stat->ailment = AILMENT_NONE;
        }
    }
    stat->level = core->level;
    stat->id = unit->id;
    if (stat->shownHp == stat->hp) {
        stat->hpFrames = 0;
    } else {
        stat->hpFrames = GAUGE_FRAMES;
        stat->hpMoving.w = 0;
        stat->hpMoving.h.hi = stat->shownHp;
        stat->hpStep.h.hi = stat->hp - stat->shownHp;
        stat->hpStep.w = stat->hpStep.w / stat->hpFrames;
    }
    if (stat->shownMp == stat->mp) {
        stat->mpFrames = 0;
    } else {
        stat->mpFrames = GAUGE_FRAMES;
        stat->mpMoving.w = 0;
        stat->mpMoving.h.hi = stat->shownMp;
        stat->mpStep.h.hi = stat->mp - stat->shownMp;
        stat->mpStep.w = stat->mpStep.w / stat->mpFrames;
    }
}

/* 0x0222E6D0 adds delta to the MP of the gauge, limited to 0 and the highest value, and lets it run there; modes as in
   BattleStats_ShowHp */
void BattleStats_ShowMp(s8 unitIndex, u8 mode, s32 delta) {
    BattleUnit *unit;
    UnitCore *core;
    BattleStat *stat;
    ShownStat *shown;
    s32 i;

    stat = BattlePanel_GetStat(unitIndex);
    unit = &gBattle->units[unitIndex];
    shown = &gBattleShownStats[unitIndex];
    core = &unit->core;

    if (MultiEnemy_CountParts(core->species) >= 2) {
        s32 firstPart = MultiEnemy_GetFirstPart(core->species);

        unitIndex = BATTLE_FIRST_ENEMY;
        unit = &gBattle->units[BATTLE_FIRST_ENEMY];
        for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; unit++, unitIndex++, i++) {
            if (unit->core.species == firstPart) {
                break;
            }
        }
        if (i == BATTLE_UNITS) {
            return;
        }
        shown = &gBattleShownStats[unitIndex];
        core = &unit->core;
    }
    if (gBattle->statsStarted[unitIndex] == 0) {
        stat->shownMp = stat->mp;
        gBattle->statsStarted[unitIndex] = 1;
    }
    stat->mp += delta;
    stat->maxMp = core->maxMp;
    if (stat->mp < 0) {
        stat->mp = 0;
    }
    if (core->maxMp < stat->mp) {
        stat->mp = core->maxMp;
    }
    if (mode == 0) {
        stat->shownAilment = stat->ailment;
        stat->ailment = shown->ailment;
        if (stat->ailment == AILMENT_DEATH) {
            stat->ailment = AILMENT_NONE;
        }
    }
    stat->level = core->level;
    stat->id = unit->id;
    if (stat->shownHp == stat->hp) {
        stat->hpFrames = 0;
    } else {
        stat->hpFrames = GAUGE_FRAMES;
        stat->hpMoving.w = 0;
        stat->hpMoving.h.hi = stat->shownHp;
        stat->hpStep.h.hi = stat->hp - stat->shownHp;
        stat->hpStep.w = stat->hpStep.w / stat->hpFrames;
    }
    if (stat->shownMp == stat->mp) {
        stat->mpFrames = 0;
    } else {
        stat->mpFrames = GAUGE_FRAMES;
        stat->mpMoving.w = 0;
        stat->mpMoving.h.hi = stat->shownMp;
        stat->mpStep.h.hi = stat->mp - stat->shownMp;
        stat->mpStep.w = stat->mpStep.w / stat->mpFrames;
    }
}

/* 0x0222E8C8 prepares the panels of the own front on the sub screen: texts for HP (1), MP (2) and level (3), two gauges */
void FrontPanels_Init(void) {
    s32 i;

    for (i = 0; i < FRONT_UNITS; i++) {
        FrontPanel *panel;
        FontWidth *font;

        if (gBattle->formation[0][i] == NO_UNIT) {
            return;
        }
        panel = &gBattle->frontPanels[i];
        font = Font_GetMain(FONT_S);
        panel->texts[1].bg = 3;
        panel->texts[1].palette = 0;
        panel->texts[1].tile = TEXT_NEW_TILES;
        panel->texts[1].font = FONT_S;
        panel->texts[1].width = (font->width * 9 + 8) / 8;
        panel->texts[1].height = 1;
        panel->texts[1].map = -1;
        panel->texts[1].buffer = -1;
        panel->texts[1].priority = panel->texts[1].objPriority = 0;
        panel->texts[1].flags = DRAW_SUB | DRAW_FIXED_WIDTH;
        Text_Init(&panel->texts[1]);
        panel->texts[2].bg = 3;
        panel->texts[2].palette = 0;
        panel->texts[2].tile = TEXT_NEW_TILES;
        panel->texts[2].font = FONT_S;
        panel->texts[2].width = (font->width * 9 + 8) / 8;
        panel->texts[2].height = 1;
        panel->texts[2].map = -1;
        panel->texts[2].buffer = -1;
        panel->texts[2].priority = panel->texts[2].objPriority = 0;
        panel->texts[2].flags = DRAW_SUB | DRAW_FIXED_WIDTH;
        Text_Init(&panel->texts[2]);
        font = Font_GetMain(FONT_S2);
        panel->texts[3].bg = 3;
        panel->texts[3].palette = 0;
        panel->texts[3].tile = TEXT_NEW_TILES;
        panel->texts[3].font = FONT_S2;
        panel->texts[3].width = (font->width * 2 + 8) / 8;
        panel->texts[3].height = 1;
        panel->texts[3].map = -1;
        panel->texts[3].buffer = -1;
        panel->texts[3].priority = panel->texts[3].objPriority = 0;
        panel->texts[3].flags = DRAW_SUB | DRAW_FIXED_WIDTH;
        Text_Init(&panel->texts[3]);
        FrontPanel_InitGauges(panel);
        panel->flags |= FRONT_PANEL_LOADED;
    }
}

/* 0x0222EA80 frees what FrontPanels_Init has made. FrontPanels_Show takes FRONT_PANEL_LOADED away, so this does nothing for a panel that
   has been shown */
void FrontPanels_Free(void) {
    s32 i;

    for (i = 0; i < FRONT_UNITS; i++) {
        FrontPanel *panel = &gBattle->frontPanels[i];

        if (panel->flags & FRONT_PANEL_LOADED) {
            Text_Free(&panel->texts[1]);
            Text_Free(&panel->texts[2]);
            Text_Free(&panel->texts[3]);
            Gauge_Free(&panel->mp);
            Gauge_Free(&panel->hp);
        }
    }
}

/* 0x0222EAEC every frame: the icon (ailment, else family), and gauges and numbers when the unit has changed */
void FrontPanels_Update(void) {
    s32 i;
    FrontPanel *panel = gBattle->frontPanels;

    for (i = 0; i < FRONT_UNITS; panel++, i++) {
        if (panel->flags & FRONT_PANEL_SHOWN) {
            BattleStat *stat = BattlePanel_GetStat(panel->unit);
            DigimonData *digimon = Digimon_Find(stat->id);

            if (stat->ailment == AILMENT_NONE || stat->ailment == AILMENT_STUN || stat->ailment == AILMENT_DEATH) {
                QueuedSprite_SetAnim(panel->iconSprite, digimon->family);
            } else {
                QueuedSprite_SetAnim(panel->iconSprite, stat->ailment + ANIM_FIRST_AILMENT);
            }
            if (BattlePanel_TakeChanged(panel->unit) == 1) {
                panel->hp.value = stat->shownHp;
                Gauge_UpdateSprites(&panel->hp);
                panel->mp.value = stat->shownMp;
                Gauge_UpdateSprites(&panel->mp);
                FrontPanel_DrawValue(&panel->texts[1], stat->shownHp, stat->maxHp);
                Text_ShowOnBackground((panel->x + 8) / 8, (panel->y + 32) / 8, &panel->texts[1]);
                FrontPanel_DrawValue(&panel->texts[2], stat->shownMp, stat->maxMp);
                Text_ShowOnBackground((panel->x + 64) / 8, (panel->y + 32) / 8, &panel->texts[2]);
            } else {
                Gauge_MoveSprites(&panel->hp, panel->x + 16, panel->y + 24);
                Gauge_MoveSprites(&panel->mp, panel->x + 72, panel->y + 24);
            }
        }
    }
}

/* 0x0222EC78 */
void FrontPanel_InitGauges(FrontPanel *panel) {
    BattleGauge *mpGauge;

    panel->hp.kind = 0;
    panel->hp.bg = BG_SPRITES;
    panel->hp.tile = TEXT_NEW_TILES;
    panel->hp.palette = 1;
    panel->hp.width = 4;
    panel->hp.value = panel->hp.value2 = 0;
    panel->hp.backColor = 0;
    panel->hp.max = 1;
    panel->hp.objPriority = panel->hp.priority = 0;
    Gauge_InitSub(&panel->hp);
    mpGauge = &panel->mp;
    mpGauge->kind = 1;
    mpGauge->bg = BG_SPRITES;
    mpGauge->tile = TEXT_NEW_TILES;
    mpGauge->palette = 1;
    mpGauge->width = 4;
    mpGauge->value = mpGauge->value2 = 0;
    mpGauge->backColor = 0;
    mpGauge->max = 1;
    mpGauge->objPriority = mpGauge->priority = 0;
    Gauge_InitSub(mpGauge);
}

/* 0x0222ED10 draws "value/max", both with four places and spaces in front */
void FrontPanel_DrawValue(void *text, u16 value, u16 max) {
    u16 letters[10];
    s32 i;
    u16 divisor;
    u16 rest;
    u16 maxDivisor;
    u16 maxRest;

    rest = value;
    divisor = 1000;
    for (i = 0; i < 4; i++) {
        if (rest / divisor > 0) {
            break;
        }
        rest = (u32)rest % divisor;
        divisor /= 10;
        letters[i] = LETTER_SPACE;
    }
    if (i == 4) {
        i = 3;
    }
    Text_FromNumber(value, 4 - i, &letters[i], 0);
    letters[4] = LETTER_SLASH;
    maxRest = max;
    maxDivisor = 1000;
    for (i = 0; i < 4; i++) {
        if (maxRest / maxDivisor > 0) {
            break;
        }
        maxRest = (u32)maxRest % maxDivisor;
        maxDivisor /= 10;
        letters[5 + i] = LETTER_SPACE;
    }
    if (i == 4) {
        i = 3;
    }
    Text_FromNumber(max, 4 - i, &letters[5 + i], 0);
    Text_Redraw(text, letters);
}

/* 0x0222EE58 shows the panels of the own units in front on the sub screen, one below the other; when they are shown already, only gauges
   and numbers are made anew */
void FrontPanels_Show(void) {
    s8 unitIndex;
    FrontPanel *panel;
    BattleUnit *unit;
    BattleStat *stat;
    u16 text[10];
    s32 i;
    DigimonData *digimon;

    if (gBattle->frontPanelsShown == 1) {
        for (i = FRONT_UNITS - 1; i >= 0; i--) {
            panel = &gBattle->frontPanels[i];
            if (panel->flags & FRONT_PANEL_SHOWN) {
                panel->flags &= ~FRONT_PANEL_SHOWN;
            }
        }
    }
    for (i = 0; i < FRONT_UNITS; i++) {
        unitIndex = gBattle->formation[0][i];
        if (unitIndex == NO_UNIT) {
            break;
        }
        panel = &gBattle->frontPanels[i];
        if ((panel->flags & FRONT_PANEL_SHOWN) == 0) {
            unit = &gBattle->units[unitIndex];
            stat = BattlePanel_GetStat(unitIndex);
            panel->unit = unitIndex;
            panel->x = 128;
            panel->y = i * 32 + 8;
            if (gBattle->frontPanelsShown == 0) {
                panel->frameSprite = i + SPRITE_FRONT_FRAMES;
                QueuedSprite_Create(IMAGE_HP_LABELS, panel->x, panel->y, 9, 0, panel->frameSprite);
                QueuedSprite_SetPriority(panel->frameSprite, 1);
                QueuedSprite_Show(panel->frameSprite);
                Battle_CopyTextTemplate(gFrontPanelNameText, &panel->texts[0]);
                Text_Init(&panel->texts[0]);
                Text_Draw(&panel->texts[0], Digimon_GetNameById(unit->id), 0, TEXT_NO_LIMIT);
                Text_ShowOnBackground(panel->x / 8, (panel->y + 8) / 8, &panel->texts[0]);
                panel->iconSprite = i + SPRITE_FRONT_ICONS;
                QueuedSprite_Create(IMAGE_FAMILY_ICON, panel->x + 72, panel->y + 24, 9, 0, panel->iconSprite);
                QueuedSprite_SetPriority(panel->iconSprite, 1);
                QueuedSprite_Show(panel->iconSprite);
                digimon = Digimon_Find(stat->id);
                if (stat->ailment == AILMENT_NONE || stat->ailment == AILMENT_STUN) {
                    QueuedSprite_SetAnim(panel->iconSprite, digimon->family);
                } else {
                    QueuedSprite_SetAnim(panel->iconSprite, stat->ailment + ANIM_FIRST_AILMENT);
                }
                Text_Init(&panel->texts[3]);
                Text_FromNumber(stat->level, 2, text, 0);
                Text_Redraw(&panel->texts[3], text);
                Text_ShowOnBackground((panel->x + 96) / 8, (panel->y + 16) / 8, &panel->texts[3]);
            }
            panel->hp.value = stat->shownHp;
            panel->hp.value2 = stat->maxHp;
            panel->hp.max = stat->maxHp;
            panel->hp.x = panel->x + 16;
            panel->hp.y = panel->y + 24;
            Gauge_UpdateSprites(&panel->hp);
            Text_Init(&panel->texts[1]);
            FrontPanel_DrawValue(&panel->texts[1], stat->shownHp, stat->maxHp);
            Text_ShowOnBackground((panel->x + 8) / 8, (panel->y + 32) / 8, &panel->texts[1]);
            panel->mp.value = stat->shownMp;
            panel->mp.value2 = stat->maxMp;
            panel->mp.max = stat->maxMp;
            panel->mp.x = panel->x + 72;
            panel->mp.y = panel->y + 24;
            Gauge_UpdateSprites(&panel->mp);
            Text_Init(&panel->texts[2]);
            FrontPanel_DrawValue(&panel->texts[2], stat->shownMp, stat->maxMp);
            Text_ShowOnBackground((panel->x + 64) / 8, (panel->y + 32) / 8, &panel->texts[2]);
            panel->flags = FRONT_PANEL_SHOWN;
        }
    }
    gBattle->frontPanelsShown = 1;
}

/* 0x0222F240 */
void FrontPanels_Hide(void) {
    s32 i;

    for (i = FRONT_UNITS - 1; i >= 0; i--) {
        FrontPanel *panel = &gBattle->frontPanels[i];

        if (panel->flags & FRONT_PANEL_SHOWN) {
            QueuedSprite_Delete(panel->frameSprite);
            QueuedSprite_Delete(panel->iconSprite);
            Text_Free(&panel->texts[0]);
            panel->flags &= ~FRONT_PANEL_SHOWN;
        }
    }
    Background_FillSub(3, 15, 2, 17, 12, 0);
    gBattle->frontPanelsShown = 0;
}

/* 0x0222F2E4 takes over what the partner has sent: the random table, a command or the answer to "another battle?"; of the other messages
   only the number counts */
void BattleLink_HandleMessage(BattleTask *task) {
    switch (gBattleLinkMessage) {
    case LINK_GOT_NOTHING:
        break;
    case LINK_GOT_RANDOM_TABLE:
        MI_CpuCopy8(Link_GetReceived(), gBattle->randTbl, sizeof(gBattle->randTbl));
        task->received = LINK_GOT_RANDOM_TABLE;
        break;
    case LINK_GOT_COMMAND:
        MI_CpuCopy8(Link_GetReceived(), &gBattle->cmd, LINK_COMMAND_SIZE);
        task->received = LINK_GOT_COMMAND;
        break;
    case LINK_GOT_SHOWN:
        task->received = LINK_GOT_SHOWN;
        break;
    case LINK_GOT_REMATCH_ANSWER:
        MI_CpuCopy8(Link_GetReceived(), &gBattle->partnerRematchAnswer, 1);
        task->received = LINK_GOT_REMATCH_ANSWER;
        break;
    case LINK_GOT_TABLE_ANSWER:
        task->received = LINK_GOT_TABLE_ANSWER;
        break;
    case LINK_GOT_COMMAND_ANSWER:
        task->received = LINK_GOT_COMMAND_ANSWER;
        break;
    case LINK_GOT_SHOWN_ANSWER:
        task->received = LINK_GOT_SHOWN_ANSWER;
        break;
    case LINK_GOT_READY:
        task->partnerReady = 1;
        break;
    }
    gBattleLinkMessage = LINK_GOT_NOTHING;
}

/* 0x0222F3EC sends what task->toSend asks for, as soon as the last message is out, and clears it */
void BattleLink_SendNext(BattleTask *task) {
    if (Link_IsSending() == 1) {
        return;
    }
    switch (task->toSend) {
    case LINK_SEND_RANDOM_TABLE:
        Link_Send(gBattle->randTbl, sizeof(gBattle->randTbl), LINK_GOT_RANDOM_TABLE);
        task->toSend = LINK_SEND_NOTHING;
        return;
    case LINK_SEND_COMMAND:
        Link_Send(&gBattle->cmd, LINK_COMMAND_SIZE, LINK_GOT_COMMAND);
        task->toSend = LINK_SEND_NOTHING;
        return;
    case LINK_SEND_SHOWN:
        Link_Send(gBattleLinkNoData, 4, LINK_GOT_SHOWN);
        task->toSend = LINK_SEND_NOTHING;
        return;
    case LINK_SEND_REMATCH_ANSWER:
        Link_Send(&gBattle->ownRematchAnswer, 1, LINK_GOT_REMATCH_ANSWER);
        task->toSend = LINK_SEND_NOTHING;
        return;
    case LINK_SEND_GOT_TABLE:
        Link_Send(gBattleLinkNoData, 4, LINK_GOT_TABLE_ANSWER);
        task->toSend = LINK_SEND_NOTHING;
        return;
    case LINK_SEND_GOT_COMMAND:
        Link_Send(gBattleLinkNoData, 4, LINK_GOT_COMMAND_ANSWER);
        task->toSend = LINK_SEND_NOTHING;
        return;
    case LINK_SEND_GOT_SHOWN:
        Link_Send(gBattleLinkNoData, 4, LINK_GOT_SHOWN_ANSWER);
        task->toSend = LINK_SEND_NOTHING;
        return;
    case LINK_SEND_READY:
        Link_Send(gBattleLinkNoData, 4, LINK_GOT_READY);
        task->toSend = LINK_SEND_NOTHING;
        return;
    }
}

/* 0x0222F540 BATTLE_STATE_INIT. Step 0 clears the whole battle and fills it: units, formation, items, neighbour bonuses, and the first 200
   turns; the other three load the pictures.
   Items: the stacks of the bag in their order without items 131 and 132; none in a wireless battle or with BATTLE_FLAG_NO_ITEMS.
   Enemies that were not drawn at random: BATTLE_FLAG_NOT_RANDOM. isMultiEnemy: one of the enemies consists of several parts */
void Battle_Init(BattleTask *task) {
    s32 i;
    s32 j;
    s32 count;
    s32 itemCount;
    BattleUnit *unit;
    BattleSound *unusedSound;
    BagStack *stack;
    BattleItem *item;
    s32 isHost;
    LinkRole role;
    s32 *enemies;
    s8 columns[5];
    u16 k;

    switch (task->step) {
    case 0: {
        Overlay_Load(OVERLAY_OV01);
        memset(gBattle, 0, sizeof(Battle));
        EquipCache_Clear();
        unit = gBattle->units;
        for (i = 0; i < BATTLE_UNITS; i++, unit++) {
            unit->slot = NO_UNIT;
        }
        item = gBattle->items;
        for (i = 0; i < BATTLE_ITEM_KINDS; i++, item++) {
            item->id = NO_ITEM;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < SIDE_UNITS; j++) {
                gBattle->formation[i][j] = NO_UNIT;
            }
        }
        QueuedSprite_InitAll();
        for (i = 0; i < 6; i++) {
            for (j = 0; j < 3; j++) {
                gBattle->unusedBytes[i][j] = 0;
            }
            gBattle->unusedPairs[i].first = -1;
        }
        for (i = 0; i < BATTLE_SOUNDS; i++) {
            gBattle->soundQueue[i].sound = NO_SOUND;
        }
        gBattle->cameraMode = CAMERA_STANDS;
        gBattle->targetFrameFollows = 0;
        gBattle->barsAction = BARS_STAND;
        gBattle->barsStep = 0;
        for (i = 0; i < BATTLE_UNITS; i++) {
            gBattle->guard[i] = 0;
            gBattle->guardUnit[i] = (u8)NO_UNIT;
        }
        if (HasBattleFlag(BATTLE_FLAG_LINK)) {
            isHost = Link_IsHost();
            if (isHost == 1) {
                role = LINK_ROLE_HOST;
            } else {
                role = LINK_ROLE_CHILD;
            }
            gBattle->linkChild = role;
        }
        if (BattleSetup_IsRandomEncounter() == 0) {
            BattleSetup_AddFlags(BATTLE_FLAG_NOT_RANDOM);
        }
        TextFile_OpenAndLoad(0);        /* the messages of the battle */
        if (task->isTest == 1) {
            task->state = BATTLE_STATE_TEST;
        } else {
            gBattle->isMultiEnemy = 0;
            if (LacksBattleFlag(BATTLE_FLAG_LINK)) {
                enemies = BattleSetup_GetEnemies();
                for (i = 0; i < ENEMIES; i++) {
                    gBattle->enemyIds[i] = *enemies++;
                }
                for (i = 0; i < ENEMIES; i++) {
                    if (gBattle->enemyIds[i] != -1 && MultiEnemy_CountParts(gBattle->enemyIds[i]) >= 2) {
                        gBattle->isMultiEnemy = 1;
                        break;
                    }
                }
            }
            for (i = 0; i < BATTLE_UNITS; i++) {
                if (BattleUnit_Assign(i) == 1) {
                    BattleUnit_Fill(i);
                }
            }
            if (LacksBattleFlag(BATTLE_FLAG_LINK)) {
                unit = &gBattle->units[BATTLE_FIRST_ENEMY];
                for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
                    if (unit->slot != NO_UNIT) {
                        BattleStats_Show(i, 0);
                        BattleStats_Show(i, 0);
                    }
                }
            }
            count = 0;
            unit = gBattle->units;
            for (i = 0; i <= BATTLE_LAST_OWN; i++, unit++) {
                if (unit->slot != NO_UNIT) {
                    gBattle->formation[0][count] = i;
                    count++;
                }
            }
            gBattle->ownUnitCount = count;
            count = 0;
            unit = &gBattle->units[BATTLE_FIRST_ENEMY];
            for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
                if (unit->slot != NO_UNIT) {
                    gBattle->formation[1][count] = i;
                    count++;
                }
            }
            if (LacksBattleFlag(BATTLE_FLAG_LINK) && LacksBattleFlag(BATTLE_FLAG_NO_ITEMS)) {
                itemCount = 0;
                stack = gSaveData.itemStacks;
                for (i = 0; i < BATTLE_ITEM_KINDS; i++, stack++) {
                    if (stack->id != ITEM_NOT_IN_BATTLE_A && stack->id != ITEM_NOT_IN_BATTLE_B && stack->count > 0) {
                        gBattle->items[itemCount].id = stack->id;
                        gBattle->itemsAtStart[itemCount].id = gBattle->items[itemCount].id;
                        gBattle->items[itemCount].count = stack->count;
                        gBattle->itemsAtStart[itemCount].count = gBattle->items[itemCount].count;
                        itemCount++;
                    }
                }
            }
            Sound_PlayMusic(BattleSetup_GetMusic());
            Battle_GetUnitsByColumn(0, columns);
            Battle_FindNeighborBonuses(columns);
            Battle_ApplyNeighborBonuses(0);
            if (HasBattleFlag(BATTLE_FLAG_LINK)) {
                Battle_GetUnitsByColumn(1, columns);
                Battle_FindNeighborBonuses(columns);
                Battle_ApplyNeighborBonuses(1);
            }
            Battle_ComputeTurnWaits(1);
            for (i = 0; i < TURNS; i++) {
                Battle_PickNextTurn(&gBattle->turns[i]);
            }
            unit = gBattle->units;
            for (k = 0; k < BATTLE_UNITS; k++, unit++) {
                gBattleShownStats[k].hp = gBattle->units[k].core.hp;
                gBattleShownStats[k].mp = gBattle->units[k].core.mp;
                gBattleShownStats[k].ailment = gBattle->units[k].core.ailment;
                if (unit->slot != NO_UNIT) {
                    BattleStats_Show(k, 0);
                }
            }
        }
        task->step++;
        Battle_SetResult(BATTLE_RUNNING);
        return;
    }
    case 1:
        Battle_StartScreens(task);
        task->step++;
        return;
    case 2:
        Battle_LoadGraphics(task);
        task->step++;
        return;
    case 3:
        Battle_CreateEnemySprites(task);
        task->state = BATTLE_STATE_OPENING;
        task->step = 0;
    default:
        return;
    }
}

/* 0x0222FBAC BATTLE_STATE_OPENING, two rows of steps side by side: BattleTask.step for the main screen (OPENING_...) and subStep for the
   sub screen (OPENING_SUB_...). At the end it looks for the first turn of a unit that stands in front and points the camera at it, then
   comes BATTLE_STATE_SEED_RANDOM.
   The scan percentage only grows in random encounters (ScanData_Add with Battle.scanRate); else the display shows
   ANIM_NO_DIGIT three times */
void Battle_PlayOpening(BattleTask *task) {
    static s16 sOpeningCardRestY[6] = {
        224, 176, 128, 96, 64, 32,
    };
    ScreenCopy copy;
    u16 name[10];
    Split32 titleSpeedX;
    Split32 titleSpeedY;
    Split32 nextSpeedY;
    Split32 shadeSpeedY;
    Split32 currentSpeedY;
    Split32 lastSpeedY;
    Split32 fallSpeedY;
    Split32 nextSpeedX;
    Split32 shadeSpeedX;
    Split32 currentSpeedX;
    Split32 lastSpeedX;
    Split32 fallSpeedX;
    s16 hitX;
    s16 hitY;
    s16 x;
    s16 y;
    Battle *battle;
    BattleLayer *layer;
    BattleTurn *turn;
    u16 *picture;
    s32 i;
    BattleUnit *unit;
    s32 unusedJ;
    s32 k;
    s32 column;
    u8 count;
    s32 number;
    s32 hundreds;
    u16 digit;
    u16 percent;
    u16 rest;
    u16 frames;
    u16 wait;
    u8 row;
    s8 firstUnit;
    s8 unitIndex;

    switch (task->step) {
    case OPENING_FADES_IN:
        Palette_UnlockMain();
        Palette_UnlockSub();
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, COLOR_WHITE, 0, 2);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, COLOR_WHITE, 0, 2);
        Palette_FadeInMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_WHITE, 0, 2);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, COLOR_WHITE, 0, 2);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, COLOR_WHITE, 0, 2);
        Palette_FadeInSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_WHITE, 0, 2);
        task->frames = 60;
        BattleBg_DisableTouch();
        gBattle->openingFrames = 0;
        task->step = OPENING_SEEN;
        task->subStep = OPENING_SUB_TURNS_IN;
        break;
    case OPENING_SEEN:
        if (--task->frames == 0) {
            task->step = OPENING_WAITS_FOR_SUB;
            Battle_QueueSound(SOUND_OPENING, 0);
        }
        break;
    case OPENING_SCAN_STARTS:
        gBattle->scanBarHeight = 1;
        gBattle->openingEnemy = 0;
        battle = gBattle;
        if (battle->isMultiEnemy == 1) {
            unit = &battle->units[BATTLE_FIRST_ENEMY];
            for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
                if (unit->slot != NO_UNIT) {
                    if (MultiEnemy_GetFirstPart(unit->id) == unit->id) {
                        break;
                    }
                    gBattle->openingEnemy++;
                }
            }
        }
        task->step = OPENING_FRAME_OPENS;
        /* fallthrough */
    case OPENING_FRAME_OPENS:
        battle = gBattle;
        if (battle->scanBarHeight < SCREEN_TILES_Y / 2 + 1) {
            layer = &battle->layers[4];
            if (battle->scanBarHeight == SCREEN_TILES_Y / 2) {
                Battle_QueueSound(SOUND_RETURNS, 0);
                QueuedSprite_Create(BATTLE_IMAGE_SCAN, 192, 48, 3, 0, SPRITE_SCAN_FRAME);
                QueuedSprite_SetAnim(SPRITE_SCAN_FRAME, 5);
                QueuedSprite_SetPriority(SPRITE_SCAN_FRAME, 1);
                QueuedSprite_SetOrder(SPRITE_SCAN_FRAME, 128);
                QueuedSprite_Show(SPRITE_SCAN_FRAME);
                QueuedSprite_Create(BATTLE_IMAGE_SCAN, 184, 64, 3, 0, SPRITE_SCAN_FRAME + 1);
                QueuedSprite_SetAnim(SPRITE_SCAN_FRAME + 1, 6);
                QueuedSprite_SetPriority(SPRITE_SCAN_FRAME + 1, 1);
                QueuedSprite_SetOrder(SPRITE_SCAN_FRAME + 1, 128);
                QueuedSprite_Show(SPRITE_SCAN_FRAME + 1);
            }
            Background_FillMain(1, 0, 0, 32, 32, 0);
            copy.bg = 1;
            copy.firstTile = layer->tile;
            copy.palette = 15;
            copy.x = 0;
            copy.y = SCREEN_TILES_Y / 2 - gBattle->scanBarHeight;
            copy.srcX = copy.srcY = 0;
            copy.width = 32;
            copy.height = gBattle->scanBarHeight;
            copy.src = &layer->out[2]->data;
            copy.srcWidth = copy.srcHeight = 32;
            Background_CopyScreenMain(&copy);
            copy.bg = 1;
            copy.firstTile = layer->tile;
            copy.palette = 15;
            copy.y = SCREEN_TILES_Y / 2;
            copy.x = copy.srcX = 0;
            copy.srcY = SCREEN_TILES_Y - gBattle->scanBarHeight;
            copy.width = 32;
            copy.height = gBattle->scanBarHeight;
            copy.src = &layer->out[2]->data;
            copy.srcWidth = copy.srcHeight = 32;
            Background_CopyScreenMain(&copy);
            gBattle->scanBarHeight++;
            break;
        }
        BgEffect_StartMain();
        BgEffect_SetOffset(0, 0);
        Background_FillMain(0, 0, 0, 32, 32, 0);
        Battle_ComputeScanRates(gBattle);
        task->step = OPENING_AIMS;
        break;
    case OPENING_AIMS:
        battle = gBattle;
        count = 0;
        for (i = 0, unit = &battle->units[BATTLE_FIRST_ENEMY]; i < SIDE_UNITS; i++, unit++) {
            if (unit->slot != NO_UNIT) {
                if (battle->openingEnemy == count) {
                    for (column = 0; column < BATTLE_COLUMNS; column++) {
                        if (unit->position & (POSITION_FIRST >> column)) {
                            break;
                        }
                    }
                    break;
                }
                count++;
            }
        }
        BattleSprite_GetHitPoint(column, &hitX, &hitY);
        hitX -= gBattleBgScroll.backX.h.hi;
        hitY -= gBattleBgScroll.backY.h.hi;
        hitX /= 8;
        hitY /= 8;
        BgEffect_SetOffset(hitX - SCREEN_TILES_X / 2, hitY - SCREEN_TILES_Y / 2);
        EffectScript_Play(EFFECT_SCAN);
        task->frames = 30;
        task->step = OPENING_SCANS;
        break;
    case OPENING_SCANS:
        if (task->frames > 0) {
            task->frames--;
            break;
        }
        QueuedSprite_Create(BATTLE_IMAGE_SCAN, 120, 176, 3, 0, SPRITE_SCAN_TITLE);
        QueuedSprite_Show(SPRITE_SCAN_TITLE);
        BattleSprite_ClearFlags(gBattle->openingEnemy, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
        picture = BattleSprite_Get(gBattle->openingEnemy, BATTLE_SPRITE_MAIN);
        if (picture == 0) {
            OS_Terminate();
        }
        gBattle->subFade = Palette_FadeInMain((picture[0x1C] << 8) + COLORS_OBJ_EXT, PALETTE_COLORS, COLOR_WHITE, 1, 1);
        battle = gBattle;
        count = 0;
        for (i = 0, unit = &battle->units[BATTLE_FIRST_ENEMY]; i < SIDE_UNITS; i++, unit++) {
            if (unit->slot != NO_UNIT) {
                if (battle->openingEnemy == count) {
                    for (column = 0; column < BATTLE_COLUMNS; column++) {
                        if (unit->position & (POSITION_FIRST >> column)) {
                            break;
                        }
                    }
                    break;
                }
                count++;
            }
        }
        if (IsLocalBattle()) {
            Text_Copy(Species_GetName(unit->id), name);
        } else {
            Text_Copy((u16 *)((DigimonData *)LinkOpponent_FindDigimon(unit->id))->name, name);
        }
        gBattle->scanName = SpriteText_CreateMain(name, 16, 29, 0, 0, 0, 1, 0);
        number = Random_Below(10);
        hundreds = Random_Below(9);
        BattleNumber_Create((s16)(u16)(number + ((hundreds + 1) * 100 + Random_Below(10) * 10)), 48, 171, 0);
        Battle_QueueSound(SOUND_DIGITS_ROLL, 0);
        task->frames = 20;
        task->step = OPENING_DIGITS_ROLL;
        break;
    case OPENING_DIGITS_ROLL:
        if (task->frames > 0) {
            if (task->frames == 20) {
                PaletteEffect_PauseMain(gBattle->subFade);
            }
            task->frames--;
            digit = Random_Below(9) + 1;
            if (QueuedSprite_GetAnim(SPRITE_NUMBERS) == digit) {
                digit++;
            }
            if (digit > 10) {
                digit = 1;
            }
            QueuedSprite_SetAnim(SPRITE_NUMBERS, digit);
            digit = Random_Below(10);
            if (QueuedSprite_GetAnim(SPRITE_NUMBERS + 1) == digit) {
                digit++;
            }
            if (digit > 10) {
                digit = 0;
            }
            QueuedSprite_SetAnim(SPRITE_NUMBERS + 1, digit);
            digit = Random_Below(10);
            if (QueuedSprite_GetAnim(SPRITE_NUMBERS + 2) == digit) {
                digit++;
            }
            if (digit > 10) {
                digit = 0;
            }
            QueuedSprite_SetAnim(SPRITE_NUMBERS + 2, digit);
            if (task->frames == 0) {
                Sound_StopEffect();
            }
            break;
        }
        PaletteEffect_ResumeMain(gBattle->subFade);
        if (IsLocalBattle() && BattleSetup_IsRandomEncounter() == 1) {
            battle = gBattle;
            count = 0;
            for (i = 0, unit = &battle->units[BATTLE_FIRST_ENEMY]; i < SIDE_UNITS; i++, unit++) {
                if (unit->slot != NO_UNIT) {
                    if (battle->openingEnemy == count) {
                        break;
                    }
                    count++;
                }
            }
            percent = ScanData_Add(unit->id, (s16)battle->scanRate[i]);
            rest = percent;
            if (percent < 100) {
                QueuedSprite_Create(BATTLE_IMAGE_SCAN, 152, 168, 3, 0, SPRITE_SCAN_PERCENT);
                QueuedSprite_SetAnim(SPRITE_SCAN_PERCENT, 1);
                QueuedSprite_Show(SPRITE_SCAN_PERCENT);
                QueuedSprite_SetAnim(SPRITE_SCAN_TITLE, 2);
            } else {
                QueuedSprite_Create(BATTLE_IMAGE_SCAN, 208, 168, 3, 0, SPRITE_SCAN_PERCENT);
                QueuedSprite_SetAnim(SPRITE_SCAN_PERCENT, 3);
                QueuedSprite_Show(SPRITE_SCAN_PERCENT);
                QueuedSprite_SetAnim(SPRITE_SCAN_TITLE, 4);
            }
            if (percent >= 100) {
                QueuedSprite_SetAnim(SPRITE_NUMBERS, percent / 100);
                rest %= 100;
            } else {
                QueuedSprite_Delete(SPRITE_NUMBERS);
            }
            if (rest >= 10 || percent >= 100) {
                QueuedSprite_SetAnim(SPRITE_NUMBERS + 1, rest / 10);
                rest %= 10;
            } else {
                QueuedSprite_Delete(SPRITE_NUMBERS + 1);
            }
            QueuedSprite_SetAnim(SPRITE_NUMBERS + 2, rest);
        } else {
            QueuedSprite_SetAnim(SPRITE_NUMBERS, ANIM_NO_DIGIT);
            QueuedSprite_SetAnim(SPRITE_NUMBERS + 1, ANIM_NO_DIGIT);
            QueuedSprite_SetAnim(SPRITE_NUMBERS + 2, ANIM_NO_DIGIT);
            QueuedSprite_Create(BATTLE_IMAGE_SCAN, 152, 168, 3, 0, SPRITE_SCAN_PERCENT);
            QueuedSprite_SetAnim(SPRITE_SCAN_PERCENT, 1);
            QueuedSprite_Show(SPRITE_SCAN_PERCENT);
            QueuedSprite_SetAnim(SPRITE_SCAN_TITLE, 2);
        }
        Battle_QueueSound(SOUND_DIGITS_STOP, 0);
        task->step = OPENING_NEXT_ENEMY;
        break;
    case OPENING_NEXT_ENEMY:
        if (Palette_IsFadingMain(gBattle->subFade) != 0) {
            break;
        }
        PaletteEffect_EndMain(gBattle->subFade);
        SpriteText_DeleteMain(gBattle->scanName);
        for (i = 0; i < 3; i++) {
            QueuedSprite_Delete(i + SPRITE_NUMBERS);
        }
        BattleSprite_SetPriority(gBattle->openingEnemy, 3, BATTLE_SPRITE_MAIN);
        gBattle->openingEnemy++;
        battle = gBattle;
        if (battle->enemyPictures <= battle->openingEnemy) {
            BgEffect_EndMain();
            for (i = SPRITE_SCAN_PERCENT; i >= SPRITE_SCAN_FRAME; i--) {
                QueuedSprite_Delete(i);
            }
            task->step = OPENING_FRAME_CLOSES;
            break;
        }
        count = 0;
        for (i = 0, unit = &battle->units[BATTLE_FIRST_ENEMY]; i < SIDE_UNITS; i++, unit++) {
            if (unit->slot != NO_UNIT) {
                if (battle->openingEnemy == count) {
                    for (column = 0; column < BATTLE_COLUMNS; column++) {
                        if (unit->position & (POSITION_FIRST >> column)) {
                            break;
                        }
                    }
                    break;
                }
                count++;
            }
        }
        battle->cameraSpeedY.w = 0;
        gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w;
        gBattle->cameraSpeedX.h.hi = gEnemyCameraX[column] - gBattleBgScroll.backX.h.hi;
        gBattle->cameraSpeedX.w /= 5;
        gBattle->cameraSpeedY.h.hi = CAMERA_BATTLE_Y - gBattleBgScroll.backY.h.hi;
        gBattle->cameraSpeedY.w /= 5;
        gBattle->cameraFrames = 5;
        gBattle->cameraMode = CAMERA_MOVES;
        task->frames = 5;
        task->step = OPENING_CAMERA_MOVES;
        break;
    case OPENING_CAMERA_MOVES:
        if (--task->frames > 0) {
            break;
        }
        battle = gBattle;
        count = 0;
        for (i = 0, unit = &battle->units[BATTLE_FIRST_ENEMY]; i < SIDE_UNITS; i++, unit++) {
            if (unit->slot != NO_UNIT) {
                if (battle->openingEnemy == count) {
                    break;
                }
                count++;
            }
        }
        QueuedSprite_Delete(SPRITE_SCAN_PERCENT);
        QueuedSprite_Delete(SPRITE_SCAN_TITLE);
        task->step = OPENING_AIMS;
        break;
    case OPENING_FRAME_CLOSES:
        battle = gBattle;
        if (battle->scanBarHeight < 0) {
            break;
        }
        layer = &battle->layers[4];
        Background_FillMain(1, 0, 0, 32, 32, 0);
        if (gBattle->scanBarHeight >= 1) {
            copy.bg = 1;
            copy.firstTile = layer->tile;
            copy.palette = 15;
            copy.y = SCREEN_TILES_Y / 2 - gBattle->scanBarHeight;
            copy.x = copy.srcX = copy.srcY = 0;
            copy.width = 32;
            copy.height = gBattle->scanBarHeight;
            copy.src = &layer->out[2]->data;
            copy.srcWidth = copy.srcHeight = 32;
            Background_CopyScreenMain(&copy);
            copy.bg = 1;
            copy.firstTile = layer->tile;
            copy.palette = 15;
            copy.y = SCREEN_TILES_Y / 2;
            copy.x = copy.srcX = 0;
            copy.srcY = SCREEN_TILES_Y - gBattle->scanBarHeight;
            copy.width = 32;
            copy.height = gBattle->scanBarHeight;
            copy.src = &layer->out[2]->data;
            copy.srcWidth = copy.srcHeight = 32;
            Background_CopyScreenMain(&copy);
        } else {
            BattleLayer_Release(layer);
            Video_FreeTilesMain(1, layer->tile);
            Background_FillMain(0, 0, 0, 32, 32, 0);
            Background_SetPrioritiesMain(1, 2, 0, 3);
            BattleSprite_SetAllPriorities(2, BATTLE_SPRITE_MAIN);
            task->step = OPENING_WAITS_FOR_SUB;
            if (task->step == 5) {      /* never */
                task->subStep = OPENING_SUB_CARDS_FALL;
            }
        }
        gBattle->scanBarHeight--;
        break;
    case OPENING_FIRST_TURN:
        turn = gBattle->turns;
        task->turnHead = TURNS;
        for (k = 0; k < TURNS; k++, turn++) {
            for (i = 0; i < FRONT_UNITS; i++) {
                unitIndex = gBattle->formation[0][i];
                if (unitIndex != NO_UNIT && turn->unit == unitIndex) {
                    task->turnHead = k;
                    break;
                }
            }
            if (task->turnHead != TURNS) {
                break;
            }
            for (i = 0; i < 5; i++) {
                unitIndex = gBattle->formation[1][i];
                if (unitIndex != NO_UNIT && turn->unit == unitIndex) {
                    task->turnHead = k;
                    break;
                }
            }
            if (task->turnHead != TURNS) {
                break;
            }
        }
        firstUnit = turn->unit;
        if (firstUnit <= BATTLE_LAST_OWN) {
            gBattle->cameraMode = CAMERA_SWAYS;
            gBattle->cameraGoesRight = 1;
        } else if (firstUnit >= BATTLE_FIRST_ENEMY) {
            battle = gBattle;
            unit = &battle->units[BATTLE_FIRST_ENEMY];
            if (battle->isMultiEnemy == 1) {
                for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
                    if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->id) == unit->id) {
                        for (column = 0; column < BATTLE_COLUMNS; column++) {
                            if (unit->position & (POSITION_FIRST >> column)) {
                                BattleSprite_GetAttackPoint(column, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                }
            } else {
                for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
                    if (unit->slot != NO_UNIT && unit->slot == firstUnit) {
                        for (column = 0; column < BATTLE_COLUMNS; column++) {
                            if (unit->position & (POSITION_FIRST >> column)) {
                                BattleSprite_GetAttackPoint(column, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            gBattle->cameraSpeedY.w = 0;
            gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w;
            gBattle->cameraSpeedX.h.hi = x - SCREEN_WIDTH / 2;
            gBattle->cameraSpeedX.w -= gBattleBgScroll.backX.w;
            gBattle->cameraSpeedX.w /= 22;
            gBattle->cameraSpeedY.h.hi = y - SCREEN_HEIGHT / 2;
            gBattle->cameraSpeedY.w -= gBattleBgScroll.backY.w;
            gBattle->cameraSpeedY.w /= 22;
            gBattle->cameraFrames = 22;
            gBattle->cameraMode = CAMERA_MOVES;
        }
        task->step = OPENING_LAST_FRAMES;
        task->frames = 20;
        /* fallthrough */
    case OPENING_LAST_FRAMES:
        if (task->frames > 0) {
            task->frames--;
            break;
        }
        task->state = BATTLE_STATE_SEED_RANDOM;
        task->step = 0;
        break;
    case OPENING_WAITS_FOR_SUB:
        break;
    }

    switch (task->subStep) {
    case OPENING_SUB_TURNS_IN:
        gBattle->openingFrames++;
        number = gBattle->openingFrames;
        Background_RotateScaleSub(OPENING_SCALE - number * 32, number * 16);
        BattleVideo_SetAlphaSub(gBattle->openingFrames / 2, 0);
        if (gBattle->openingFrames != 32) {
            return;
        }
        task->subFrames = 60;
        task->step = OPENING_SCAN_STARTS;
        task->subStep = OPENING_SUB_STANDS;
        Background_RotateScaleSub(FULL_SCALE, 0);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        BattleSprite_SetAllPriorities(1, BATTLE_SPRITE_MAIN);
        return;
    case OPENING_SUB_STANDS:
        if (--task->subFrames > 0) {
            return;
        }
        battle = gBattle;
        layer = &battle->subLayers[2];
        BattleLayer_Release(layer);
        Video_FreeTilesSub(2, layer->tile);
        gBattle->curtainStep = 1;
        task->subStep = OPENING_SUB_FOLDS_BG0;
        return;
    case OPENING_SUB_FOLDS_BG0:
        battle = gBattle;
        layer = &battle->subLayers[0];
        if (battle->curtainStep <= 9) {
            Background_FillSub(0, 0, 0, 32, 32, 0);
            copy.bg = 0;
            copy.firstTile = layer->tile;
            copy.palette = 0;
            copy.x = 23 - gBattle->curtainStep;
            copy.y = copy.srcX = copy.srcY = 0;
            copy.width = gBattle->curtainStep;
            copy.height = 32;
            copy.src = &layer->out[2]->data;
            copy.srcWidth = layer->out[2]->width / 8;
            copy.srcHeight = layer->out[2]->height / 8;
            Background_CopyScreenSub(&copy);
            if (gBattle->curtainStep > 1) {
                copy.bg = 0;
                copy.firstTile = layer->tile;
                copy.palette = 0;
                copy.x = 23;
                copy.y = 0;
                copy.srcX = 17 - (gBattle->curtainStep - 1);
                copy.srcY = 0;
                copy.width = gBattle->curtainStep - 1;
                copy.height = 32;
                copy.src = &layer->out[2]->data;
                copy.srcWidth = layer->out[2]->width / 8;
                copy.srcHeight = layer->out[2]->height / 8;
                Background_CopyScreenSub(&copy);
            }
            gBattle->curtainStep++;
            return;
        }
        BattleLayer_Release(layer);
        Video_FreeTilesSub(0, layer->tile);
        gBattle->curtainStep = 1;
        task->subStep = OPENING_SUB_FOLDS_BG1;
        return;
    case OPENING_SUB_FOLDS_BG1:
        battle = gBattle;
        layer = &battle->subLayers[1];
        if (battle->curtainStep <= 4) {
            Background_FillSub(1, 0, 0, 32, 32, 0);
            copy.bg = 1;
            copy.firstTile = layer->tile;
            copy.palette = 1;
            copy.y = 20 - gBattle->curtainStep;
            copy.x = copy.srcX = copy.srcY = 0;
            copy.width = 32;
            copy.height = gBattle->curtainStep;
            copy.src = &layer->out[2]->data;
            copy.srcWidth = layer->out[2]->width / 8;
            copy.srcHeight = layer->out[2]->height / 8;
            Background_CopyScreenSub(&copy);
            copy.bg = 1;
            copy.firstTile = layer->tile;
            copy.palette = 1;
            copy.y = 20;
            copy.x = copy.srcX = 0;
            copy.srcY = 8 - gBattle->curtainStep;
            copy.width = 32;
            copy.height = gBattle->curtainStep;
            copy.src = &layer->out[2]->data;
            copy.srcWidth = layer->out[2]->width / 8;
            copy.srcHeight = layer->out[2]->height / 8;
            Background_CopyScreenSub(&copy);
            gBattle->curtainStep++;
            return;
        }
        BattleLayer_Release(layer);
        Video_FreeTilesSub(1, layer->tile);
        gBattle->openingFrames = 0;
        task->subStep = OPENING_SUB_TURNS_OUT;
        return;
    case OPENING_SUB_TURNS_OUT:
        gBattle->openingFrames++;
        number = gBattle->openingFrames;
        Background_RotateScaleSub(number * 64 + FULL_SCALE, -(number * 16));
        battle = gBattle;
        if (battle->openingFrames == 64) {
            BattleLayer_Release(&battle->subLayers[3]);
            Background_FillSub(3, 0, 0, 32, 32, 0);
            Background_RotateScaleSub(FULL_SCALE, 0);
            BattleVideo_SetSubMode(3, 0);
            BattleVideo_ClearBlendSub();
            if (task->step == OPENING_WAITS_FOR_SUB) {
                task->subStep = OPENING_SUB_CARDS_FALL;
            } else {
                task->subStep = OPENING_SUB_WAITS_FOR_SCAN;
            }
            return;
        }
        BattleVideo_SetAlphaSub(16 - (battle->openingFrames / 4), 16);
        return;
    case OPENING_SUB_WAITS_FOR_SCAN:
        if (task->step == OPENING_WAITS_FOR_SUB) {
            task->subStep = OPENING_SUB_CARDS_FALL;
        }
        return;
    case OPENING_SUB_CARDS_FALL:
        QueuedSprite_Show(SPRITE_NEXT_TITLE);
        titleSpeedX.w = 0;
        titleSpeedX.h.hi = 8;
        titleSpeedY.w = 0;
        QueuedSprite_Move(0, SPRITE_NEXT_TITLE, titleSpeedX, titleSpeedY, 14, 0);
        wait = 0;
        fallSpeedY.w = 0;
        fallSpeedX.w = 0;
        fallSpeedY.h.hi = 4;
        for (i = 0; i < NEXT_CARDS; i++) {
            frames = sOpeningCardRestY[i + 1] / fallSpeedY.h.hi;
            TurnCard_CreateNext(i, 0, 0);
            TurnCard_MoveNext(CARD_MOVE_AND_STAY, i, fallSpeedX, fallSpeedY, frames, wait);
            Battle_QueueSound(SOUND_CARD_STOPS, wait + frames);
            wait += frames / 2;
        }
        task->subFrames = wait;
        battle = gBattle;
        layer = &battle->subLayers[3];
        BattleLayer_Load(gBattleSubBackgrounds[BattleSetup_GetBackground()], layer);
        layer->tile = Video_LoadCharsSub(3, NEW_TILES, layer->out[1]);
        Palette_LoadSub(3 * PALETTE_ROW, 3 * PALETTE_ROW, layer->out[0]->data);
        gBattle->curtainStep = 1;
        task->subStep = OPENING_SUB_FIRST_CARD;
        return;
    case OPENING_SUB_FIRST_CARD:
        if (--task->subFrames <= 0) {
            lastSpeedY.w = 0;
            lastSpeedX.w = 0;
            lastSpeedY.h.hi = 4;
            digit = (sOpeningCardRestY[0] - sOpeningCardRestY[1]) / lastSpeedY.h.hi;   /* here: frames */
            TurnCard_MoveNext(CARD_MOVE_AND_STAY, 0, lastSpeedX, lastSpeedY, digit, 0);
            task->subFrames = digit;
            task->subStep = OPENING_SUB_CARD_ARRIVES;
        }
        battle = gBattle;
        layer = &battle->subLayers[3];
        if (battle->curtainStep <= 9) {
            Background_FillSub(3, 0, 0, 32, 32, 0);
            copy.bg = 3;
            copy.firstTile = layer->tile;
            copy.palette = 3;
            copy.x = 23 - gBattle->curtainStep;
            copy.y = copy.srcX = copy.srcY = 0;
            copy.width = gBattle->curtainStep;
            copy.height = 32;
            copy.src = &layer->out[2]->data;
            copy.srcWidth = layer->out[2]->width / 8;
            copy.srcHeight = layer->out[2]->height / 8;
            Background_CopyScreenSub(&copy);
            if (gBattle->curtainStep > 1) {
                copy.bg = 3;
                copy.firstTile = layer->tile;
                copy.palette = 3;
                copy.x = 23;
                copy.srcX = 17 - (gBattle->curtainStep - 1);
                copy.y = copy.srcY = 0;
                copy.width = gBattle->curtainStep - 1;
                copy.height = 32;
                copy.src = &layer->out[2]->data;
                copy.srcWidth = layer->out[2]->width / 8;
                copy.srcHeight = layer->out[2]->height / 8;
                Background_CopyScreenSub(&copy);
            }
            gBattle->curtainStep++;
            return;
        }
        if (battle->curtainStep != 10) {
            return;
        }
        BattleLayer_Release(layer);
        FrontPanels_Show();
        count = 0;
        for (i = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; i < BATTLE_UNITS; i++, unit++) {
            if (unit->slot != NO_UNIT) {
                QueuedSprite_Show(count + SPRITE_ENEMY_ICONS);
                count++;
            }
        }
        gBattle->curtainStep++;
        return;
    case OPENING_SUB_CARD_ARRIVES:
        if (--task->subFrames > 0) {
            return;
        }
        TurnCard_CreateCurrent(0, -16);
        currentSpeedX.w = 0;
        currentSpeedY.w = 8 * PIXEL;
        TurnCard_MoveCurrent(CARD_MOVE_WITHOUT_LEVEL, currentSpeedX, currentSpeedY, 22, 0);
        QueuedSprite_Create(BATTLE_IMAGE_CARD_BACK, -96, 192, 15, 0, SPRITE_CARD_BACK);
        QueuedSprite_Show(SPRITE_CARD_BACK);
        shadeSpeedX.w = 8 * PIXEL;
        shadeSpeedY.w = 0;
        QueuedSprite_Move(0, SPRITE_CARD_BACK, shadeSpeedX, shadeSpeedY, 12, 0);
        Battle_QueueSound(SOUND_CARD_MOVES, 0);
        Battle_QueueSound(SOUND_CARD_STOPS, 20);
        for (i = NEXT_CARDS - 1; i >= 0; i--) {
            TurnCard_DeleteNext(i);
        }
        battle = gBattle;
        row = 0;
        wait = 1;
        /* the turns of the own reserve get no card */
        for (k = 0; k < TURNS; k++) {
            for (i = FRONT_UNITS; i < SIDE_UNITS; i++) {
                if (battle->turns[k].unit == battle->formation[0][i]) {
                    break;
                }
            }
            if (i == SIDE_UNITS) {
                break;
            }
        }
        for (k++; k < TURNS; k++) {
            for (i = FRONT_UNITS; i < SIDE_UNITS; i++) {
                if (gBattle->turns[k].unit == gBattle->formation[0][i]) {
                    break;
                }
            }
            if (i >= SIDE_UNITS) {
                x = gNextCardStartPlaces[row].x;
                y = gNextCardStartPlaces[row].y;
                TurnCard_SetNextUnit(row, gBattle->turns[k].unit);
                TurnCard_CreateNext(row, x, y);
                nextSpeedY.w = 0;
                nextSpeedX.w = 0;
                nextSpeedY.h.hi = 4;
                frames = (sOpeningCardRestY[row + 1] - y) / nextSpeedY.h.hi;
                TurnCard_MoveNext(CARD_MOVE_AND_STAY, row, nextSpeedX, nextSpeedY, frames, wait);
                Battle_QueueSound(SOUND_CARD_STOPS, wait + frames);
                wait += frames / 2;
                row++;
                if (row == NEXT_CARDS) {
                    break;
                }
            }
        }
        task->step = OPENING_FIRST_TURN;
        task->subStep = OPENING_SUB_DONE;
        break;
    case OPENING_SUB_DONE:
        break;
    }
}

/* 0x02231964 BATTLE_STATE_SEED_RANDOM, at the start of every turn: fills Battle.randTbl with 30 random values from 0 to 0xFFFE. In a
   wireless battle the host makes them and sends them, and both go on when the partner has them; so both consoles work out the same
   battle */
void Battle_SeedRandTable(BattleTask *task) {
    s32 i;

    switch (task->step) {
    case 0:
        gBattle->randIdx = 0;
        if (IsLocalBattle() || gBattle->linkChild == LINK_ROLE_HOST) {
            for (i = 0; i < RANDOM_VALUES; i++) {
                gBattle->randTbl[i] = Random_Below(0xFFFF);
            }
        }
        if (IsLocalBattle()) {
            task->state = BATTLE_STATE_BUFFS;
            return;
        }
        if (gBattle->linkChild == LINK_ROLE_HOST) {
            task->toSend = LINK_SEND_RANDOM_TABLE;
            task->step++;
        } else {
            task->step++;
        }
        break;
    case 1:
        if (gBattle->linkChild == LINK_ROLE_HOST) {
            if (task->received == LINK_GOT_TABLE_ANSWER) {
                task->toSend = LINK_SEND_NOTHING;
                task->received = LINK_GOT_NOTHING;
                task->state = BATTLE_STATE_BUFFS;
            }
        } else if (task->received == LINK_GOT_RANDOM_TABLE) {
            task->toSend = LINK_SEND_GOT_TABLE;
            task->step++;
        }
        break;
    case 2:
        if (task->toSend == LINK_SEND_NOTHING && Link_IsSending() == 0) {
            task->toSend = LINK_SEND_NOTHING;
            task->received = LINK_GOT_NOTHING;
            task->state = BATTLE_STATE_BUFFS;
        }
        break;
    }
}

/* 0x02231AF4 brings the command menu in from the right edge: the title, then the five commands, each 2 frames later than the one before.
   selected: this line comes 2 frames further.
   The index of the functions splits it at 0x02231AF8: the first instruction only pushes parameters */
void CommandMenu_SlideIn(Split32 speedX, Split32 speedY, s32 selected, s16 delay) {
    static XY sCommandPlaces[5] = {
        { 256, 40 }, { 256, 60 }, { 256, 80 }, { 256, 100 }, { 256, 120 },
    };
    /* no function reads it; it stands among the local tables. Of which function cannot be told; it stands here by its contents */
    static XY sUnusedCommandPlaces[5] = {
        { 256, 48 }, { 256, 68 }, { 256, 88 }, { 256, 108 }, { 256, 128 },
    };
    s32 more;

    QueuedSprite_Create(BATTLE_IMAGE_MENU_TITLE, SCREEN_WIDTH, 24, 13, 0, SPRITE_MENU_TITLE);
    QueuedSprite_Show(SPRITE_MENU_TITLE);
    QueuedSprite_Move(0, SPRITE_MENU_TITLE, speedX, speedY, 10, delay);
    more = 0;
    if (selected == 0) {
        more = 2;
    }
    QueuedSprite_Create(BATTLE_IMAGE_ATTACK, sCommandPlaces[0].x, sCommandPlaces[0].y, 13, 0, SPRITE_MENU_COMMANDS);
    QueuedSprite_Show(SPRITE_MENU_COMMANDS);
    QueuedSprite_Move(0, SPRITE_MENU_COMMANDS, speedX, speedY, more + 6, delay + 2);
    more = 0;
    if (selected == 1) {
        more = 2;
    }
    QueuedSprite_Create(BATTLE_IMAGE_PLACE, sCommandPlaces[1].x, sCommandPlaces[1].y, 13, 0, SPRITE_MENU_COMMANDS + 1);
    QueuedSprite_Show(SPRITE_MENU_COMMANDS + 1);
    QueuedSprite_Move(0, SPRITE_MENU_COMMANDS + 1, speedX, speedY, more + 6, delay + 4);
    more = 0;
    if (selected == 2) {
        more = 2;
    }
    QueuedSprite_Create(BATTLE_IMAGE_ITEM, sCommandPlaces[2].x, sCommandPlaces[2].y, 13, 0, SPRITE_MENU_COMMANDS + 2);
    QueuedSprite_Show(SPRITE_MENU_COMMANDS + 2);
    QueuedSprite_Move(0, SPRITE_MENU_COMMANDS + 2, speedX, speedY, more + 6, delay + 6);
    more = 0;
    if (selected == 3) {
        more = 2;
    }
    QueuedSprite_Create(BATTLE_IMAGE_GUARD, sCommandPlaces[3].x, sCommandPlaces[3].y, 13, 0, SPRITE_MENU_COMMANDS + 3);
    QueuedSprite_Show(SPRITE_MENU_COMMANDS + 3);
    QueuedSprite_Move(0, SPRITE_MENU_COMMANDS + 3, speedX, speedY, more + 6, delay + 8);
    more = 0;
    if (selected == 4) {
        more = 2;
    }
    QueuedSprite_Create(BATTLE_IMAGE_FLEE, sCommandPlaces[4].x, sCommandPlaces[4].y, 13, 0, SPRITE_MENU_COMMANDS + 4);
    QueuedSprite_Show(SPRITE_MENU_COMMANDS + 4);
    QueuedSprite_Move(0, SPRITE_MENU_COMMANDS + 4, speedX, speedY, more + 6, delay + 10);
}

/* 0x02231DD0 moves the command menu away and deletes it: the commands from the first on, each step frames later than the one before, the
   title 12 frames after delay. The index of the functions splits it at 0x02231DD4, as CommandMenu_SlideIn */
void CommandMenu_SlideOut(Split32 speedX, Split32 speedY, s32 selected, s16 delay, s16 step) {
    s32 more;

    QueuedSprite_Move(1, SPRITE_MENU_TITLE, speedX, speedY, 10, delay + 12);
    more = 0;
    if (selected == 0) {
        more = 2;
    }
    QueuedSprite_Move(1, SPRITE_MENU_COMMANDS, speedX, speedY, more + 6, delay + step);
    more = 0;
    if (selected == 1) {
        more = 2;
    }
    QueuedSprite_Move(1, SPRITE_MENU_COMMANDS + 1, speedX, speedY, more + 6, delay + step * 2);
    more = 0;
    if (selected == 2) {
        more = 2;
    }
    QueuedSprite_Move(1, SPRITE_MENU_COMMANDS + 2, speedX, speedY, more + 6, delay + step * 3);
    more = 0;
    if (selected == 3) {
        more = 2;
    }
    QueuedSprite_Move(1, SPRITE_MENU_COMMANDS + 3, speedX, speedY, more + 6, delay + step * 4);
    more = 0;
    if (selected == 4) {
        more = 2;
    }
    QueuedSprite_Move(1, SPRITE_MENU_COMMANDS + 4, speedX, speedY, more + 6, delay + step * 5);
}

/* the target frame, gBattle->layers at 0x88C; the ROM counts from battle + 0x8C */
#define FRAME_LAYER(p) ((BattleLayer *)((u8 *)(p) + 0x800))

/* puts the cursor beside a line of the move menu or the item menu */
static inline void ShowCursor(s32 x, s32 y) {
    QueuedSprite_Create(BATTLE_IMAGE_CURSOR, x, y, 15, 0, SPRITE_CURSOR);
}

/* 0x02231F9C the player gives the command of the unit whose turn it is (steps MENU_STEP_...); keys (A or L confirms, B goes
   back) or pen. A command locked by the script (gLockedBattleCommands) only gives the error sound.
   Attack: one of up to seven moves, then the targets. Bits 0x700 of the targeting of the move say how often a target is
     chosen. A shiftable range starts where it covers most targets; a fixed one is the mask of the move, the user, or the
     user with its neighbours. The choice counts only if somebody stands in the range.
   Change place: to a free column. It does not end the turn, and it can be done again; the neighbour bonuses and the order of
     the turns are made anew. With four or more units X leads to the swap with the reserve: a unit of the front, a living one of
     the reserve, then Yes or No. The swap is the whole turn (BATTLE_STATE_NEXT_TURN without a command).
   Item: always for the own side. Guard: the own column or one beside it, if a living own unit stands there.
   Flee: in a wireless battle it is the surrender.
   Before a move or an item counts the unit may go wild or disobey (Battle_CheckWild, Battle_CheckDisobey); then that is the
   command. Alone the command is worked out at once, in a wireless battle it is sent first.
   After the step: the pulsing of the target frame; the background may not be dragged in the frame of a touch (menuTouched) */
void CommandMenu_Run(BattleTask *task) {
    static XY sItemTextPlaces[3] = {
        { 5, 17 }, { 5, 19 }, { 5, 21 },
    };
    static XY sMoveCursorPlaces[3] = {
        { 102, 141 }, { 102, 157 }, { 102, 173 },
    };
    static XY sItemCursorPlaces[3] = {
        { 6, 149 }, { 6, 165 }, { 6, 181 },
    };
    static Quad16 sCommandAreas[9] = {
        { 208, 28, 256, 43 }, { 208, 48, 256, 63 }, { 208, 68, 256, 83 }, { 208, 88, 256, 103 },
        { 208, 108, 256, 123 }, { 208, 44, 256, 47 }, { 208, 64, 256, 67 }, { 208, 84, 256, 87 },
        { 208, 104, 256, 107 },
    };
    static Quad16 sButtonAreas[7] = {
        { 192, 4, 256, 24 }, { 192, 28, 256, 48 }, { 192, 25, 256, 27 }, { 208, 52, 256, 72 },
        { 208, 76, 256, 96 }, { 208, 73, 256, 75 }, { 208, 28, 256, 48 },
    };
    static s16 sTargetCameraX[5] = {
        0, 16, 108, 200, 216,
    };
    static XY sMoveTextPlaces[3] = {
        { 14, 16 }, { 14, 18 }, { 14, 20 },
    };
    static Quad16 sMoveLineAreas[3] = {
        { 112, 128, 236, 143 }, { 112, 144, 236, 159 }, { 112, 160, 236, 175 },
    };
    static Quad16 sItemLineAreas[3] = {
        { 16, 136, 176, 151 }, { 16, 152, 176, 166 }, { 16, 167, 176, 179 },
    };
    static Quad16 sColumnAreas[5] = {
        { 8, 136, 55, 184 }, { 56, 136, 103, 184 }, { 104, 136, 151, 184 }, { 152, 136, 199, 184 },
        { 200, 136, 247, 184 },
    };
    static XY sItemIconPlaces[6] = {
        { 24, 137 }, { 24, 153 }, { 24, 169 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    };
    /* no function reads it; it stands among the local tables. Of which function cannot be told; it stands here by its contents */
    static s16 sUnusedCameraX[5] = {
        0, 62, 154, 216, 0,
    };
    s32 choice;
    u8 column;
    BattleUnit *unit; /* whose turn it is */
    BattleLayer *columnLayer;
    UnitCore *core;
    u8 toColumn;
    u8 found; /* its use changes from step to step */
    s32 touch; /* low byte: area under the pen, high byte: area where it was put down */
    u8 fromColumn; /* also a count of targets (moves) and a mask (guard) */
    s32 prev;
    u8 counter;
    s8 lastScroll;
    u8 *battle8C;
    s32 i;
    s32 j;
    s32 k;
    u8 picked; /* first column of the range; in the guard step PLAYER_... */
    u8 key; /* KEY_UP or KEY_DOWN; after the question YES_CHOSEN or NO_CHOSEN */
    ScreenCopy copy;
    WindowDesc desc;
    TextListSetup list;
    Split32 speedX, speedY;
    s8 oldOrder[5];
    s8 unitsByColumn[5];
    Split32 guardEndY, guardDoneY, guardBackListY, guardBackCardY, guardBackMenuY, guardCloseY;
    Split32 guardButtonsY, itemsBackCardY, itemsAgainY, itemsMenuY, itemBackY, itemArrowY, itemCursorY, itemsCloseY;
    Split32 itemsDownY, itemMenuY, itemSwitchY, itemsUpY, reserveCloseY, placeAgainY, placeBackListY, placeBackCardY;
    Split32 placeBackMenuY, placeCloseY, undoLowerY, undoAcrossY, swapAcrossY, reserveBackY, swapRaiseY, reserveDoneY;
    Split32 frontBackY, frontButtonY, acrossY, reserveOpenY, placeButtonsY, targetDoneY, movesAgainY, movesCardY;
    Split32 movesMenuY, targetBackY, nextPickY, targetButtonsY, moveArrowY, moveCursorY, movesCloseY, targetCardY;
    Split32 movesDownY, targetMenuY, switchY, selectY, guardCardY, guardMenuY, fleeCardY, fleeMenuY;
    Split32 itemsCardY, placeMenuY, placeCardY, movesUpY, guardEndX, guardDoneX, guardBackListX, guardBackCardX;
    Split32 guardBackMenuX, guardCloseX, guardButtonsX, itemsBackCardX, itemsAgainX, itemsMenuX, itemBackX, itemArrowX;
    Split32 itemCursorX, itemsCloseX, itemsDownX, itemMenuX, itemsUpX, reserveCloseX, placeAgainX, placeBackListX;
    Split32 placeBackCardX, placeBackMenuX, placeCloseX, undoLowerX, reserveBackX, swapRaiseX, reserveDoneX, frontBackX;
    Split32 frontButtonX, lowerX, reserveOpenX, raiseX, placeButtonsX, targetDoneX, movesAgainX, movesCardX;
    Split32 movesMenuX, targetBackX, nextPickX, targetButtonsX, moveArrowX, moveCursorX, movesCloseX, targetCardX;
    Split32 movesDownX, targetMenuX, selectX, guardCardX, guardMenuX, fleeCardX, fleeMenuX, itemsCardX;
    Split32 placeMenuX, placeCardX, movesUpX;

    columnLayer = &gBattle->layers[2];
    unit = GetUnit(gBattle->turns[task->turnHead].unit);
    core = GetCore(unit);
    battle8C = (u8 *)gBattle + 0x8C;

    switch (task->step) {
    case MENU_STEP_OPEN: {
        speedX.w = 0;
        speedX.h.hi = -8;
        speedY.w = 0;
        CommandMenu_SlideIn(speedX, speedY, 0, 0);
        MENUS->ownPositions = 0;
        for (i = 0; i < FRONT_UNITS; i++) {
            if (gBattle->formation[0][i] != NO_UNIT) {
                MENUS->ownPositions |= gBattle->units[gBattle->formation[0][i]].position;
            }
        }
        gBattle->cmd.newPositions[0] = 0;
        if (gBattle->ownUnitCount >= 4) {
            WindowGraphic_LoadFilesMain(Background_GetFiles(3), 0, NEW_TILES, 13);
        }
        MENUS->command = MENU_ATTACK;
        MENUS->line = MENUS->blinkUp = MENUS->blinkDown = MENUS->row = MENUS->scroll = 0;
        gBattle->targetFrameMode = TARGET_RANGE_NONE;
        gBattle->targetPulse = 0;
        gBattle->blinkCount = 0;
        BattleBg_EnableTouch();
        gBattle->menuTouched = 0;
        gBattle->menuFrames = 2;
        Background_SetPrioritiesMain(1, 2, 0, 3);
        FrontPanels_Show();
        task->step++;
        break;
    }
    case MENU_STEP_SLIDES_IN:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        Sprite_CopyPaletteMain(SPRITE_MENU_COMMANDS, 14);
        gBattle->menuFrames = 13;
        task->step++;
        /* fallthrough */
    case MENU_STEP_COMMANDS: {
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        prev = MENUS->command;
        choice = PLAYER_WAITS;
        if (!(Keys_Pressed() & (KEY_B | KEY_A))) {
            /* the pen: once chooses a command, again on the chosen one confirms */
            s32 tapped;

            touch = TouchArea_Check(sCommandAreas, 9);
            tapped = touch >> 8;
            if (tapped != TOUCH_NONE) {
                if (tapped < MENU_COMMANDS) {
                    s32 old = MENUS->command;

                    MENUS->command = tapped;
                    if (old == MENUS->command) {
                        choice = PLAYER_CONFIRMS;
                    }
                }
                gBattle->menuTouched = 1;
            } else if ((touch & 0xFF) != TOUCH_NONE) {
                if ((touch & 0xFF) < MENU_COMMANDS) {
                    MENUS->command = touch & 0xFF;
                    if (MENUS->command != prev) {
                        MENUS->line = MENUS->scroll = MENUS->row = choice;
                    }
                }
                gBattle->menuTouched = 1;
            }
        }
        if (choice != PLAYER_CONFIRMS) {
            if (Keys_Pressed() & (KEY_L | KEY_A)) {
                choice = PLAYER_CONFIRMS;
            } else if (Keys_Pressed() & KEY_B) {
                choice = PLAYER_GOES_BACK;
            } else if ((touch >> 8) == TOUCH_NONE && (touch & 0xFF) == TOUCH_NONE) {
                if (Keys_Repeated() & KEY_DOWN) {
                    MENUS->command++;
                }
                if (Keys_Repeated() & KEY_UP) {
                    MENUS->command--;
                }
            }
        }
        /* while (choice == PLAYER_CONFIRMS) gives other bytes */
        for (;;) {
            if (choice != PLAYER_CONFIRMS) {
                break;
            }
            if ((gLockedBattleCommands & (1 << MENU_ATTACK)) && MENUS->command == MENU_ATTACK) {
                choice = PLAYER_WAITS;
                Battle_QueueSound(SOUND_ERROR, choice);
            } else if ((gLockedBattleCommands & (1 << MENU_PLACE)) && MENUS->command == MENU_PLACE) {
                choice = PLAYER_WAITS;
                Battle_QueueSound(SOUND_ERROR, choice);
            } else if ((gLockedBattleCommands & (1 << MENU_ITEM)) && MENUS->command == MENU_ITEM) {
                choice = PLAYER_WAITS;
                Battle_QueueSound(SOUND_ERROR, choice);
            } else if ((gLockedBattleCommands & (1 << MENU_GUARD)) && MENUS->command == MENU_GUARD) {
                choice = PLAYER_WAITS;
                Battle_QueueSound(SOUND_ERROR, choice);
            } else if ((gLockedBattleCommands & (1 << MENU_FLEE)) && MENUS->command == MENU_FLEE) {
                choice = PLAYER_WAITS;
                Battle_QueueSound(SOUND_ERROR, choice);
            } else {
                if (MENUS->command == MENU_ATTACK) {
                    /* a move that costs more than the MP left is written in grey and cannot be chosen */
                    MENUS->pick = 0;
                    core = &GetUnit(gBattle->turns[task->turnHead].unit)->core;
                    for (j = MENUS->moveLines = 0; j < MOVES_PER_DIGIMON; j++) {
                        if (core->moves[j].id != -1) {
                            MoveRecord *record;

                            Text_Copy(Move_GetName(core->moves[j].id), MENUS->lines[j].text + 1);
                            record = Move_GetRecord((u16)core->moves[j].id);
                            if (record != NULL) {
                                if (record->mpCost <= core->mp) {
                                    core->moves[j].noMp = 0;
                                } else {
                                    core->moves[j].noMp = 1;
                                }
                            }
                            if (core->moves[j].noMp == 0) {
                                MENUS->lines[j].text[0] = CODE_WHITE;
                                for (k = 1; MENUS->lines[j].text[k] != LETTER_END; k++) {
                                }
                                MENUS->lines[j].text[k] = CODE_WHITE;
                                MENUS->lines[j].text[k + 1] = LETTER_END;
                            } else {
                                MENUS->lines[j].text[0] = CODE_GREY;
                                for (k = 1; MENUS->lines[j].text[k] != LETTER_END; k++) {
                                }
                                MENUS->lines[j].text[k] = CODE_GREY;
                                MENUS->lines[j].text[k + 1] = LETTER_END;
                            }
                            MENUS->lineTexts[j] = MENUS->lines[j].text;
                            MENUS->lineIds[j] = j;
                            MENUS->moveLines++;
                        }
                    }
                    ShowCursor(sMoveCursorPlaces[MENUS->row].x, sMoveCursorPlaces[MENUS->row].y);
                    QueuedSprite_SetOrder(0, 0);
                    QueuedSprite_Create(BATTLE_IMAGE_MOVES_BACK, 108, 256, 15, 0, SPRITE_LIST_BACK);
                    QueuedSprite_Show(SPRITE_LIST_BACK);
                    QueuedSprite_Create(BATTLE_IMAGE_INFO_BACK, 200, 256, 15, 0, SPRITE_INFO_BACK);
                    QueuedSprite_Show(SPRITE_INFO_BACK);
                    movesUpY.w = 0;
                    movesUpY.h.hi = -8;
                    movesUpX.w = 0;
                    QueuedSprite_Move(0, SPRITE_LIST_BACK, movesUpX, movesUpY, 9, 3);
                    QueuedSprite_Move(0, SPRITE_INFO_BACK, movesUpX, movesUpY, 9, 3);
                    QueuedSprite_SetPriority(SPRITE_LIST_BACK, 1);
                    QueuedSprite_SetPriority(SPRITE_INFO_BACK, 1);
                    gBattle->menuFrames = 1;
                    Background_SetPrioritiesMain(2, 0, 1, 3);
                    Battle_QueueSound(SOUND_CONFIRM, 0);
                    gBattle->blinkSprite = SPRITE_MENU_COMMANDS + MENU_ATTACK;
                    gBattle->blinkFrames = BLINK_FRAMES;
                    task->nextStep = MENU_STEP_MOVES;
                    task->step = MENU_STEP_BLINK;
                } else if (MENUS->command == MENU_PLACE) {
                    MENUS->freePositions = POSITION_ALL;
                    for (j = 0; j < FRONT_UNITS; j++) {
                        k = gBattle->formation[0][j];
                        if (k != NO_UNIT) {
                            BattleUnit *other = &gBattle->units[k];
                            if (other->slot != NO_UNIT) {
                                MENUS->freePositions &= ~other->position;
                            }
                        }
                    }
                    for (j = 0; j < BATTLE_COLUMNS; j++) {
                        if (MENUS->freePositions & (POSITION_FIRST >> j)) {
                            MENUS->newPosition = POSITION_FIRST >> j;
                            break;
                        }
                    }
                    placeCardX.w = 0;
                    placeCardX.h.hi = -8;
                    placeCardY.w = 0;
                    TurnCard_MoveCurrent(CARD_MOVE_AND_DELETE, placeCardX, placeCardY, 17, 34);
                    QueuedSprite_Move(1, SPRITE_CARD_BACK, placeCardX, placeCardY, 16, 34);
                    placeMenuX.w = 0;
                    placeMenuX.h.hi = 8;
                    placeMenuY.w = 0;
                    CommandMenu_SlideOut(placeMenuX, placeMenuY, 1, 24, -2);
                    Background_SetPrioritiesMain(2, 0, 1, 3);
                    BattleVideo_SetBlendMain(PLANE_BG1, PLANE_BG3 | PLANE_SPRITES | PLANE_BACK_COLOR, 16, 8);
                    Battle_QueueSound(SOUND_CONFIRM, 0);
                    gBattle->menuFrames = 40;
                    gBattle->barsKind = BARS_OWN_AND_ENEMIES;
                    gBattle->blinkSprite = SPRITE_MENU_COMMANDS + MENU_PLACE;
                    gBattle->blinkFrames = BLINK_FRAMES;
                    task->nextStep = MENU_STEP_PLACE_OPEN;
                    task->step = MENU_STEP_BLINK;
                } else if (MENUS->command == MENU_ITEM) {
                    BattleMenus *menus;
                    BattleItem *item;

                    MENUS->pick = 0;
                    menus = MENUS;
                    menus->itemCount = 0;
                    item = ((Battle *)menus)->items;
                    MENUS->itemLines = MENUS->itemCount;
                    if (((Battle *)menus)->items[0].id != NO_ITEM) {
                        for (j = 0; j < BATTLE_ITEM_KINDS; j++, item++) {
                            if (item->id == NO_ITEM) {
                                break;
                            }
                            Text_Copy(Item_GetName((s16)item->id), MENUS->lines[j].text);
                            for (k = 0; k < 32; k++) {
                                if (MENUS->lines[j].text[k] == LETTER_END) {
                                    break;
                                }
                            }
                            MENUS->itemCount++;
                            MENUS->itemLines++;
                            MENUS->lineTexts[j] = MENUS->lines[j].text;
                            MENUS->lineIds[j] = j;
                        }
                        itemsCardX.w = 0;
                        itemsCardX.h.hi = -8;
                        itemsCardY.w = 0;
                        TurnCard_MoveCurrent(CARD_MOVE_AND_DELETE, itemsCardX, itemsCardY, 17, 0);
                        QueuedSprite_Move(1, SPRITE_CARD_BACK, itemsCardX, itemsCardY, 16, 0);
                        gBattle->menuFrames = 17;
                        Battle_QueueSound(SOUND_CONFIRM, 0);
                        Background_SetPrioritiesMain(2, 0, 1, 3);
                        gBattle->blinkSprite = SPRITE_MENU_COMMANDS + MENU_ITEM;
                        gBattle->blinkFrames = BLINK_FRAMES;
                        task->nextStep = MENU_STEP_ITEMS_OPEN;
                        task->step = MENU_STEP_BLINK;
                    } else {
                        Battle_QueueSound(SOUND_ERROR, 0);
                    }
                } else if (MENUS->command == MENU_FLEE) {
                    fleeMenuX.w = 0;
                    fleeMenuX.h.hi = 8;
                    fleeMenuY.w = 0;
                    CommandMenu_SlideOut(fleeMenuX, fleeMenuY, 4, 12, 2);
                    fleeCardX.w = 0;
                    fleeCardX.h.hi = -8;
                    fleeCardY.w = 0;
                    TurnCard_MoveCurrent(CARD_MOVE_AND_DELETE, fleeCardX, fleeCardY, 17, 12);
                    QueuedSprite_Move(1, SPRITE_CARD_BACK, fleeCardX, fleeCardY, 16, 12);
                    gBattle->blinkSprite = SPRITE_MENU_COMMANDS + MENU_FLEE;
                    gBattle->blinkFrames = BLINK_FRAMES;
                    task->nextStep = MENU_STEP_FLEE;
                    task->step = MENU_STEP_BLINK;
                    Battle_QueueSound(SOUND_CONFIRM, 0);
                    gBattle->menuFrames = 9;
                } else if (MENUS->command == MENU_GUARD) {
                    guardMenuX.w = 0;
                    guardMenuX.h.hi = 8;
                    guardMenuY.w = 0;
                    CommandMenu_SlideOut(guardMenuX, guardMenuY, 3, 12, 2);
                    guardCardX.w = 0;
                    guardCardX.h.hi = -8;
                    guardCardY.w = 0;
                    TurnCard_MoveCurrent(CARD_MOVE_AND_DELETE, guardCardX, guardCardY, 17, 34);
                    QueuedSprite_Move(1, SPRITE_CARD_BACK, guardCardX, guardCardY, 16, 34);
                    gBattle->blinkSprite = SPRITE_MENU_COMMANDS + MENU_GUARD;
                    gBattle->blinkFrames = BLINK_FRAMES;
                    task->nextStep = MENU_STEP_GUARD_OPEN;
                    task->step = MENU_STEP_BLINK;
                    gBattle->targetFrameMode = TARGET_RANGE_NONE;
                    TargetFrame_Pulse(0, task->turnHead);
                    MENUS->targets[0] = 0;
                    MENUS->pick = 0;
                    Battle_QueueSound(SOUND_CONFIRM, 0);
                    gBattle->menuFrames = 40;
                }
                MENUS->blinkUp = MENUS->blinkDown = 0;
                goto afterStep;
            }
        }
        if (MENUS->command != prev) {
            Battle_QueueSound(SOUND_CURSOR, 0);
            if (MENUS->command < 0) {
                MENUS->command = MENU_FLEE;
            } else if (MENUS->command >= MENU_COMMANDS) {
                MENUS->command = MENU_ATTACK;
            }
            MENUS->line = MENUS->scroll = MENUS->row = 0;
            selectX.w = 0;
            selectX.h.hi = -16;
            selectY.w = 0;
            QueuedSprite_Move(0, MENUS->command + SPRITE_MENU_COMMANDS, selectX, selectY, 1, 0);
            selectX.h.lo = 0;
            selectX.h.hi = 16;
            QueuedSprite_Move(0, prev + SPRITE_MENU_COMMANDS, selectX, selectY, 1, 0);
        }
        break;
    }
    case MENU_STEP_MOVES: {
        s32 act;
        s32 cur;
        u8 range;
        s32 n;

        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            if (gBattle->menuFrames == 0) {
                UnitCore *turnCore;
                FontWidth *font;

                Background_SetScrollMain(1, 0, 0);
                Background_FillMain(1, 0, 0, 64, 32, 0);
                font = Font_GetMain(FONT_00);
                list.texts = MENUS->lineTexts;
                list.order = MENUS->lineIds;
                list.bg = 1;
                list.width = 11;
                list.tile = 150;
                list.font = font->id;
                list.unreadE = -1;
                list.visible = MENUS->moveLines >= MENU_ROWS ? MENU_ROWS : MENUS->moveLines;
                list.total = MENUS->moveLines;
                list.places = sMoveTextPlaces;
                list.flags = 0;
                list.first = MENUS->scroll;
    list.lines = &gBattle->texts[TEXT_LINES];
                list.window = 0xFF;
                for (n = 0; n < 8; n++) {
                    list.rowColors[n] = 0;
                }
                MENUS->list = TextList_Create(&list);
                QueuedSprite_Show(SPRITE_CURSOR);
                if (MENUS->moveLines > MENU_ROWS) {
                    QueuedSprite_Create(BATTLE_IMAGE_ARROW_UP, 144, 135, 15, 0, SPRITE_ARROW_UP);
                    QueuedSprite_Create(BATTLE_IMAGE_ARROW_DOWN, 144, 186, 15, 0, SPRITE_ARROW_DOWN);
                }
                if (MENUS->scroll != 0) {
                    QueuedSprite_Show(SPRITE_ARROW_UP);
                }
                lastScroll = MENUS->moveLines - MENU_ROWS;
                if (lastScroll < 0) {
                    lastScroll = 0;
                }
                if (MENUS->scroll < lastScroll) {
                    QueuedSprite_Show(SPRITE_ARROW_DOWN);
                }
                turnCore = &GetUnit(gBattle->turns[task->turnHead].unit)->core;
                MoveInfo_ColorRange(turnCore->moves[MENUS->line].id);
                MoveInfo_DrawMain(turnCore->moves[MENUS->line].id);
                FrontPanels_Hide();
                MoveInfo_ShowMove(turnCore->moves[MENUS->line].id);
            }
            break;
        }
        act = PLAYER_WAITS;
        key = act;
        if (!(Keys_Pressed() & (KEY_B | KEY_A))) {
            /* the pen on another command leaves the list and goes to that command */
            touch = TouchArea_Check(sCommandAreas, 9);
            counter = touch & 0xFF;
            if (counter != TOUCH_NONE) {
                if ((s32)counter < MENU_COMMANDS && MENUS->command != counter) {
                    act = PLAYER_GOES_BACK;
                    Battle_QueueSound(SOUND_CURSOR, 0);
                    speedX.h.hi = 16;
                    switchY.w = 0;
                    speedX.h.lo = key;
                    QueuedSprite_Move(0, MENUS->command + SPRITE_MENU_COMMANDS, speedX, switchY, 1, 0);
                    speedX.h.hi = -16;
                    speedX.h.lo = key;
                    QueuedSprite_Move(0, counter + SPRITE_MENU_COMMANDS, speedX, switchY, 1, 0);
                    MENUS->command = counter;
                    MENUS->line = MENUS->scroll = MENUS->row = key;
                }
                gBattle->menuTouched = 1;
            }
        }
        cur = MENUS->line;
        if (!(Keys_Held() & KEYS_UP_DOWN)) {
            touch = TouchArea_Check(sMoveLineAreas, MENU_ROWS);
            if (act == PLAYER_WAITS) {
                if ((touch >> 8) != TOUCH_NONE) {
                    s32 tapped = touch >> 8;
                    s32 line = tapped + MENUS->scroll;

                    if (core->moves[line].noMp == 0) {
                        MENUS->line = line;
                        act = PLAYER_CONFIRMS;
                        MENUS->row = tapped;
                    } else {
                        Battle_QueueSound(SOUND_ERROR, 0);
                    }
                    gBattle->menuTouched = 1;
                } else if ((touch & 0xFF) != TOUCH_NONE) {
                    s32 line = (touch & 0xFF) + MENUS->scroll;

                    if (line < MENUS->moveLines) {
                        MENUS->line = line;
                        MENUS->row = touch;
                    }
                    gBattle->menuTouched = 1;
                } else {
                    if (MENUS->scroll >= 1 && QueuedSprite_IsCreated(SPRITE_ARROW_UP) == 1 &&
                        Sprite_IsTouchRepeated(SPRITE_ARROW_UP) == 1) {
                        MENUS->scroll--;
                        MENUS->line--;
                    }
                    if (MENUS->scroll < MENUS->moveLines - MENU_ROWS && QueuedSprite_IsCreated(SPRITE_ARROW_DOWN) == 1 &&
                        Sprite_IsTouchRepeated(SPRITE_ARROW_DOWN) == 1) {
                        MENUS->scroll++;
                        MENUS->line++;
                    }
                }
            }
        }
        if (act == PLAYER_WAITS) {
            if (Keys_Pressed() & (KEY_L | KEY_A)) {
                if (core->moves[MENUS->line].noMp == 0) {
                    act = PLAYER_CONFIRMS;
                } else {
                    Battle_QueueSound(SOUND_ERROR, 0);
                }
            } else if (Keys_Pressed() & KEY_B) {
                act = PLAYER_GOES_BACK;
            } else if ((touch >> 8) == TOUCH_NONE && (touch & 0xFF) == TOUCH_NONE) {
                if (Keys_Repeated() & KEY_UP) {
                    if (MENUS->line == 0) {
                        MENUS->line = MENUS->moveLines;
                    }
                    key = KEY_UP;
                    MENUS->line--;
                } else if (Keys_Repeated() & KEY_DOWN) {
                    key = KEY_DOWN;
                    MENUS->line++;
                    if (MENUS->moveLines <= MENUS->line) {
                        MENUS->line = 0;
                    }
                }
            }
        }
        for (;;) {
            u16 targeting;

            if (act != PLAYER_CONFIRMS) {
                break;
            }
            if (MENUS->line != cur) {
                act = PLAYER_WAITS;
                continue;
            }
            Battle_QueueSound(SOUND_CONFIRM, 0);
            targeting = core->moves[MENUS->line].targeting;
            MENUS->picks = (targeting & TARGETING_PICKS) >> 8;
            range = targeting & POSITION_ALL;
            MENUS->pick = 0;
            for (n = 0; n < 5; n++) {
                MENUS->targets[n] = 0;
            }
            counter = 0;
            if (core->moves[MENUS->line].targeting & TARGET_OWN_SIDE) {
                gBattle->targetSide = 0;
                if (core->moves[MENUS->line].targeting & TARGETING_MOVABLE) {
                    /* from left to right: the first place with most own units wins */
                    u8 best;

                    gBattle->targetFrameMode = TARGET_RANGE_SHIFTS;
                    for (n = 0; n < FRONT_UNITS; n++) {
                        k = gBattle->formation[0][n];
                        if (k != NO_UNIT) {
                            BattleUnit *other = &gBattle->units[k];

                            if (other->slot != NO_UNIT && (other->position & range)) {
                                counter++;
                            }
                        }
                    }
                    best = range;
                    for (;;) { /* a while with the condition gives other bytes */
                        if (range & POSITION_FIRST) {
                            break;
                        }
                        range <<= 1;
                    }
                    for (;;) {
                        fromColumn = 0;
                        for (j = 0; j < FRONT_UNITS; j++) {
                            k = gBattle->formation[0][j];
                            if (k != NO_UNIT) {
                                BattleUnit *other = &gBattle->units[k];

                                if (other->slot != NO_UNIT && (other->position & range)) {
                                    fromColumn++;
                                }
                            }
                        }
                        if (counter < fromColumn) {
                            counter = fromColumn;
                            best = range;
                        }
                        if (range & POSITION_LAST) {
                            break;
                        }
                        range >>= 1;
                    }
                    MENUS->targets[MENUS->pick] = best;
                    gBattle->penRepeat = 0;
                } else {
                    MoveRecord *record;
                    u16 scope; /* 0: the columns of the move, 1: the user, 2: the user and its neighbours */

                    gBattle->targetFrameMode = counter;
                    record = Move_GetRecord((u16)core->moves[MENUS->line].id);
                    scope = record->t.w.scope;
                    if (scope == 0) {
                        MENUS->targets[MENUS->pick] = range;
                    } else if (scope == 1) {
                        MENUS->targets[MENUS->pick] = unit->position;
                    } else if (scope == 2) {
                        touch = unit->position;
                        if (!(touch & POSITION_FIRST)) {
                            touch = (u8)(touch | (touch << 1));
                        }
                        if (!(touch & POSITION_LAST)) {
                            touch = (u8)(touch | (touch >> 1));
                        }
                        MENUS->targets[MENUS->pick] = touch;
                    }
                }
            } else {
                gBattle->targetSide = 1;
                if (core->moves[MENUS->line].targeting & TARGETING_MOVABLE) {
                    /* tries the range at both sides of its place, farther each time: the place with most living enemies wins */
                    const Battle *battle; /* only read here */
                    s32 shift;
                    s32 id;
                    u8 enemies;
                    const BattleUnit *enemy;

                    gBattle->targetFrameMode = TARGET_RANGE_SHIFTS;
                    battle = gBattle;
                    touch = counter;
                    for (shift = 0; shift < BATTLE_COLUMNS; shift++) {
                        if (shift & 1) {
                            for (k = 0; k < shift; k++) {
                                if (range & POSITION_FIRST) {
                                    break;
                                }
                                range <<= 1;
                            }
                        } else {
                            for (k = 0; k < shift; k++) {
                                if (range & POSITION_LAST) {
                                    break;
                                }
                                range >>= 1;
                            }
                        }
                        enemies = 0;
                        for (id = BATTLE_FIRST_ENEMY, enemy = &battle->units[BATTLE_FIRST_ENEMY]; id < 12; id++, enemy++) {
                            if (enemy->slot != NO_UNIT && (enemy->position & range) && enemy->core.hp > 0) {
                                enemies++;
                            }
                        }
                        if (counter < enemies) {
                            counter = enemies;
                            touch = range;
                        }
                    }
                    MENUS->targets[MENUS->pick] = touch;
                    gBattle->penRepeat = 0;
                } else {
                    MENUS->targets[MENUS->pick] = range;
                    gBattle->targetFrameMode = counter;
                }
                {
                    u8 columns = 0;
                    s16 sum = 0;
                    s16 middle;
                    BattleMenus *menus = MENUS;

                    for (j = 0; j < BATTLE_COLUMNS; j++) {
                        if (menus->targets[menus->pick] & (POSITION_FIRST >> j)) {
                            columns++;
                            sum += sTargetCameraX[j];
                        }
                    }
                    middle = _s32_div_f(sum, columns);     /* a call, not sum / columns: with that the bytes differ */
                    ((Battle *)menus)->cameraSpeedY.w = 0;
                    gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w;
                    gBattle->cameraSpeedX.h.hi = (s16)middle - gBattleBgScroll.backX.h.hi;
                    gBattle->cameraSpeedX.w /= 5;
                    gBattle->cameraSpeedY.h.hi = CAMERA_BATTLE_Y - gBattleBgScroll.backY.h.hi;
                    gBattle->cameraSpeedY.w /= 5;
                    gBattle->cameraFrames = 5;
                    gBattle->cameraMode = CAMERA_MOVES;
                }
                FRAME_LAYER(battle8C)->tile = Video_LoadCharsMain(0, NEW_TILES, FRAME_LAYER(battle8C)->out[1]);
                copy.bg = 0;
                copy.firstTile = FRAME_LAYER(battle8C)->tile;
                copy.palette = 15;
                copy.x = copy.y = copy.srcX = copy.srcY = 0;
                copy.width = copy.srcWidth = 64;
                copy.height = copy.srcHeight = 32;
                copy.src = &FRAME_LAYER(battle8C)->out[2]->data;
                Background_CopyScreenMain(&copy);
                BattleVideo_SetBlendMain(PLANE_BG0, PLANE_BG3 | PLANE_SPRITES | PLANE_BACK_COLOR, 16, 8);
                gBattle->targetFrameFollows = 1;
            }
            targetMenuX.w = 0;
            targetMenuX.h.hi = 8;
            targetMenuY.w = 0;
            CommandMenu_SlideOut(targetMenuX, targetMenuY, 0, 6, 2);
            QueuedSprite_Delete(SPRITE_CURSOR);
            movesDownY.w = 0;
            movesDownY.h.hi = 8;
            movesDownX.w = 0;
            QueuedSprite_Move(1, SPRITE_LIST_BACK, movesDownX, movesDownY, 9, 0);
            QueuedSprite_Move(1, SPRITE_INFO_BACK, movesDownX, movesDownY, 9, 0);
            if (MENUS->moveLines > MENU_ROWS) {
                QueuedSprite_Delete(SPRITE_ARROW_UP);
                QueuedSprite_Delete(SPRITE_ARROW_DOWN);
            }
            TextList_Delete(MENUS->list);
            Background_FillMain(1, 0, 0, 32, 32, 0);
            MoveInfo_ClearMain();
            targetCardX.w = 0;
            targetCardX.h.hi = -8;
            targetCardY.w = 0;
            TurnCard_MoveCurrent(CARD_MOVE_AND_DELETE, targetCardX, targetCardY, 17, 0);
            QueuedSprite_Move(1, SPRITE_CARD_BACK, targetCardX, targetCardY, 16, 0);
            gBattle->menuFrames = 17;
            task->step = MENU_STEP_TARGET_OPEN;
            goto movesMoveCursor;
        }
        if (act == PLAYER_GOES_BACK) {
            Battle_QueueSound(SOUND_CANCEL, 0);
            QueuedSprite_Delete(SPRITE_CURSOR);
            movesCloseY.w = 0;
            movesCloseY.h.hi = 8;
            movesCloseX.w = 0;
            QueuedSprite_Move(1, SPRITE_LIST_BACK, movesCloseX, movesCloseY, 9, 0);
            QueuedSprite_Move(1, SPRITE_INFO_BACK, movesCloseX, movesCloseY, 9, 0);
            if (MENUS->moveLines > MENU_ROWS) {
                QueuedSprite_Delete(SPRITE_ARROW_UP);
                QueuedSprite_Delete(SPRITE_ARROW_DOWN);
            }
            TextList_Delete(MENUS->list);
            Background_FillMain(1, 0, 0, 64, 32, 0);
            MoveInfo_Hide();
            MoveInfo_ClearMain();
            FrontPanels_Show();
            gBattle->menuFrames = 9;
            task->step = MENU_STEP_LIST_CLOSED;
            goto movesMoveCursor;
        }
        if (MENUS->line != cur) {
            UnitCore *turnCore;

            Battle_QueueSound(SOUND_CURSOR, 0);
            for (j = 0; j < MENU_ROWS; j++) {
                Text_Free((u8 *)gBattle->texts + (j + TEXT_LINES) * TEXT_SIZE);
            }
            if (key == KEY_UP) {
                if (cur < MENUS->line) {
                    if (MENUS->moveLines < MENU_ROWS) {
                        MENUS->row = MENUS->moveLines - 1;
                    } else {
                        s32 last;

                        MENUS->row = 2;
                        last = MENUS->moveLines - MENU_ROWS;
                        if (last > 0) {
                            MENUS->scroll = last;
                        }
                    }
                } else if (MENUS->row == 0) {
                    MENUS->scroll--;
                } else if (MENUS->row != 0) {
                    MENUS->row--;
                }
            } else if (key == KEY_DOWN) {
                if (MENUS->line < cur) {
                    MENUS->row = MENUS->scroll = 0;
                } else if (MENUS->row == 2) {
                    MENUS->scroll++;
                } else if (MENUS->row < 2) {
                    MENUS->row++;
                }
            }
            k = MENUS->row;
            QueuedSprite_SetPos(SPRITE_CURSOR, sMoveCursorPlaces[k].x, sMoveCursorPlaces[k].y);
            MENUS->blinkUp = 0;
            TextList_SetTop(MENUS->list, MENUS->scroll);
            TextList_Redraw(MENUS->list);
            if (MENUS->scroll != 0) {
                QueuedSprite_Show(SPRITE_ARROW_UP);
            } else {
                QueuedSprite_Hide(SPRITE_ARROW_UP);
            }
            lastScroll = MENUS->moveLines - MENU_ROWS;
            if (lastScroll < 0) {
                lastScroll = 0;
            }
            if (MENUS->scroll < lastScroll) {
                QueuedSprite_Show(SPRITE_ARROW_DOWN);
            } else {
                QueuedSprite_Hide(SPRITE_ARROW_DOWN);
            }
            turnCore = &GetUnit(gBattle->turns[task->turnHead].unit)->core;
            MoveInfo_ColorRange(turnCore->moves[MENUS->line].id);
            MoveInfo_DrawMain(turnCore->moves[MENUS->line].id);
            MoveInfo_ShowMove(turnCore->moves[MENUS->line].id);
        }
        QueuedSprite_Show(SPRITE_CURSOR);
    movesMoveCursor: {
            if (MENUS->blinkUp & BLINK_DOWN) {
                MENUS->blinkUp--;
                moveCursorX.w = -PIXEL / 4;
                if ((MENUS->blinkUp & ~BLINK_DOWN) == 0) {
                    MENUS->blinkUp &= ~BLINK_DOWN;
                }
            } else {
                MENUS->blinkUp++;
                moveCursorX.w = PIXEL / 4;
                if (MENUS->blinkUp > 15) {
                    MENUS->blinkUp |= BLINK_DOWN;
                }
            }
            moveCursorY.w = 0;
            QueuedSprite_Move(0, SPRITE_CURSOR, moveCursorX, moveCursorY, 1, 0);
            if (MENUS->blinkDown & BLINK_DOWN) {
                MENUS->blinkDown--;
                moveArrowY.w = PIXEL / 4;
                if ((MENUS->blinkDown & ~BLINK_DOWN) == 0) {
                    MENUS->blinkDown &= ~BLINK_DOWN;
                }
            } else {
                MENUS->blinkDown++;
                moveArrowY.w = -PIXEL / 4;
                if (MENUS->blinkDown > 15) {
                    MENUS->blinkDown |= BLINK_DOWN;
                }
            }
            moveArrowX.w = 0;
            QueuedSprite_Move(0, SPRITE_ARROW_UP, moveArrowX, moveArrowY, 1, 0);
            moveArrowY.w *= -1;
            QueuedSprite_Move(0, SPRITE_ARROW_DOWN, moveArrowX, moveArrowY, 1, 0);
        }
        break;
    }
    case MENU_STEP_TARGET_OPEN:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            if (gBattle->menuFrames == 0) {
                targetButtonsX.w = 0;
                targetButtonsY.w = 0;
                targetButtonsX.h.hi = -8;
                QueuedSprite_Create(BATTLE_IMAGE_OK, SCREEN_WIDTH, 24, 13, 0, SPRITE_OK_BUTTON);
                QueuedSprite_Show(SPRITE_OK_BUTTON);
                QueuedSprite_Move(0, SPRITE_OK_BUTTON, targetButtonsX, targetButtonsY, 8, 0);
                QueuedSprite_Create(BATTLE_IMAGE_BACK, SCREEN_WIDTH, 48, 13, 0, SPRITE_BACK_BUTTON);
                QueuedSprite_Show(SPRITE_BACK_BUTTON);
                QueuedSprite_Move(0, SPRITE_BACK_BUTTON, targetButtonsX, targetButtonsY, 8, 2);
                gBattle->menuFrames = 8;
                if (gBattle->targetSide == 0) {
                    Background_SetPrioritiesMain(0, 1, 2, 3);
                    BattleSprite_SetAllPriorities(3, BATTLE_SPRITE_MAIN);
                    BattleVideo_SetBlendMain(PLANE_BG0, PLANE_BG1 | PLANE_SPRITES | PLANE_BACK_COLOR, 10, 12);
                    gBattle->barsAction = BARS_OPEN;
                    gBattle->barsKind = BARS_OWN;
                    gBattle->barsStep = 1;
                    gBattle->menuFrames = 8;
                } else {
                    TargetGauges_Create();
                }
                task->step = MENU_STEP_TARGET;
            }
        }
        break;
    case MENU_STEP_TARGET: {
        u8 m;
        s32 moved;
        s32 act;
        s32 touch;

        if (MENUS->picks >= 2 && gBattle->messageOpen == 0) {
            /* "Select N more times", texts 19 - 5 to 19 - 1 */
            Battle_ShowMessage(19 - MENUS->picks + MENUS->pick, 0);
            QueuedSprite_SetPriority(SPRITE_MESSAGE, 1);
        }
        moved = 0;
        m = MENUS->targets[MENUS->pick];
        if (gBattle->menuFrames == 0 && gBattle->targetFrameMode == TARGET_RANGE_SHIFTS) {
            if (gBattle->targetSide == 0) {
                /* own side: the pen on a column shifts the range until it covers it */
                s32 touched;

                touch = TouchArea_Check(sColumnAreas, BATTLE_COLUMNS);
                touched = touch & 0xFF;
                if (touched != TOUCH_NONE) {
                    if (!(m & (POSITION_FIRST >> touched))) {
                        for (i = 0; i < BATTLE_COLUMNS; i++) {
                            if (m & (POSITION_FIRST >> i)) {
                                picked = i;
                                break;
                            }
                        }
                        do {
                            if (touched < picked) {
                                m <<= 1;
                            } else if (picked < touched) {
                                m >>= 1;
                            }
                        } while (!(m & (0x10L >> touched))); /* POSITION_FIRST; without the L other bytes */
                        moved = 1;
                    }
                    gBattle->menuTouched = 1;
                }
                if (Keys_Repeated() & KEY_LEFT) {
                    if (!(m & POSITION_FIRST)) {
                        m <<= 1;
                        moved = 1;
                    }
                } else if (Keys_Repeated() & KEY_RIGHT) {
                    if (!(m & POSITION_LAST)) {
                        m >>= 1;
                        moved = 1;
                    }
                }
            } else if ((Keys_Repeated() & KEY_LEFT) ||
                       (Touch_IsRepeated() != 0 && Touch_GetX() < SCREEN_WIDTH / 2 && Touch_GetY() > 48)) {
                /* enemies: the pen held in the left or the right half shifts it every fourth frame */
                if (Keys_Repeated() & KEY_LEFT) {
                    gBattle->penRepeat = 0;
                }
                if (!(m & POSITION_FIRST) && !(gBattle->penRepeat & 3)) {
                    m <<= 1;
                    moved = 1;
                }
                gBattle->penRepeat++;
            } else if ((Keys_Repeated() & KEY_RIGHT) ||
                       (Touch_IsRepeated() != 0 && Touch_GetX() > SCREEN_WIDTH / 2 && Touch_GetY() > 48)) {
                if (Keys_Repeated() & KEY_RIGHT) {
                    gBattle->penRepeat = 0;
                }
                if (!(m & POSITION_LAST) && !(gBattle->penRepeat & 3)) {
                    m >>= 1;
                    moved = 1;
                }
                gBattle->penRepeat++;
            }
        }
        act = PLAYER_WAITS;
        if (gBattle->menuFrames == 0) {
            touch = TouchArea_Check(sButtonAreas, 3);
            if ((touch >> 8) != TOUCH_NONE) {
                if ((touch >> 8) < 2) {
                    if ((touch >> 8) == 0) {
                        act = PLAYER_CONFIRMS;
                    } else {
                        act = PLAYER_GOES_BACK;
                    }
                }
                gBattle->menuTouched = 1;
            }
            if ((touch & 0xFF) != TOUCH_NONE) {
                gBattle->menuTouched = 1;
            }
            if (Keys_Pressed() & (KEY_L | KEY_A)) {
                act = PLAYER_CONFIRMS;
            } else if (Keys_Pressed() & KEY_B) {
                act = PLAYER_GOES_BACK;
            }
        }
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            act = PLAYER_WAITS;
            if (gBattle->menuFrames == 0) {
                if (gBattle->targetSide == 0) {
                    TargetFrame_Draw(MENUS->targets[MENUS->pick], act);
                }
                if (gBattle->targetFrameMode == TARGET_RANGE_FIXED) {
                    gBattle->cameraMode = CAMERA_STANDS;
                }
            }
        }
        if (act == PLAYER_CONFIRMS) {
            /* at least one unit must stand in the range; an enemy must live or have a maximum below 0 */
            s32 lines;

            moved = 0;
            prev = gBattle->targetSide;
            counter = MENUS->targets[MENUS->pick];
            j = 0;
            lines = prev == 0 ? 3 : 6;
            for (; j < lines; j++) {
                k = prev == 0 ? gBattle->formation[0][j] : gBattle->formation[1][j];
                if (k != NO_UNIT) {
                    BattleUnit *other = &gBattle->units[k];

                    if (other->slot != NO_UNIT && (other->position & counter)) {
                        if (prev == 1) {
                            if (other->core.hp > 0 || other->core.maxHp < 0) {
                                moved = 1;
                                break;
                            }
                        } else {
                            moved = 1;
                            break;
                        }
                    }
                }
            }
            if (moved != 1) {
                break;
            }
            MENUS->pick++;
            if (MENUS->picks <= MENUS->pick) {
                task->nextStep = MENU_STEP_TARGET_DONE;
                if (gBattle->targetSide == 0) {
                    TargetFrame_Clear();
                } else {
                    TargetGauges_Delete();
                }
            } else {
                task->nextStep = MENU_STEP_TARGET;
                nextPickX.w = 0;
                nextPickX.h.hi = 16;
                MENUS->targets[MENUS->pick] = counter;
                nextPickY.w = 0;
                QueuedSprite_Move(0, SPRITE_OK_BUTTON, nextPickX, nextPickY, 1, BLINK_FRAMES);
                gBattle->menuFrames = BLINK_FRAMES;
            }
            Battle_QueueSound(SOUND_CONFIRM, 0);
            Battle_CloseMessage();
            {
                QueuedSprite *button = QueuedSprite_Find(SPRITE_OK_BUTTON);

                QueuedSprite_SetPos(SPRITE_OK_BUTTON, button->x.h.hi - 16, button->y.h.hi);
            }
            gBattle->blinkSprite = SPRITE_OK_BUTTON;
            gBattle->blinkFrames = BLINK_FRAMES;
            task->step = MENU_STEP_BLINK;
        } else if (act == PLAYER_GOES_BACK && moved == 0) {
            Battle_QueueSound(SOUND_CANCEL, 0);
            if (gBattle->targetSide != 1) {
                TargetFrame_Clear();
            }
            {
                QueuedSprite *button = QueuedSprite_Find(SPRITE_BACK_BUTTON);

                QueuedSprite_SetPos(SPRITE_BACK_BUTTON, button->x.h.hi - 16, button->y.h.hi);
            }
            if (MENUS->picks >= 2) {
                Battle_CloseMessage();
            }
            if (MENUS->command == MENU_ATTACK) {
                task->nextStep = MENU_STEP_TARGET_TO_MOVES;
            } else if (MENUS->command == MENU_ITEM) {
                task->nextStep = MENU_STEP_TARGET_TO_ITEMS;
            }
            if (gBattle->targetSide == 1) {
                TargetGauges_Delete();
            }
            gBattle->blinkSprite = SPRITE_BACK_BUTTON;
            gBattle->blinkFrames = BLINK_FRAMES;
            task->step = MENU_STEP_BLINK;
        } else if (moved == 1) {
            BattleMenus *menus;

            Battle_QueueSound(SOUND_TARGET, 0);
            MENUS->targets[MENUS->pick] = m;
            menus = MENUS;
            if (((Battle *)menus)->targetSide == 1) {
                /* the camera goes to the middle of the columns in the range */
                u8 columns = 0;
                s16 sum = 0;
                s32 middle;

                for (j = 0; j < BATTLE_COLUMNS; j++) {
                    if (menus->targets[menus->pick] & (POSITION_FIRST >> j)) {
                        columns++;
                        sum += sTargetCameraX[j];
                    }
                }
                middle = _s32_div_f(sum, columns);     /* a call, not sum / columns: with that the bytes differ */
                ((Battle *)menus)->cameraSpeedY.w = 0;
                gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w;
                gBattle->cameraSpeedX.h.hi = (s16)middle - gBattleBgScroll.backX.h.hi;
                gBattle->cameraSpeedX.w /= 5;
                gBattle->cameraFrames = 5;
                gBattle->cameraMode = CAMERA_MOVES;
            } else if (gBattle->targetSide == 0) {
                TargetFrame_Clear();
                TargetFrame_Draw(MENUS->targets[MENUS->pick], 0);
            }
        } else if (!(Keys_Held() & KEYS_LEFT_RIGHT)) {
            /* the cross moves the picture; to the sides only where it does not shift the range */
            if (Keys_Held() & KEY_UP) {
                gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w = 0;
                gBattle->cameraSpeedY.h.hi = -2;
                gBattle->cameraFrames = 1;
                gBattle->cameraMode = CAMERA_MOVES;
            } else if (Keys_Held() & KEY_DOWN) {
                gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w = 0;
                gBattle->cameraSpeedY.h.hi = 2;
                gBattle->cameraFrames = 1;
                gBattle->cameraMode = CAMERA_MOVES;
            }
        } else if (gBattle->targetFrameMode == TARGET_RANGE_FIXED && gBattle->targetSide == 1) {
            if (Keys_Held() & KEY_LEFT) {
                gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w = 0;
                gBattle->cameraSpeedX.h.hi = -2;
                gBattle->cameraFrames = 1;
                gBattle->cameraMode = CAMERA_MOVES;
            } else if (Keys_Held() & KEY_RIGHT) {
                gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w = 0;
                gBattle->cameraSpeedX.h.hi = 2;
                gBattle->cameraFrames = 1;
                gBattle->cameraMode = CAMERA_MOVES;
            }
        }
        break;
    }
    case MENU_STEP_LIST_CLOSED:
        gBattle->menuFrames--;
        if (gBattle->menuFrames <= 0) {
            gBattle->menuFrames = 41;
            task->step = MENU_STEP_COMMANDS;
        }
        break;
    case MENU_STEP_TARGET_TO_MOVES:
        targetBackX.w = 0;
        targetBackX.h.hi = 8;
        targetBackY.w = 0;
        QueuedSprite_Move(1, SPRITE_OK_BUTTON, targetBackX, targetBackY, 8, 0);
        QueuedSprite_Move(1, SPRITE_BACK_BUTTON, targetBackX, targetBackY, 10, 2);
        gBattle->cameraMode = CAMERA_SWAYS;
        gBattle->targetFrameFollows = 0;
        if (gBattle->targetSide == 0) {
            Background_SetPrioritiesMain(2, 0, 1, 3);
            BattleSprite_SetAllPriorities(2, BATTLE_SPRITE_MAIN);
            TargetFrame_Clear();
            gBattle->barsAction = BARS_CLOSE;
            gBattle->barsKind = BARS_OWN;
            gBattle->barsStep = 8;
        } else {
            Video_PopTilesMain(0);
            Background_FillMain(0, 0, 0, 64, 32, 0);
        }
        TargetFrame_Pulse(0, task->turnHead);
        BattleVideo_ClearBlendMain();
        gBattle->targetFrameMode = TARGET_RANGE_NONE;
        gBattle->menuFrames = 10;
        task->step = MENU_STEP_MOVES_BACK;
        break;
    case MENU_STEP_MOVES_BACK:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            if (gBattle->menuFrames == 0) {
                movesMenuX.w = 0;
                movesMenuX.h.hi = -8;
                movesMenuY.w = 0;
                CommandMenu_SlideIn(movesMenuX, movesMenuY, 0, 0);
                ShowCursor(sMoveCursorPlaces[MENUS->row].x, sMoveCursorPlaces[MENUS->row].y);
                MENUS->blinkUp = MENUS->blinkDown = 0;
                TurnCard_CreateCurrent(-136, 160);
                movesCardX.w = 0;
                movesCardX.h.hi = 8;
                movesCardY.w = 0;
                TurnCard_MoveCurrent(CARD_MOVE_AND_STAY, movesCardX, movesCardY, 17, 0);
                QueuedSprite_Create(BATTLE_IMAGE_CARD_BACK, -136, 192, 15, 0, SPRITE_CARD_BACK);
                QueuedSprite_Show(SPRITE_CARD_BACK);
                QueuedSprite_Move(0, SPRITE_CARD_BACK, movesCardX, movesCardY, 17, 0);
                QueuedSprite_Create(BATTLE_IMAGE_MOVES_BACK, 108, 256, 15, 0, SPRITE_LIST_BACK);
                QueuedSprite_Show(SPRITE_LIST_BACK);
                QueuedSprite_Create(BATTLE_IMAGE_INFO_BACK, 200, 256, 15, 0, SPRITE_INFO_BACK);
                QueuedSprite_Show(SPRITE_INFO_BACK);
                movesAgainY.w = 0;
                movesAgainY.h.hi = -8;
                movesAgainX.w = 0;
                QueuedSprite_Move(0, SPRITE_LIST_BACK, movesAgainX, movesAgainY, 9, 0);
                QueuedSprite_Move(0, SPRITE_INFO_BACK, movesAgainX, movesAgainY, 9, 0);
                QueuedSprite_SetPriority(SPRITE_LIST_BACK, 1);
                QueuedSprite_SetPriority(SPRITE_INFO_BACK, 1);
                gBattle->menuFrames = 17;
                task->step = MENU_STEP_MOVES;
            }
        }
        break;
    case MENU_STEP_TARGET_DONE:
        if (gBattle->targetSide == 0) {
            TargetFrame_Clear();
        } else {
            Video_PopTilesMain(0);
            Background_FillMain(0, 0, 0, 64, 32, 0);
        }
        gBattle->targetFrameMode = TARGET_RANGE_NONE;
        TargetFrame_Pulse(0, task->turnHead);
        BattleVideo_ClearBlendMain();
        targetDoneX.w = 0;
        targetDoneX.h.hi = 8;
        targetDoneY.w = 0;
        QueuedSprite_Move(1, SPRITE_OK_BUTTON, targetDoneX, targetDoneY, 9, 0);
        QueuedSprite_Move(1, SPRITE_BACK_BUTTON, targetDoneX, targetDoneY, 8, 2);
        gBattle->menuFrames = 10;
        task->step = MENU_STEP_FINISH;
        break;
    case MENU_STEP_PLACE_OPEN:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            if (gBattle->menuFrames == 0) {
                if (gBattle->barsKind != BARS_ENEMIES) {
                    gBattle->barsAction = BARS_OPEN;
                    gBattle->barsKind = BARS_OWN_AND_ENEMIES;
                    gBattle->barsStep = 1;
                    Background_SetPrioritiesMain(0, 1, 2, 3);
                    BattleSprite_SetAllPriorities(3, BATTLE_SPRITE_MAIN);
                    QueuedSprite_Create(BATTLE_IMAGE_BACK, SCREEN_WIDTH, 72, 13, 0, SPRITE_BACK_BUTTON);
                    QueuedSprite_Show(SPRITE_BACK_BUTTON);
                    placeButtonsX.w = 0;
                    placeButtonsX.h.hi = -8;
                    placeButtonsY.w = 0;
                    QueuedSprite_Move(0, SPRITE_BACK_BUTTON, placeButtonsX, placeButtonsY, 8, 0);
                    if (gBattle->ownUnitCount >= 4) {
                        QueuedSprite_Create(BATTLE_IMAGE_RESERVE, SCREEN_WIDTH, 96, 13, 0, SPRITE_RESERVE_BUTTON);
                        QueuedSprite_Show(SPRITE_RESERVE_BUTTON);
                        QueuedSprite_Move(0, SPRITE_RESERVE_BUTTON, placeButtonsX, placeButtonsY, 8, 2);
                    }
                    gBattle->menuFrames = 8;
                } else {
                    gBattle->menuFrames = 1;
                }
                task->step = MENU_STEP_PLACE;
            }
        }
        break;
    case MENU_STEP_PLACE: {
        s32 touch;
        s32 tapped;
        s32 act;
        u8 m;
        s32 button;

        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            if (gBattle->menuFrames > 0) {
                break;
            }
            Battle_GetUnitsByColumn(0, unitsByColumn);
            Battle_FindNeighborBonuses(unitsByColumn);
            NeighborBonuses_Draw(gBattle->formation[0][0]);
        }
        j = 0; /* 1 = another free column was chosen */
        act = j;
        m = MENUS->newPosition;
        button = TouchArea_Check(&sButtonAreas[3], 3) >> 8;
        if (button != TOUCH_NONE) {
            if (button < 2) {
                if (button == 0) {
                    act = PLAYER_GOES_BACK;
                } else if (gBattle->ownUnitCount >= 4) {
                    act = PLAYER_WANTS_RESERVE;
                }
            }
            gBattle->menuTouched = 1;
        }
        touch = TouchArea_Check(sColumnAreas, BATTLE_COLUMNS);
        tapped = touch >> 8;
        if (tapped != TOUCH_NONE) {
            if (MENUS->freePositions & (POSITION_FIRST >> tapped)) {
                MENUS->newPosition = POSITION_FIRST >> tapped;
                act = PLAYER_CONFIRMS;
            }
            gBattle->menuTouched = 1;
        } else if ((touch & 0xFF) != TOUCH_NONE) {
            s32 touched = touch & 0xFF;

            if ((MENUS->freePositions & (POSITION_FIRST >> touched)) && (POSITION_FIRST >> touched) != m) {
                m = POSITION_FIRST >> touched;
                j = 1;
            }
            gBattle->menuTouched = 1;
        }
        if (Keys_Pressed() & (KEY_L | KEY_A)) {
            act = PLAYER_CONFIRMS;
        } else if (Keys_Pressed() & KEY_B) {
            act = PLAYER_GOES_BACK;
        } else if ((Keys_Pressed() & KEY_X) && gBattle->ownUnitCount >= 4) {
            act = PLAYER_WANTS_RESERVE;
        } else if (tapped == TOUCH_NONE && (touch & 0xFF) == TOUCH_NONE) {
            if (Keys_Repeated() & KEY_LEFT) {
                if (!(m & POSITION_FIRST)) {
                    for (;;) {
                        m <<= 1;
                        if (MENUS->freePositions & m) {
                            j = 1;
                            break;
                        }
                        if (m & POSITION_FIRST) {
                            break;
                        }
                    }
                }
            } else if (Keys_Repeated() & KEY_RIGHT) {
                while (!(m & POSITION_LAST)) {
                    m >>= 1;
                    if (MENUS->freePositions & m) {
                        j = 1;
                        break;
                    }
                }
            }
        }
        if (act == PLAYER_CONFIRMS) {
            Battle_QueueSound(SOUND_CONFIRM, 0);
            raiseX.w = 0;
            speedY.h.hi = -3;
            speedY.h.lo = 0;
            BattlePanel_Move(0, unit->slot, raiseX, speedY, 16, 0);
            gBattle->targetPulse = 30;
            task->step = MENU_STEP_PLACE_RAISED;
            NeighborBonuses_Delete();
        } else if (act == PLAYER_GOES_BACK) {
            Battle_QueueSound(SOUND_CANCEL, 0);
            {
                QueuedSprite *button = QueuedSprite_Find(SPRITE_BACK_BUTTON);

                QueuedSprite_SetPos(SPRITE_BACK_BUTTON, button->x.h.hi - 16, button->y.h.hi);
            }
            gBattle->blinkSprite = SPRITE_BACK_BUTTON;
            gBattle->blinkFrames = BLINK_FRAMES;
            task->nextStep = MENU_STEP_PLACE_CLOSE;
            task->step = MENU_STEP_BLINK;
        } else if (act == PLAYER_WANTS_RESERVE) {
            Battle_QueueSound(SOUND_CONFIRM, 0);
            gBattle->firstPick = unit->slot;
            gBattle->secondPick = gBattle->formation[0][3];
            {
                QueuedSprite *button = QueuedSprite_Find(SPRITE_RESERVE_BUTTON);

                QueuedSprite_SetPos(SPRITE_RESERVE_BUTTON, button->x.h.hi - 16, button->y.h.hi);
            }
            {
                Split32 unused1, unused2; /* they only take room on the stack */

                reserveOpenX.w = 0;
                reserveOpenX.h.hi = 8;
                reserveOpenY.w = 0;
                QueuedSprite_Move(1, SPRITE_RESERVE_BUTTON, reserveOpenX, reserveOpenY, 10, BLINK_FRAMES);
                QueuedSprite_Move(1, SPRITE_BACK_BUTTON, reserveOpenX, reserveOpenY, 8, 10);
            }
            gBattle->menuFrames = 9;
            gBattle->blinkSprite = SPRITE_RESERVE_BUTTON;
            gBattle->blinkFrames = BLINK_FRAMES;
            task->nextStep = MENU_STEP_RESERVE_OPEN;
            task->step = MENU_STEP_BLINK;
            NeighborBonuses_Delete();
        } else if (j == 1) {
            Battle_QueueSound(SOUND_CURSOR, 0);
            MENUS->newPosition = m;
        }
        /* the chosen column becomes red */
        memcpy(columnLayer->colors, columnLayer->out[0]->data, PALETTE_ROW * sizeof(u16));
        if (act != PLAYER_WANTS_RESERVE) {
            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (m & (POSITION_FIRST >> i)) {
                    u16 color = (columnLayer->colors + 3)[i].a;
                    u16 green = (color & 0x3E0) >> 5;
                    u16 blue = (color & 0x7C00) >> 10;

                    (columnLayer->colors + 3)[i].a = (blue << 10) | (green << 5) | 30;
                    break;
                }
            }
        }
        Palette_LoadMain(11 * PALETTE_ROW, PALETTE_ROW, columnLayer->colors);
        if (gBattle->targetPulse & BLINK_DOWN) {
            gBattle->targetPulse -= 2;
            if ((gBattle->targetPulse & ~BLINK_DOWN) == 0) {
                gBattle->targetPulse &= ~BLINK_DOWN;
            }
        } else {
            gBattle->targetPulse += 2;
            if (gBattle->targetPulse >= 32) {
                gBattle->targetPulse = BLINK_DOWN | 28;
            }
        }
        break;
    }
    case MENU_STEP_PLACE_RAISED:
        if (BattlePanel_IsStill(unit->slot) == 1) {
            s32 distance;

            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (unit->position & (POSITION_FIRST >> i)) {
                    fromColumn = i;
                    break;
                }
            }
            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (MENUS->newPosition & (POSITION_FIRST >> i)) {
                    toColumn = i;
                    break;
                }
            }
            speedX.h.hi = toColumn < fromColumn ? -4 : 4;
            speedX.h.lo = 0;
            acrossY.w = 0;
            distance = gBattlePanelPlaces[toColumn].x - gBattlePanelPlaces[fromColumn].x;
            if (distance < 0) {
                distance = -distance;
            }
            BattlePanel_Move(0, unit->slot, speedX, acrossY, distance / 4, 0);
            task->step = MENU_STEP_PLACE_ACROSS;
        }
        break;
    case MENU_STEP_PLACE_ACROSS:
        if (BattlePanel_IsStill(unit->slot) == 1) {
            speedY.h.hi = 3;
            speedY.h.lo = 0;
            lowerX.w = 0;
            BattlePanel_Move(0, unit->slot, lowerX, speedY, 16, 0);
            task->step = MENU_STEP_PLACE_LOWERED;
        }
        break;
    case MENU_STEP_PLACE_LOWERED:
        /* the unit stands in the new column: bonuses and order of turns anew; the turn goes on */
        if (BattlePanel_IsStill(unit->slot) == 1) {
            unit->position = MENUS->newPosition;
            Battle_GetUnitsByColumn(0, unitsByColumn);
            Battle_FindNeighborBonuses(unitsByColumn);
            Battle_ApplyNeighborBonuses(0);
            NeighborBonuses_Draw(gBattle->formation[0][0]);
            MENUS->freePositions = POSITION_ALL;
            for (j = 0; j <= FRONT_UNITS - 1; j++) {
                k = gBattle->formation[0][j];
                if (k != NO_UNIT) {
                    BattleUnit *other = &gBattle->units[k];

                    if (other->slot != NO_UNIT) {
                        MENUS->freePositions &= ~other->position;
                    }
                }
            }
            for (j = 0; j < BATTLE_COLUMNS; j++) {
                if (MENUS->freePositions & (POSITION_FIRST >> j)) {
                    MENUS->newPosition = POSITION_FIRST >> j;
                    break;
                }
            }
            for (k = 0; k < 5; k++) {
                oldOrder[k] = gBattle->turns[task->turnHead + k].unit;
            }
            Battle_RecomputeTurns(task);
            for (k = 0; k < 5; k++) {
                if (oldOrder[k] != gBattle->turns[task->turnHead + k].unit) {
                    break;
                }
            }
            if (k < 5) {
                gBattle->cardsChange = CARDS_REBUILD;
                gBattle->cardsStep = 0;
            }
            task->step = MENU_STEP_PLACE_CARDS;
        }
        break;
    case MENU_STEP_PLACE_CARDS:
        if (gBattle->cardsChange == CARDS_STAY) {
            task->step = MENU_STEP_PLACE;
        }
        break;
    case MENU_STEP_RESERVE_OPEN:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        gBattle->barsAction = BARS_CLOSE;
        gBattle->barsKind = BARS_ENEMIES;
        gBattle->barsStep = 8;
        gBattle->menuFrames = 9;
        QueuedSprite_Create(BATTLE_IMAGE_BACK, SCREEN_WIDTH, 48, 13, 0, SPRITE_BACK_BUTTON);
        QueuedSprite_Show(SPRITE_BACK_BUTTON);
        frontButtonX.w = 0;
        frontButtonX.h.hi = -8;
        frontButtonY.w = 0;
        QueuedSprite_Move(0, SPRITE_BACK_BUTTON, frontButtonX, frontButtonY, 8, 0);
        task->step = MENU_STEP_RESERVE_OPEN_BARS;
        /* fallthrough */
    case MENU_STEP_RESERVE_OPEN_BARS:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        gBattle->barsAction = BARS_OPEN;
        gBattle->barsKind = BARS_OWN_AND_RESERVE;
        gBattle->barsStep = 8;
        for (i = 0; i < BATTLE_COLUMNS; i++) {
            if (unit->position & (POSITION_FIRST >> i)) {
                gBattle->pickColumn = i;
                break;
            }
        }
        BattleVideo_SetBlendMain(PLANE_BG0, PLANE_BG1 | PLANE_SPRITES | PLANE_BACK_COLOR, 10, 12);
        gBattle->menuFrames = 9;
        task->step = MENU_STEP_RESERVE_FRONT;
        break;
    case MENU_STEP_RESERVE_FRONT: {
        s32 tries;
        s32 act;
        s32 touch;
        s32 id;

        if (gBattle->menuFrames > 0) {
            BattleUnit *front;

            gBattle->menuFrames--;
            if (gBattle->menuFrames != 0) {
                break;
            }
            front = &gBattle->units[gBattle->firstPick];
            TargetFrame_Clear();
            TargetFrame_Draw(0, front->position);
            /* without a living unit in the reserve the player can only go back */
            for (k = 3; k < 6; k++) {
                id = gBattle->formation[0][k];
                if (id != NO_UNIT && gBattle->units[id].core.hp > 0) {
                    gBattle->secondPick = id;
                    break;
                }
            }
            gBattle->canConfirm = k < 6 ? 1 : 0;
            NeighborBonuses_Draw(gBattle->formation[0][0]);
            break;
        }
        found = 0; /* 1 = another unit was chosen */
        act = found;
        column = gBattle->pickColumn;
        if (gBattle->canConfirm == 1) {
            if ((TouchArea_Check(&sButtonAreas[6], 1) >> 8) != TOUCH_NONE) {
                act = PLAYER_GOES_BACK;
            }
            gBattle->menuTouched = 1;
        }
        touch = TouchArea_Check(gUpperRowAreas, 5);
        i = touch >> 8;
        if (i != TOUCH_NONE) {
            for (k = 0; k < FRONT_UNITS; k++) {
                id = gBattle->formation[0][k];
                if (id != NO_UNIT) {
                    BattleUnit *other = &gBattle->units[id];

                    if (other->slot != NO_UNIT && (other->position & (POSITION_FIRST >> i))) {
                        gBattle->firstPick = id;
                        gBattle->pickColumn = column = i;
                        act = PLAYER_CONFIRMS;
                        break;
                    }
                }
            }
            gBattle->menuTouched = 1;
        } else if ((i = touch & 0xFF) != TOUCH_NONE) {
            for (j = 0; j < FRONT_UNITS; j++) {
                id = gBattle->formation[0][j];
                if (id != NO_UNIT) {
                    BattleUnit *other = &gBattle->units[id];

                    if (other->slot != NO_UNIT && (other->position & (POSITION_FIRST >> i))) {
                        if (gBattle->firstPick != id) {
                            gBattle->firstPick = id;
                            gBattle->pickColumn = column = i;
                            found = 1;
                        }
                        break;
                    }
                }
            }
            gBattle->menuTouched = 1;
        }
        if (Keys_Pressed() & (KEY_L | KEY_A)) {
            if (gBattle->canConfirm == 1) {
                act = PLAYER_CONFIRMS;
            }
        } else if (Keys_Pressed() & KEY_B) {
            act = PLAYER_GOES_BACK;
        } else if ((Keys_Repeated() & KEY_LEFT) || (Keys_Repeated() & KEY_RIGHT)) {
            for (tries = 0; tries < BATTLE_COLUMNS; tries++) {
                s32 n;

                if (Keys_Repeated() & KEY_LEFT) {
                    if (column == 0) {
                        column = BATTLE_COLUMNS;
                    }
                    column--;
                } else if (Keys_Repeated() & KEY_RIGHT) {
                    column++;
                    if (column >= BATTLE_COLUMNS) {
                        column = 0;
                    }
                }
                for (j = 0; j < 5; j++) {
                    for (n = 0; n < FRONT_UNITS; n++) {
                        id = gBattle->formation[0][n];
                        if (id != NO_UNIT) {
                            BattleUnit *other = &gBattle->units[id];
                            if (other->slot != NO_UNIT && (other->position & (POSITION_FIRST >> column))) {
                                gBattle->pickColumn = column;
                                found = 1;
                                gBattle->firstPick = id;
                                break;
                            }
                        }
                    }
                    if (found == 1) {
                        break;
                    }
                }
                if (found == 1) {
                    break;
                }
            }
        }
        if (act == PLAYER_CONFIRMS) {
            Battle_QueueSound(SOUND_CONFIRM, 0);
            TargetFrame_Clear();
            TargetFrame_Draw(0, gBattle->units[gBattle->firstPick].position);
            for (k = 3; k < 6; k++) {
                id = gBattle->formation[0][k];
                if (id != NO_UNIT && (gBattle->units[id].position & 4)) {
                    gBattle->secondPick = id;
                    break;
                }
            }
            task->step = MENU_STEP_RESERVE_BACK_START;
        } else if (act == PLAYER_GOES_BACK) {
            Battle_QueueSound(SOUND_CANCEL, 0);
            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (MENUS->freePositions & (POSITION_FIRST >> i)) {
                    MENUS->newPosition = POSITION_FIRST >> i;
                    break;
                }
            }
            {
                QueuedSprite *button = QueuedSprite_Find(SPRITE_BACK_BUTTON);

                QueuedSprite_SetPos(SPRITE_BACK_BUTTON, button->x.h.hi - 16, button->y.h.hi);
            }
            TargetFrame_Clear();
            frontBackX.w = 0;
            frontBackX.h.hi = 8;
            frontBackY.w = 0;
            QueuedSprite_Move(1, SPRITE_BACK_BUTTON, frontBackX, frontBackY, 10, BLINK_FRAMES);
            gBattle->blinkSprite = SPRITE_BACK_BUTTON;
            gBattle->blinkFrames = BLINK_FRAMES;
            task->nextStep = MENU_STEP_RESERVE_CLOSE;
            task->step = MENU_STEP_BLINK;
            NeighborBonuses_Delete();
            gBattle->menuFrames = 9;
        } else if (found == 1) {
            Battle_QueueSound(SOUND_CURSOR, 0);
            TargetFrame_Clear();
            TargetFrame_Draw(0, gBattle->units[gBattle->firstPick].position);
        }
        break;
    }
    case MENU_STEP_RESERVE_BACK_START:
        TargetFrame_Clear();
        TargetFrame_Draw(gBattle->units[gBattle->secondPick].position, gBattle->units[gBattle->firstPick].position);
        task->step = MENU_STEP_RESERVE_BACK;
        /* fallthrough */
    case MENU_STEP_RESERVE_BACK: {
        s32 touch;
        s32 tapped;
        s32 id;

        /* found: line of the chosen unit in the formation, 3 to 5; counter: 1 = another one was chosen */
        for (k = 3; k < 6; k++) {
            id = gBattle->formation[0][k];
            if (id == gBattle->secondPick) {
                found = k;
                break;
            }
        }
        counter = 0;
        choice = counter;
        if ((TouchArea_Check(&sButtonAreas[6], 1) >> 8) != TOUCH_NONE) {
            choice = PLAYER_GOES_BACK;
            gBattle->menuTouched = 1;
        }
        touch = TouchArea_Check(&gLowerRowAreas[2], 3);
        tapped = touch >> 8;
        if (tapped != TOUCH_NONE) {
            id = gBattle->formation[0][tapped + 3];
            if (id != NO_UNIT) {
                BattleUnit *other = &gBattle->units[id];

                if (other->slot != NO_UNIT && other->core.hp > 0) {
                    gBattle->secondPick = id;
                    choice = PLAYER_CONFIRMS;
                }
            }
            gBattle->menuTouched = 1;
        } else if ((touch & 0xFF) != TOUCH_NONE) {
            s32 touched = touch & 0xFF;

            id = gBattle->formation[0][touched + 3];
            if (id != NO_UNIT) {
                BattleUnit *other = &gBattle->units[id];

                if (other->slot != NO_UNIT && other->core.hp > 0 && gBattle->secondPick != id) {
                    gBattle->secondPick = id;
                    found = touched + 2;
                    counter = 1;
                }
            }
            gBattle->menuTouched = 1;
        }
        if (Keys_Pressed() & (KEY_L | KEY_A)) {
            choice = PLAYER_CONFIRMS;
        } else if (Keys_Pressed() & KEY_B) {
            choice = PLAYER_GOES_BACK;
        } else if (tapped == TOUCH_NONE && (touch & 0xFF) == TOUCH_NONE) {
            if (Keys_Repeated() & KEY_LEFT) {
                for (k = 3; k < 6; k++) {
                    found--;
                    if (found < 3) {
                        found = 5;
                    }
                    id = gBattle->formation[0][found];
                    if (id != NO_UNIT) {
                        BattleUnit *other = &gBattle->units[id];
                        if (other->slot != NO_UNIT && other->core.hp > 0) {
                            gBattle->secondPick = id;
                            counter = 1;
                            break;
                        }
                    }
                }
            } else if (Keys_Repeated() & KEY_RIGHT) {
                for (k = 3; k < 6; k++) {
                    found++;
                    if (found >= 6) {
                        found = 3;
                    }
                    id = gBattle->formation[0][found];
                    if (id != NO_UNIT) {
                        BattleUnit *other = &gBattle->units[id];
                        if (other->slot != NO_UNIT && other->core.hp > 0) {
                            gBattle->secondPick = id;
                            counter = 1;
                            break;
                        }
                    }
                }
            }
        }
        if (choice == PLAYER_CONFIRMS && gBattle->units[gBattle->secondPick].core.hp <= 0 &&
            gBattle->units[gBattle->firstPick].core.hp <= 0) {
            Battle_QueueSound(SOUND_ERROR, 0);
            choice = PLAYER_WAITS;
        }
        if (choice == PLAYER_CONFIRMS) {
            Battle_QueueSound(SOUND_CONFIRM, 0);
            reserveDoneX.w = 0;
            reserveDoneX.h.hi = 8;
            reserveDoneY.w = 0;
            QueuedSprite_Move(1, SPRITE_BACK_BUTTON, reserveDoneX, reserveDoneY, 8, 0);
            TargetFrame_Clear();
            TargetFrame_Draw(gBattle->units[gBattle->secondPick].position, gBattle->units[gBattle->firstPick].position);
            swapRaiseY.w = 0;
            swapRaiseY.h.hi = 4;
            swapRaiseX.w = 0;
            BattlePanel_Move(0, gBattle->firstPick, swapRaiseX, swapRaiseY, 16, 0);
            swapRaiseY.h.hi = -4;
            BattlePanel_Move(0, gBattle->secondPick, swapRaiseX, swapRaiseY, 16, 0);
            task->step = MENU_STEP_RESERVE_ACROSS;
            NeighborBonuses_Delete();
        } else if (choice == PLAYER_GOES_BACK) {
            Battle_QueueSound(SOUND_CANCEL, 0);
            {
                QueuedSprite *button = QueuedSprite_Find(SPRITE_BACK_BUTTON);

                QueuedSprite_SetPos(SPRITE_BACK_BUTTON, button->x.h.hi - 16, button->y.h.hi);
            }
            TargetFrame_Clear();
            TargetFrame_Draw(0, gBattle->units[gBattle->firstPick].position);
            reserveBackX.w = 0;
            reserveBackX.h.hi = 16;
            reserveBackY.w = 0;
            QueuedSprite_Move(0, SPRITE_BACK_BUTTON, reserveBackX, reserveBackY, 1, BLINK_FRAMES);
            gBattle->blinkSprite = SPRITE_BACK_BUTTON;
            gBattle->blinkFrames = BLINK_FRAMES;
            task->nextStep = MENU_STEP_RESERVE_FRONT;
            task->step = MENU_STEP_BLINK;
        } else if (counter == 1) {
            Battle_QueueSound(SOUND_CURSOR, 0);
            TargetFrame_Clear();
            TargetFrame_Draw(gBattle->units[gBattle->secondPick].position, gBattle->units[gBattle->firstPick].position);
        }
        break;
    }
    case MENU_STEP_RESERVE_ACROSS:
        if (BattlePanel_IsStill(gBattle->firstPick) == 1) {
            s32 distance;
            s8 goesOut = gBattle->firstPick;

            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (GetUnit(goesOut)->position & (POSITION_FIRST >> i)) {
                    fromColumn = i;
                    break;
                }
            }
            {
                Battle *battle = gBattle;
                s32 comesIn = battle->secondPick;

                for (j = 0; j < BATTLE_COLUMNS; j++) {
                    if (battle->units[comesIn].position & (POSITION_FIRST >> j)) {
                        toColumn = j;
                        break;
                    }
                }
            }
            if (fromColumn != toColumn) {
                speedX.h.hi = toColumn < fromColumn ? -4 : 4;
                speedX.h.lo = 0;
                swapAcrossY.w = 0;
                distance = gBattlePanelPlaces[toColumn].x - gBattlePanelPlaces[fromColumn].x;
                if (distance < 0) {
                    distance = -distance;
                }
                BattlePanel_Move(0, goesOut, speedX, swapAcrossY, distance / 4, 0);
                speedX.h.hi *= -1;
                distance = gBattlePanelPlaces[toColumn].x - gBattlePanelPlaces[fromColumn].x;
                if (distance < 0) {
                    distance = -distance;
                }
                BattlePanel_Move(0, gBattle->secondPick, speedX, swapAcrossY, distance / 4, 0);
            }
            task->step = MENU_STEP_RESERVE_ASK;
        }
        break;
    case MENU_STEP_RESERVE_ASK:
        if (BattlePanel_IsStill(gBattle->firstPick) == 1) {
            YesNoWindow *yesNo = gBattle->yesNoWindows;
            WindowDesc *src = gYesNoWindowDescs;

            for (j = 0; j < 2; j++) {
                u16 *windowFlags;

                desc.flags = src->flags;
                desc.x = src->x;
                desc.y = src->y;
                desc.graphic = src->graphic;
                desc.graphicX = src->graphicX;
                desc.graphicY = src->graphicY;
                desc.width = src->width;
                desc.height = src->height;
                desc.textFill = src->textFill;
                desc.frameFill = src->frameFill;
                desc.textTiles = src->textTiles;
                desc.frameTiles = src->frameTiles;
                desc.objTiles = src->objTiles;
                desc.callback = src->callback;
                yesNo->window = Window_Open(&desc);
                windowFlags = (u16 *)Window_Get(yesNo->window);
                yesNo++;
                *windowFlags &= ~WINDOW_DRAW;
                src++;
            }
            /* the neighbour bonuses as they would be after the swap */
            Battle_GetUnitsByColumn(0, unitsByColumn);
            for (k = 0; k < BATTLE_COLUMNS; k++) {
                if (unitsByColumn[k] == gBattle->firstPick) {
                    unitsByColumn[k] = gBattle->secondPick;
                    break;
                }
            }
            Battle_FindNeighborBonuses(unitsByColumn);
            NeighborBonuses_Draw(gBattle->secondPick);
            task->step = MENU_STEP_RESERVE_ASK_OPEN;
        }
        break;
    case MENU_STEP_RESERVE_ASK_OPEN: {
        s32 n;
        YesNoWindow *yesNo = (YesNoWindow *)(battle8C + 0x6C00);

        for (n = 0; n < 2; n++) {
            Window *window;

            yesNo->mode = WINDOW_OPENS;
            yesNo->frames = 10;
            window = Window_Get(yesNo->window);
            Window_OpenTilesFromMiddle(window->frame, window->width, window->height, 0, 0);
            Window_Redraw(yesNo++->window);
        }
        task->step = MENU_STEP_RESERVE_ASK_OPENED;
        break;
    }
    case MENU_STEP_RESERVE_ASK_OPENED:
        if (YesNoWindows_Update() != 0) {
            gBattle->yesNoCursor = Cursor_Create(0, 1, YesNoWindows_OnCursor);
            Cursor_AddRect(gYesNoWindowDescs[0].x * 8, gYesNoWindowDescs[0].y * 8, gYesNoWindowDescs[0].width * 8,
                           gYesNoWindowDescs[0].height * 8, 0, gBattle->yesNoCursor);
            Cursor_AddRect(gYesNoWindowDescs[1].x * 8, gYesNoWindowDescs[1].y * 8, gYesNoWindowDescs[1].width * 8,
                           gYesNoWindowDescs[1].height * 8, 0, gBattle->yesNoCursor);
            gBattle->yesNoRow = 1;
            Cursor_Select(gBattle->yesNoRow, gBattle->yesNoCursor);
            Window_DrawFrameGraphic(gBattle->yesNoWindows[1].window, 0, gYesNoGraphicParts[3], 0, 0);
            Window_Redraw(gBattle->yesNoWindows[1].window);
            task->step = MENU_STEP_RESERVE_ANSWER;
            gBattle->yesNoAnswer = 0;
        }
        break;
    case MENU_STEP_RESERVE_ANSWER:
        if (gBattle->yesNoAnswer != 0) {
            YesNoWindow *yesNo;

            Cursor_End(gBattle->yesNoCursor);
            yesNo = gBattle->yesNoWindows;
            for (j = 0; j < 2; j++) {
                Window *window;

                yesNo->mode = WINDOW_CLOSES;
                yesNo->frames = 10;
                window = Window_Get(yesNo->window);
                Window_OpenTilesFromMiddle(window->frame, window->width, window->height, 0, 100);
                Window_Redraw(yesNo++->window);
            }
            task->step = MENU_STEP_RESERVE_ANSWERED;
            if (gBattle->yesNoAnswer == YES_CHOSEN) {
                Battle_QueueSound(SOUND_CONFIRM, 0);
            }
            if (gBattle->yesNoAnswer == NO_CHOSEN) {
                Battle_QueueSound(SOUND_CANCEL, 0);
            }
        }
        break;
    case MENU_STEP_RESERVE_ANSWERED: {
        if (YesNoWindows_Update() != 0) {
            u8 answer;

            Window_Close(gBattle->yesNoWindows[0].window);
            Window_Close(gBattle->yesNoWindows[1].window);
            answer = gBattle->yesNoAnswer;
            if (answer == YES_CHOSEN) {
                key = YES_CHOSEN;
            }
            if (answer == NO_CHOSEN) {
                key = NO_CHOSEN;
            }
            NeighborBonuses_Delete();
            if (key == YES_CHOSEN) {
                /* the two change their lines in the formation and their columns */
                s8 frontLine;

                for (k = 0; k < FRONT_UNITS; k++) {
                    if (gBattle->firstPick == gBattle->formation[0][k]) {
                        frontLine = k;
                        break;
                    }
                }
                for (k = 3; k < 6; k++) {
                    if (gBattle->secondPick == gBattle->formation[0][k]) {
                        s8 comesIn = gBattle->formation[0][k];
                        u8 position;

                        gBattle->formation[0][k] = gBattle->formation[0][frontLine];
                        gBattle->formation[0][frontLine] = comesIn;
                        position = gBattle->units[comesIn].position;
                        gBattle->units[comesIn].position = gBattle->units[gBattle->firstPick].position;
                        gBattle->units[gBattle->firstPick].position = position;
                        break;
                    }
                }
                task->step = MENU_STEP_RESERVE_DONE;
            } else if (key == NO_CHOSEN) {
                s32 distance;
                s8 goesOut = gBattle->firstPick;

                for (i = 0; i < BATTLE_COLUMNS; i++) {
                    if (GetUnit(goesOut)->position & (POSITION_FIRST >> i)) {
                        fromColumn = i;
                        break;
                    }
                }
                {
                    Battle *battle = gBattle;
                    s32 comesIn = battle->secondPick;

                    for (j = 0; j < BATTLE_COLUMNS; j++) {
                        if (battle->units[comesIn].position & (POSITION_FIRST >> j)) {
                            toColumn = j;
                            break;
                        }
                    }
                }
                if (fromColumn != toColumn) {
                    speedX.h.hi = toColumn < fromColumn ? -4 : 4;
                    undoAcrossY.w = 0;
                    speedX.h.lo = 0;
                    speedX.h.hi *= -1;
                    distance = gBattlePanelPlaces[toColumn].x - gBattlePanelPlaces[fromColumn].x;
                    if (distance < 0) {
                        distance = -distance;
                    }
                    BattlePanel_Move(0, goesOut, speedX, undoAcrossY, distance / 4, 12);
                    speedX.h.hi *= -1;
                    distance = gBattlePanelPlaces[toColumn].x - gBattlePanelPlaces[fromColumn].x;
                    if (distance < 0) {
                        distance = -distance;
                    }
                    BattlePanel_Move(0, gBattle->secondPick, speedX, undoAcrossY, distance / 4, 12);
                }
                task->step = MENU_STEP_RESERVE_UNDO_ACROSS;
            }
        }
        break;
    }
    case MENU_STEP_RESERVE_UNDO_ACROSS:
        if (BattlePanel_IsStill(gBattle->firstPick) == 1) {
            undoLowerY.w = 0;
            undoLowerY.h.hi = -4;
            undoLowerX.w = 0;
            BattlePanel_Move(0, gBattle->firstPick, undoLowerX, undoLowerY, 16, 0);
            undoLowerY.h.hi = 4;
            BattlePanel_Move(0, gBattle->secondPick, undoLowerX, undoLowerY, 16, 0);
            task->step = MENU_STEP_RESERVE_UNDONE;
        }
        break;
    case MENU_STEP_RESERVE_UNDONE:
        if (BattlePanel_IsStill(gBattle->firstPick) == 1) {
            TargetFrame_Clear();
            gBattle->menuFrames = 1;
            task->step = MENU_STEP_RESERVE_CLOSE;
        }
        break;
    case MENU_STEP_PLACE_CLOSE: {
        gBattle->barsAction = BARS_CLOSE;
        placeCloseX.w = 0;
        gBattle->barsKind = BARS_OWN_AND_ENEMIES;
        placeCloseX.h.hi = 8;
        placeCloseY.w = 0;
        QueuedSprite_Move(1, SPRITE_BACK_BUTTON, placeCloseX, placeCloseY, 10, 0);
        if (gBattle->ownUnitCount >= 4) {
            QueuedSprite_Move(1, SPRITE_RESERVE_BUTTON, placeCloseX, placeCloseY, 8, 2);
        }
        gBattle->menuFrames = 11;
        NeighborBonuses_Delete();
        task->step = MENU_STEP_PLACE_TO_COMMANDS;
        break;
    }
    case MENU_STEP_PLACE_TO_COMMANDS:
        if (gBattle->menuFrames-- > 0) {
            break;
        }
        BattleVideo_ClearBlendMain();
        placeBackMenuX.w = 0;
        placeBackMenuX.h.hi = -8;
        placeBackMenuY.w = 0;
        CommandMenu_SlideIn(placeBackMenuX, placeBackMenuY, 1, 0);
        Background_SetPrioritiesMain(1, 2, 0, 3);
        BattleSprite_SetAllPriorities(2, BATTLE_SPRITE_MAIN);
        TurnCard_CreateCurrent(-136, 160);
        placeBackCardX.w = 0;
        placeBackCardX.h.hi = 8;
        placeBackCardY.w = 0;
        TurnCard_MoveCurrent(CARD_MOVE_AND_STAY, placeBackCardX, placeBackCardY, 17, 0);
        QueuedSprite_Create(BATTLE_IMAGE_CARD_BACK, -136, 192, 15, 0, SPRITE_CARD_BACK);
        QueuedSprite_Show(SPRITE_CARD_BACK);
        QueuedSprite_Move(0, SPRITE_CARD_BACK, placeBackCardX, placeBackCardY, 17, 0);
        placeBackListY.w = 0;
        placeBackListY.h.hi = -8;
        placeBackListX.w = 0;
        QueuedSprite_Move(0, SPRITE_LIST_BACK, placeBackListX, placeBackListY, 9, 0);
        gBattle->menuFrames = 41;
        task->step = MENU_STEP_COMMANDS;
        break;
    case MENU_STEP_RESERVE_CLOSE:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        gBattle->barsAction = BARS_CLOSE;
        gBattle->barsKind = BARS_OWN_AND_RESERVE;
        placeAgainX.w = 0;
        placeAgainY.w = 0;
        placeAgainX.h.hi = -8;
        QueuedSprite_Create(BATTLE_IMAGE_BACK, SCREEN_WIDTH, 72, 13, 0, SPRITE_BACK_BUTTON);
        QueuedSprite_Show(SPRITE_BACK_BUTTON);
        QueuedSprite_Move(0, SPRITE_BACK_BUTTON, placeAgainX, placeAgainY, 8, 0);
        QueuedSprite_Create(BATTLE_IMAGE_RESERVE, SCREEN_WIDTH, 96, 13, 0, SPRITE_RESERVE_BUTTON);
        QueuedSprite_Show(SPRITE_RESERVE_BUTTON);
        QueuedSprite_Move(0, SPRITE_RESERVE_BUTTON, placeAgainX, placeAgainY, 8, 2);
        BattleVideo_SetBlendMain(PLANE_BG1, PLANE_BG3 | PLANE_SPRITES | PLANE_BACK_COLOR, 16, 8);
        gBattle->menuFrames = 9;
        task->step = MENU_STEP_RESERVE_TO_PLACE;
        break;
    case MENU_STEP_RESERVE_TO_PLACE:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        gBattle->barsAction = BARS_OPEN;
        gBattle->barsKind = BARS_ENEMIES;
        gBattle->barsStep = 0;
        gBattle->menuFrames = 7;
        task->step = MENU_STEP_PLACE_OPEN;
        break;
    case MENU_STEP_RESERVE_DONE: {
        gBattle->barsAction = BARS_CLOSE;
        reserveCloseX.w = 0;
        gBattle->barsKind = BARS_CLOSE_OWN_AND_RESERVE;
        reserveCloseX.h.hi = 8;
        reserveCloseY.w = 0;
        QueuedSprite_Move(1, SPRITE_OK_BUTTON, reserveCloseX, reserveCloseY, 10, 0);
        QueuedSprite_Move(1, SPRITE_BACK_BUTTON, reserveCloseX, reserveCloseY, 8, 2);
        FrontPanels_Hide();
        FrontPanels_Show();
        TargetFrame_Clear();
        gBattle->menuFrames = 16;
        task->step = MENU_STEP_FINISH;
        break;
    }
    case MENU_STEP_ITEMS_OPEN:
        if (gBattle->menuFrames < 0) {
            break;
        }
        if (gBattle->menuFrames == 0) {
            ShowCursor(sItemCursorPlaces[MENUS->row].x, sItemCursorPlaces[MENUS->row].y);
            QueuedSprite_Create(BATTLE_IMAGE_ITEMS_BACK, 0, 263, 15, 0, SPRITE_LIST_BACK);
            QueuedSprite_Show(SPRITE_LIST_BACK);
            QueuedSprite_Create(BATTLE_IMAGE_INFO_BACK, 200, 263, 15, 0, SPRITE_INFO_BACK);
            QueuedSprite_Show(SPRITE_INFO_BACK);
            itemsUpY.w = 0;
            itemsUpY.h.hi = -8;
            itemsUpX.w = 0;
            QueuedSprite_Move(0, SPRITE_LIST_BACK, itemsUpX, itemsUpY, 9, 0);
            QueuedSprite_Move(0, SPRITE_INFO_BACK, itemsUpX, itemsUpY, 9, 0);
            QueuedSprite_SetPriority(SPRITE_LIST_BACK, 1);
            QueuedSprite_SetPriority(SPRITE_INFO_BACK, 1);
            gBattle->menuFrames = 9;
            task->step = MENU_STEP_ITEMS;
        } else {
            gBattle->menuFrames--;
        }
        break;
    case MENU_STEP_ITEMS: {
        s32 cur;
        s32 sel;

        if (gBattle->menuFrames >= 0) {
            if (gBattle->menuFrames == 0) {
                FontWidth *font;

                Background_SetScrollMain(1, 0, 0);
                Background_SetPrioritiesMain(2, 0, 1, 3);
                Background_FillMain(1, 0, 0, 64, 32, 0);
                font = Font_GetMain(FONT_00);
                list.texts = MENUS->lineTexts;
                list.order = MENUS->lineIds;
                list.bg = 1;
                list.width = 19;
                list.tile = 150;
                list.font = font->id;
                list.unreadE = -1;
                list.visible = MENUS->itemLines >= MENU_ROWS ? MENU_ROWS : MENUS->itemLines;
                list.total = MENUS->itemLines;
                list.places = sItemTextPlaces;
                list.flags = 0x80;
                list.first = MENUS->scroll;
    list.lines = &gBattle->texts[TEXT_LINES];
                list.window = 0xFF;
                for (j = 0; j < 8; j++) {
                    list.rowColors[j] = 0;
                }
                MENUS->list = TextList_Create(&list);
                QueuedSprite_Show(SPRITE_CURSOR);
                if (MENUS->itemLines > MENU_ROWS) {
                    QueuedSprite_Create(BATTLE_IMAGE_ARROW_UP, 88, 143, 15, 0, SPRITE_ARROW_UP);
                    QueuedSprite_Create(BATTLE_IMAGE_ARROW_DOWN, 88, 194, 15, 0, SPRITE_ARROW_DOWN);
                }
                if (MENUS->scroll != 0) {
                    QueuedSprite_Show(SPRITE_ARROW_UP);
                } else {
                    QueuedSprite_Hide(SPRITE_ARROW_UP);
                }
                lastScroll = MENUS->itemLines - MENU_ROWS;
                if (lastScroll < 0) {
                    lastScroll = 0;
                }
                if (MENUS->scroll < lastScroll) {
                    QueuedSprite_Show(SPRITE_ARROW_DOWN);
                } else {
                    QueuedSprite_Hide(SPRITE_ARROW_DOWN);
                }
                for (i = 0; i < MENU_ROWS; i++) {
                    QueuedSprite_Create(IMAGE_BAG_ITEM, sItemIconPlaces[i].x, sItemIconPlaces[i].y, 3, 0, i + SPRITE_ITEM_ICONS);
                    if (i + MENUS->scroll < MENUS->itemCount) {
                        QueuedSprite_Show(i + SPRITE_ITEM_ICONS);
                    }
                }
                {
                    BattleItem *item = &gBattle->items[MENUS->line];

                    MoveInfo_ColorItemRange(item->id, unit->position);
                    MoveInfo_DrawItemMain(item->count);
                    FrontPanels_Hide();
                    MoveInfo_ShowItem(item->id);
                }
            }
            gBattle->menuFrames--;
            break;
        }
        choice = PLAYER_WAITS;
        if (!(Keys_Pressed() & (KEY_B | KEY_A))) {
            /* the pen on another command leaves the list and goes to that command */
            touch = TouchArea_Check(sCommandAreas, 9);
            sel = touch & 0xFF;
            if (sel != TOUCH_NONE) {
                if (sel < MENU_COMMANDS && MENUS->command != sel) {
                    choice = PLAYER_GOES_BACK;
                    Battle_QueueSound(SOUND_CURSOR, 0);
                    speedX.h.hi = 16;
                    itemSwitchY.w = 0;
                    speedX.h.lo = 0;
                    QueuedSprite_Move(0, MENUS->command + SPRITE_MENU_COMMANDS, speedX, itemSwitchY, 1, 0);
                    speedX.h.lo = 0;
                    speedX.h.hi = -16;
                    QueuedSprite_Move(0, sel + SPRITE_MENU_COMMANDS, speedX, itemSwitchY, 1, 0);
                    MENUS->command = sel;
                    MENUS->line = MENUS->scroll = MENUS->row = 0;
                }
                gBattle->menuTouched = 1;
            }
        }
        cur = MENUS->line;
        if (!(Keys_Held() & (KEYS_UP_DOWN | KEY_B | KEY_A))) {
            /* the pen chooses a line; put down again on the chosen line it confirms */
            touch = TouchArea_Check(sItemLineAreas, MENU_ROWS);
            if (choice == PLAYER_WAITS) {
                if ((touch >> 8) != TOUCH_NONE) {
                    s32 tapped = touch >> 8;
                    s32 line = MENUS->scroll + tapped;

                    if (gBattle->items[line].id != NO_ITEM) {
                        MENUS->line = line;
                        MENUS->row = tapped;
                        if (cur == MENUS->line) {
                            choice = PLAYER_CONFIRMS;
                        }
                    }
                    gBattle->menuTouched = 1;
                } else if ((touch & 0xFF) != TOUCH_NONE) {
                    s32 line = MENUS->scroll + (touch & 0xFF);

                    if (gBattle->items[line].id != NO_ITEM) {
                        MENUS->line = line;
                        MENUS->row = touch;
                    }
                    gBattle->menuTouched = 1;
                } else {
                    if (MENUS->scroll >= 1 && QueuedSprite_IsCreated(SPRITE_ARROW_UP) == 1 &&
                        Sprite_IsTouchRepeated(SPRITE_ARROW_UP) == 1) {
                        MENUS->scroll--;
                        MENUS->line--;
                    }
                    if (MENUS->scroll < MENUS->itemLines - MENU_ROWS && QueuedSprite_IsCreated(SPRITE_ARROW_DOWN) == 1 &&
                        Sprite_IsTouchRepeated(SPRITE_ARROW_DOWN) == 1) {
                        MENUS->scroll++;
                        if (MENUS->itemLines - MENU_ROWS <= MENUS->scroll) {
                            MENUS->scroll = MENUS->itemLines - MENU_ROWS;
                        }
                        MENUS->line++;
                    }
                }
            }
        }
        if (choice == PLAYER_WAITS) {
            if (Keys_Pressed() & (KEY_L | KEY_A)) {
                choice = PLAYER_CONFIRMS;
            } else if (Keys_Pressed() & KEY_B) {
                choice = PLAYER_GOES_BACK;
            } else if ((touch >> 8) == TOUCH_NONE && (touch & 0xFF) == TOUCH_NONE) {
                key = 0;
                if (Keys_Repeated() & KEY_UP) {
                    key = KEY_UP;
                    MENUS->line--;
                } else if (Keys_Repeated() & KEY_DOWN) {
                    key = KEY_DOWN;
                    MENUS->line++;
                }
            }
        }
        for (;;) {
            if (choice != PLAYER_CONFIRMS) {
                break;
            }
            if (MENUS->line != cur) {
                choice = PLAYER_WAITS;
                continue;
            }
            Battle_QueueSound(SOUND_CONFIRM, 0);
            {
                /* an item always goes to the own side, once, and its range can be shifted */
                MoveRecord *record = Item_GetRecord(gBattle->items[MENUS->line].id);

                for (j = 0; j < 5; j++) {
                    MENUS->targets[j] = 0;
                }
                MENUS->targets[0] = record->t.w.range & POSITION_ALL;
            }
            gBattle->targetFrameMode = TARGET_RANGE_SHIFTS;
            gBattle->targetSide = 0;
            task->step = MENU_STEP_TARGET_OPEN;
            MENUS->picks = 1;
            itemMenuX.w = 0;
            itemMenuX.h.hi = 8;
            itemMenuY.w = 0;
            CommandMenu_SlideOut(itemMenuX, itemMenuY, 2, 6, 2);
            QueuedSprite_Delete(SPRITE_CURSOR);
            itemsDownY.w = 0;
            itemsDownY.h.hi = 8;
            itemsDownX.w = 0;
            QueuedSprite_Move(1, SPRITE_LIST_BACK, itemsDownX, itemsDownY, 9, 0);
            QueuedSprite_Move(1, SPRITE_INFO_BACK, itemsDownX, itemsDownY, 9, 0);
            if (MENUS->itemLines > MENU_ROWS) {
                QueuedSprite_Delete(SPRITE_ARROW_UP);
                QueuedSprite_Delete(SPRITE_ARROW_DOWN);
            }
            for (k = MENU_ROWS - 1; k >= 0; k--) {
                QueuedSprite_Delete(k + SPRITE_ITEM_ICONS);
            }
            TextList_Delete(MENUS->list);
            Background_FillMain(1, 0, 0, 32, 32, 0);
            gBattle->menuFrames = 9;
            goto itemsMoveCursor;
        }
        if (choice == PLAYER_GOES_BACK) {
            Battle_QueueSound(SOUND_CANCEL, 0);
            QueuedSprite_Delete(SPRITE_CURSOR);
            itemsCloseY.w = 0;
            itemsCloseY.h.hi = 8;
            itemsCloseX.w = 0;
            QueuedSprite_Move(1, SPRITE_LIST_BACK, itemsCloseX, itemsCloseY, 9, 0);
            QueuedSprite_Move(1, SPRITE_INFO_BACK, itemsCloseX, itemsCloseY, 9, 0);
            if (MENUS->itemLines > MENU_ROWS) {
                QueuedSprite_Delete(SPRITE_ARROW_UP);
                QueuedSprite_Delete(SPRITE_ARROW_DOWN);
            }
            for (k = MENU_ROWS - 1; k >= 0; k--) {
                QueuedSprite_Delete(k + SPRITE_ITEM_ICONS);
            }
            TextList_Delete(MENUS->list);
            Background_FillMain(1, 0, 0, 64, 32, 0);
            MoveInfo_Hide();
            MoveInfo_ClearMain();
            FrontPanels_Show();
            gBattle->menuFrames = 9;
            task->step = MENU_STEP_ITEMS_CLOSED;
            goto itemsMoveCursor;
        }
        if (MENUS->line != cur) {
            for (j = 0; j < MENU_ROWS; j++) {
                Text_Free((u8 *)gBattle->texts + (j + TEXT_LINES) * TEXT_SIZE);
            }
            if (MENUS->line < 0 || MENUS->itemCount <= MENUS->line) {
                MENUS->line = cur;
            }
            if (MENUS->line != cur) {
                Battle_QueueSound(SOUND_CURSOR, 0);
                if (key == KEY_UP) {
                    if (MENUS->row == 0) {
                        if (MENUS->scroll >= 1) {
                            MENUS->scroll--;
                        }
                    } else if (MENUS->row >= 1) {
                        MENUS->row--;
                    }
                } else if (key == KEY_DOWN) {
                    if (MENUS->row >= 2) {
                        MENUS->scroll++;
                        if (MENUS->itemLines - MENU_ROWS <= MENUS->scroll) {
                            MENUS->scroll = MENUS->itemLines - MENU_ROWS;
                        }
                    } else if (MENUS->row < 2) {
                        MENUS->row++;
                    }
                }
                k = MENUS->row;
                QueuedSprite_SetPos(SPRITE_CURSOR, sItemCursorPlaces[k].x, sItemCursorPlaces[k].y);
                MENUS->blinkUp = 0;
                TextList_SetTop(MENUS->list, MENUS->scroll);
                TextList_Redraw(MENUS->list);
                if (MENUS->scroll != 0) {
                    QueuedSprite_Show(SPRITE_ARROW_UP);
                } else {
                    QueuedSprite_Hide(SPRITE_ARROW_UP);
                }
                lastScroll = MENUS->itemLines - MENU_ROWS;
                if (lastScroll < 0) {
                    lastScroll = 0;
                }
                if (MENUS->scroll < lastScroll) {
                    QueuedSprite_Show(SPRITE_ARROW_DOWN);
                } else {
                    QueuedSprite_Hide(SPRITE_ARROW_DOWN);
                }
                for (k = 0; k < MENU_ROWS; k++) {
                    if (k + MENUS->scroll < MENUS->itemCount) {
                        QueuedSprite_Show(k + SPRITE_ITEM_ICONS);
                    } else {
                        QueuedSprite_Hide(k + SPRITE_ITEM_ICONS);
                    }
                }
                {
                    BattleItem *item = &gBattle->items[MENUS->line];

                    MoveInfo_ColorItemRange(item->id, unit->position);
                    MoveInfo_DrawItemMain(item->count);
                    MoveInfo_ShowItem(item->id);
                }
            }
        }
        QueuedSprite_Show(SPRITE_CURSOR);
    itemsMoveCursor: {
            if (MENUS->blinkUp & BLINK_DOWN) {
                MENUS->blinkUp--;
                itemCursorX.w = -PIXEL / 4;
                if ((MENUS->blinkUp & ~BLINK_DOWN) == 0) {
                    MENUS->blinkUp &= ~BLINK_DOWN;
                }
            } else {
                MENUS->blinkUp++;
                itemCursorX.w = PIXEL / 4;
                if (MENUS->blinkUp > 15) {
                    MENUS->blinkUp |= BLINK_DOWN;
                }
            }
            itemCursorY.w = 0;
            QueuedSprite_Move(0, SPRITE_CURSOR, itemCursorX, itemCursorY, 1, 0);
            if (MENUS->blinkDown & BLINK_DOWN) {
                MENUS->blinkDown--;
                itemArrowY.w = PIXEL / 4;
                if ((MENUS->blinkDown & ~BLINK_DOWN) == 0) {
                    MENUS->blinkDown &= ~BLINK_DOWN;
                }
            } else {
                MENUS->blinkDown++;
                itemArrowY.w = -PIXEL / 4;
                if (MENUS->blinkDown > 15) {
                    MENUS->blinkDown |= BLINK_DOWN;
                }
            }
            itemArrowX.w = 0;
            QueuedSprite_Move(0, SPRITE_ARROW_UP, itemArrowX, itemArrowY, 1, 0);
            itemArrowY.w *= -1;
            QueuedSprite_Move(0, SPRITE_ARROW_DOWN, itemArrowX, itemArrowY, 1, 0);
        }
        break;
    }
    case MENU_STEP_TARGET_TO_ITEMS:
        itemBackX.w = 0;
        itemBackX.h.hi = 8;
        itemBackY.w = 0;
        QueuedSprite_Move(1, SPRITE_OK_BUTTON, itemBackX, itemBackY, 8, 0);
        QueuedSprite_Move(1, SPRITE_BACK_BUTTON, itemBackX, itemBackY, 10, 2);
        gBattle->cameraMode = CAMERA_SWAYS;
        gBattle->targetFrameFollows = 0;
        BattleSprite_SetAllPriorities(2, BATTLE_SPRITE_MAIN);
        TargetFrame_Clear();
        gBattle->barsAction = BARS_CLOSE;
        gBattle->barsKind = BARS_OWN;
        gBattle->barsStep = 8;
        TargetFrame_Pulse(0, task->turnHead);
        BattleVideo_ClearBlendMain();
        gBattle->targetFrameMode = TARGET_RANGE_NONE;
        gBattle->menuFrames = 13;
        task->step = MENU_STEP_ITEMS_BACK;
        break;
    case MENU_STEP_ITEMS_BACK:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        itemsMenuX.w = 0;
        itemsMenuX.h.hi = -8;
        itemsMenuY.w = 0;
        CommandMenu_SlideIn(itemsMenuX, itemsMenuY, 2, 2);
        ShowCursor(sItemCursorPlaces[MENUS->row].x, sItemCursorPlaces[MENUS->row].y);
        MENUS->blinkUp = MENUS->blinkDown = 0;
        QueuedSprite_Create(BATTLE_IMAGE_ITEMS_BACK, 0, 263, 15, 0, SPRITE_LIST_BACK);
        QueuedSprite_Show(SPRITE_LIST_BACK);
        QueuedSprite_Create(BATTLE_IMAGE_INFO_BACK, 200, 263, 15, 0, SPRITE_INFO_BACK);
        QueuedSprite_Show(SPRITE_INFO_BACK);
        itemsAgainY.w = 0;
        itemsAgainY.h.hi = -8;
        itemsAgainX.w = 0;
        QueuedSprite_Move(0, SPRITE_LIST_BACK, itemsAgainX, itemsAgainY, 9, 8);
        QueuedSprite_Move(0, SPRITE_INFO_BACK, itemsAgainX, itemsAgainY, 9, 8);
        QueuedSprite_SetPriority(SPRITE_LIST_BACK, 1);
        QueuedSprite_SetPriority(SPRITE_INFO_BACK, 1);
        gBattle->menuFrames = 19;
        task->step = MENU_STEP_ITEMS;
        break;
    case MENU_STEP_ITEMS_CLOSED:
        if (gBattle->menuFrames < 0) {
            break;
        }
        if (gBattle->menuFrames == 0) {
            TurnCard_CreateCurrent(-136, 160);
            itemsBackCardX.w = 0;
            itemsBackCardX.h.hi = 8;
            itemsBackCardY.w = 0;
            TurnCard_MoveCurrent(CARD_MOVE_AND_STAY, itemsBackCardX, itemsBackCardY, 17, 0);
            QueuedSprite_Create(BATTLE_IMAGE_CARD_BACK, -136, 192, 15, 0, SPRITE_CARD_BACK);
            QueuedSprite_Show(SPRITE_CARD_BACK);
            QueuedSprite_Move(0, SPRITE_CARD_BACK, itemsBackCardX, itemsBackCardY, 17, 0);
            gBattle->menuFrames = 17;
            task->step = MENU_STEP_LIST_CLOSED;
        } else {
            gBattle->menuFrames--;
        }
        break;
    case MENU_STEP_FLEE:
        if (gBattle->menuFrames <= 0) {
            task->step = MENU_STEP_FINISH;
        } else {
            gBattle->menuFrames--;
        }
        break;
    case MENU_STEP_GUARD_OPEN:
        gBattle->cameraMode = CAMERA_SWAYS;
        gBattle->targetFrameFollows = 0;
        gBattle->targetFrameMode = TARGET_RANGE_SHIFTS;
        gBattle->targetSide = 0;
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            if (gBattle->menuFrames == 0) {
                u8 m;

                guardButtonsX.w = 0;
                guardButtonsY.w = 0;
                guardButtonsX.h.hi = -8;
                QueuedSprite_Create(BATTLE_IMAGE_OK, SCREEN_WIDTH, 24, 13, 0, SPRITE_OK_BUTTON);
                QueuedSprite_Show(SPRITE_OK_BUTTON);
                QueuedSprite_Move(0, SPRITE_OK_BUTTON, guardButtonsX, guardButtonsY, 8, 0);
                QueuedSprite_Create(BATTLE_IMAGE_BACK, SCREEN_WIDTH, 48, 13, 0, SPRITE_BACK_BUTTON);
                QueuedSprite_Show(SPRITE_BACK_BUTTON);
                QueuedSprite_Move(0, SPRITE_BACK_BUTTON, guardButtonsX, guardButtonsY, 8, 2);
                gBattle->menuFrames = 8;
                Background_SetPrioritiesMain(0, 1, 2, 3);
                BattleSprite_SetAllPriorities(3, BATTLE_SPRITE_MAIN);
                BattleVideo_SetBlendMain(PLANE_BG0, PLANE_BG1 | PLANE_SPRITES | PLANE_BACK_COLOR, 10, 12);
                gBattle->barsAction = BARS_OPEN;
                gBattle->barsKind = BARS_OWN;
                gBattle->barsStep = 1;
                gBattle->menuFrames = 8;
                task->step = MENU_STEP_GUARD;
                /* targets[0]: the chosen column, at first the own one; targets[1]: what can be chosen, the own column
                   and its neighbours */
                MENUS->targets[0] = m = gBattle->units[unit->slot].position;
                if (m == POSITION_LAST) {
                    MENUS->targets[1] = 1 | 2;
                } else if (m == 2) {
                    MENUS->targets[1] = 1 | 2 | 4;
                } else if (m == 4) {
                    MENUS->targets[1] = 2 | 4 | 8;
                } else if (m == 8) {
                    MENUS->targets[1] = 4 | 8 | POSITION_FIRST;
                } else if (m == POSITION_FIRST) {
                    MENUS->targets[1] = 8 | POSITION_FIRST;
                }
                gBattle->menuFrames = 10;
            }
        }
        break;
    case MENU_STEP_GUARD: {
        u8 m;

        m = MENUS->targets[0];
        prev = 0; /* here: 1 = the column has changed */
        if (gBattle->menuFrames == 0) {
            s32 touch = TouchArea_Check(sColumnAreas, BATTLE_COLUMNS);
            s32 touched = touch & 0xFF;

            counter = prev;
            if (touched != TOUCH_NONE) {
                if (!(m & (POSITION_FIRST >> touched))) {
                    for (k = 0; k < BATTLE_COLUMNS; k++) {
                        if (m & (POSITION_FIRST >> k)) {
                            picked = k;
                            break;
                        }
                    }
                    do {
                        if (touched < picked) {
                            m <<= 1;
                        } else if (picked < touched) {
                            m >>= 1;
                        }
                    } while (!(m & (0x10L >> touched))); /* as in MENU_STEP_TARGET */
                    prev = 1;
                    if (!(MENUS->targets[1] & (POSITION_FIRST >> touched))) {
                        prev = 0;
                    }
                }
                gBattle->menuTouched = 1;
                counter++;
            }
            if (counter == 0) {
                if (Keys_Repeated() & KEY_LEFT) {
                    if (!(m & POSITION_FIRST)) {
                        m <<= 1;
                        prev = 1;
                        if (!(MENUS->targets[1] & m)) {
                            m >>= 1;
                            prev = 0;
                        }
                    }
                    counter++;
                } else if (Keys_Repeated() & KEY_RIGHT) {
                    if (!(m & POSITION_LAST)) {
                        m >>= 1;
                        prev = 1;
                        if (!(MENUS->targets[1] & m)) {
                            m <<= 1;
                            prev = 0;
                        }
                    }
                    counter++;
                }
            }
            picked = PLAYER_WAITS;
            if (counter == 0) {
                touch = TouchArea_Check(sButtonAreas, 3);
                if ((touch >> 8) != TOUCH_NONE) {
                    if ((touch >> 8) < 2) {
                        picked = (touch >> 8) == 0 ? PLAYER_CONFIRMS : PLAYER_GOES_BACK;
                    }
                    gBattle->menuTouched = 1;
                }
                if ((touch & 0xFF) != TOUCH_NONE) {
                    gBattle->menuTouched = 1;
                }
                if (Keys_Pressed() & (KEY_L | KEY_A)) {
                    picked = PLAYER_CONFIRMS;
                } else if (Keys_Pressed() & KEY_B) {
                    picked = PLAYER_GOES_BACK;
                }
            }
        }
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            picked = PLAYER_WAITS;
            if (gBattle->menuFrames == 0) {
                TargetFrame_Draw(MENUS->targets[0], picked);
            }
        }
        if (picked == PLAYER_CONFIRMS) {
            /* only a column with a living own unit can be guarded */
            found = 0;
            fromColumn = MENUS->targets[0] & MENUS->targets[1];
            for (k = 0; k < FRONT_UNITS; k++) {
                s32 id = gBattle->formation[0][k];

                if (id != NO_UNIT) {
                    BattleUnit *other = &gBattle->units[id];

                    if (other->slot != NO_UNIT && (other->position & fromColumn) && other->core.hp != 0) {
                        found = 1;
                        break;
                    }
                }
            }
            if (found != 1) {
                break;
            }
            gBattle->cmd.guardPositions = fromColumn;
            task->nextStep = MENU_STEP_GUARD_DONE;
            TargetFrame_Clear();
            Battle_QueueSound(SOUND_CONFIRM, 0);
            Battle_CloseMessage();
            {
                QueuedSprite *button = QueuedSprite_Find(SPRITE_OK_BUTTON);

                QueuedSprite_SetPos(SPRITE_OK_BUTTON, button->x.h.hi - 16, button->y.h.hi);
            }
            gBattle->blinkSprite = SPRITE_OK_BUTTON;
            gBattle->blinkFrames = BLINK_FRAMES;
            task->step = MENU_STEP_BLINK;
        } else if (picked == PLAYER_GOES_BACK) {
            Battle_QueueSound(SOUND_CANCEL, 0);
            TargetFrame_Clear();
            {
                QueuedSprite *button = QueuedSprite_Find(SPRITE_BACK_BUTTON);

                QueuedSprite_SetPos(SPRITE_BACK_BUTTON, button->x.h.hi - 16, button->y.h.hi);
            }
            gBattle->targetFrameMode = TARGET_RANGE_NONE;
            TargetFrame_Pulse(0, task->turnHead);
            task->nextStep = MENU_STEP_GUARD_CLOSE;
            gBattle->blinkSprite = SPRITE_BACK_BUTTON;
            gBattle->blinkFrames = BLINK_FRAMES;
            task->step = MENU_STEP_BLINK;
        } else if (prev == 1) {
            Battle_QueueSound(SOUND_TARGET, 0);
            MENUS->targets[0] = m;
            TargetFrame_Clear();
            TargetFrame_Draw(MENUS->targets[0], 0);
        }
        break;
    }
    case MENU_STEP_GUARD_CLOSE: {
        gBattle->barsAction = BARS_CLOSE;
        guardCloseX.w = 0;
        gBattle->barsKind = BARS_OWN;
        gBattle->barsStep = 8;
        guardCloseX.h.hi = 8;
        guardCloseY.w = 0;
        QueuedSprite_Move(1, SPRITE_OK_BUTTON, guardCloseX, guardCloseY, 8, 0);
        QueuedSprite_Move(1, SPRITE_BACK_BUTTON, guardCloseX, guardCloseY, 10, 2);
        gBattle->menuFrames = 11;
        task->step = MENU_STEP_GUARD_TO_COMMANDS;
        break;
    }
    case MENU_STEP_GUARD_TO_COMMANDS:
        if (gBattle->menuFrames-- > 0) {
            break;
        }
        BattleVideo_ClearBlendMain();
        guardBackMenuX.w = 0;
        guardBackMenuX.h.hi = -8;
        guardBackMenuY.w = 0;
        CommandMenu_SlideIn(guardBackMenuX, guardBackMenuY, 3, 0);
        Background_SetPrioritiesMain(1, 2, 0, 3);
        BattleSprite_SetAllPriorities(2, BATTLE_SPRITE_MAIN);
        TurnCard_CreateCurrent(-136, 160);
        guardBackCardX.w = 0;
        guardBackCardX.h.hi = 8;
        guardBackCardY.w = 0;
        TurnCard_MoveCurrent(CARD_MOVE_AND_STAY, guardBackCardX, guardBackCardY, 17, 0);
        QueuedSprite_Create(BATTLE_IMAGE_CARD_BACK, -136, 192, 15, 0, SPRITE_CARD_BACK);
        QueuedSprite_Show(SPRITE_CARD_BACK);
        QueuedSprite_Move(0, SPRITE_CARD_BACK, guardBackCardX, guardBackCardY, 17, 0);
        guardBackListY.w = 0;
        guardBackListY.h.hi = -8;
        guardBackListX.w = 0;
        QueuedSprite_Move(0, SPRITE_LIST_BACK, guardBackListX, guardBackListY, 9, 0);
        gBattle->menuFrames = 41;
        task->step = MENU_STEP_COMMANDS;
        break;
    case MENU_STEP_GUARD_DONE: {
        gBattle->barsAction = BARS_CLOSE;
        guardDoneX.w = 0;
        gBattle->barsKind = BARS_OWN;
        gBattle->barsStep = 8;
        guardDoneX.h.hi = 8;
        guardDoneY.w = 0;
        QueuedSprite_Move(1, SPRITE_OK_BUTTON, guardDoneX, guardDoneY, 8, 0);
        QueuedSprite_Move(1, SPRITE_BACK_BUTTON, guardDoneX, guardDoneY, 10, 2);
        gBattle->menuFrames = 11;
        task->step = MENU_STEP_GUARD_FINISH;
        break;
    }
    case MENU_STEP_GUARD_FINISH:
        if (gBattle->menuFrames-- > 0) {
            break;
        }
        if (gBattle->targetSide == 0) {
            TargetFrame_Clear();
        } else {
            Video_PopTilesMain(0);
            Background_FillMain(0, 0, 0, 64, 32, 0);
        }
        gBattle->targetFrameMode = TARGET_RANGE_NONE;
        TargetFrame_Pulse(0, task->turnHead);
        BattleVideo_ClearBlendMain();
        guardEndX.w = 0;
        guardEndX.h.hi = 8;
        guardEndY.w = 0;
        QueuedSprite_Move(1, SPRITE_OK_BUTTON, guardEndX, guardEndY, 9, 0);
        QueuedSprite_Move(1, SPRITE_BACK_BUTTON, guardEndX, guardEndY, 8, 2);
        TurnCard_DeleteCurrent();
        gBattle->menuFrames = 10;
        task->step = MENU_STEP_FINISH;
        break;
    case MENU_STEP_BLINK:
        /* the chosen button blinks, then nextStep follows */
        if (gBattle->blinkFrames != 0) {
            gBattle->blinkFrames--;
            if (gBattle->blinkFrames % 3 == 0) {
                gBattle->blinkCount++;
                QueuedSprite_SetPalette(gBattle->blinkSprite, 14, 0);
                if (gBattle->blinkCount & 1) {
                    Palette_SetBrightnessMain(BLINK_COLORS, PALETTE_ROW, 15);
                } else {
                    Palette_SetBrightnessMain(BLINK_COLORS, PALETTE_ROW, 0);
                }
                Palette_MarkChangedMain();
            }
            if (gBattle->blinkFrames == 0) {
                QueuedSprite_SetPalette(gBattle->blinkSprite, 13, 0);
                task->step = task->nextStep;
            }
        }
        break;
    case MENU_STEP_FINISH: {
        BattleCmd *cmd;
        s32 will;
        s32 move;

        gBattle->menuFrames--;
        if (gBattle->menuFrames > 0) {
            break;
        }
        if (gBattle->ownUnitCount >= 4) {
            Graphic_Release(0);
        }
        cmd = &gBattle->cmd;
        switch (MENUS->command) {
        case MENU_ATTACK:
        case MENU_ITEM:
            cmd->unit = gBattle->turns[task->turnHead].unit;
            will = Battle_CheckWild(gBattle, gBattle->turns[task->turnHead].unit);
            if (will == COMMAND_WILD) {
                cmd->unit = gBattle->turns[task->turnHead].unit;
                cmd->move = will;
            } else if ((will = Battle_CheckDisobey(gBattle, gBattle->turns[task->turnHead].unit)) == 0) {
                if (MENUS->command == MENU_ATTACK) {
                    move = core->moves[MENUS->line].id;
                } else {
                    move = gBattle->items[MENUS->line].id | COMMAND_ITEM;
                }
                cmd->move = move;
                for (i = 0; i < 5; i++) {
                    cmd->targets[i] = MENUS->targets[i];
                    if (cmd->targets[i] != 0 && gBattle->targetSide == 0) {
                        cmd->targets[i] |= TARGET_OWN_SIDE;
                    }
                }
            } else {
                cmd->unit = gBattle->turns[task->turnHead].unit;
                cmd->move = will;
            }
            MoveInfo_Hide();
            break;
        case MENU_FLEE: {
            BOOL alone;

            cmd->unit = gBattle->turns[task->turnHead].unit;
            alone = !(BattleSetup_GetFlags() & BATTLE_FLAG_LINK);
            if (alone) {
                cmd->move = COMMAND_FLEE;
            } else {
                cmd->move = COMMAND_SURRENDER;
            }
            break;
        }
        case MENU_GUARD:
            cmd->unit = gBattle->turns[task->turnHead].unit;
            cmd->move = COMMAND_GUARD;
            break;
        }
        for (i = SPRITE_MENU_TITLE; i <= SPRITE_BACK_BUTTON; i++) {
            QueuedSprite_Delete(i);
        }
        gBattle->targetFrameFollows = 0;
        gBattle->targetFrameMode = TARGET_RANGE_NONE;
        if (MENUS->command != MENU_PLACE) {
            BOOL alone = !(BattleSetup_GetFlags() & BATTLE_FLAG_LINK);

            if (alone) {
                task->state = BATTLE_STATE_RESOLVE;
            } else {
                /* menuFieldsB[0] is MENUS->ownPositions: the partner gets the columns taken since the menu opened */
                Battle *battle = gBattle;
                u8 taken = 0;

                for (i = 0; i < FRONT_UNITS; i++) {
                    if (gBattle->formation[0][i] != NO_UNIT) {
                        taken |= gBattle->units[gBattle->formation[0][i]].position;
                    }
                }
                if (taken != battle->menuFieldsB[0]) {
                    cmd->newPositions[0] = ~battle->menuFieldsB[0] & taken;
                }
                task->toSend = LINK_SEND_COMMAND;
                task->state = BATTLE_STATE_SEND_COMMAND;
            }
        } else {
            /* a swap with the reserve was the whole turn */
            task->state = BATTLE_STATE_NEXT_TURN;
            task->step = 0;
            Background_SetPrioritiesMain(1, 2, 0, 3);
            BattleSprite_SetAllPriorities(2, BATTLE_SPRITE_MAIN);
        }
        FrontPanels_Show();
        break;
    }
    }

afterStep:
    if (task->step == MENU_STEP_TARGET_OPEN || task->step == MENU_STEP_TARGET || task->step == MENU_STEP_GUARD_OPEN ||
        task->step == MENU_STEP_GUARD) {
        TargetFrame_Pulse(MENUS->targets[MENUS->pick], task->turnHead);
    }
    if (gBattle->menuTouched == 1) {
        BattleBg_DisableTouch();
        gBattle->menuTouched = 2;
    } else if (gBattle->menuTouched == 2) {
        BattleBg_EnableTouch();
        gBattle->menuTouched = 0;
    }
}

/* 0x02239878: the picture of a move's range, five fields for the five columns: gets the colours for both screens ready (layers 7 and
   8). Orange = is hit, and the player can shift the range; blue = is hit, the range is fixed; grey = is not hit.
   The order of the locals decides the registers. */
void MoveInfo_ColorRange(u16 move) {
    s32 i;
    MoveRecord *record;
    BattleLayer *mainLayer;
    BattleLayer *subLayer;
    s32 mask;

    record = Move_GetRecord(move);
    mask = record->t.w.range & POSITION_ALL;
    mainLayer = &gBattle->layers[7];
    subLayer = &gBattle->layers[8];
    for (i = 0; i < BATTLE_COLUMNS; i++) {
        if (mask & (POSITION_FIRST >> i)) {
            if (!record->t.b.fixed) {
                mainLayer->colors[i].a = subLayer->colors[i].a = RANGE_ORANGE;
                mainLayer->colors[i].b = subLayer->colors[i].b = RANGE_DARK_ORANGE;
            } else {
                mainLayer->colors[i].a = subLayer->colors[i].a = RANGE_BLUE;
                mainLayer->colors[i].b = subLayer->colors[i].b = RANGE_DARK_BLUE;
            }
        } else {
            mainLayer->colors[i].a = subLayer->colors[i].a = RANGE_DARK_GREY;
            mainLayer->colors[i].b = subLayer->colors[i].b = RANGE_GREY;
        }
    }
}

/* 0x0223995C: beside the move menu on the main screen: MP cost, power (a dash for moves without one, see MoveRecord.effectType) and
   the picture of the range, whose colours MoveInfo_ColorRange has set */
void MoveInfo_DrawMain(u16 move) {
    static TextTemplate sMoveInfoMainTexts[2] = {
        { 27, 20, 136, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 27, 18, 136, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    ScreenCopy copy;
    u16 number[10];
    u16 pal[PALETTE_ROW];
    MoveRecord *record;
    BattleLayer *bg;
    BattleText *text;
    TextTemplate *place;
    s32 i;

    Background_FillMain(1, 26, 16, 5, 6, 0);
    for (i = TEXT_INFO_MAIN; i <= TEXT_INFO_MAIN + 1; i++) {
        Text_Free(&gBattle->texts[i]);
    }
    record = Move_GetRecord(move);
    TextFile_OpenAndLoad(0);
    QueuedSprite_Create(BATTLE_IMAGE_LABEL_LOWER, 202, 177, 3, 0, SPRITE_INFO_LABELS);
    QueuedSprite_Show(SPRITE_INFO_LABELS);
    text = &gBattle->texts[TEXT_INFO_MAIN];
    Battle_CopyTextTemplate(sMoveInfoMainTexts, text);
    Text_Init(text);
    Text_FromNumber(record->mpCost, 3, number, 0);
    Text_Draw(text, number, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(sMoveInfoMainTexts[0].x, sMoveInfoMainTexts[0].y, text);
    QueuedSprite_Create(BATTLE_IMAGE_LABEL_UPPER, 202, 160, 3, 0, SPRITE_INFO_LABELS + 1);
    QueuedSprite_Show(SPRITE_INFO_LABELS + 1);
    text = &gBattle->texts[TEXT_INFO_MAIN + 1];
    place = &sMoveInfoMainTexts[1];
    Battle_CopyTextTemplate(place, text);
    Text_Init(text);
    if (record->effectType != 0 && record->effectType <= MOVE_EFFECT_RESIST_OWN) {
        Text_FromNumber(record->value, 3, number, 0);
        Text_Draw(text, number, 0, TEXT_NO_LIMIT);
    } else {
        Text_Draw(text, TextFile_GetText(TEXT_NO_POWER), 0, TEXT_NO_LIMIT);
    }
    Text_ShowOnBackground(place->x, place->y, text);
    bg = &gBattle->layers[7];
    __memcpy(pal, bg->out[0]->data, RANGE_FIRST_COLOR * sizeof(u16));
    __memcpy(&pal[RANGE_FIRST_COLOR], bg->colors, (PALETTE_ROW - RANGE_FIRST_COLOR) * sizeof(u16));
    Palette_LoadMain(15 * PALETTE_ROW, PALETTE_ROW, pal);
    copy.bg = 1;
    copy.firstTile = bg->tile;
    copy.palette = 15;
    copy.x = 26;
    copy.y = 16;
    copy.srcX = copy.srcY = 0;
    copy.width = 4;
    copy.height = 2;
    copy.src = &bg->out[2]->data;
    copy.srcWidth = bg->out[2]->width / 8;
    copy.srcHeight = bg->out[2]->height / 8;
    Background_CopyScreenMain(&copy);
}

/* 0x02239C28: the same as MoveInfo_ColorRange for an item; its record has the range at the same place as that of a move. The callers
   hand over the position of the unit, which is not used */
void MoveInfo_ColorItemRange(u16 item, u8 unused) {
    BattleLayer *mainLayer = &gBattle->layers[7];
    BattleLayer *subLayer = &gBattle->layers[8];
    s32 i;
    MoveRecord *record = Item_GetRecord(item);
    s32 mask = record->t.w.range & POSITION_ALL;

    for (i = 0; i < BATTLE_COLUMNS; i++) {
        if (mask & (POSITION_FIRST >> i)) {
            if (!record->t.b.fixed) {
                mainLayer->colors[i].a = subLayer->colors[i].a = RANGE_ORANGE;
                mainLayer->colors[i].b = subLayer->colors[i].b = RANGE_DARK_ORANGE;
            } else {
                mainLayer->colors[i].a = subLayer->colors[i].a = RANGE_BLUE;
                mainLayer->colors[i].b = subLayer->colors[i].b = RANGE_DARK_BLUE;
            }
        } else {
            mainLayer->colors[i].a = subLayer->colors[i].a = RANGE_DARK_GREY;
            mainLayer->colors[i].b = subLayer->colors[i].b = RANGE_GREY;
        }
    }
}

/* 0x02239D0C: beside the item menu on the main screen: the word "Stock" with the number of items left, and the picture of the range */
void MoveInfo_DrawItemMain(u16 count) {
    static TextTemplate sItemInfoMainTexts[2] = {
        { 27, 19, 128, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 28, 21, 128, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    ScreenCopy copy;
    u16 number[10];
    u16 pal[PALETTE_ROW];
    Battle *battle;
    BattleLayer *bg;
    BattleText *text;
    TextTemplate *place;
    s32 i;

    Background_FillMain(1, 27, 16, 4, 6, 0);
    for (i = TEXT_INFO_MAIN; i <= TEXT_INFO_MAIN + 1; i++) {
        Text_Free(&gBattle->texts[i]);
    }
    TextFile_OpenAndLoad(0);
    text = &gBattle->texts[TEXT_INFO_MAIN];
    Battle_CopyTextTemplate(sItemInfoMainTexts, text);
    Text_Init(text);
    Text_Draw(text, TextFile_GetText(TEXT_STOCK), 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(sItemInfoMainTexts[0].x, sItemInfoMainTexts[0].y, text);
    text = &gBattle->texts[TEXT_INFO_MAIN + 1];
    place = &sItemInfoMainTexts[1];
    Battle_CopyTextTemplate(place, text);
    Text_Init(text);
    number[0] = 0x51;
    Text_FromNumber(count, 2, &number[1], 0);
    Text_Draw(text, number, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(place->x, place->y, text);
    bg = &gBattle->layers[7];
    __memcpy(pal, bg->out[0]->data, RANGE_FIRST_COLOR * sizeof(u16));
    __memcpy(&pal[RANGE_FIRST_COLOR], bg->colors, (PALETTE_ROW - RANGE_FIRST_COLOR) * sizeof(u16));
    Palette_LoadMain(15 * PALETTE_ROW, PALETTE_ROW, pal);
    copy.bg = 1;
    copy.firstTile = bg->tile;
    copy.palette = 15;
    copy.x = 26;
    copy.y = 17;
    copy.srcX = copy.srcY = 0;
    copy.width = 4;
    copy.height = 2;
    copy.src = &bg->out[2]->data;
    copy.srcWidth = bg->out[2]->width / 8;
    copy.srcHeight = bg->out[2]->height / 8;
    Background_CopyScreenMain(&copy);
}

/* 0x02239F3C: takes away the two labels of MoveInfo_DrawMain and the lowest line beside the menu */
void MoveInfo_ClearMain(void) {
    Background_FillMain(1, 27, 21, 4, 2, 0);
    QueuedSprite_Delete(SPRITE_INFO_LABELS);
    QueuedSprite_Delete(SPRITE_INFO_LABELS + 1);
}

/* 0x02239F80: the description of a move on the sub screen: name, MP cost, power (as in MoveInfo_DrawMain), element, text, range */
void MoveInfo_ShowMove(u16 move) {
    static TextTemplate sMoveInfoTexts[5] = {
        { 15, 2, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 16, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 26, 4, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 19, 6, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 23, 6, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 15, 8, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 14, 6, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    ScreenCopy copy;
    u16 number[10];
    u16 pal[PALETTE_ROW];
    MoveRecord *record;
    BattleLayer *bg;
    BattleText *text;
    s32 i;
    s16 id;
    TextTemplate *place;

    Background_FillSub(3, 15, 2, 17, 12, 0);
    for (i = SPRITE_MOVE_INFO; i <= SPRITE_SUB_END - 2; i++) {
        QueuedSprite_Hide(i);
    }
    for (i = TEXT_INFO_SUB; i <= TEXT_INFO_SUB_END - 1; i++) {
        Text_Free(&gBattle->texts[i]);
    }
    record = Move_GetRecord(move);
    text = &gBattle->texts[1];
    Battle_CopyTextTemplate(sMoveInfoTexts, text);
    Text_Init(text);
    id = move;
    Text_Draw(text, Move_GetName(id), 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(sMoveInfoTexts[0].x, sMoveInfoTexts[0].y, text);
    TextFile_OpenAndLoad(0);
    QueuedSprite_Show(SPRITE_MOVE_INFO);
    QueuedSprite_Show(SPRITE_MOVE_INFO + 1);
    text = &gBattle->texts[2];
    place = &sMoveInfoTexts[1];
    Battle_CopyTextTemplate(place, text);
    Text_Init(text);
    Text_FromNumber(record->mpCost, 3, number, 0);
    Text_Draw(text, number, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(place->x, place->y, text);
    QueuedSprite_Show(SPRITE_MOVE_INFO + 2);
    text = &gBattle->texts[3];
    place = &sMoveInfoTexts[2];
    Battle_CopyTextTemplate(place, text);
    Text_Init(text);
    if (record->effectType != 0 && record->effectType <= MOVE_EFFECT_RESIST_OWN) {
        Text_FromNumber(record->value, 3, number, 0);
        Text_Draw(text, number, 0, TEXT_NO_LIMIT);
    } else {
        Text_Draw(text, TextFile_GetText(TEXT_NO_POWER), 0, TEXT_NO_LIMIT);
    }
    Text_ShowOnBackground(place->x, place->y, text);
    QueuedSprite_Show(SPRITE_MOVE_INFO + 3);
    if (record->element < ELEMENTS) {
        QueuedSprite_Show(record->element + SPRITE_ELEMENTS);
    }
    text = &gBattle->texts[5];
    place = &sMoveInfoTexts[4];
    Battle_CopyTextTemplate(place, text);
    Text_Init(text);
    Text_Draw(text, Move_GetDescription(id), 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(place->x, place->y, text);
    bg = &gBattle->layers[8];
    bg->tile = Video_LoadCharsSub(3, NEW_TILES, gBattle->layers[7].out[1]);
    __memcpy(pal, gBattle->layers[7].out[0]->data, RANGE_FIRST_COLOR * sizeof(u16));
    __memcpy(&pal[RANGE_FIRST_COLOR], bg->colors, (PALETTE_ROW - RANGE_FIRST_COLOR) * sizeof(u16));
    Palette_LoadSub(15 * PALETTE_ROW, PALETTE_ROW, pal);
    copy.bg = 3;
    copy.firstTile = bg->tile;
    copy.palette = 15;
    copy.x = 19;
    copy.y = 4;
    copy.srcX = copy.srcY = 0;
    copy.width = 4;
    copy.height = 2;
    copy.src = &gBattle->layers[7].out[2]->data;
    copy.srcWidth = gBattle->layers[7].out[2]->width / 8;
    copy.srcHeight = gBattle->layers[7].out[2]->height / 8;
    Background_CopyScreenSub(&copy);
}

/* 0x0223A320: the description of an item on the sub screen: name, text, range */
void MoveInfo_ShowItem(u16 item) {
    static TextTemplate sItemInfoTexts[2] = {
        { 17, 2, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 15, 6, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 14, 8, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    ScreenCopy copy;
    u16 pal[PALETTE_ROW];
    BattleLayer *bg;
    BattleText *text;
    s32 i;
    TextTemplate *place;

    Background_FillSub(3, 15, 2, 17, 12, 0);
    for (i = SPRITE_MOVE_INFO; i <= SPRITE_SUB_END - 1; i++) {
        QueuedSprite_Hide(i);
    }
    for (i = TEXT_INFO_SUB; i <= TEXT_INFO_SUB_END - 1; i++) {
        Text_Free(&gBattle->texts[i]);
    }
    QueuedSprite_Show(SPRITE_SUB_END - 1);
    text = &gBattle->texts[1];
    Battle_CopyTextTemplate(sItemInfoTexts, text);
    Text_Init(text);
    Text_Draw(text, Item_GetName((s16)item), 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(sItemInfoTexts[0].x, sItemInfoTexts[0].y, text);
    QueuedSprite_Show(SPRITE_MOVE_INFO);
    text = &gBattle->texts[2];
    place = &sItemInfoTexts[1];
    Battle_CopyTextTemplate(place, text);
    Text_Init(text);
    Text_Draw(text, Item_GetDescription((s16)item), 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(place->x, place->y, text);
    bg = &gBattle->layers[8];
    bg->tile = Video_LoadCharsSub(3, NEW_TILES, gBattle->layers[7].out[1]);
    __memcpy(pal, gBattle->layers[7].out[0]->data, RANGE_FIRST_COLOR * sizeof(u16));
    __memcpy(&pal[RANGE_FIRST_COLOR], bg->colors, (PALETTE_ROW - RANGE_FIRST_COLOR) * sizeof(u16));
    Palette_LoadSub(15 * PALETTE_ROW, PALETTE_ROW, pal);
    copy.bg = 3;
    copy.firstTile = bg->tile;
    copy.palette = 15;
    copy.x = 19;
    copy.y = 4;
    copy.srcX = copy.srcY = 0;
    copy.width = 4;
    copy.height = 2;
    copy.src = &gBattle->layers[7].out[2]->data;
    copy.srcWidth = gBattle->layers[7].out[2]->width / 8;
    copy.srcHeight = gBattle->layers[7].out[2]->height / 8;
    Background_CopyScreenSub(&copy);
}

/* 0x0223A594: takes the description of a move or an item off the sub screen */
void MoveInfo_Hide(void) {
    s32 i;

    Background_FillSub(3, 15, 2, 17, 12, 0);
    for (i = SPRITE_MOVE_INFO; i <= SPRITE_SUB_END - 1; i++) {
        QueuedSprite_Hide(i);
    }
    for (i = TEXT_INFO_SUB; i <= TEXT_INFO_SUB_END - 1; i++) {
        Text_Free(&gBattle->texts[i]);
    }
    Video_FreeTilesSub(3, gBattle->layers[8].tile);
}

/* 0x0223A62C: while the player looks for a new column: shows between the own panels which bonus a neighbour gives
   (Battle.neighborBonuses). Above the row those from the left neighbour, below it those from the right one; one picture for each of
   TRAIT_ATTACK to TRAIT_SPEED. unit: any one with a panel, it only gives the height. At most two on each side find a sprite: three own
   units have two gaps */
void NeighborBonuses_Draw(s8 unit) {
    static u16 sNeighborBonusImages[4] = {
        169, 170, 171, 172,
    };
    QueuedSprite *panel;
    u16 anim;
    s32 side;
    s32 i;
    u8 count;
    s16 y;
    s32 firstSprite;

    panel = QueuedSprite_Find(BattlePanel_GetFrameSprite(unit));
    if (panel == NULL) {
        return;
    }
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            firstSprite = SPRITE_NEIGHBOR_BONUSES;
            y = panel->y.h.hi - 48;
        } else {
            firstSprite = SPRITE_NEIGHBOR_BONUSES + 2;
            y = panel->y.h.hi + 16;
        }
        count = 0;
        anim = side;
        for (i = 0; i < BATTLE_COLUMNS; i++) {
            u8 effect = gBattle->neighborBonuses[i][side].effect;

            if (effect != 0) {
                QueuedSprite_Create(sNeighborBonusImages[effect - 1], (s16)((i + side) * 48 + 8), y, 3, 0, firstSprite + count);
                QueuedSprite_SetAnim(firstSprite + count, anim);
                QueuedSprite_Show(firstSprite + count);
                count++;
            }
        }
    }
}

/* 0x0223A738: deletes them again */
void NeighborBonuses_Delete(void) {
    s32 i;

    for (i = SPRITE_NEIGHBOR_BONUSES + 3; i >= SPRITE_NEIGHBOR_BONUSES; i--) {
        if (QueuedSprite_Find(i)) {
            QueuedSprite_Delete(i);
        }
    }
}

/* 0x0223A768: draws frames around columns of the panels, on BG0 of the main screen (layer 1). lowerMask: position mask for the lower
   row, the own front, or the reserve while the player swaps; upperMask: for the row above it, the front while the player swaps.
   The frame is blue with TARGET_RANGE_FIXED, else it has the colours of the file */
void TargetFrame_Draw(u32 lowerMask, u32 upperMask) {
    static u16 sFixedFrameColors[3] = {
        32448, 32764, 10336,
    };
    ScreenCopy copy;
    u16 pal[PALETTE_ROW];
    Battle *battle = gBattle;
    BattleLayer *bg = &battle->layers[1];
    u32 colors;
    s32 i;
    s32 lowerX;
    s32 upperX;

    Background_FillMain(0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    bg->tile = Video_LoadCharsMain(0, NEW_TILES, bg->out[1]);
    colors = Palette_GetSize(battle->layers[1].res[0], bg->out[0]) / sizeof(u16);
    memcpy(pal, bg->out[0]->data, sizeof(pal));
    if (gBattle->targetFrameMode == TARGET_RANGE_FIXED) {
        __memcpy(&pal[1], sFixedFrameColors, sizeof(sFixedFrameColors));
    }
    Palette_LoadMain(15 * PALETTE_ROW, colors, pal);
    if (lowerMask != 0) {
        for (i = 0, lowerX = 1; i < BATTLE_COLUMNS; i++, lowerX += 6) {
            if (lowerMask & (POSITION_FIRST >> i)) {
                copy.bg = 0;
                copy.firstTile = bg->tile;
                copy.palette = 15;
                copy.x = lowerX;
                copy.y = 16;
                copy.srcX = copy.srcY = 0;
                copy.width = 6;
                copy.height = 8;
                copy.src = &bg->out[2]->data;
                copy.srcWidth = bg->out[2]->width / 8;
                copy.srcHeight = bg->out[2]->height / 8;
                Background_CopyScreenMain(&copy);
            }
        }
    }
    if (upperMask != 0) {
        for (i = 0, upperX = 1; i < BATTLE_COLUMNS; i++, upperX += 6) {
            if (upperMask & (POSITION_FIRST >> i)) {
                copy.bg = 0;
                copy.firstTile = bg->tile;
                copy.palette = 15;
                copy.x = upperX;
                copy.y = 8;
                copy.srcX = copy.srcY = 0;
                copy.width = 6;
                copy.height = 8;
                copy.src = &bg->out[2]->data;
                copy.srcWidth = bg->out[2]->width / 8;
                copy.srcHeight = bg->out[2]->height / 8;
                Background_CopyScreenMain(&copy);
            }
        }
    }
    Background_SetScrollMain(0, 0, 0);
}

/* 0x0223A988: takes all frames away */
void TargetFrame_Clear(void) {
    BattleLayer *bg = &gBattle->layers[1];

    Background_FillMain(0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Video_FreeTilesMain(0, bg->tile);
}

/* 0x0223A9D8: every frame while the player chooses a target: the columns that would be hit light up and fade, blue when the range is
   fixed, red when it can be shifted (against enemies in the colours of layer 0, one per column). The brightness goes from 0 to 30 and
   back in steps of 2 (targetPulse). Cards of the next turns whose unit would be hit blink along. mask: position mask; turn: the turn
   that is going on. An enemy of several parts counts as hit as a whole when one of its columns is hit */
void TargetFrame_Pulse(u32 mask, s32 turn) {
    Battle *battle = gBattle;
    u32 allPositions;
    s32 found;
    BattleUnit *unit;
    long i;
    u16 color;
    u16 red;
    u16 green;
    u16 blue;
    BattleLayer *bg = &battle->layers[0];

    if (battle->targetSide != 0) {
        memcpy(bg->colors, bg->out[0]->data, PALETTE_ROW * sizeof(u16));
        for (i = 0; i < BATTLE_COLUMNS; i++) {
            if (mask & (POSITION_FIRST >> i)) {
                color = bg->colors[3 + i].a;
                red = color & 0x1F;
                green = (color & 0x3E0) >> 5;
                blue = (color & 0x7C00) >> 10;
                if (gBattle->targetFrameMode == TARGET_RANGE_FIXED) {
                    blue = gBattle->targetPulse & ~BLINK_DOWN;
                } else {
                    red = gBattle->targetPulse & ~BLINK_DOWN;
                }
                bg->colors[3 + i].a = red | ((blue << 10) | (green << 5));
            }
        }
        Palette_LoadMain(15 * PALETTE_ROW, PALETTE_ROW, bg->colors);
    }
    battle = gBattle;
    if (battle->isMultiEnemy == 1 && battle->turns[turn].unit <= BATTLE_LAST_OWN && battle->targetSide == 1) {
        allPositions = 0;
        found = 0;
        unit = &battle->units[BATTLE_FIRST_ENEMY];
        for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
            if (unit->slot != NO_UNIT) {
                allPositions |= unit->position;
                if (unit->position & mask) {
                    found = 1;
                }
            }
        }
        if (found == 1) {
            mask = allPositions;
        }
    }
    for (i = 0; i < NEXT_CARDS; i++) {
        battle = gBattle;
        unit = &battle->units[TurnCard_GetNextUnit(i)];
        if ((battle->targetSide == 0 && unit->slot >= BATTLE_FIRST_ENEMY) ||
            (battle->targetSide == 1 && unit->slot <= BATTLE_LAST_OWN)) {
            TurnCard_SetNextPalette(i, 7, 0);
        } else if (unit->slot != NO_UNIT) {
            if (unit->position & mask) {
                TurnCard_SetNextPalette(i, 8, 0);
                Palette_SetBrightnessSub(HIT_CARD_COLORS, PALETTE_ROW, 14 - (gBattle->targetPulse & ~BLINK_DOWN) / 2);
                Palette_MarkChangedSub();
            } else {
                TurnCard_SetNextPalette(i, 7, 0);
            }
        }
    }
    if (gBattle->targetPulse & BLINK_DOWN) {
        gBattle->targetPulse -= 2;
        if ((gBattle->targetPulse & ~BLINK_DOWN) == 0) {
            gBattle->targetPulse &= ~BLINK_DOWN;
        }
    } else {
        gBattle->targetPulse += 2;
        if (gBattle->targetPulse >= 32) {
            gBattle->targetPulse = BLINK_DOWN | 28;
        }
    }
}

/* 0x0223AC8C: every frame while the windows "Yes" and "No" open or close, from the middle and in ten frames; TRUE once they stand still.
   The final check never advances window, so it tests the first one twice (original bug; the ROM loads the byte once and loops on the
   register). */
BOOL YesNoWindows_Update(void) {
    s32 i;
    s16 percent;
    YesNoWindow *window = gBattle->yesNoWindows;

    for (i = 0; i < 2; i++) { /* window++ in two places: the ROM has both */
        Window *data = Window_Get(window->window);
        Graphic *graphic = Graphic_Get(data->graphic);

        if (graphic->screen == NULL) {
            window++;
            continue;
        }
        ScreenData_CopyPart(data->graphicX, data->graphicY, data->width, data->height, 32, graphic->screen + 0xC, data->frame, 0,
                            graphic->tile | (graphic->palette << 12));
        window->frames--;
        if (window->mode == WINDOW_OPENS) {
            percent = (10 - window->frames) * 10;
        } else if (window->mode == WINDOW_CLOSES) {
            percent = window->frames * 10;
        }
        Window_OpenTilesFromMiddle(data->frame, data->width, data->height, 0, percent);
        Window_Redraw(window->window);
        if (window->frames == 0) {
            window->mode = 0;
        }
        window++;
    }
    window = gBattle->yesNoWindows;
    for (i = 0; i < 2; i++) {
        if (window->mode != 0) {
            return FALSE;
        }
    }
    return TRUE;
}

/* 0x0223ADE8: called by the cursor with the row it stands on, 0 = "Yes", 1 = "No": draws both windows, the chosen one lit up, and
   takes the answer: B is always No; A, L or a tap answer with the chosen row. The answer goes to Battle.yesNoAnswer */
void YesNoWindows_OnCursor(s32 row) {
    Battle *battle;
    u8 answer;

    switch (row) {
    case 0:
        if (row != gBattle->yesNoRow) {
            Window_DrawFrameGraphic(gBattle->yesNoWindows[0].window, 0, gYesNoGraphicParts[1], 0, 0);
            Window_DrawFrameGraphic(gBattle->yesNoWindows[1].window, 0, gYesNoGraphicParts[2], 0, 0);
            Window_Redraw(gBattle->yesNoWindows[0].window);
            Window_Redraw(gBattle->yesNoWindows[1].window);
            gBattle->yesNoRow = row;
        }
        break;
    case 1:
        if (row != gBattle->yesNoRow) {
            Window_DrawFrameGraphic(gBattle->yesNoWindows[0].window, 0, gYesNoGraphicParts[0], 0, 0);
            Window_DrawFrameGraphic(gBattle->yesNoWindows[1].window, 0, gYesNoGraphicParts[3], 0, 0);
            Window_Redraw(gBattle->yesNoWindows[0].window);
            Window_Redraw(gBattle->yesNoWindows[1].window);
            gBattle->yesNoRow = row;
        }
        break;
    }
    if (Keys_Pressed() & KEY_B) {
        gBattle->yesNoAnswer = NO_CHOSEN;
    }
    if ((Keys_Pressed() & (KEY_L | KEY_A)) == 0 && Cursor_TakeTap(gBattle->yesNoCursor) == 0) {
        return;
    }
    battle = gBattle;
    if (battle->yesNoRow == 0) {
        answer = YES_CHOSEN;
    } else {
        answer = NO_CHOSEN;
    }
    battle->yesNoAnswer = answer;
}

/* 0x0223B048: every frame while a target among the enemies is chosen: the HP gauges stay at the enemies when the camera moves */
void TargetGauges_Update(void) {
    s32 i;
    TargetGauge *gauge = gBattle->targetGauges;

    for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; gauge++, i++) {
        if (gauge->active == TARGET_GAUGE_SHOWN) {
            TargetGauge_Place(gauge);
            Gauge_MoveSprites(&gauge->gauge, gauge->gauge.x, gauge->gauge.y);
            QueuedSprite_SetPos(gauge->enemy + SPRITE_TARGET_GAUGES, gauge->gauge.x, gauge->gauge.y);
        } else if (gauge->active == TARGET_GAUGE_NEW) {
            gauge->active = TARGET_GAUGE_SHOWN;
        }
    }
}

/* 0x0223B0C0: gives every enemy with HP left a gauge of its HP. An enemy of several parts gets a wider one: 4, 10, 16, 22 or 28 tiles for
   one to five parts; in a wireless battle it is always 4 */
void TargetGauges_Create(void) {
    static u8 sTargetGaugeWidths[5] = {
        4, 10, 16, 22, 28,
    };
    s32 i;
    u8 enemy = 0;
    BattleUnit *unit = &gBattle->units[BATTLE_FIRST_ENEMY];
    TargetGauge *gauge = gBattle->targetGauges;

    for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; unit++, gauge++, i++) {
        gauge->active = 0;
        if (unit->slot != NO_UNIT) {
            if (unit->core.hp > 0) {
                BattleStat *stat = BattlePanel_GetStat(unit->slot);
                s32 parts;

                if (!(BattleSetup_GetFlags() & BATTLE_FLAG_LINK)) {
                    parts = MultiEnemy_CountParts(stat->id);
                    if (parts == -1) {
                        parts = 1;
                    }
                } else {
                    parts = 1;
                }
                gauge->active = TARGET_GAUGE_NEW;
                gauge->enemy = enemy;
                gauge->width = sTargetGaugeWidths[parts - 1];
                gauge->gauge.kind = 0;
                gauge->gauge.bg = 4;
                gauge->gauge.tile = 0xFFFF;
                gauge->gauge.palette = 1;
                gauge->gauge.backColor = 0;
                gauge->gauge.width = gauge->width;
                gauge->gauge.value = stat->shownHp;
                gauge->gauge.value2 = gauge->gauge.max = stat->maxHp;
                gauge->gauge.objPriority = gauge->gauge.priority = 0;
                TargetGauge_Place(gauge);
                Gauge_InitMain(&gauge->gauge);
                Gauge_UpdateSprites(&gauge->gauge);
                QueuedSprite_Create(BATTLE_IMAGE_TARGET_GAUGE, gauge->gauge.x, gauge->gauge.y, 2, 0,
                                    gauge->enemy + SPRITE_TARGET_GAUGES);
                QueuedSprite_Show(gauge->enemy + SPRITE_TARGET_GAUGES);
            }
            enemy++;
        }
    }
}

/* 0x0223B220: takes the gauges of all enemies away */
void TargetGauges_Delete(void) {
    s32 i;
    TargetGauge *gauge = gBattle->targetGauges;

    for (i = BATTLE_LAST_ENEMY; i >= BATTLE_FIRST_ENEMY; gauge++, i--) {
        if (gauge->active) {
            QueuedSprite_Delete(gauge->enemy + SPRITE_TARGET_GAUGES);
            Gauge_Free(&gauge->gauge);
            gauge->active = 0;
        }
    }
}

/* 0x0223B278: puts a gauge at the picture of its enemy, minus the scroll of the background. pos: x and y of the picture, 16.16, so [1]
   and [3] are the whole pixels. Only the widths 4, 16 and 28 are centred; 10 and 22 begin at the middle of the picture */
void TargetGauge_Place(TargetGauge *gauge) {
    s16 *pos = BattleSprite_Get(gauge->enemy, BATTLE_SPRITE_MAIN);

    if (gauge->width == 4 || gauge->width == 16 || gauge->width == 28) {
        gauge->gauge.x = pos[1] - (gauge->width / 2) * 8 - gBattleBgScroll.backX.h.hi;
    } else {
        gauge->gauge.x = pos[1] - gBattleBgScroll.backX.h.hi;
    }
    gauge->gauge.y = pos[3] + 96 - gBattleBgScroll.backY.h.hi;
}

/* 0x0223B2EC: wireless battle, BATTLE_STATE_PARTNER_MOVES: shows how a unit of the partner goes to another column
   (cmd.newPositions[0]), which it does before its command is carried out; one step per frame, TRUE at the end. The bar of the enemies
   opens, the panel comes out of its row, goes across (4 pixels per frame, the icon on the sub screen in the same time) and back into
   the row. Then the unit stands in the new column: its picture is made anew there, the bonuses of the neighbours change, and with the
   speed the turn order may change. At the end the partner is told that it has been shown, and its answer is waited for */
BOOL BattleLink_ShowPartnerMove(BattleTask *task) {
    Split32 speedX;
    Split32 speedY;
    s8 oldOrder[NEXT_CARDS];
    s8 unitsByColumn[BATTLE_COLUMNS];
    Split32 iconSpeedY;
    Split32 noSpeed3;
    Split32 noSpeed4;
    Split32 iconSpeedX;
    Split32 noSpeed2;
    s8 mover;
    s32 i;
    BattleUnit *unit;
    s32 k;
    s32 j;
    u8 fromColumn;
    u8 toColumn;
    u8 frames;

    mover = gBattle->turns[task->turnHead].unit;
    switch (task->step) {
    case PARTNER_STEP_CARD_LEAVES:
        speedX.w = 0;
        speedX.h.hi = -8;
        speedY.w = 0;
        TurnCard_MoveCurrent(CARD_MOVE_AND_DELETE, speedX, speedY, 17, 34);
        QueuedSprite_Move(1, SPRITE_CARD_BACK, speedX, speedY, 16, 34);
        gBattle->menuFrames = 45;
        task->step = PARTNER_STEP_OPEN_BAR;
        break;
    case PARTNER_STEP_OPEN_BAR:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
        } else {
            gBattle->barsAction = BARS_OPEN;
            gBattle->barsKind = BARS_ENEMIES;
            gBattle->barsStep = 1;
            gBattle->menuFrames = 8;
            task->step = PARTNER_STEP_LIFTED;
        }
        break;
    case PARTNER_STEP_LIFTED:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
        } else {
            unit = &gBattle->units[BATTLE_FIRST_ENEMY];
            for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
                if (unit->slot != NO_UNIT && unit->slot == mover) {
                    speedY.h.hi = 3;
                    speedY.h.lo = 0;
                    noSpeed2.w = 0;
                    BattlePanel_Move(0, mover, noSpeed2, speedY, 16, 0);
                    break;
                }
            }
            task->step = PARTNER_STEP_ACROSS;
        }
        break;
    case PARTNER_STEP_ACROSS:
        unit = &gBattle->units[BATTLE_FIRST_ENEMY];
        j = 0;
        for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
            if (unit->slot != NO_UNIT) {
                if (unit->slot == mover && BattlePanel_IsStill(mover) == 1) {
                    for (k = 0; k < BATTLE_COLUMNS; k++) {
                        if (unit->position & (POSITION_FIRST >> k)) {
                            fromColumn = k;
                            break;
                        }
                    }
                    for (k = 0; k < BATTLE_COLUMNS; k++) {
                        if (gBattle->cmd.newPositions[0] & (POSITION_FIRST >> k)) {
                            toColumn = k;
                            break;
                        }
                    }
                    speedX.h.hi = (toColumn < fromColumn) ? -4 : 4;
                    /* the places of the enemies stand behind the five own ones */
                    fromColumn += BATTLE_COLUMNS;
                    toColumn += BATTLE_COLUMNS;
                    speedX.h.lo = 0;
                    noSpeed3.w = 0;
                    k = gBattlePanelPlaces[toColumn].x - gBattlePanelPlaces[fromColumn].x; /* the distance */
                    if (k < 0) {
                        k = -k;
                    }
                    frames = k / 4;
                    BattlePanel_Move(0, mover, speedX, noSpeed3, frames, 0);
                    fromColumn -= BATTLE_COLUMNS;
                    toColumn -= BATTLE_COLUMNS;
                    iconSpeedX.w = 0;
                    iconSpeedY.w = 0;
                    iconSpeedX.h.hi = gEnemyIconPlaces[toColumn].x - gEnemyIconPlaces[fromColumn].x;
                    iconSpeedY.h.hi = gEnemyIconPlaces[toColumn].y - gEnemyIconPlaces[fromColumn].y;
                    iconSpeedX.w /= frames;
                    iconSpeedY.w /= frames;
                    QueuedSprite_Move(0, j + SPRITE_ENEMY_ICONS, iconSpeedX, iconSpeedY, frames, 0);
                    task->step = PARTNER_STEP_PUT_BACK;
                    break;
                }
                j = (u8)(j + 1);
            }
        }
        break;
    case PARTNER_STEP_PUT_BACK:
        unit = &gBattle->units[BATTLE_FIRST_ENEMY];
        i = 0;
        for (j = BATTLE_FIRST_ENEMY; j <= BATTLE_LAST_ENEMY; j++, unit++) {
            if (unit->slot != NO_UNIT) {
                if (unit->slot == mover && BattlePanel_IsStill(mover) == 1) {
                    speedY.h.lo = 0;
                    speedY.h.hi = -3;
                    noSpeed4.w = 0;
                    BattlePanel_Move(0, mover, noSpeed4, speedY, 16, 0);
                    task->step = PARTNER_STEP_MOVED;
                    break;
                }
                i = (u8)(i + 1);
            }
        }
        break;
    case PARTNER_STEP_MOVED:
        unit = &gBattle->units[BATTLE_FIRST_ENEMY];
        i = 0; /* number of the picture */
        for (j = BATTLE_FIRST_ENEMY; j <= BATTLE_LAST_ENEMY; j++, unit++) {
            if (unit->slot != NO_UNIT) {
                if (unit->slot == mover && BattlePanel_IsStill(mover) == 1) {
                    unit->position = gBattle->cmd.newPositions[0];
                    for (k = 0; k < BATTLE_COLUMNS; k++) {
                        if (unit->position & (POSITION_FIRST >> k)) {
                            fromColumn = k; /* here the new column */
                            break;
                        }
                    }
                    BattleSprite_Delete(i, BATTLE_SPRITE_MAIN);
                    BattleSprite_Create(Species_GetBattleSprite(unit->core.species), -1, -1, i, i, fromColumn, 0, 1,
                                        BATTLE_SPRITE_MAIN);
                    BattleSprite_SetAnim(i, 0, ANIM_FOREVER, BATTLE_SPRITE_MAIN);
                    BattleSprite_ClearFlags(i, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
                    Battle_GetUnitsByColumn(1, unitsByColumn);
                    Battle_FindNeighborBonuses(unitsByColumn);
                    Battle_ApplyNeighborBonuses(1);
                    for (k = 0; k < NEXT_CARDS; k++) {
                        oldOrder[k] = gBattle->turns[task->turnHead + k].unit;
                    }
                    Battle_RecomputeTurns(task);
                    for (k = 0; k < NEXT_CARDS; k++) {
                        if (oldOrder[k] != (&gBattle->turns[task->turnHead])[k].unit) {
                            break;
                        }
                    }
                    if (k < NEXT_CARDS) {
                        gBattle->cardsChange = CARDS_REBUILD;
                        gBattle->cardsStep = 0;
                    }
                    task->step = PARTNER_STEP_CLOSE_BAR;
                    break;
                }
                i = (u8)(i + 1);
            }
        }
        break;
    case PARTNER_STEP_CLOSE_BAR:
        if (gBattle->cardsChange == CARDS_STAY) {
            gBattle->barsAction = BARS_CLOSE;
            gBattle->barsKind = BARS_ENEMIES;
            gBattle->barsStep = 7;
            gBattle->menuFrames = 7;
            task->step = PARTNER_STEP_REPORT;
        }
        break;
    case PARTNER_STEP_REPORT:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
        } else {
            task->toSend = LINK_SEND_SHOWN;
            task->step = PARTNER_STEP_WAIT_ANSWER;
        }
        break;
    case PARTNER_STEP_WAIT_ANSWER:
        if (task->received == LINK_GOT_SHOWN_ANSWER) {
            task->toSend = LINK_SEND_NOTHING;
            task->received = LINK_GOT_NOTHING;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

/* 0x0223B980: writes Battle.script, the list of what the display does after a command, from Battle.res; BattleScript_Run runs it.
   COMMAND_GUARD to COMMAND_WILD only show their message; a boss that changes its form also flashes. Fleeing: the message, three dots,
   then "failed" or "fled"; an enemy that flees fades out after its message, for it there is no other result.
   A move or an item, for each pick (Battle.res.targets) in this order:
    1. an enemy first shows the name of the move, once. The camera goes to the attacking enemy, or for an own attack to the middle of
       all columns that are hit; the enemy plays its attack; the effect runs: number of the move * 2, + 1 for the version that is seen
       on the own side; an item has a number of its own. The MP cost is shown with the first pick
    2. everyone who is hit shakes and flashes white; "critical" stands over the unit
    3. the numbers: damage, healing (below 0, see SCRIPT_NUMBER), the word for a buff or an ailment, or "miss" for no effect. The parts
       of an enemy of several parts lose their HP in one sum. Who has no HP left falls, but only with the last pick that hits the unit
    4. what the attacker drains: the word, then the number
    5. the damage of the counter, after the word over all units that hit back; when it kills the attacker the remaining picks are
       dropped
    6. who was hit in its sleep wakes up
    7. what a hit does besides the damage: ailments and buffs. AILMENT_DEATH takes all HP
   After the last pick the poison takes its HP from the unit that has acted, unless the battle is over or the counter has killed it.
   At the end the fallen leave the turn order.
   Only the display runs here, with a few exceptions: shownHp goes down, the highest damage is recorded (Record_UpdateDamage), a stun is
   cleared again after it has done its work, and the script itself changes the HP for drains, counters, poison and AILMENT_DEATH.
   Each command of the script, a SCRIPT_... with its parameters behind it, is one block of lines. */
void BattleScript_Write(void) {
    long pick;
    u8 side;
    u8 targetSide;          /* 0 = the side of the unit that acts, 1 = the other one; Battle.targetSide is something else */
    u8 fatalHit;            /* 1 = this hit has taken the last HP and none follows for the unit */
    u8 openBars;            /* OWN_BAR_OPEN, ENEMY_BAR_OPEN */
    u8 orderChanged;        /* 1 = a revived unit or another speed */
    s16 noNumbers;          /* not 0 = a unit got HP and MP at once; from there on no numbers are shown */
    u16 word;
    u8 someoneFell;
    u8 removeFallen;
    s16 hpDrained;
    u8 killedByCounter;
    BattleHit *pickHits;
    u8 firstPartColumn;
    long multiDamage;       /* sum over the parts of an enemy */
    long counterSum;
    s16 x;
    s16 y;
    s16 hitX;
    s16 hitY;
    s16 unusedX;
    BattleResult *result;
    BattleStat *stat;
    Battle *battle;
    long j;
    long m;
    long n;
    u8 any;                 /* columns that are hit; then 1 = a word is shown; then 1 = the counter kills */
    u8 any2;                /* 1 = someone is hit; then 1 = someone has AILMENT_DEATH */
    long found;
    long hitLater;
    BattleHit *later;
    s16 value2;
    long poison;
    u16 effect;
    long state;
    BattleHit *hit;
    s16 value;
    s16 *out;               /* where the next word of the script goes */
    BattleUnit *unit;
    BattleUnit *actor;
    u8 mask;

    hpDrained = killedByCounter = 0;
    battle = gBattle;
    battle->scriptUnit = battle->res.unit;
    out = battle->script;
    removeFallen = multiDamage = killedByCounter;
    result = &battle->res;
    counterSum = killedByCounter;
    side = result->unit > BATTLE_LAST_OWN ? 1 : 0;
    openBars = 0;
    gBattle->alwaysMinusOne = openBars - 1;
    noNumbers = openBars;
    *out++ = openBars;      /* SCRIPT_BEGIN; the ROM takes the 0 from this variable */
    if (side == 0) {
        *out++ = openBars;
    } else {
        *out++ = 1;
    }
    if (result->move < COMMAND_GUARD) {
        if (side == 1) {
            *out++ = SCRIPT_MESSAGE;
            *out++ = MESSAGE_MOVE_NAME;
            *out++ = result->move;

            *out++ = SCRIPT_WAIT;
            *out++ = 10;
        }
        for (pick = 0, pickHits = result->hits[0]; pick < ACTION_TARGETS; pickHits += HITS_PER_TARGET, pick++) {
            if (result->targets[pick] == 0) {
                break;
            }
            if (openBars != 0) {
                *out++ = SCRIPT_CLOSE_BARS;
                if ((openBars & OWN_BAR_OPEN) && (openBars & ENEMY_BAR_OPEN)) {
                    *out++ = BARS_OWN_AND_ENEMIES_BEHIND;
                } else if (openBars & OWN_BAR_OPEN) {
                    *out++ = BARS_OWN;
                } else {
                    *out++ = BARS_ENEMIES;
                }

                *out++ = SCRIPT_WAIT;
                *out++ = 10;
                openBars = 0;
            }
            if (gBattle->alwaysMinusOne == -1) { /* always */
                if (result->targets[pick] & TARGET_OWN_SIDE) {
                    targetSide = 0;
                } else {
                    targetSide = 1;
                }
                if (!(openBars & OWN_BAR_OPEN)) {
                    if (side == 0 && targetSide == 0) {
                        openBars |= OWN_BAR_OPEN;
                    } else if (side == 1 && targetSide == 1) {
                        *out++ = SCRIPT_OPEN_BARS;
                        *out++ = BARS_OWN;
                        openBars |= OWN_BAR_OPEN;
                    }
                }
                found = 0;
                if (side == 0 && targetSide == 1) {
                    if (gBattle->isMultiEnemy == 1) {
                        unit = &gBattle->units[BATTLE_FIRST_ENEMY];
                        for (m = BATTLE_FIRST_ENEMY; m <= BATTLE_LAST_ENEMY; unit++, m++) {
                            if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->id) == unit->id) {
                                for (mask = unit->position, j = 0; j < BATTLE_COLUMNS; j++) {
                                    if (mask & (POSITION_FIRST >> j)) {
                                        firstPartColumn = j;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    any = 0;
                    y = 0;
                    x = 0;
                    for (j = 0; j < BATTLE_COLUMNS; j++) {
                        if (result->targets[pick] & (POSITION_FIRST >> j)) {
                            BattleSprite_GetHitPoint(j, &hitX, &hitY);
                            if (gBattle->isMultiEnemy == 1) {
                                BattleSprite_GetHitPoint(firstPartColumn, &unusedX, &hitY);
                            }
                            x += hitX;
                            y += hitY;
                            any++;
                        }
                    }
                    x = x / any;
                    y = y / any;
                    found = 1;
                } else if (side == 1) {
                    battle = gBattle;
                    unit = &battle->units[BATTLE_FIRST_ENEMY];
                    if (battle->isMultiEnemy == 1) {
                        for (m = BATTLE_FIRST_ENEMY; m <= BATTLE_LAST_ENEMY; unit++, m++) {
                            if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->id) == unit->id) {
                                for (mask = unit->position, j = 0; j < BATTLE_COLUMNS; j++) {
                                    if (mask & (POSITION_FIRST >> j)) {
                                        BattleSprite_GetAttackPoint(j, &x, &y);
                                        break;
                                    }
                                }
                                break;
                            }
                        }
                    } else {
                        for (m = BATTLE_FIRST_ENEMY; m <= BATTLE_LAST_ENEMY; unit++, m++) {
                            if (unit->slot != NO_UNIT && unit->slot == result->unit) {
                                for (mask = unit->position, j = 0; j < BATTLE_COLUMNS; j++) {
                                    if (mask & (POSITION_FIRST >> j)) {
                                        BattleSprite_GetAttackPoint(j, &x, &y);
                                        break;
                                    }
                                }
                                break;
                            }
                        }
                    }
                    found = 1;
                }
                if (found == 1) {
                    *out++ = SCRIPT_CAMERA;
                    *out++ = x;
                    *out++ = y;
                    *out++ = 10;

                    *out++ = SCRIPT_WAIT;
                    *out++ = 10;
                }
                if (side == 1) {
                    *out++ = SCRIPT_ENEMY_ANIM;
                    *out++ = result->unit;
                    *out++ = ENEMY_ANIM_ATTACK;
                    *out++ = 1;

                    *out++ = SCRIPT_WAIT;
                    *out++ = 12;
                }

                *out++ = SCRIPT_EFFECT;
                state = result->targets[pick] & POSITION_ALL;
                if (result->move & COMMAND_ITEM) {
                    effect = ((ItemRecord *)Item_GetRecord(result->move & ~COMMAND_ITEM))->script * 2;
                } else {
                    effect = result->move * 2;
                }
                if ((side == 0 && targetSide == 0) || (side == 1 && targetSide == 1)) {
                    effect++;
                }
                *out++ = result->unit;
                *out++ = state;
                *out++ = targetSide;
                *out++ = effect;
                if (!(result->move & COMMAND_ITEM) && pick == 0) {
                    /* the MP cost */
                    unit = &gBattle->units[result->unit];
                    stat = BattlePanel_GetStat(result->unit);
                    if (pickHits->mpHealed != 0) {
                        *out++ = SCRIPT_CHANGE_STATS;
                        *out++ = result->unit;
                        *out++ = 0;
                        *out++ = -(pickHits->mpDelta < 0 ? -pickHits->mpDelta : pickHits->mpDelta);
                        *out++ = AILMENT_STAYS;

                        *out++ = SCRIPT_SHOW_STATS;
                        *out++ = result->unit;
                        *out++ = 0;
                    } else {
                        *out++ = SCRIPT_CHANGE_STATS;
                        *out++ = result->unit;
                        *out++ = 0;
                        *out++ = -(stat->mp - unit->core.mp);
                        *out++ = AILMENT_STAYS;

                        *out++ = SCRIPT_SHOW_MP;
                        *out++ = result->unit;
                        *out++ = 1;
                        *out++ = -(stat->mp - unit->core.mp);
                    }
                }

                *out++ = SCRIPT_WAIT_EFFECT;
                if (((side == 0 && targetSide == 1) || (side == 1 && targetSide == 0)) && !(openBars & ENEMY_BAR_OPEN)) {
                    *out++ = SCRIPT_OPEN_BARS;
                    *out++ = BARS_ENEMIES;
                    openBars |= ENEMY_BAR_OPEN;
                }

                *out++ = SCRIPT_WAIT;
                *out++ = 8;
            }

            /* everyone who is hit shakes and flashes */
            any2 = 0;
            if (targetSide == 1) {
                for (m = 0, hit = pickHits; m < HITS_PER_TARGET; hit++, m++) {
                    if (hit->slot != NO_UNIT &&
                        (hit->result == HIT_NORMAL || hit->result == HIT_CRITICAL || hit->result == HIT_STATUS)) {
                        if (hit->slot >= BATTLE_FIRST_ENEMY) {
                            *out++ = SCRIPT_ENEMY_ANIM;
                            *out++ = hit->slot;
                            *out++ = ENEMY_ANIM_HIT;
                            *out++ = 1;
                        }

                        *out++ = SCRIPT_SOUND;
                        *out++ = SOUND_HIT;

                        *out++ = SCRIPT_SHAKE;
                        *out++ = hit->slot;

                        *out++ = SCRIPT_FLASH;
                        *out++ = hit->slot;
                        *out++ = FULL_LIGHT;
                        *out++ = FULL_LIGHT;
                        *out++ = FULL_LIGHT;
                        if (hit->result == HIT_CRITICAL) {
                            *out++ = SCRIPT_NUMBER;
                            *out++ = hit->slot;
                            *out++ = WORD_CRITICAL;
                        }
                        any2 = 1;
                        if (gBattle->isMultiEnemy == 1 && hit->slot >= BATTLE_FIRST_ENEMY) {
                            break;
                        }
                    }
                }
                if (any2 == 1) {
                    *out++ = SCRIPT_WAIT;
                    *out++ = 30;
                }
            }

            /* numbers and words */
            any = 0;
            orderChanged = any;
            fatalHit = any;
            someoneFell = any;
            for (j = any, hit = pickHits; j < HITS_PER_TARGET; hit++, j++) {
                if (hit->slot == NO_UNIT) {
                    continue;
                }
                value = 0;
                switch (hit->result) {
                case HIT_NORMAL:
                case HIT_CRITICAL:
                    value = hit->hpDelta < 0 ? -hit->hpDelta : hit->hpDelta;
                    if (hit->slot >= BATTLE_FIRST_ENEMY && gBattle->isMultiEnemy == 1) {
                        multiDamage = (s16)(multiDamage + (value >= 0 ? value : -value));
                    } else {
                        *out++ = SCRIPT_CHANGE_STATS;
                        *out++ = hit->slot;
                        *out++ = -(value >= 0 ? value : -value);
                        *out++ = 0;
                        *out++ = AILMENT_STAYS;
                    }
                    if (fatalHit == 0) {
                        unit = &gBattle->units[hit->slot];
                        if (hit->slot >= BATTLE_FIRST_ENEMY && gBattle->isMultiEnemy == 1) {
                            unit = &gBattle->units[BATTLE_FIRST_ENEMY];
                            for (m = BATTLE_FIRST_ENEMY; m <= BATTLE_LAST_ENEMY; unit++, m++) {
                                if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->core.species) == unit->core.species) {
                                    break;
                                }
                            }
                        }
                        if (hit->hpDelta < 0 && unit->core.hp == 0) {
                            hitLater = 0;
                            for (m = pick + 1; m < ACTION_TARGETS; m++) {
                                for (n = 0; n < HITS_PER_TARGET; n++) {
                                    later = &result->hits[m][n];
                                    if (hit->slot >= BATTLE_FIRST_ENEMY && gBattle->isMultiEnemy == 1) {
                                        if (later->hpDelta < 0 && later->slot >= BATTLE_FIRST_ENEMY) {
                                            hitLater = 1;
                                            break;
                                        }
                                    } else if (later->hpDelta < 0 && later->slot == hit->slot) {
                                        hitLater = 1;
                                        break;
                                    }
                                }
                                if (hitLater == 1) {
                                    break;
                                }
                            }
                            if (hitLater == 0) {
                                fatalHit = 1;
                            }
                        }
                    }
                    if (hit->slot >= BATTLE_FIRST_ENEMY && hit->hpDelta < 0) {
                        Record_UpdateDamage(value);
                    }
                    break;
                case HIT_HEALED:
                    if (hit->mpDelta != 0 && hit->hpDelta != 0) {
                        value = -(hit->mpDelta + 1);
                        value2 = -(hit->hpDelta + 1);
                        *out++ = SCRIPT_CHANGE_STATS;
                        *out++ = hit->slot;
                        *out++ = (value2 < 0 ? -value2 : value2) - 1;
                        *out++ = (value >= 0 ? value : -value) - 1;
                        *out++ = AILMENT_STAYS;
                        noNumbers++;
                    } else if (hit->mpDelta != 0) {
                        value = -(hit->mpDelta + 1);
                        if (hit->mpHealed != 0) {
                            *out++ = SCRIPT_CHANGE_STATS;
                            *out++ = hit->slot;
                            *out++ = 0;
                            *out++ = hit->mpHealed < 0 ? -hit->mpHealed : hit->mpHealed;
                            *out++ = AILMENT_STAYS;
                        } else {
                            *out++ = SCRIPT_CHANGE_STATS;
                            *out++ = hit->slot;
                            *out++ = 0;
                            *out++ = (value >= 0 ? value : -value) - 1;
                            *out++ = AILMENT_STAYS;
                        }
                    } else if (hit->hpDelta != 0) {
                        value = -(hit->hpDelta + 1);
                        *out++ = SCRIPT_CHANGE_STATS;
                        *out++ = hit->slot;
                        *out++ = (value >= 0 ? value : -value) - 1;
                        *out++ = 0;
                        *out++ = AILMENT_STAYS;
                        stat = BattlePanel_GetStat(hit->slot);
                        if (hit->hpDelta > 0 && stat->hp == 0) {
                            /* revived */
                            *out++ = SCRIPT_CHANGE_STATS;
                            *out++ = hit->slot;
                            *out++ = 0;
                            *out++ = 0;
                            *out++ = AILMENT_NONE;
                            if (orderChanged == 0) {
                                orderChanged = 1;
                            }
                            if (hit->slot >= BATTLE_FIRST_ENEMY) {
                                *out++ = SCRIPT_ENEMY_RETURNS;
                                *out++ = hit->slot;
                            }
                        }
                    }
                    if (hit->cured != AILMENT_NONE) {
                        *out++ = SCRIPT_CHANGE_STATS;
                        *out++ = hit->slot;
                        *out++ = 0;
                        *out++ = 0;
                        *out++ = AILMENT_NONE;
                    }
                    break;
                case HIT_STATUS:
                    if (hit->ailment != AILMENT_NONE && hit->ailment != AILMENT_STUN) {
                        value = hit->ailment + WORD_AILMENTS;
                        if (hit->ailment == AILMENT_DEATH) {
                            *out++ = SCRIPT_CHANGE_STATS;
                            *out++ = hit->slot;
                            *out++ = -MAX_HP_MP;
                            *out++ = 0;
                            *out++ = hit->ailment;
                        } else {
                            *out++ = SCRIPT_CHANGE_STATS;
                            *out++ = hit->slot;
                            *out++ = 0;
                            *out++ = 0;
                            *out++ = hit->ailment;
                        }
                    } else if (hit->buff != BUFF_NONE) {
                        value = hit->buff + WORD_BUFFS;
                        if (hit->buff == BUFF_SPEED_UP || hit->buff == BUFF_SPEED_DOWN) {
                            orderChanged = 1;
                        }
                    }
                    break;
                case HIT_MISSED:
                case HIT_NO_EFFECT:
                case HIT_STATUS_FAILED:
                    value = WORD_MISS;
                    break;
                }
                if (noNumbers == 0 && value != 0) {
                    if (hit->mpLost != 0) {
                        *out++ = SCRIPT_NUMBER;
                        *out++ = hit->slot;
                        *out++ = -(hit->mpLost < 0 ? -hit->mpLost : hit->mpLost);

                        *out++ = SCRIPT_CHANGE_STATS;
                        *out++ = hit->slot;
                        *out++ = 0;
                        *out++ = -(hit->mpLost < 0 ? -hit->mpLost : hit->mpLost);
                        *out++ = AILMENT_STAYS;
                    } else if (hit->mpHealed != 0) {
                        *out++ = SCRIPT_NUMBER;
                        *out++ = hit->slot;
                        *out++ = hit->mpHealed < 0 ? -hit->mpHealed : hit->mpHealed;
                        hit->mpDelta = hit->mpHealed < 0 ? -hit->mpHealed : hit->mpHealed;
                    } else {
                        *out++ = SCRIPT_NUMBER;
                        *out++ = hit->slot;
                        *out++ = value;
                    }
                }
                if ((hit->ailment != AILMENT_NONE && hit->ailment != AILMENT_STUN) || hit->cured != AILMENT_NONE ||
                    hit->mpDelta != 0 || hit->hpDelta != 0) {
                    if (hit->slot < BATTLE_FIRST_ENEMY || gBattle->isMultiEnemy != 1) {
                        *out++ = SCRIPT_SHOW_STATS;
                        *out++ = hit->slot;
                        *out++ = 0;
                    }
                }
                if (value > WORD_STUN) {
                    any = 1; /* a word for a buff or an ailment stays longer */
                }
                if (fatalHit == 1) {
                    if (hit->slot != NO_UNIT && hit->slot >= BATTLE_FIRST_ENEMY) {
                        battle = gBattle;
                        unit = &battle->units[hit->slot];
                        if (battle->isMultiEnemy == 1) {
                            for (unit = &battle->units[BATTLE_FIRST_ENEMY], m = 0; m <= BATTLE_LAST_ENEMY; unit++, m++) {
                                if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->core.species) == unit->core.species) {
                                    break;
                                }
                            }
                        }
                    }
                    if (hit->slot >= BATTLE_FIRST_ENEMY) {
                        if (hit->hpDelta < 0) {
                            unit->core.shownHp += hit->hpDelta;
                            if (unit->core.shownHp < 0) {
                                unit->core.shownHp = 0;
                            }
                        }
                        if (unit->core.hp == 0 && hit->hpDelta < 0 && unit->core.shownHp == 0) {
                            *out++ = SCRIPT_ENEMY_FALLS;
                            *out++ = hit->slot;
                            someoneFell = 1;
                        }
                    } else {
                        if (hit->hpDelta < 0) {
                            unit->core.shownHp += hit->hpDelta;
                            if (unit->core.shownHp < 0) {
                                unit->core.shownHp = 0;
                            }
                        }
                        if (unit->core.hp == 0 && hit->hpDelta < 0 && unit->core.shownHp == 0) {
                            someoneFell = 1;
                        }
                    }
                    fatalHit = 0;
                }
            }
            if (multiDamage != 0) {
                *out++ = SCRIPT_CHANGE_STATS;
                *out++ = BATTLE_FIRST_ENEMY;
                multiDamage = multiDamage >= 0 ? multiDamage : -multiDamage;
                *out++ = -multiDamage;
                multiDamage = 0;
                *out++ = 0;
                *out++ = AILMENT_STAYS;

                *out++ = SCRIPT_SHOW_STATS;
                *out++ = BATTLE_FIRST_ENEMY;
                *out++ = multiDamage;
            }
            if (someoneFell != 0) {
                *out++ = SCRIPT_WAIT;
                *out++ = 120;
                removeFallen = 1;
                fatalHit = 0;
            }
            if (orderChanged == 1) {
                *out++ = SCRIPT_REBUILD_CARDS;

                *out++ = SCRIPT_WAIT;
                *out++ = 120;
            }

            *out++ = SCRIPT_WAIT;
            if (any == 0) {
                *out++ = 30;
            } else {
                *out++ = 60;
            }

            /* what the attacker drains */
            if (result->hpDrain[pick] > 0 || result->mpDrain[pick] > 0) {
                if (result->unit <= BATTLE_LAST_OWN && !(openBars & OWN_BAR_OPEN)) {
                    *out++ = SCRIPT_OPEN_BARS;
                    *out++ = BARS_OWN;
                    openBars |= OWN_BAR_OPEN;

                    *out++ = SCRIPT_WAIT;
                    *out++ = 8;
                } else if (result->unit >= BATTLE_FIRST_ENEMY && !(openBars & ENEMY_BAR_OPEN)) {
                    *out++ = SCRIPT_OPEN_BARS;
                    *out++ = BARS_ENEMIES;
                    openBars |= ENEMY_BAR_OPEN;

                    *out++ = SCRIPT_WAIT;
                    *out++ = 8;
                }

                *out++ = SCRIPT_NUMBER;
                *out++ = result->unit;
                *out++ = WORD_DRAIN;

                *out++ = SCRIPT_WAIT;
                *out++ = 60;

                /* with a drain of both HP and MP the second value would stand in the place of a command */
                *out++ = SCRIPT_NUMBER;
                *out++ = result->unit;
                if (result->hpDrain[pick] > 0) {
                    if (result->hpDrain[pick] >= MAX_HP_MP - 1) {
                        result->hpDrain[pick] = MAX_HP_MP;
                    }
                    *out++ = -(result->hpDrain[pick] + 1);

                    *out++ = SCRIPT_ADD_HP;
                    *out++ = result->unit;
                    *out++ = result->hpDrain[pick];

                    *out++ = SCRIPT_CHANGE_STATS;
                    *out++ = result->unit;
                    *out++ = result->hpDrain[pick] < 0 ? -result->hpDrain[pick] : result->hpDrain[pick];
                    *out++ = 0;
                    *out++ = AILMENT_STAYS;
                    hpDrained = result->hpDrain[pick] < 0 ? -result->hpDrain[pick] : result->hpDrain[pick];
                }
                if (result->mpDrain[pick] > 0) {
                    if (result->mpDrain[pick] >= MAX_HP_MP - 1) {
                        result->mpDrain[pick] = MAX_HP_MP;
                    }
                    *out++ = -(result->mpDrain[pick] + 1);

                    *out++ = SCRIPT_ADD_MP;
                    *out++ = result->unit;
                    *out++ = result->mpDrain[pick];

                    *out++ = SCRIPT_CHANGE_STATS;
                    *out++ = result->unit;
                    *out++ = 0;
                    *out++ = result->mpDrain[pick] < 0 ? -result->mpDrain[pick] : result->mpDrain[pick];
                    *out++ = AILMENT_STAYS;
                }

                *out++ = SCRIPT_SHOW_STATS;
                *out++ = result->unit;
                *out++ = 1;

                *out++ = SCRIPT_WAIT;
                *out++ = 30;
            }
            if (fatalHit == 1) { /* never: the loop above has cleared it */
                for (m = 0, hit = pickHits; m < HITS_PER_TARGET; hit++, m++) {
                    if (hit->slot != NO_UNIT && hit->slot >= BATTLE_FIRST_ENEMY) {
                        battle = gBattle;
                        unit = &battle->units[hit->slot];
                        if (battle->isMultiEnemy == 1) {
                            for (unit = &battle->units[BATTLE_FIRST_ENEMY], n = 0; n <= BATTLE_LAST_ENEMY; unit++, n++) {
                                if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->core.species) == unit->core.species) {
                                    break;
                                }
                            }
                        }
                        if (unit->core.hp == 0 && hit->hpDelta < 0) {
                            *out++ = SCRIPT_ENEMY_FALLS;
                            *out++ = hit->slot;
                        }
                    }
                }

                *out++ = SCRIPT_WAIT;
                *out++ = 120;
                removeFallen = 1;
            }

            /* the counter */
            any = 0;
            if (result->counterDamage[pick] < 0) {
                for (j = 0; j < COUNTER_UNITS; j++) {
                    if (result->counterUnits[pick][j] == NO_UNIT) {
                        break;
                    }
                    *out++ = SCRIPT_NUMBER;
                    *out++ = result->counterUnits[pick][j];
                    *out++ = WORD_COUNTER;
                }

                *out++ = SCRIPT_WAIT;
                *out++ = 60;
                if (result->unit <= BATTLE_LAST_OWN && !(openBars & OWN_BAR_OPEN)) {
                    *out++ = SCRIPT_OPEN_BARS;
                    *out++ = BARS_OWN;

                    *out++ = SCRIPT_WAIT;
                    openBars |= OWN_BAR_OPEN;
                    *out++ = 8;
                } else if (result->unit >= BATTLE_FIRST_ENEMY && !(openBars & ENEMY_BAR_OPEN)) {
                    *out++ = SCRIPT_OPEN_BARS;
                    *out++ = BARS_ENEMIES;
                    openBars |= ENEMY_BAR_OPEN;

                    *out++ = SCRIPT_WAIT;
                    *out++ = 8;
                }

                *out++ = SCRIPT_WAIT;
                *out++ = 8;
                if (result->unit >= BATTLE_FIRST_ENEMY) {
                    *out++ = SCRIPT_ENEMY_ANIM;
                    *out++ = result->unit;
                    *out++ = ENEMY_ANIM_HIT;
                    *out++ = 1;
                }

                *out++ = SCRIPT_SOUND;
                *out++ = SOUND_HIT;

                *out++ = SCRIPT_SHAKE;
                *out++ = result->unit;

                *out++ = SCRIPT_FLASH;
                *out++ = result->unit;
                *out++ = FULL_LIGHT;
                *out++ = FULL_LIGHT;
                *out++ = FULL_LIGHT;

                *out++ = SCRIPT_WAIT;
                *out++ = 30;

                *out++ = SCRIPT_NUMBER;
                *out++ = result->unit;
                *out++ = result->counterDamage[pick] < 0 ? -result->counterDamage[pick] : result->counterDamage[pick];

                *out++ = SCRIPT_CHANGE_STATS;
                *out++ = result->unit;
                *out++ = -(result->counterDamage[pick] < 0 ? -result->counterDamage[pick] : result->counterDamage[pick]);
                *out++ = 0;
                *out++ = AILMENT_STAYS;

                *out++ = SCRIPT_ADD_HP;
                *out++ = result->unit;
                *out++ = result->counterDamage[pick];
                if (result->unit >= BATTLE_FIRST_ENEMY) {
                    battle = gBattle;
                    if (battle->isMultiEnemy == 1) {
                        for (unit = &battle->units[BATTLE_FIRST_ENEMY], m = 0; m <= BATTLE_LAST_ENEMY; unit++, m++) {
                            if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->core.species) == unit->core.species) {
                                break;
                            }
                        }
                    } else {
                        unit = &battle->units[result->unit];
                    }
                } else {
                    unit = &gBattle->units[result->unit];
                }

                *out++ = SCRIPT_SHOW_STATS;
                *out++ = result->unit;
                *out++ = 1;

                *out++ = SCRIPT_WAIT;
                *out++ = 30;
                counterSum = (s16)(counterSum + (result->counterDamage[pick] < 0 ? -result->counterDamage[pick]
                                                                                 : result->counterDamage[pick]));
                if (unit->core.hp <= (counterSum >= 0 ? counterSum : -counterSum)) {
                    if (result->targets[pick + 1] != 0) {
                        result->targets[pick + 1] = 0;
                    }
                    killedByCounter = any = 1;
                }
            }
            if (any == 1) {
                if (result->unit >= BATTLE_FIRST_ENEMY) {
                    *out++ = SCRIPT_ENEMY_FALLS;
                    *out++ = result->unit;

                    *out++ = SCRIPT_WAIT;
                    *out++ = 120;
                    removeFallen = 1;
                } else {
                    *out++ = SCRIPT_WAIT;
                    *out++ = 120;
                    removeFallen = 1;
                }
            }

            /* waking up. The ailment is taken off the attacker, not off the unit that wakes: looks like a mistake of the original */
            if (targetSide == 1) {
                for (n = 0, hit = pickHits; n < HITS_PER_TARGET; hit++, n++) {
                    if (hit->slot != NO_UNIT && hit->result <= HIT_CRITICAL && hit->cured == AILMENT_SLEEP) {
                        *out++ = SCRIPT_CHANGE_STATS;
                        *out++ = result->unit;
                        *out++ = 0;
                        *out++ = 0;
                        *out++ = AILMENT_NONE;

                        *out++ = SCRIPT_SHOW_STATS;
                        *out++ = hit->slot;
                        *out++ = 0;

                        *out++ = SCRIPT_WAIT;
                        *out++ = 45;
                    }
                }
            }

            /* ailments and buffs of a hit. state: 1 = there was one, 2 = and the turn order changes with it */
            state = 0;
            any2 = 0;
            for (j = 0, hit = pickHits; j < HITS_PER_TARGET; hit++, j++) {
                if (hit->slot == NO_UNIT) {
                    continue;
                }
                if (hit->result > HIT_CRITICAL) {
                    continue;
                }
                if (hit->ailment == AILMENT_NONE && hit->buff == BUFF_NONE) {
                    continue;
                }
                battle = gBattle;
                unit = &battle->units[hit->slot];
                if (battle->isMultiEnemy == 1) {
                    for (unit = &battle->units[BATTLE_FIRST_ENEMY], n = 0; n <= BATTLE_LAST_ENEMY; unit++, n++) {
                        if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->core.species) == unit->core.species) {
                            break;
                        }
                    }
                }
                if (unit->core.hp == 0) {
                    continue;
                }
                if (hit->slot >= BATTLE_FIRST_ENEMY) {
                    *out++ = SCRIPT_ENEMY_ANIM;
                    *out++ = hit->slot;
                    *out++ = ENEMY_ANIM_HIT;
                    *out++ = 1;
                }

                *out++ = SCRIPT_SOUND;
                *out++ = SOUND_HIT;

                *out++ = SCRIPT_SHAKE;
                *out++ = hit->slot;

                *out++ = SCRIPT_FLASH;
                *out++ = hit->slot;
                *out++ = FULL_LIGHT;
                *out++ = FULL_LIGHT;
                *out++ = FULL_LIGHT;
                if (hit->ailment != AILMENT_NONE) {
                    if (hit->ailment == AILMENT_STUN) {
                        word = WORD_STUN;
                        state = 2;
                        unit = &gBattle->units[hit->slot];
                        unit->core.ailment = AILMENT_NONE;
                        unit->core.poisonDamage = 0;
                        unit->core.ailmentTurns = 0;
                    } else {
                        word = hit->ailment + WORD_AILMENTS;
                        if (hit->ailment == AILMENT_DEATH) {
                            unit = &gBattle->units[hit->slot];
                            hit->hpDelta = -unit->core.hp;
                            *out++ = SCRIPT_ADD_HP;
                            *out++ = hit->slot;
                            *out++ = hit->hpDelta;

                            *out++ = SCRIPT_CHANGE_STATS;
                            *out++ = hit->slot;
                            *out++ = -MAX_HP_MP;
                            *out++ = 0;
                            *out++ = AILMENT_DEATH;
                            any2 = 1;
                        } else {
                            *out++ = SCRIPT_CHANGE_STATS;
                            *out++ = hit->slot;
                            *out++ = 0;
                            *out++ = 0;
                            *out++ = hit->ailment;

                            *out++ = SCRIPT_SHOW_STATS;
                            *out++ = hit->slot;
                            *out++ = 0;
                        }
                    }
                } else if (hit->buff != BUFF_NONE) {
                    word = hit->buff + WORD_BUFFS;
                    if (hit->buff == BUFF_SPEED_UP || hit->buff == BUFF_SPEED_DOWN) {
                        state = 2;
                    }
                }

                *out++ = SCRIPT_NUMBER;
                if (state == 0) {
                    state = 1;
                }
                *out++ = hit->slot;
                *out++ = word;

                *out++ = SCRIPT_SHOW_STATS;
                *out++ = hit->slot;
                *out++ = 0;
            }
            if (state == 2) {
                state = 1;
                *out++ = SCRIPT_REBUILD_CARDS;
            }
            if (state == 1) {
                *out++ = SCRIPT_WAIT;
                *out++ = 60;
            }
            if (any2 == 1) {
                for (n = 0, hit = pickHits; n < HITS_PER_TARGET; hit++, n++) {
                    if (hit->slot != NO_UNIT && hit->slot >= BATTLE_FIRST_ENEMY) {
                        unit = &gBattle->units[hit->slot];
                        if (hit->ailment == AILMENT_DEATH) {
                            *out++ = SCRIPT_ENEMY_FALLS;
                            *out++ = hit->slot;
                        }
                    }
                }

                *out++ = SCRIPT_WAIT;
                *out++ = 120;
                removeFallen = 1;
            }
        }
        if (openBars != 0) {
            *out++ = SCRIPT_CLOSE_BARS;
            if ((openBars & OWN_BAR_OPEN) && (openBars & ENEMY_BAR_OPEN)) {
                *out++ = BARS_OWN_AND_ENEMIES_BEHIND;
            } else if (openBars & OWN_BAR_OPEN) {
                *out++ = BARS_OWN;
            } else {
                *out++ = BARS_ENEMIES;
            }

            *out++ = SCRIPT_WAIT;
            *out++ = 10;
            openBars = 0;
        }
    } else if (result->move >= COMMAND_CONFUSED && result->move <= COMMAND_WILD) {
        *out++ = SCRIPT_MESSAGE;
        if (result->move == COMMAND_CONFUSED) {
            *out++ = MESSAGE_CONFUSED;
        } else if (result->move == COMMAND_PARALYZED) {
            *out++ = MESSAGE_PARALYZED;
        } else if (result->move == COMMAND_ASLEEP) {
            *out++ = MESSAGE_ASLEEP;
        } else if (result->move == COMMAND_DISOBEYS) {
            *out++ = MESSAGE_DISOBEYS;
        } else {
            *out++ = MESSAGE_WILD;
        }
        *out++ = 0;

        *out++ = SCRIPT_WAIT;
        *out++ = 75;
        if (gBattle->targetSide == 0 && side == 0) {
            openBars |= OWN_BAR_OPEN;
        }
    } else if (result->move == COMMAND_GUARD) {
        *out++ = SCRIPT_MESSAGE;
        *out++ = MESSAGE_GUARD;
        *out++ = 0;

        *out++ = SCRIPT_WAIT;
        *out++ = 75;
    } else if (result->move == COMMAND_BOSS_CHANGE) {
        *out++ = SCRIPT_MESSAGE;
        *out++ = MESSAGE_BOSS_CHANGE;
        *out++ = 0;

        *out++ = SCRIPT_WAIT;
        *out++ = 75;

        *out++ = SCRIPT_SOUND;
        *out++ = SOUND_CHANGE;

        *out++ = SCRIPT_FLASH;
        *out++ = result->unit;
        *out++ = FULL_LIGHT;
        *out++ = FULL_LIGHT;
        *out++ = FULL_LIGHT;

        *out++ = SCRIPT_WAIT;
        *out++ = 30;
    } else if (result->move == COMMAND_SURRENDER) {
        *out++ = SCRIPT_MESSAGE;
        *out++ = MESSAGE_SURRENDER;
        *out++ = 0;

        *out++ = SCRIPT_WAIT;
        *out++ = 75;
    } else if (side == 0) {
        /* COMMAND_FLEE */
        *out++ = SCRIPT_MESSAGE;
        *out++ = MESSAGE_FLEE_TRIES;
        *out++ = 0;

        *out++ = SCRIPT_WAIT;
        *out++ = 75;

        *out++ = SCRIPT_MESSAGE;
        *out++ = MESSAGE_FLEE_DOT_1;
        *out++ = 0;

        *out++ = SCRIPT_WAIT;
        *out++ = 30;

        *out++ = SCRIPT_MESSAGE;
        *out++ = MESSAGE_FLEE_DOT_2;
        *out++ = 0;

        *out++ = SCRIPT_WAIT;
        *out++ = 30;

        *out++ = SCRIPT_MESSAGE;
        *out++ = MESSAGE_FLEE_DOT_3;
        *out++ = 0;

        *out++ = SCRIPT_WAIT;
        *out++ = 30;

        *out++ = SCRIPT_MESSAGE;
        if (result->hits[0][0].result == HIT_ESCAPED) {
            *out++ = MESSAGE_FLED;
        } else {
            *out++ = MESSAGE_FLEE_FAILED;
        }
        *out++ = 0;
        if (result->hits[0][0].result == HIT_ESCAPED) {
            *out++ = SCRIPT_SOUND;
            *out++ = SOUND_FLED;
        }

        *out++ = SCRIPT_WAIT;
        *out++ = 75;
    } else {
        for (m = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; m <= BATTLE_LAST_ENEMY; unit++, m++) {
            if (unit->slot != NO_UNIT && unit->slot == result->unit) {
                for (mask = unit->position, j = 0; j < BATTLE_COLUMNS; j++) {
                    if (mask & (POSITION_FIRST >> j)) {
                        BattleSprite_GetAttackPoint(j, &x, &y);
                        break;
                    }
                }
                break;
            }
        }
        *out++ = SCRIPT_CAMERA;
        *out++ = x;
        *out++ = y;
        *out++ = 10;

        *out++ = SCRIPT_WAIT;
        *out++ = 10;

        *out++ = SCRIPT_MESSAGE;
        *out++ = MESSAGE_ENEMY_FLEES;
        *out++ = 0;

        *out++ = SCRIPT_WAIT;
        *out++ = 10;

        *out++ = SCRIPT_ENEMY_FALLS;
        *out++ = result->unit;

        *out++ = SCRIPT_WAIT;
        *out++ = 45;
    }

    /* poison */
    if (Battle_CheckEnd(1) == 0) {
        actor = &gBattle->units[result->unit];
        if (actor->core.hp > 0 && actor->core.poisonDamage < 0 && killedByCounter == 0) {
            if (result->unit <= BATTLE_LAST_OWN && !(openBars & OWN_BAR_OPEN)) {
                *out++ = SCRIPT_OPEN_BARS;
                openBars |= OWN_BAR_OPEN;
                *out++ = BARS_OWN;

                *out++ = SCRIPT_WAIT;
                *out++ = 8;
            } else if (result->unit >= BATTLE_FIRST_ENEMY && !(openBars & ENEMY_BAR_OPEN)) {
                *out++ = SCRIPT_OPEN_BARS;
                *out++ = BARS_ENEMIES;
                openBars |= ENEMY_BAR_OPEN;

                *out++ = SCRIPT_WAIT;
                *out++ = 8;
            }

            *out++ = SCRIPT_ADD_HP;
            *out++ = result->unit;
            *out++ = actor->core.poisonDamage;

            *out++ = SCRIPT_NUMBER;
            *out++ = result->unit;
            *out++ = WORD_AILMENTS + AILMENT_POISON;

            *out++ = SCRIPT_SOUND;
            *out++ = SOUND_HIT;

            *out++ = SCRIPT_SHAKE;
            *out++ = result->unit;

            *out++ = SCRIPT_WAIT;
            *out++ = 30;

            *out++ = SCRIPT_WAIT;
            *out++ = 60;
            found = 0;
            value2 = actor->core.poisonDamage < 0 ? -actor->core.poisonDamage : actor->core.poisonDamage;

            *out++ = SCRIPT_NUMBER;
            *out++ = result->unit;
            *out++ = value2;

            *out++ = SCRIPT_CHANGE_STATS;
            *out++ = result->unit;
            *out++ = -(value2 < 0 ? -value2 : value2);
            *out++ = 0;
            *out++ = AILMENT_STAYS;

            /* does it fall? The drains and counters are not in core.hp yet, the script adds them */
            if (counterSum != 0) {
                poison = actor->core.poisonDamage < 0 ? -actor->core.poisonDamage : actor->core.poisonDamage;
                counterSum = counterSum < 0 ? -counterSum : counterSum;
                if (actor->core.hp + hpDrained - counterSum <= poison) {
                    found = 1;
                }
            } else {
                poison = actor->core.poisonDamage < 0 ? -actor->core.poisonDamage : actor->core.poisonDamage;
                if (actor->core.hp + hpDrained <= poison) {
                    found = 1;
                }
            }

            *out++ = SCRIPT_SHOW_STATS;
            *out++ = result->unit;
            *out++ = 0;

            *out++ = SCRIPT_WAIT;
            *out++ = 30;
            if (found == 1) {
                if (result->unit >= BATTLE_FIRST_ENEMY) {
                    *out++ = SCRIPT_ENEMY_FALLS;
                    *out++ = result->unit;

                    *out++ = SCRIPT_WAIT;
                    *out++ = 120;
                    removeFallen = 1;
                } else {
                    *out++ = SCRIPT_WAIT;
                    *out++ = 120;
                    removeFallen = 1;
                }
            }
        }
    }
    if (removeFallen != 0) {
        *out++ = SCRIPT_REMOVE_FALLEN;

        *out++ = SCRIPT_WAIT;
        *out++ = 60;
    }
    if (openBars != 0) {
        *out++ = SCRIPT_CLOSE_BARS;
        if ((openBars & OWN_BAR_OPEN) && (openBars & ENEMY_BAR_OPEN)) {
            *out++ = BARS_OWN_AND_ENEMIES_BEHIND;
        } else if (openBars & OWN_BAR_OPEN) {
            *out++ = BARS_OWN;
        } else {
            *out++ = BARS_ENEMIES;
        }

        *out++ = SCRIPT_WAIT;
        *out++ = 10;
    }

    *out++ = SCRIPT_END;
    *out++ = side != 0 ? 1 : 0;
}

/* 0x0223DDC4 runs the command list that BattleScript_Write has written, from BattleTask.pc on, until a command waits; the commands and
   their parameters stand at SCRIPT_BEGIN. TRUE after SCRIPT_END, the next state of the battle is then set. What the commands have
   started (message, numbers, shakes, flashes, animations, camera, fades) goes on in every frame, also while the list waits.
   An enemy that is one of the parts of a big one stands for all of them: numbers aside, what is shown is shown for every part, but
   only once.
   param1 to param5 hold the parameters of the command, usually in this order; all commands share them, the registers show it */
BOOL BattleScript_Run(BattleTask *task) {
    u8 result;          /* SCRIPT_GOES_ON, SCRIPT_PAUSES, SCRIPT_IS_OVER */
    s16 offsetX;        /* of an effect */
    s16 offsetY;
    s16 param3;
    s16 param4;
    u16 effect;
    u16 param;          /* the same parameters without sign */
    u16 partColumn;     /* column of the first part of a big enemy */
    s16 unitOrBg;       /* the unit or the background of the command */
    s16 param2;
    s32 i;
    s32 j;
    s32 k;
    s16 mask;           /* of positions */
    u8 columns;         /* how many are in the mask; also: number of a column */
    s32 index;          /* number of the picture of an enemy: the enemies that are there, counted */
    u8 nth;
    s16 sumX;
    s16 sumY;
    s16 unusedX;
    s16 hitX;
    s16 hitY;
    s16 param1;
    BattleUnit *unit;
    s16 param5;
    RisingNumber *number;
    BattleShake *shake;
    QueuedSprite *sprite;
    EnemyPic *picture;
    s32 allParts;       /* 1 = a big enemy, for which it has not been started yet */
    BattleFlash *flash;
    s8 *animated;
    s32 cameraX;
    s32 cameraY;
    EnemyFade *unusedFade;
    s32 image;
    s32 isFurtherPart;
    ShownStat *shown;
    BattleLayer *layers;
    BattleLayer *layer;
    ScreenCopy copy;
    BgScrollAnim *scroll;
    u16 colorOrWait;
    Split32 speedX;
    Split32 speedY;
    u8 palette;
    s32 step;
    u32 unusedIndex;
    u32 size;
    u8 single;

    result = SCRIPT_GOES_ON;
    if (task->wait > 0) {
        task->wait--;
    } else {
    do { /* one command after the other; not indented, so that the long switch stays readable */
    switch (*task->pc++) {
    case SCRIPT_BEGIN:
        task->pc++;
        gBattle->messageFrames = 0;
        for (i = 0; i < BATTLE_UNITS; i++) {
            gBattle->numbers[i].id = NO_UNIT;
            gBattle->shakes[i].id = NO_UNIT;
            gBattle->flashes[i].id = NO_UNIT;
        }
        for (i = 0; i < ENEMY_PLACES; i++) {
            gBattle->animatedEnemies[i] = -1;
            gBattle->fallingEnemies[i].id = -1;
        }
        for (i = 0; i < 4; i++) {
            gBattle->scriptGraphicsMain[i] = gBattle->scriptGraphicsSub[i] = gBattle->layerPalettesMain[i] =
                gBattle->layerFadesMain[i] = gBattle->layerPalettesSub[i] = gBattle->layerFadesSub[i] = NO_FADE;
            gBattle->bgPosMain[i].x.w = gBattle->bgPosMain[i].y.w = gBattle->bgPosSub[i].x.w = gBattle->bgPosSub[i].y.w =
                gBattle->bgAnimMain[i].count = gBattle->bgAnimSub[i].count = 0;
        }
        gBattle->subFade = NO_FADE;
        gBattle->scriptCameraFrames = 0;
        BattleBg_DisableTouch();
        BgEffect_StartMain();
        BgEffect_StartSub();
        BgEffect_SetOffset(0, 0);
        Background_SetScrollMain(0, 0, 0);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Sprite_SetAllPrioritiesMain(1);
        BattleSprite_SetAllPriorities(3, BATTLE_SPRITE_MAIN);
        break;
    case SCRIPT_END:
        param1 = *task->pc++;
        BgEffect_EndMain();
        BgEffect_EndSub();
        if (param1 == 1) {
            gBattle->barsAction = BARS_CLOSE;
            gBattle->barsKind = BARS_OWN_AND_ENEMIES_BEHIND;
            Background_SetPrioritiesMain(1, 2, 0, 3);
            Sprite_SetAllPrioritiesMain(0);
        }
        Background_SetPrioritiesMain(1, 2, 0, 3);
        BattleSprite_SetAllPriorities(2, BATTLE_SPRITE_MAIN);
        BattleBg_EnableTouch();
        result = SCRIPT_IS_OVER;
        task->state++;
        break;
    case SCRIPT_MESSAGE:
        param1 = *task->pc++;
        Battle_ShowMessage(param1, *task->pc++);
        gBattle->messageFrames = MESSAGE_FRAMES;
        break;
    case SCRIPT_EFFECT:
        /* Where the effect is put: a gap of one column between the targets is filled first (two targets, or four without the middle
           one). Then the mean of all targets; with two or four of them x is that of the first or second one, because no column is in
           the middle */
        task->pc++;
        mask = *task->pc++;
        task->pc++;
        effect = *task->pc++;
        columns = 0;
        for (k = 0; k < BATTLE_COLUMNS; k++) {
            if (mask & (POSITION_FIRST >> k)) {
                columns++;
            }
        }
        if (columns == 2) {
            if ((mask & (POSITION_FIRST >> 1)) && (mask & (POSITION_FIRST >> 3))) {
                mask |= POSITION_FIRST >> 2;
                columns = 3;
            } else if ((mask & POSITION_FIRST) && (mask & (POSITION_FIRST >> 2))) {
                mask |= POSITION_FIRST >> 1;
                columns = 3;
            } else if ((mask & (POSITION_FIRST >> 2)) && (mask & (POSITION_FIRST >> 4))) {
                mask |= POSITION_FIRST >> 3;
                columns = 3;
            }
        } else if (columns == 4) {
            if (!(mask & (POSITION_FIRST >> 2))) {
                mask |= POSITION_FIRST >> 2;
                columns = 5;
            }
        }
        if (effect & 1) {
            /* the version for the own side: the place is worked out from the columns */
            if (columns == 2) {
                for (k = 0; k < BATTLE_COLUMNS; k++) {
                    if (mask & (POSITION_FIRST >> k)) {
                        offsetX = k * COLUMN_WIDTH - 96;
                        offsetY = 40;
                        break;
                    }
                }
            } else if (columns == 4) {
                nth = 0;
                for (k = 0; k < BATTLE_COLUMNS; k++) {
                    if (mask & (POSITION_FIRST >> k)) {
                        nth++;
                        if (nth == 2) {
                            offsetX = k * COLUMN_WIDTH - 96;
                            offsetY = 40;
                            break;
                        }
                    }
                }
            } else {
                sumY = 0;
                sumX = 0;
                for (k = 0; k < BATTLE_COLUMNS; k++) {
                    if (mask & (POSITION_FIRST >> k)) {
                        sumX += k * COLUMN_WIDTH + 32;
                        sumY += 152;
                    }
                }
                offsetX = sumX / columns - 128;
                offsetY = sumY / columns - 112;
            }
            offsetX /= 8;
            offsetY /= 8;
            BgEffect_SetOffset(offsetX, -1);
        } else {
            /* the version for the enemies: the place is that of their hit points, less the scrolling of the background. All parts of a
               big enemy take y from its first part */
            if (gBattle->isMultiEnemy == 1) {
                for (k = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; k <= BATTLE_LAST_ENEMY; unit++, k++) {
                    if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->id) == unit->id) {
                        for (j = 0; j < BATTLE_COLUMNS; j++) {
                            if (unit->position & (POSITION_FIRST >> j)) {
                                partColumn = (u8)j;
                                break;
                            }
                        }
                    }
                }
            }
            if (columns == 2) {
                nth = 0;
                index = 0;
                sumY = 0;
                for (k = 0; k < BATTLE_COLUMNS; k++) {
                    if (mask & (POSITION_FIRST >> k)) {
                        nth++;
                        if (BattleSprite_FindHitPoint(k, &hitX, &hitY) == 1) {
                            if (gBattle->isMultiEnemy == 1) {
                                BattleSprite_FindHitPoint(partColumn, &unusedX, &hitY);
                            }
                            sumY += hitY;
                            index = (u8)(index + 1);
                        }
                        if (nth == 1) {
                            offsetX = hitX;
                        }
                    }
                }
                offsetY = sumY / index;
            } else if (columns == 4) {
                nth = 0;
                index = 0;
                sumY = 0;
                for (k = 0; k < BATTLE_COLUMNS; k++) {
                    if (mask & (POSITION_FIRST >> k)) {
                        nth++;
                        if (BattleSprite_FindHitPoint(k, &hitX, &hitY) == 1) {
                            if (gBattle->isMultiEnemy == 1) {
                                BattleSprite_FindHitPoint(partColumn, &unusedX, &hitY);
                            }
                            sumY += hitY;
                            index = (u8)(index + 1);
                        }
                        if (nth == 2) {
                            offsetX = hitX;
                        }
                    }
                }
                offsetY = sumY / index;
            } else {
                sumY = 0;
                sumX = 0;
                for (k = 0; k < BATTLE_COLUMNS; k++) {
                    if (mask & (POSITION_FIRST >> k)) {
                        BattleSprite_FindHitPoint(k, &hitX, &hitY);
                        if (gBattle->isMultiEnemy == 1) {
                            BattleSprite_FindHitPoint(partColumn, &unusedX, &hitY);
                        }
                        sumX += hitX;
                        sumY += hitY;
                    }
                }
                offsetX = sumX / columns;
                offsetY = sumY / columns;
            }
            offsetX = (s16)(offsetX - gBattleBgScroll.backX.h.hi) / 8;
            offsetY = (s16)(offsetY - gBattleBgScroll.backY.h.hi) / 8;
            BgEffect_SetOffset(offsetX - 16, offsetY - 12);
        }
        EffectScript_Play(effect);
        break;
    case SCRIPT_SOUND:
        Battle_QueueSound(*task->pc++, 0);
        break;
    case SCRIPT_NUMBER:
        param1 = *task->pc++;
        param5 = *task->pc++;
        for (i = 0, number = gBattle->numbers; i < BATTLE_UNITS; number++, i++) {
            if (number->id == NO_UNIT) {
                number->id = param1;
                if (param5 < WORD_STUN) {
                    number->slow = 0;
                    number->timer = NUMBER_FRAMES;
                } else {
                    number->slow = 1;
                    number->timer = WORD_FRAMES;
                }
                number->y.w = 0;
                number->x.w = 0;
                if (param1 <= BATTLE_LAST_OWN) {
                    for (j = 0; j < FRONT_UNITS; j++) {
                        if (param1 == gBattle->formationList[j]) {
                            break;
                        }
                    }
                    sprite = QueuedSprite_Find(BattlePanel_GetFrameSprite((s8)param1));
                    number->x.h.hi = sprite->x.h.hi + 25;
                    number->y.h.hi = sprite->y.h.hi - 28;
                } else if (param1 >= BATTLE_FIRST_ENEMY && param1 <= BATTLE_LAST_ENEMY) {
                    for (j = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; j <= BATTLE_LAST_ENEMY; unit++, j++) {
                        if (unit->slot != NO_UNIT) {
                            if (unit->slot == param1) {
                                s32 column;

                                for (column = 0; column < BATTLE_COLUMNS; column++) {
                                    if (unit->position == (POSITION_FIRST >> column)) {
                                        columns = column;
                                        break;
                                    }
                                }
                                break;
                            }
                            index = (u8)(index + 1); /* not used here */
                        }
                    }
                    number->x.h.hi = columns * COLUMN_WIDTH + 33;
                    number->y.h.hi = 48;
                }
                number->sprite = BattleNumber_Create(param5, number->x.h.hi, number->y.h.hi, 1);
                break;
            }
        }
        break;
    case SCRIPT_SHAKE:
        param1 = *task->pc++;
        allParts = 0;
        if (param1 >= BATTLE_FIRST_ENEMY && param1 <= BATTLE_LAST_ENEMY && gBattle->isMultiEnemy == 1) {
            for (i = 0, shake = gBattle->shakes; i < BATTLE_UNITS; shake++, i++) {
                if ((s8)(shake->id & ~SHAKE_PICTURE_ONLY) == (s8)param1) {
                    break;
                }
            }
            if (i < BATTLE_UNITS) {
                break;
            }
            allParts = 1;
        }
        shake = gBattle->shakes;
        if (allParts == 0) {
            for (k = 0; k < BATTLE_UNITS; shake++, k++) {
                if (shake->id == NO_UNIT) {
                    shake->id = param1;
                    shake->timer = SHAKE_FRAMES;
                    if (param1 <= BATTLE_LAST_OWN) {
                        sprite = QueuedSprite_Find(BattlePanel_GetFrameSprite((s8)param1));
                        if (sprite != NULL) {
                            shake->x.w = sprite->x.w;
                            shake->y.w = sprite->y.w;
                        } else {
                            shake->x.w = 0;
                            shake->y.w = 0;
                        }
                    } else if (param1 >= BATTLE_FIRST_ENEMY && param1 <= BATTLE_LAST_ENEMY) {
                        sprite = QueuedSprite_Find(BattlePanel_GetFrameSprite((s8)param1));
                        if (sprite != NULL) {
                            shake->x.w = sprite->x.w;
                            shake->y.w = sprite->y.w;
                        } else {
                            shake->x.w = 0;
                            shake->y.w = 0;
                        }
                        sprite = QueuedSprite_Find(param1 + (SPRITE_ENEMY_ICONS - BATTLE_FIRST_ENEMY));
                        shake->iconX.w = sprite->x.w;
                        shake->iconY.w = sprite->y.w;
                        picture = BattleSprite_Get(param1 - BATTLE_FIRST_ENEMY, BATTLE_SPRITE_MAIN);
                        if (picture != NULL) {
                            shake->pictureX = picture->x.w;
                            shake->pictureY = picture->y.w;
                        } else {
                            shake->pictureX = SCREEN_WIDTH;
                            shake->pictureY = SCREEN_HEIGHT;
                        }
                    }
                    break;
                }
            }
        } else {
            for (index = 0, k = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; k < BATTLE_UNITS; unit++, k++) {
                if (unit->slot != NO_UNIT) {
                    for (j = 0, shake = gBattle->shakes; j < BATTLE_UNITS; shake++, j++) {
                        if (shake->id == NO_UNIT) {
                            shake->id = k;
                            shake->timer = SHAKE_FRAMES;
                            if (MultiEnemy_GetFirstPart(unit->id) == unit->id) {
                                sprite = QueuedSprite_Find(BattlePanel_GetFrameSprite((s8)k));
                                shake->x.w = sprite->x.w;
                                shake->y.w = sprite->y.w;
                                sprite = QueuedSprite_Find(k + (SPRITE_ENEMY_ICONS - BATTLE_FIRST_ENEMY));
                                shake->iconX.w = sprite->x.w;
                                shake->iconY.w = sprite->y.w;
                            } else {
                                shake->id |= SHAKE_PICTURE_ONLY;
                            }
                            picture = BattleSprite_Get(index, BATTLE_SPRITE_MAIN);
                            if (picture != NULL) {
                                shake->pictureX = picture->x.w;
                                shake->pictureY = picture->y.w;
                            }
                            index = (u8)(index + 1);
                            break;
                        }
                    }
                }
            }
        }
        break;
    case SCRIPT_FLASH:
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        allParts = 0;
        if (param1 >= BATTLE_FIRST_ENEMY && param1 <= BATTLE_LAST_ENEMY && gBattle->isMultiEnemy == 1) {
            for (k = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; k <= BATTLE_LAST_ENEMY; unit++, k++) {
                if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->id) == unit->id) {
                    for (j = 0, flash = gBattle->flashes; j < BATTLE_UNITS; flash++, j++) {
                        if (flash->id == j) { /* as in the original: j is the place in the list, not the unit (k) */
                            break;
                        }
                    }
                    break;
                }
            }
            if (j < BATTLE_UNITS) {
                break;
            }
            allParts = 1;
        }
        if (allParts == 0) {
            for (k = 0, flash = gBattle->flashes; k < BATTLE_UNITS; flash++, k++) {
                if (flash->id == NO_UNIT) {
                    flash->id = param1;
                    flash->timer = FLASH_FRAMES;
                    flash->color = param4 + ((param2 << 10) + (param3 << 5));
                    break;
                }
            }
        } else {
            for (k = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; k < BATTLE_UNITS; unit++, k++) {
                if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->core.species) == unit->core.species) {
                    for (j = 0, flash = gBattle->flashes; j < BATTLE_UNITS; flash++, j++) {
                        if (flash->id == NO_UNIT) {
                            flash->id = k;
                            flash->timer = FLASH_FRAMES;
                            flash->color = param4 + ((param2 << 10) + (param3 << 5));
                            break;
                        }
                    }
                    break;
                }
            }
        }
        break;
    case SCRIPT_ENEMY_ANIM:
    {
        Battle *battle;

        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        allParts = 0;
        if (param1 >= BATTLE_FIRST_ENEMY && param1 <= BATTLE_LAST_ENEMY && (battle = gBattle)->isMultiEnemy == 1) {
            /* animated: first the slots of the units, then the list */
            animated = &battle->units[BATTLE_FIRST_ENEMY].slot;
            for (k = BATTLE_FIRST_ENEMY, index = 0; k <= BATTLE_LAST_ENEMY; animated += sizeof(BattleUnit), k++) {
                if (*animated != NO_UNIT) {
                    if (*animated == param1) {
                        for (j = 0, animated = battle->animatedEnemies; j < ENEMY_PLACES; animated++, j++) {
                            if (*animated == index) {
                                break;
                            }
                        }
                        break;
                    }
                    index = (u8)(index + 1);
                }
            }
            if (j < ENEMY_PLACES) {
                break;
            }
            allParts = 1;
        }
        if (allParts == 0) {
            for (k = 0, animated = gBattle->animatedEnemies; k < ENEMY_PLACES; animated++, k++) {
                if (*animated == -1) {
                    unit = &gBattle->units[BATTLE_FIRST_ENEMY];
                    for (j = BATTLE_FIRST_ENEMY, index = 0; j <= BATTLE_LAST_ENEMY; unit++, j++) {
                        if (unit->slot != NO_UNIT) {
                            if (unit->slot == param1) {
                                break;
                            }
                            index = (u8)(index + 1);
                        }
                    }
                    *animated = index;
                    BattleSprite_SetAnim(*animated, param2, param3, BATTLE_SPRITE_MAIN);
                    break;
                }
            }
        } else {
            param = param2;
            for (k = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY], index = 0; k < BATTLE_UNITS; unit++, k++) {
                if (unit->slot != NO_UNIT) {
                    for (j = 0, animated = gBattle->animatedEnemies; j < ENEMY_PLACES; animated++, j++) {
                        if (*animated == -1) {
                            *animated = index;
                            BattleSprite_SetAnim(*animated, param, param3, BATTLE_SPRITE_MAIN);
                            break;
                        }
                    }
                    index = (u8)(index + 1);
                }
            }
        }
        break;
    }
    case SCRIPT_CAMERA:
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        cameraY = 0;
        ((Split32 *)&cameraY)->h.hi = param2 - SCREEN_HEIGHT / 2;
        cameraX = 0;
        ((Split32 *)&cameraX)->h.hi = param1 - SCREEN_WIDTH / 2;
        cameraX -= gBattleBgScroll.backX.w;
        cameraY -= gBattleBgScroll.backY.w;
        cameraX = cameraX / param3;
        cameraY = cameraY / param3;
        gBattle->scriptCameraX = cameraX;
        gBattle->scriptCameraY = cameraY;
        gBattle->scriptCameraFrames = param3;
        break;
    case SCRIPT_ENEMY_FALLS:
        /* counts it as defeated (SpeciesCount_AddDefeated), except in a wireless battle; of a big enemy only the first part. An enemy
           that flees gets this command too, so it counts as defeated as well */
    {
        EnemyFade *enemyFade;
        BattleUnit *enemy;

        param1 = *task->pc++;
        for (i = 0, enemyFade = gBattle->fallingEnemies; i < ENEMY_PLACES; enemyFade++, i++) {
            if (enemyFade->id == -1) {
                j = BATTLE_FIRST_ENEMY;
                index = 0;
                enemy = &gBattle->units[BATTLE_FIRST_ENEMY];
                if (gBattle->isMultiEnemy == 1) {
                    for (; j <= BATTLE_LAST_ENEMY; enemy++, j++) {
                        if (enemy->slot != NO_UNIT) {
                            if (MultiEnemy_GetFirstPart(enemy->core.species) == enemy->core.species) {
                                break;
                            }
                            index = (u8)(index + 1);
                        }
                    }
                    /* as in the original: enemyFade does not move on, so this is never found (it is a free one, -1) */
                    for (j = 0; j < ENEMY_PLACES; j++) {
                        if (enemyFade->id == index) {
                            break;
                        }
                    }
                    if (j < ENEMY_PLACES) {
                        goto commandDone; /* out of the loop and without the sound */
                    }
                } else {
                    for (; j <= BATTLE_LAST_ENEMY; enemy++, j++) {
                        if (enemy->slot != NO_UNIT) {
                            if (enemy->slot == param1) {
                                break;
                            }
                            index = (u8)(index + 1);
                        }
                    }
                }
                enemyFade->id = index;
                enemyFade->timer = FALL_FRAMES;
                picture = BattleSprite_Get(index, BATTLE_SPRITE_MAIN);
                if (picture != NULL) {
                    enemyFade->fade = Palette_FadeOutMain(picture->palette * PALETTE_COLORS + COLORS_OBJ_EXT, PALETTE_COLORS,
                                                          COLOR_WHITE, 1, 1);
                }
                if (LacksBattleFlag(BATTLE_FLAG_LINK)) {
                    SpeciesCount_AddDefeated(enemy->core.species, 1);
                }
                break;
            }
        }
        Battle_QueueSound(SOUND_FALLS, 0);
        break;
    }
    case SCRIPT_ENEMY_RETURNS:
    {
        EnemyFade *enemyFade;
        BattleUnit *enemy;

        param1 = *task->pc++;
        for (i = 0, enemyFade = gBattle->returningEnemies; i < ENEMY_PLACES; enemyFade++, i++) {
            if (enemyFade->id == -1) {
                j = BATTLE_FIRST_ENEMY;
                index = 0;
                enemy = &gBattle->units[BATTLE_FIRST_ENEMY];
                if (gBattle->isMultiEnemy == 1) {
                    for (; j <= BATTLE_LAST_ENEMY; enemy++, j++) {
                        if (enemy->slot != NO_UNIT) {
                            if (MultiEnemy_GetFirstPart(enemy->core.species) == enemy->core.species) {
                                break;
                            }
                            index = (u8)(index + 1);
                        }
                    }
                    for (j = 0; j < ENEMY_PLACES; j++) {
                        if (enemyFade->id == index) {
                            break;
                        }
                    }
                    if (j < ENEMY_PLACES) {
                        goto commandDone;
                    }
                } else {
                    for (; j <= BATTLE_LAST_ENEMY; enemy++, j++) {
                        if (enemy->slot != NO_UNIT) {
                            if (enemy->slot == param1) {
                                break;
                            }
                            index = (u8)(index + 1);
                        }
                    }
                }
                enemyFade->id = index;
                enemyFade->timer = 0;
                single = gBattle->isMultiEnemy == 0;
                image = Species_GetBattleSprite(enemy->core.species);
                if (image != NO_PICTURE) {
                    for (j = 0; j < BATTLE_COLUMNS; j++) {
                        if (enemy->position == (POSITION_FIRST >> j)) {
                            columns = j;
                            break;
                        }
                    }
                    BattleSprite_Create(image, -1, -1, index, index, columns, gBattle->isMultiEnemy, single, BATTLE_SPRITE_MAIN);
                    BattleSprite_SetAnim(index, 0, ANIM_FOREVER, BATTLE_SPRITE_MAIN);
                    if (gBattle->isMultiEnemy == 1 && MultiEnemy_GetFirstPart(enemy->id) != enemy->id) {
                        isFurtherPart = 1;
                    } else {
                        isFurtherPart = 0;
                    }
                    BattleSprite_ClearFlags(index, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
                    picture = BattleSprite_Get(index, BATTLE_SPRITE_MAIN);
                    enemyFade->fade = Palette_FadeInMain(picture->palette * PALETTE_COLORS + COLORS_OBJ_EXT, PALETTE_COLORS,
                                                         COLOR_WHITE, 1, 1);
                    if (isFurtherPart != 0) {
                        BattleSprite_ClearFlags(index, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
                    }
                }
                break;
            }
        }
        Battle_QueueSound(SOUND_RETURNS, 0);
        break;
    }
    case SCRIPT_OPEN_BARS:
        param1 = *task->pc++;
        gBattle->barsAction = BARS_OPEN;
        gBattle->barsKind = param1;
        gBattle->barsStep = 1;
        if (gBattle->messageOpen == 1) {
            QueuedSprite_SetPriority(SPRITE_MESSAGE, 2);
        }
        break;
    case SCRIPT_CLOSE_BARS:
        param1 = *task->pc++;
        gBattle->barsAction = BARS_CLOSE;
        gBattle->barsKind = param1;
        gBattle->barsStep = 8;
        break;
    case SCRIPT_SHOW_STATS:
        unitOrBg = *task->pc++;
        param2 = *task->pc++;
        if (unitOrBg <= BATTLE_LAST_OWN) {
            FrontPanels_Show();
            BattleStats_Show(unitOrBg, param2);
        } else if (gBattle->isMultiEnemy == 1) {
            for (k = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; k <= BATTLE_LAST_ENEMY; unit++, k++) {
                if (unit->slot != NO_UNIT) {
                    BattleStats_Show(k, param2);
                }
            }
        } else {
            BattleStats_Show(unitOrBg, param2);
        }
        ((BattleStat *)BattlePanel_GetStat(unitOrBg))->ailment = gBattleShownStats[unitOrBg].ailment;
        BattlePanel_RedrawIcon(unitOrBg);
        gTurnCardsIconsDue = 1;
        break;
    case SCRIPT_SHOW_HP:
        unitOrBg = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        if (unitOrBg <= BATTLE_LAST_OWN) {
            FrontPanels_Show();
            BattleStats_ShowHp(unitOrBg, param2, param3);
        } else if (gBattle->isMultiEnemy == 1) {
            for (k = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; k <= BATTLE_LAST_ENEMY; unit++, k++) {
                if (unit->slot != NO_UNIT) {
                    BattleStats_ShowHp(k, param2, param3);
                }
            }
        } else {
            BattleStats_ShowHp(unitOrBg, param2, param3);
        }
        break;
    case SCRIPT_SHOW_MP:
        unitOrBg = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        if (unitOrBg <= BATTLE_LAST_OWN) {
            FrontPanels_Show();
            BattleStats_ShowMp(unitOrBg, param2, param3);
        } else if (gBattle->isMultiEnemy == 1) {
            for (k = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; k <= BATTLE_LAST_ENEMY; unit++, k++) {
                if (unit->slot != NO_UNIT) {
                    BattleStats_ShowMp(k, param2, param3);
                }
            }
        } else {
            BattleStats_ShowMp(unitOrBg, param2, param3);
        }
        break;
    case SCRIPT_CHANGE_STATS:
    {
        s16 unitIndex, hpChange, mpChange;

        unitIndex = *task->pc++;
        hpChange = *task->pc++;
        mpChange = *task->pc++;
        param4 = *task->pc++;
        if (unitIndex <= BATTLE_LAST_OWN) {
            shown = &gBattleShownStats[unitIndex];
            shown->hp += hpChange;
            shown->mp += mpChange;
            if (shown->hp <= 0) {
                Battle_QueueSound(SOUND_FALLS, 0);
            }
        } else if (gBattle->isMultiEnemy == 1) {
            for (k = BATTLE_FIRST_ENEMY, unit = &gBattle->units[BATTLE_FIRST_ENEMY]; k <= BATTLE_LAST_ENEMY; unit++, k++) {
                if (unit->slot != NO_UNIT) {
                    gBattleShownStats[k].hp += hpChange;
                    gBattleShownStats[k].mp += mpChange;
                }
            }
        } else {
            shown = &gBattleShownStats[unitIndex];
            shown->hp += hpChange;
            shown->mp += mpChange;
        }
        /* losing HP wakes a sleeping unit */
        if (param4 != AILMENT_STAYS) {
            gBattleShownStats[unitIndex].ailment = param4;
        } else if (gBattleShownStats[unitIndex].ailment == AILMENT_SLEEP && hpChange < 0) {
            gBattleShownStats[unitIndex].ailment = AILMENT_NONE;
        }
        break;
    }
    case SCRIPT_ADD_HP:
        param1 = *task->pc++;
        Battle_AddHp(gBattle, param1, *task->pc++);
        break;
    case SCRIPT_ADD_MP:
        param1 = *task->pc++;
        Battle_AddMp(gBattle, param1, *task->pc++);
        break;
    case SCRIPT_REMOVE_FALLEN:
        gBattle->cardsChange = CARDS_REMOVE_FALLEN;
        gBattle->cardsStep = 0;
        break;
    case SCRIPT_REBUILD_CARDS:
        gBattle->cardsChange = CARDS_REBUILD;
        gBattle->cardsStep = 0;
        break;
    case SCRIPT_LOAD_LAYER_MAIN:
        param1 = *task->pc++;
        unitOrBg = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        gBattle->scriptGraphicsMain[unitOrBg] = param1;
        layers = gBattle->scriptLayersMain;
        /* the byte distances: here layers[unitOrBg] gives other registers */
        layer = (BattleLayer *)((u8 *)layers + unitOrBg * sizeof(BattleLayer));
        BattleLayer_Load(param1, layer);
        layer->tile = Video_LoadCharsMain(unitOrBg, NEW_TILES, layer->out[1]);
        size = Palette_GetSize(((BattleLayer *)((u8 *)layers + unitOrBg * sizeof(BattleLayer)))->res[0], layer->out[0]);
        Palette_LoadMain(param4 * PALETTE_ROW, size / sizeof(u16), layer->out[0]->data);
        copy.bg = unitOrBg;
        copy.firstTile = layer->tile;
        copy.palette = param4;
        copy.x = param2;
        copy.y = param3;
        copy.srcX = copy.srcY = 0;
        copy.width = layer->out[2]->width / 8;
        copy.height = layer->out[2]->height / 8;
        copy.src = &layer->out[2]->data;
        copy.srcWidth = layer->out[2]->width / 8;
        copy.srcHeight = layer->out[2]->height / 8;
        Background_CopyScreenMain(&copy);
        gBattle->layerPalettesMain[unitOrBg] = param4;
        break;
    case SCRIPT_LOAD_LAYER_SUB:
        param1 = *task->pc++;
        unitOrBg = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        gBattle->scriptGraphicsSub[unitOrBg] = param1;
        layers = gBattle->scriptLayersSub;
        /* the byte distances: here layers[unitOrBg] gives other registers */
        layer = (BattleLayer *)((u8 *)layers + unitOrBg * sizeof(BattleLayer));
        BattleLayer_Load(param1, layer);
        layer->tile = Video_LoadCharsSub(unitOrBg, NEW_TILES, layer->out[1]);
        size = Palette_GetSize(((BattleLayer *)((u8 *)layers + unitOrBg * sizeof(BattleLayer)))->res[0], layer->out[0]);
        Palette_LoadSub(param4 * PALETTE_ROW, size / sizeof(u16), layer->out[0]->data);
        copy.bg = unitOrBg;
        copy.firstTile = layer->tile;
        copy.palette = param4;
        copy.x = param2;
        copy.y = param3;
        copy.srcX = copy.srcY = 0;
        copy.width = layer->out[2]->width / 8;
        copy.height = layer->out[2]->height / 8;
        copy.src = &layer->out[2]->data;
        copy.srcWidth = layer->out[2]->width / 8;
        copy.srcHeight = layer->out[2]->height / 8;
        Background_CopyScreenSub(&copy);
        gBattle->layerPalettesSub[unitOrBg] = param4;
        break;
    case SCRIPT_FREE_LAYER_MAIN:
        task->pc++;
        unitOrBg = *task->pc++;
        layer = &gBattle->scriptLayersMain[unitOrBg];
        Background_FillMain(unitOrBg, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Video_FreeTilesMain(unitOrBg, layer->tile);
        BattleLayer_Release(layer);
        gBattle->scriptGraphicsMain[unitOrBg] = NO_FADE;
        gBattle->layerPalettesMain[unitOrBg] = NO_FADE;
        gBattle->layerFadesMain[unitOrBg] = NO_FADE;
        break;
    case SCRIPT_FREE_LAYER_SUB:
        task->pc++;
        unitOrBg = *task->pc++;
        layer = &gBattle->scriptLayersSub[unitOrBg];
        Background_FillSub(unitOrBg, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Video_FreeTilesSub(unitOrBg, layer->tile);
        BattleLayer_Release(layer);
        gBattle->scriptGraphicsSub[unitOrBg] = NO_FADE;
        gBattle->layerPalettesSub[unitOrBg] = NO_FADE;
        gBattle->layerFadesSub[unitOrBg] = NO_FADE;
        break;
    case SCRIPT_CREATE_SPRITE:
    {
        s16 imageId, spriteId, x, y, row;

        imageId = *task->pc++;
        spriteId = *task->pc++;
        x = *task->pc++;
        y = *task->pc++;
        row = *task->pc++;
        if (x == -1 && y == -1) {
            sprite = QueuedSprite_Find(BattlePanel_GetFrameSprite(gBattle->scriptUnit));
            x = sprite->x.h.hi + 32;
            y = sprite->y.h.hi - 32;
        }
        QueuedSprite_Create(imageId, x, y, row, 0, spriteId);
        QueuedSprite_Show(spriteId);
        break;
    }
    case SCRIPT_DELETE_SPRITE:
        QueuedSprite_Delete(*task->pc++);
        break;
    case SCRIPT_SPRITE_ANIM:
        param1 = *task->pc++;
        QueuedSprite_SetAnim(param1, *task->pc++);
        break;
    case SCRIPT_CREATE_ACTOR:
        param2 = *task->pc++;
        param3 = *task->pc++;
        unit = GetUnit(gBattle->scriptUnit);
        if (IsSpecies(unit, SPECIES_LOW_ACTOR)) {
            param2 = 128;
            param3 = 188;
        }
        BattleSprite_Create(Species_GetBattleSprite(unit->core.species), param2, param3, 0, 0, 0, 0, 0, BATTLE_SPRITE_SUB);
        BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        break;
    case SCRIPT_CREATE_ACTOR_HERE:
        param2 = *task->pc++;
        BattleSprite_Create(Species_GetBattleSprite(gBattle->units[gBattle->scriptUnit].core.species), param2, *task->pc++, 0, 0, 0,
                            0, 0, BATTLE_SPRITE_SUB);
        BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        break;
    case SCRIPT_DELETE_ACTOR:
        BattleSprite_Delete(0, BATTLE_SPRITE_SUB);
        break;
    case SCRIPT_FADE_IN_ACTOR:
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        unitOrBg = *task->pc++; /* here: size of a step */
        gBattle->subFade = Palette_FadeInSub(COLORS_OBJ_EXT, PALETTE_COLORS, param3 | ((param1 << 10) | (param2 << 5)), param4,
                                             unitOrBg);
        break;
    case SCRIPT_FADE_OUT_ACTOR:
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        unitOrBg = *task->pc++;
        gBattle->subFade = Palette_FadeOutSub(COLORS_OBJ_EXT, PALETTE_COLORS, param3 | ((param1 << 10) | (param2 << 5)), param4,
                                              unitOrBg);
        break;
    case SCRIPT_ACTOR_ANIM:
        BattleSprite_SetAnim(0, *task->pc++, 1, BATTLE_SPRITE_SUB);
        break;
    case SCRIPT_DELETE_ENEMIES:
        BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
        break;
    case SCRIPT_CREATE_ENEMIES:
        unit = &gBattle->units[BATTLE_FIRST_ENEMY];
        single = gBattle->isMultiEnemy == 0;
        index = 0;
        for (k = BATTLE_FIRST_ENEMY; k < BATTLE_UNITS; unit++, k++) {
            if (unit->slot != NO_UNIT) {
                if (((BattleStat *)BattlePanel_GetStat(unit->slot))->hp != 0) {
                    for (j = 0; j < BATTLE_COLUMNS; j++) {
                        if (unit->position == (POSITION_FIRST >> j)) {
                            columns = j;
                            break;
                        }
                    }
                    image = Species_GetBattleSprite(unit->core.species);
                    if (image != NO_PICTURE) {
                        BattleSprite_Create(image, -1, -1, index, index, columns, gBattle->isMultiEnemy, single, BATTLE_SPRITE_MAIN);
                        BattleSprite_SetAnim(index, 0, ANIM_FOREVER, BATTLE_SPRITE_MAIN);
                        BattleSprite_ClearFlags(index, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
                    }
                }
                index = (u8)(index + 1);
            }
        }
        break;
    case SCRIPT_SCROLL_LAYER_MAIN:
    {
        s16 background, x, y;

        background = *task->pc++;
        x = *task->pc++;
        y = *task->pc++;
        Background_SetScrollMain(background, x, y);
        gBattle->bgPosMain[background].x.h.hi = x;
        gBattle->bgPosMain[background].x.h.lo = 0;
        gBattle->bgPosMain[background].y.h.hi = y;
        gBattle->bgPosMain[background].y.h.lo = 0;
        break;
    }
    case SCRIPT_SCROLL_LAYER_SUB:
    {
        s16 background, x, y;

        background = *task->pc++;
        x = *task->pc++;
        y = *task->pc++;
        Background_SetScrollSub(background, x, y);
        gBattle->bgPosSub[background].x.h.hi = x;
        gBattle->bgPosSub[background].x.h.lo = 0;
        gBattle->bgPosSub[background].y.h.hi = y;
        gBattle->bgPosSub[background].y.h.lo = 0;
        break;
    }
    case SCRIPT_PLACE_SPRITE:
        param1 = *task->pc++;
        param2 = *task->pc++;
        QueuedSprite_SetPos(param1, param2, *task->pc++);
        break;
    case SCRIPT_MOVE_LAYER_MAIN:
        unitOrBg = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        param1 = *task->pc++;
        scroll = &gBattle->bgAnimMain[unitOrBg];
        scroll->count = param4;
        scroll->delay = param1;
        scroll->dx.h.hi = param2 / 256;
        scroll->dx.h.lo = param2 % 256;
        scroll->dy.h.hi = param3 / 256;
        scroll->dy.h.lo = param3 % 256;
        break;
    case SCRIPT_MOVE_LAYER_SUB:
        unitOrBg = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        param1 = *task->pc++;
        scroll = &gBattle->bgAnimSub[unitOrBg];
        scroll->count = param4;
        scroll->delay = param1;
        scroll->dx.h.hi = param2 / 256;
        scroll->dx.h.lo = param2 % 256;
        scroll->dy.h.hi = param3 / 256;
        scroll->dy.h.lo = param3 % 256;
        break;
    case SCRIPT_MOVE_SPRITE:
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param = *task->pc++;
        colorOrWait = *task->pc++;
        speedX.h.hi = param2 / 256;
        speedX.h.lo = param2 % 256;
        speedY.h.hi = param3 / 256;
        speedY.h.lo = param3 % 256;
        QueuedSprite_Move(0, param1, speedX, speedY, param, colorOrWait);
        break;
    case SCRIPT_LAYER_ORDER_MAIN:
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        Background_SetPrioritiesMain(param1, param2, param3, *task->pc++);
        break;
    case SCRIPT_LAYER_ORDER_SUB:
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        Background_SetPrioritiesSub(param1, param2, param3, *task->pc++);
        break;
    case SCRIPT_SPRITE_PRIORITY:
        param1 = *task->pc++;
        QueuedSprite_SetPriority(param1, *task->pc++);
        break;
    case SCRIPT_FADE_IN_LAYER_MAIN:
        unitOrBg = *task->pc++;
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        gBattle->layerFadesMain[unitOrBg] = Palette_FadeInMain(gBattle->layerPalettesMain[unitOrBg] * PALETTE_ROW, PALETTE_ROW,
                                                               param3 | ((param1 << 10) | (param2 << 5)), param4, *task->pc++);
        break;
    case SCRIPT_FADE_IN_LAYER_SUB:
        unitOrBg = *task->pc++;
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        param5 = *task->pc++;
        colorOrWait = param3 | ((param1 << 10) | (param2 << 5));
        palette = gBattle->layerPalettesSub[unitOrBg];
        if (palette != NO_FADE && (palette & PALETTE_EXTENDED)) {
            gBattle->layerFadesSub[unitOrBg] = Palette_FadeInSub((palette & ~PALETTE_EXTENDED) * PALETTE_COLORS + COLORS_BG_EXT,
                                                                 PALETTE_COLORS, colorOrWait, param4, param5);
        } else {
            gBattle->layerFadesSub[unitOrBg] = Palette_FadeInSub(palette * PALETTE_ROW, PALETTE_ROW, colorOrWait, param4, param5);
        }
        break;
    case SCRIPT_FADE_OUT_LAYER_MAIN:
        unitOrBg = *task->pc++;
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        gBattle->layerFadesMain[unitOrBg] = Palette_FadeOutMain(gBattle->layerPalettesMain[unitOrBg] * PALETTE_ROW, PALETTE_ROW,
                                                                param3 | ((param1 << 10) | (param2 << 5)), param4, *task->pc++);
        break;
    case SCRIPT_FADE_OUT_LAYER_SUB:
        unitOrBg = *task->pc++;
        param1 = *task->pc++;
        param2 = *task->pc++;
        param3 = *task->pc++;
        param4 = *task->pc++;
        param5 = *task->pc++;
        colorOrWait = param3 | ((param1 << 10) | (param2 << 5));
        palette = gBattle->layerPalettesSub[unitOrBg];
        if (palette != NO_FADE && (palette & PALETTE_EXTENDED)) {
            gBattle->layerFadesSub[unitOrBg] = Palette_FadeOutSub((palette & ~PALETTE_EXTENDED) * PALETTE_COLORS + COLORS_BG_EXT,
                                                                  PALETTE_COLORS, colorOrWait, param4, param5);
        } else {
            gBattle->layerFadesSub[unitOrBg] = Palette_FadeOutSub(palette * PALETTE_ROW, PALETTE_ROW, colorOrWait, param4, param5);
        }
        break;
    case SCRIPT_FADE_IN_MAIN:
        param1 = *task->pc++;
        param2 = *task->pc++;
        if (param1 == 0) {
            step = 32 / param2;
            Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, step);
            Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, step);
            Palette_FadeInMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, step);
        } else {
            step = 32 / param2;
            Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, COLOR_WHITE, 0, step);
            Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, COLOR_WHITE, 0, step);
            Palette_FadeInMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_WHITE, 0, step);
        }
        break;
    case SCRIPT_FADE_OUT_MAIN:
        param1 = *task->pc++;
        param2 = *task->pc++;
        if (param1 == 0) {
            step = 32 / param2;
            Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, step);
            Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, step);
            Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, step);
        } else {
            step = 32 / param2;
            Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_WHITE, 0, step);
            Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_WHITE, 0, step);
            Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_WHITE, 0, step);
        }
        break;
    case SCRIPT_FADE_IN_SUB:
        param1 = *task->pc++;
        param2 = *task->pc++;
        if (param1 == 0) {
            step = 32 / param2;
            Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, step);
            Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, step);
            Palette_FadeInSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, step);
        } else {
            step = 32 / param2;
            Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, COLOR_WHITE, 0, step);
            Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, COLOR_WHITE, 0, step);
            Palette_FadeInSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_WHITE, 0, step);
        }
        break;
    case SCRIPT_FADE_OUT_SUB:
        param1 = *task->pc++;
        param2 = *task->pc++;
        if (param1 == 0) {
            step = 32 / param2;
            Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, step);
            Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, step);
            Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, step);
        } else {
            step = 32 / param2;
            Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_WHITE, 0, step);
            Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_WHITE, 0, step);
            Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_WHITE, 0, step);
        }
        break;
    case SCRIPT_CLOSE_SUB_SCREEN:
        BattleSubScreen_Close();
        BattleVideo_SetSubMode(3, 2);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        break;
    case SCRIPT_SUB_SCREEN_MODE:
        BattleVideo_SetSubMode(3, 0);
        break;
    case SCRIPT_LOAD_SUB_SCREEN:
        BattleSubScreen_LoadLayers();
        break;
    case SCRIPT_RESTORE_SUB_SCREEN:
        BattleSubScreen_RestoreSprites();
        for (i = 0, layer = gBattle->subLayers; i < 4; layer++, i++) {
            BattleLayer_Release(layer);
            if (i < 3) {
                Video_FreeTilesSub(i, layer->tile);
            }
        }
        break;
    case SCRIPT_LOCK_PALETTES_SUB:
        Palette_LockSub();
        break;
    case SCRIPT_UNLOCK_PALETTES_SUB:
        Palette_UnlockSub();
        break;
    case SCRIPT_HIDE_LAYERS_SUB:
        Video_HideLayersSub(*task->pc++);
        break;
    case SCRIPT_SHOW_LAYERS_SUB:
        Video_ShowLayersSub(*task->pc++);
        break;
    case SCRIPT_SCREEN_SWAP:
        BattleVideo_SetScreenSwap(*task->pc++);
        break;
    case SCRIPT_EFFECT_IN_PLACE:
        param = *task->pc++;
        BgEffect_SetOffset(0, 0);
        EffectScript_Play(param);
        break;
    case SCRIPT_WAIT:
        param1 = *task->pc++;
        result = SCRIPT_PAUSES;
        task->wait = param1;
        break;
    /* the next three ask again in the next frame */
    case SCRIPT_WAIT_ENEMY_ANIMS:
        for (i = 0, animated = gBattle->animatedEnemies; i < ENEMY_PLACES; animated++, i++) {
            if (*animated != -1) {
                break;
            }
        }
        if (i < ENEMY_PLACES) {
            result = SCRIPT_PAUSES;
            task->pc--;
        }
        break;
    case SCRIPT_WAIT_EFFECT:
        if (EffectScript_IsDone() == 0) {
            result = SCRIPT_PAUSES;
            task->pc--;
            break;
        }
        Background_FillMain(0, 0, 0, 32, 32, 0);
        break;
    case SCRIPT_WAIT_MOVIE:
        if (Battle_IsMovieRoundDone() == 0) {
            result = SCRIPT_PAUSES;
            task->pc--;
        }
        break;
    }
    commandDone:;
    } while (result == SCRIPT_GOES_ON);
    }
    BattleScript_UpdateMessage();
    BattleScript_UpdateNumbers();
    BattleScript_UpdateShakes();
    BattleScript_UpdateFlashes();
    BattleScript_UpdateEnemyAnims();
    BattleScript_UpdateCamera();
    BattleScript_UpdateFalling();
    BattleScript_UpdateReturning();
    if (gBattle->subFade != NO_FADE && Palette_IsFadingSub(gBattle->subFade) == 0) {
        PaletteEffect_EndSub(gBattle->subFade);
        gBattle->subFade = NO_FADE;
    }
    for (i = 0; i < 4; i++) {
        if (gBattle->layerFadesMain[i] != NO_FADE && Palette_IsFadingMain(gBattle->layerFadesMain[i]) == 0) {
            PaletteEffect_EndMain(gBattle->layerFadesMain[i]);
            gBattle->layerFadesMain[i] = NO_FADE;
        }
        if (gBattle->layerFadesSub[i] != NO_FADE && Palette_IsFadingSub(gBattle->layerFadesSub[i]) == 0) {
            PaletteEffect_EndSub(gBattle->layerFadesSub[i]);
            gBattle->layerFadesSub[i] = NO_FADE;
        }
    }
    BattleScript_UpdateLayers();
    if (result == SCRIPT_PAUSES) {
        return 0;
    }
    return result == SCRIPT_IS_OVER ? 1 : 0;
}

/* 0x022410B4 closes the message when its time is over */
void BattleScript_UpdateMessage(void) {
    if (gBattle->messageFrames == 0) {
        return;
    }
    gBattle->messageFrames--;
    if (gBattle->messageFrames != 0) {
        return;
    }
    Battle_CloseMessage();
}

/* 0x022410F8 lets the numbers and words rise, up to five sprites each; when the time is over it deletes them */
void BattleScript_UpdateNumbers(void) {
    s32 i;
    s32 j;
    u16 spriteId;
    RisingNumber *number = gBattle->numbers;

    for (i = 0; i < BATTLE_UNITS; i++, number++) {
        if (number->id != NO_UNIT) {
            spriteId = number->sprite;
            j = 0;
            if (number->timer != 0) {
                number->timer--;
                number->y.w -= number->slow == 0 ? PIXEL / 2 : PIXEL / 4;
                for (; j < NUMBER_SPRITES; spriteId++, j++) {
                    QueuedSprite *sprite = QueuedSprite_Find(spriteId);

                    if (sprite == NULL) {
                        break;
                    }
                    /* (u16): the ROM loads both unsigned and extends them for the call */
                    QueuedSprite_SetPos(spriteId, (u16)sprite->x.h.hi, (u16)number->y.h.hi);
                }
            } else {
                for (; j < NUMBER_SPRITES; spriteId++, j++) {
                    if (QueuedSprite_Find(spriteId) == NULL) {
                        break;
                    }
                    QueuedSprite_Delete(spriteId);
                }
                number->id = NO_UNIT;
            }
        }
    }
}

/* 0x022411F4 shakes the units that are hit: with odd timer 0 to 3 pixels to the right, another number than the last time, with even
   timer back to where it was. Own units: the panel; enemies: picture, panel and icon. The parts of a big enemy all take the same number.
   For own units the number goes into unusedShift and not into lastShift, so there it can be the same twice (as in the original) */
void BattleScript_UpdateShakes(void) {
    Split32 ownX;
    u16 iconSprite;
    Split32 ownY;
    s8 unit;
    BOOL hasRoll;
    BattleShake *shake;
    s32 index;
    s32 k;
    EnemyPic *picture;
    s32 i;
    Split32 enemyY;
    s8 roll;
    Split32 enemyX;
    s8 *slot;

    hasRoll = 0;
    for (i = 0, shake = gBattle->shakes; i < BATTLE_UNITS; i++, shake++) {
        if (shake->id != NO_UNIT) {
            unit = (s8)(shake->id & ~SHAKE_PICTURE_ONLY);
            if (unit <= BATTLE_LAST_OWN) {
                iconSprite = BattlePanel_GetFrameSprite(unit);
            } else {
                iconSprite = unit + (SPRITE_ENEMY_ICONS - BATTLE_FIRST_ENEMY);
                index = 0;
                slot = &gBattle->units[BATTLE_FIRST_ENEMY].slot;
                for (k = BATTLE_FIRST_ENEMY; k <= BATTLE_LAST_ENEMY; k++, slot += sizeof(BattleUnit)) {
                    if (*slot != NO_UNIT) {
                        if (*slot == unit) {
                            picture = BattleSprite_Get(index, BATTLE_SPRITE_MAIN);
                            break;
                        }
                        index = (u8)(index + 1);
                    }
                }
            }
            shake->timer--;
            if (shake->timer & 1) {
                if (unit <= BATTLE_LAST_OWN) {
                    s8 shift;

                    do {
                        shift = Random_BelowSigned(4);
                    } while (shake->lastShift == shift);
                    ownY.w = 0;
                    ownX.w = 0;
                    ownX.h.hi = shift;
                    shake->unusedShift[0] = shift;
                    BattlePanel_Move(0, unit, ownX, ownY, 1, 0);
                } else {
                    if (!hasRoll) {
                        do {
                            roll = Random_BelowSigned(4);
                        } while (shake->lastShift == roll);
                        if (gBattle->isMultiEnemy == 1) {
                            hasRoll = 1;
                        }
                    }
                    shake->lastShift = roll;
                    enemyY.w = 0;
                    enemyX.w = 0;
                    if (picture != NULL) {
                        picture->x.h.hi += roll;
                    }
                    if ((shake->id & SHAKE_PICTURE_ONLY) == 0) {
                        enemyX.h.hi = roll;
                        QueuedSprite_Move(0, iconSprite, enemyX, enemyY, 1, 0);
                        BattlePanel_Move(0, unit, enemyX, enemyY, 1, 0);
                    }
                }
            } else {
                if (unit <= BATTLE_LAST_OWN) {
                    BattlePanel_SetPos(unit, (u16)shake->x.h.hi, (u16)shake->y.h.hi);
                } else {
                    if (picture != NULL) {
                        picture->x.w = shake->pictureX;
                        picture->y.w = shake->pictureY;
                    }
                    if ((shake->id & SHAKE_PICTURE_ONLY) == 0) {
                        QueuedSprite_SetPos(iconSprite, (u16)shake->iconX.h.hi, (u16)shake->iconY.h.hi);
                        BattlePanel_GetFrameSprite(unit);
                        BattlePanel_SetPos(unit, (u16)shake->x.h.hi, (u16)shake->y.h.hi);
                    }
                }
            }
            if (shake->timer == 0) {
                shake->id = NO_UNIT;
            }
        }
    }
}

/* 0x022414A0 flashes enemies: icon (sub screen) and picture (main screen) go 0, 3, 6 or 9 steps from their own colours towards the
   colour, a new one of the four in every frame. Nothing happens to own units but that the time runs */
void BattleScript_UpdateFlashes(void) {
    s32 i;
    BattleFlash *flash = gBattle->flashes;

    for (i = 0; i < BATTLE_UNITS; i++, flash++) {
        if (flash->id != NO_UNIT) {
            flash->timer--;
            if (flash->id > BATTLE_LAST_OWN) {
                u16 colors;
                EnemyPic *picture;
                QueuedSprite *icon = QueuedSprite_Find(flash->id + (SPRITE_ENEMY_ICONS - BATTLE_FIRST_ENEMY));

                colors = icon->palette * PALETTE_COLORS + COLORS_OBJ_EXT;
                MI_CpuCopy8(Palette_GetLoadedSub(colors), Palette_GetShownSub(colors), PALETTE_COLORS * sizeof(u16));
                Palette_MoveToColor(flash->color, PALETTE_COLORS, (flash->timer & 3) * 3, Palette_GetShownSub(colors));
                picture = BattleSprite_Get(flash->id - BATTLE_FIRST_ENEMY, BATTLE_SPRITE_MAIN);
                if (picture == NULL) {
                    colors = COLORS_OBJ_EXT;
                } else {
                    colors = picture->palette * PALETTE_COLORS + COLORS_OBJ_EXT;
                }
                MI_CpuCopy8(Palette_GetLoadedMain(colors), Palette_GetShownMain(colors), PALETTE_COLORS * sizeof(u16));
                Palette_MoveToColor(flash->color, PALETTE_COLORS, (flash->timer & 3) * 3, Palette_GetShownMain(colors));
                Palette_MarkChangedMain();
                Palette_MarkChangedSub();
            }
            if (flash->timer == 0) {
                flash->id = NO_UNIT;
            }
        }
    }
}

/* 0x02241604 an enemy whose animation is over stands again as before (animation 0) */
void BattleScript_UpdateEnemyAnims(void) {
    s32 i;
    s8 *index = gBattle->animatedEnemies;

    for (i = 0; i < ENEMY_PLACES; i++, index++) {
        if (*index != -1 && BattleSprite_IsAnimDone(*index, BATTLE_SPRITE_MAIN) == 1) {
            BattleSprite_SetAnim(*index, 0, ANIM_FOREVER, BATTLE_SPRITE_MAIN);
            *index = -1;
        }
    }
}

/* 0x02241674 SCRIPT_CAMERA: moves the background; across an edge it does not go, each direction for itself */
void BattleScript_UpdateCamera(void) {
    Split32 x;
    Split32 y;
    Split32 dx;
    Split32 dy;

    if (gBattle->scriptCameraFrames == 0) {
        return;
    }
    x.w = gBattleBgScroll.backX.w + gBattle->scriptCameraX;
    y.w = gBattleBgScroll.backY.w + gBattle->scriptCameraY;
    if (x.h.hi < 0 || gBattle->cameraMaxX < x.h.hi) {
        dx.w = 0;
    } else {
        dx.w = gBattle->scriptCameraX;
    }
    if (y.h.hi < 0 || gBattle->cameraMaxY < y.h.hi) {
        dy.w = 0;
    } else {
        dy.w = gBattle->scriptCameraY;
    }
    BattleBg_AddScroll(dx, dy);
    gBattle->scriptCameraFrames--;
}

/* 0x02241738 SCRIPT_ENEMY_FALLS: when the time is over, picture and icon of the enemy go away */
void BattleScript_UpdateFalling(void) {
    s32 i;
    EnemyFade *enemy = gBattle->fallingEnemies;

    for (i = 0; i < ENEMY_PLACES; i++, enemy++) {
        if (enemy->id != -1 && enemy->timer != 0) {
            enemy->timer--;
            if (enemy->timer == 0) {
                PaletteEffect_EndMain(enemy->fade);
                BattleSprite_Delete(enemy->id, BATTLE_SPRITE_MAIN);
                QueuedSprite_Hide(enemy->id + SPRITE_ENEMY_ICONS);
                enemy->id = -1;
            }
        }
    }
}

/* 0x022417B8 SCRIPT_ENEMY_RETURNS: when the picture is there, the icon comes too. It waits for the effect of the enemy, but ends the
   one in Battle.subFade (as in the original) */
void BattleScript_UpdateReturning(void) {
    s32 i;
    EnemyFade *enemy = gBattle->returningEnemies;

    for (i = 0; i < ENEMY_PLACES; i++, enemy++) {
        if (enemy->id != -1 && Palette_IsFadingMain(enemy->fade) == 0) {
            PaletteEffect_EndMain(gBattle->subFade);
            QueuedSprite_Show(enemy->id + SPRITE_ENEMY_ICONS);
            enemy->id = -1;
        }
    }
}

/* 0x02241828 SCRIPT_MOVE_LAYER_...: moves the four backgrounds of each screen */
void BattleScript_UpdateLayers(void) {
    s32 i;
    BgScrollAnim *anim;

    anim = gBattle->bgAnimMain;
    for (i = 0; i < 4; i++, anim++) {
        if (anim->count > 0) {
            if (anim->delay > 0) {
                anim->delay--;
            } else {
                gBattle->bgPosMain[i].x.w += anim->dx.w;
                gBattle->bgPosMain[i].y.w += anim->dy.w;
                anim->count--;
            }
            Background_SetScrollMain(i, gBattle->bgPosMain[i].x.h.hi, gBattle->bgPosMain[i].y.h.hi);
        }
    }
    anim = gBattle->bgAnimSub;
    for (i = 0; i < 4; i++, anim++) {
        if (anim->count > 0) {
            if (anim->delay > 0) {
                anim->delay--;
            } else {
                gBattle->bgPosSub[i].x.w += anim->dx.w;
                gBattle->bgPosSub[i].y.w += anim->dy.w;
                anim->count--;
            }
            Background_SetScrollSub(i, gBattle->bgPosSub[i].x.h.hi, gBattle->bgPosSub[i].y.h.hi);
        }
    }
}

/* 0x02241980 is the battle over after this command? mode 0 stores the outcome in Battle.result and counts a wireless battle, 1 only asks.
   In this order:
   1. an own unit has fled successfully: BATTLE_FLED, no matter who still stands
   2. an enemy that flees always gets away and leaves the battle (with mode 1 too); if it was the last one that was there: BATTLE_WON
   3. no own unit has HP, the reserve counts too: BATTLE_LOST
   4. no enemy has HP: BATTLE_WON. If both sides fall at the same time, the battle is lost, because this comes last.
   A battle in which only the front has fallen goes on (Battle_IsFrontFallen) */
BOOL Battle_CheckEnd(s32 mode) {
    Battle *battle = gBattle;
    s32 actor;
    s32 i;
    BattleUnit *enemy;
    u8 ownAlive;
    BattleUnit *unit;
    s32 j;
    u8 enemiesAlive;

    actor = battle->res.unit;
    if (actor <= BATTLE_LAST_OWN) {
        if (battle->res.move == COMMAND_FLEE && battle->res.hits[0][0].result == HIT_ESCAPED) {
            if (mode == 0) {
                battle->result = BATTLE_FLED;
            }
            return 1;
        }
    }
    if (actor >= BATTLE_FIRST_ENEMY && battle->res.move == COMMAND_FLEE) {
        battle->units[actor].slot = NO_UNIT;
        battle = gBattle;
        for (i = BATTLE_FIRST_ENEMY, unit = &battle->units[BATTLE_FIRST_ENEMY]; i <= BATTLE_LAST_ENEMY; i++, unit++) {
            if (unit->slot != NO_UNIT) {
                break;
            }
        }
        if (i == BATTLE_UNITS) {
            if (mode == 0) {
                battle->result = BATTLE_WON;
            }
            return 1;
        }
    }
    ownAlive = 0;
    for (unit = &battle->units[0], i = 0; i <= BATTLE_LAST_OWN; i++, unit++) {
        if (unit->slot != NO_UNIT && unit->core.hp > 0) {
            ownAlive++;
        }
    }
    if (ownAlive == 0) {
        if (mode == 0) {
            battle->result = BATTLE_LOST;
            if (HasBattleFlag(BATTLE_FLAG_LINK)) {
                gBattle->wirelessWins = WirelessRecord_AddWins(0);
                gBattle->wirelessLosses = WirelessRecord_AddLosses(1);
                gBattle->linkBattleLost = 1;
            }
        }
        return 1;
    }
    enemy = &battle->units[BATTLE_FIRST_ENEMY];
    enemiesAlive = 0;
    for (j = BATTLE_FIRST_ENEMY; j <= BATTLE_LAST_ENEMY; j++, enemy++) {
        if (enemy->slot != NO_UNIT && enemy->core.hp > 0) {
            enemiesAlive++;
        }
    }
    if (enemiesAlive == 0) {
        if (mode == 0) {
            battle->result = BATTLE_WON;
            if (HasBattleFlag(BATTLE_FLAG_LINK)) {
                gBattle->wirelessWins = WirelessRecord_AddWins(1);
                gBattle->wirelessLosses = WirelessRecord_AddLosses(0);
                gBattle->linkBattleLost = 0;
            }
        }
        return 1;
    }
    return 0;
}

/* 0x02241BD4 TRUE when nobody in the three places of the front has HP left. Battle_Task then lets the player bring in the reserve */
BOOL Battle_IsFrontFallen(void) {
    BattleUnit *units = gBattle->units;
    s32 i;

    for (i = 0; i < FRONT_UNITS; i++) {
        s32 index = gBattle->formationList[i];

        if (index != NO_UNIT && units[index].slot != NO_UNIT && units[index].core.hp > 0) {
            return FALSE;
        }
    }
    return TRUE;
}

/* 0x02241C44 BATTLE_STATE_FORMATION: the three units in front have fallen, but one of the reserve still lives. The player swaps units of
   the front with units of the reserve, as many as they like; a pair without any HP is refused. The OK button comes as soon as one unit
   of the front lives, and after Yes the cards of the turn order are made new and the next turn begins. Steps: FORMATION_STEP_... */
void FormationChange_Run(BattleTask *task) {
    static Quad16 sFormationButtonAreas[2] = {
        { 208, 12, 256, 31 }, { 208, 36, 256, 55 },
    };
    u8 action;              /* PLAYER_... */
    s32 i;
    s32 j;
    u8 changedOrColumn;     /* FORMATION_STEP_FRONT: 1 = another unit was chosen; FORMATION_STEP_RESERVE: the column */
    u8 columnOrChanged;     /* the other way round */
    u16 touch;
    Split32 speedX;
    Split32 speedY;
    Split32 backToFrontY;
    Split32 okY;
    Split32 acrossY;
    Split32 cancelY;
    Split32 backButtonY;
    Split32 raiseY;
    Split32 finishY;
    Split32 backToFrontX;
    Split32 okX;
    Split32 cancelX;
    Split32 raiseX;
    Split32 finishX;

    switch (task->step) {
    case FORMATION_STEP_OPEN:
        gBattle->menuFrames = 12;
        task->step = FORMATION_STEP_MESSAGE;
        gBattle->menuTouched = 0;
        QueuedSprite_Create(BATTLE_IMAGE_FINISH, SCREEN_WIDTH, 32, 13, 0, SPRITE_OK_BUTTON);
        gFormationChangeColumn = 0;
    case FORMATION_STEP_MESSAGE:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        Battle_ShowMessage(MESSAGE_CHANGE, 0);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        BattleSprite_SetAllPriorities(3, BATTLE_SPRITE_MAIN);
        gBattle->menuFrames = 120;
        Sprite_CopyPaletteMain(SPRITE_OK_BUTTON, 14);
        task->step = FORMATION_STEP_OPEN_BARS;
    case FORMATION_STEP_OPEN_BARS:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        Battle_CloseMessage();
        {
            Battle *battle = gBattle;
            s32 id = battle->formationList[0];

            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (battle->units[id].position & (POSITION_FIRST >> i)) {
                    battle->pickColumn = i;
                    gBattle->firstPick = id;
                    break;
                }
            }
        }
        gBattle->secondPick = gBattle->formationList[3];
        gBattle->canConfirm = 0;
        Background_SetPrioritiesMain(0, 1, 2, 3);
        BattleSprite_SetAllPriorities(3, BATTLE_SPRITE_MAIN);
        BattleVideo_SetBlendMain(PLANE_BG0, PLANE_BG1 | PLANE_SPRITES | PLANE_BACK_COLOR, 10, 12);
        gBattle->barsAction = BARS_OPEN;
        gBattle->barsKind = BARS_ALL_OWN;
        gBattle->barsStep = 0;
        gBattle->menuFrames = 16;
        task->step = FORMATION_STEP_FRONT;
        break;
    case FORMATION_STEP_FRONT:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            if (gBattle->menuFrames == 0) {
                BattleUnit *unit = &gBattle->units[gBattle->firstPick];

                TargetFrame_Clear();
                TargetFrame_Draw(0, unit->position);
            }
            break;
        }
        changedOrColumn = 0;
        action = PLAYER_WAITS;
        columnOrChanged = gBattle->pickColumn;
        if (gBattle->canConfirm == 1 && (TouchArea_Check(sFormationButtonAreas, 1) >> 8) != TOUCH_NONE) {
            action = PLAYER_FINISHES;
            gBattle->menuTouched = 1;
        }
        touch = TouchArea_Check(gUpperRowAreas, 5);
        if ((touch >> 8) != TOUCH_NONE) {
            for (i = 0; i < FRONT_UNITS; i++) {
                s32 id = gBattle->formationList[i];

                if (id != NO_UNIT) {
                    BattleUnit *unit = &gBattle->units[id];

                    if (unit->slot != NO_UNIT && (unit->position & (POSITION_FIRST >> (touch >> 8)))) {
                        gBattle->firstPick = id;
                        action = PLAYER_CONFIRMS;
                        break;
                    }
                }
            }
            gBattle->menuTouched = 1;
        } else if ((touch & 0xFF) != TOUCH_NONE) {
            for (i = 0; i < FRONT_UNITS; i++) {
                s32 id = gBattle->formationList[i];

                if (id != NO_UNIT) {
                    BattleUnit *unit = &gBattle->units[id];

                    if (unit->slot != NO_UNIT && (unit->position & (POSITION_FIRST >> (touch & 0xFF))) &&
                        gBattle->firstPick != id) {
                        gBattle->firstPick = id;
                        gBattle->menuTouched = 1;
                        changedOrColumn = 1;
                        columnOrChanged = touch & 0xFF;
                        break;
                    }
                }
            }
            gBattle->menuTouched = 1;
        }
        if (Keys_Pressed() & (KEY_L | KEY_A)) {
            action = PLAYER_CONFIRMS;
        } else if (gBattle->canConfirm == 1 && (Keys_Pressed() & KEY_X)) {
            action = PLAYER_FINISHES;
        } else if ((Keys_Repeated() & KEY_LEFT) || (Keys_Repeated() & KEY_RIGHT)) {
            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (Keys_Repeated() & KEY_LEFT) {
                    if (columnOrChanged == 0) {
                        columnOrChanged = BATTLE_COLUMNS;
                    }
                    columnOrChanged--;
                } else if (Keys_Repeated() & KEY_RIGHT) {
                    columnOrChanged++;
                    if (columnOrChanged >= BATTLE_COLUMNS) {
                        columnOrChanged = 0;
                    }
                }
                for (j = 0; j < FRONT_UNITS; j++) {
                    s32 id = gBattle->formationList[j];

                    if (id != NO_UNIT) {
                        BattleUnit *unit = &gBattle->units[id];

                        if (unit->slot != NO_UNIT && (unit->position & (POSITION_FIRST >> columnOrChanged))) {
                            gBattle->pickColumn = columnOrChanged;
                            changedOrColumn = 1;
                            gBattle->firstPick = id;
                            break;
                        }
                    }
                }
                if (changedOrColumn == 1) {
                    break;
                }
            }
        }
        if (action == PLAYER_CONFIRMS) {
            gFormationChangeColumn = columnOrChanged;
            Battle_QueueSound(SOUND_CONFIRM, 0);
            TargetFrame_Clear();
            TargetFrame_Draw(0, gBattle->units[gBattle->firstPick].position);
            speedY.w = 0;
            speedX.w = 0;
            if (gBattle->canConfirm == 1) {
                speedX.h.hi = 8;
                QueuedSprite_Move(0, SPRITE_OK_BUTTON, speedX, speedY, 8, 12);
            }
            QueuedSprite_Create(BATTLE_IMAGE_BACK, SCREEN_WIDTH, 56, 13, 0, SPRITE_BACK_BUTTON);
            QueuedSprite_Show(SPRITE_BACK_BUTTON);
            speedX.h.lo = 0;
            speedX.h.hi = -8;
            QueuedSprite_Move(0, SPRITE_BACK_BUTTON, speedX, speedY, 8, 12);
            task->step = FORMATION_STEP_RESERVE_START;
        } else if (action == PLAYER_FINISHES) {
            QueuedSprite *button;

            Battle_QueueSound(SOUND_CONFIRM, 0);
            TargetFrame_Clear();
            button = QueuedSprite_Find(SPRITE_OK_BUTTON);
            QueuedSprite_SetPos(SPRITE_OK_BUTTON, button->x.h.hi - 16, button->y.h.hi);
            finishX.w = 0;
            finishX.h.hi = 8;
            finishY.w = 0;
            QueuedSprite_Move(0, SPRITE_OK_BUTTON, finishX, finishY, 10, BLINK_FRAMES);
            gBattle->menuFrames = 10;
            gBattle->blinkSprite = SPRITE_OK_BUTTON;
            gBattle->blinkFrames = BLINK_FRAMES;
            task->nextStep = FORMATION_STEP_ASK;
            task->step = FORMATION_STEP_BLINK;
        } else if (changedOrColumn == 1) {
            Battle_QueueSound(SOUND_CURSOR, 0);
            TargetFrame_Clear();
            TargetFrame_Draw(0, gBattle->units[gBattle->firstPick].position);
        }
        break;
    case FORMATION_STEP_RESERVE_START:
        {
            BattleUnit *unit = &gBattle->units[gBattle->secondPick];

            TargetFrame_Clear();
            TargetFrame_Draw(gBattle->units[gBattle->secondPick].position, gBattle->units[gBattle->firstPick].position);
            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (unit->position & (POSITION_FIRST >> i)) {
                    gBattle->pickColumn = i;
                    break;
                }
            }
        }
        task->step = FORMATION_STEP_RESERVE;
    case FORMATION_STEP_RESERVE:
        /* the reserve stands in the columns 2 to 4 */
        columnOrChanged = 0;
        action = PLAYER_WAITS;
        changedOrColumn = gBattle->pickColumn;
        if ((TouchArea_Check(&sFormationButtonAreas[1], 1) >> 8) != TOUCH_NONE) {
            action = PLAYER_GOES_BACK;
            gBattle->menuTouched = 1;
        }
        touch = TouchArea_Check(&gLowerRowAreas[2], 3);
        if ((touch >> 8) != TOUCH_NONE) {
            for (i = FRONT_UNITS; i < OWN_UNITS; i++) {
                s32 id = gBattle->formationList[i];

                if (id != NO_UNIT) {
                    BattleUnit *unit = &gBattle->units[id];

                    if (unit->slot != NO_UNIT && (unit->position & (POSITION_FIRST >> ((touch >> 8) + 2)))) {
                        gBattle->secondPick = id;
                        changedOrColumn = (touch >> 8) + 2;
                        gBattle->pickColumn = changedOrColumn;
                        action = PLAYER_CONFIRMS;
                        break;
                    }
                }
            }
            gBattle->menuTouched = 1;
        } else if ((touch & 0xFF) != TOUCH_NONE) {
            for (i = FRONT_UNITS; i < OWN_UNITS; i++) {
                s32 id = gBattle->formationList[i];

                if (id != NO_UNIT) {
                    BattleUnit *unit = &gBattle->units[id];

                    if (unit->slot != NO_UNIT && (unit->position & (POSITION_FIRST >> ((touch & 0xFF) + 2))) &&
                        gBattle->secondPick != id) {
                        gBattle->secondPick = id;
                        changedOrColumn = (touch & 0xFF) + 2;
                        gBattle->pickColumn = changedOrColumn;
                        columnOrChanged = 1;
                        break;
                    }
                }
            }
            gBattle->menuTouched = 1;
        }
        if (Keys_Pressed() & (KEY_L | KEY_A)) {
            action = PLAYER_CONFIRMS;
        } else if (Keys_Pressed() & KEY_B) {
            action = PLAYER_GOES_BACK;
        } else if ((Keys_Repeated() & KEY_LEFT) || (Keys_Repeated() & KEY_RIGHT)) {
            for (i = 0; i < BATTLE_COLUMNS; i++) {
                if (Keys_Repeated() & KEY_LEFT) {
                    if (changedOrColumn == 0) {
                        changedOrColumn = BATTLE_COLUMNS;
                    }
                    changedOrColumn--;
                } else if (Keys_Repeated() & KEY_RIGHT) {
                    changedOrColumn++;
                    if (changedOrColumn >= BATTLE_COLUMNS) {
                        changedOrColumn = 0;
                    }
                }
                for (j = FRONT_UNITS; j < OWN_UNITS; j++) {
                    s32 id = gBattle->formationList[j];

                    if (id != NO_UNIT) {
                        BattleUnit *unit = &gBattle->units[id];

                        if (unit->slot != NO_UNIT && (unit->position & (POSITION_FIRST >> changedOrColumn))) {
                            gBattle->pickColumn = changedOrColumn;
                            columnOrChanged = 1;
                            gBattle->secondPick = id;
                            break;
                        }
                    }
                }
                if (columnOrChanged == 1) {
                    break;
                }
            }
        }
        if (action == PLAYER_CONFIRMS && gBattle->units[gBattle->secondPick].core.hp <= 0 &&
            gBattle->units[gBattle->firstPick].core.hp <= 0) {
            Battle_QueueSound(SOUND_ERROR, 0);
            action = PLAYER_WAITS;
        }
        if (action == PLAYER_CONFIRMS) {
            Battle_QueueSound(SOUND_CONFIRM, 0);
            TargetFrame_Clear();
            TargetFrame_Draw(gBattle->units[gBattle->secondPick].position, gBattle->units[gBattle->firstPick].position);
            raiseY.w = 0;
            raiseY.h.hi = 4;
            raiseX.w = 0;
            BattlePanel_Move(0, gBattle->firstPick, raiseX, raiseY, 16, 0);
            raiseY.h.hi = -4;
            BattlePanel_Move(0, gBattle->secondPick, raiseX, raiseY, 16, 0);
            raiseX.h.lo = 0;
            raiseX.h.hi = 8;
            backButtonY.w = 0;
            QueuedSprite_Move(1, SPRITE_BACK_BUTTON, raiseX, backButtonY, 8, 12);
            task->step = FORMATION_STEP_ACROSS;
        } else if (action == PLAYER_GOES_BACK) {
            QueuedSprite *button;

            Battle_QueueSound(SOUND_CANCEL, 0);
            TargetFrame_Clear();
            TargetFrame_Draw(0, gBattle->units[gBattle->firstPick].position);
            cancelY.w = 0;
            cancelX.w = 0;
            button = QueuedSprite_Find(SPRITE_BACK_BUTTON);
            QueuedSprite_SetPos(SPRITE_BACK_BUTTON, button->x.h.hi - 16, button->y.h.hi);
            cancelX.h.hi = 8;
            QueuedSprite_Move(1, SPRITE_BACK_BUTTON, cancelX, cancelY, 10, BLINK_FRAMES);
            gBattle->menuFrames = 10;
            gBattle->blinkSprite = SPRITE_BACK_BUTTON;
            gBattle->blinkFrames = BLINK_FRAMES;
            task->nextStep = FORMATION_STEP_TO_FRONT;
            task->step = FORMATION_STEP_BLINK;
        } else if (columnOrChanged == 1) {
            Battle_QueueSound(SOUND_CURSOR, 0);
            TargetFrame_Clear();
            TargetFrame_Draw(gBattle->units[gBattle->secondPick].position, gBattle->units[gBattle->firstPick].position);
        }
        break;
    case FORMATION_STEP_ACROSS:
        if (BattlePanel_IsStill(gBattle->firstPick) == 1) {
            u8 fromColumn;
            u8 toColumn;
            s32 j;
            s32 distance;

            {
                Battle *battle = gBattle;
                s32 id = battle->firstPick;

                for (i = 0; i < BATTLE_COLUMNS; i++) {
                    if (battle->units[id].position & (POSITION_FIRST >> i)) {
                        fromColumn = i;
                        break;
                    }
                }
            }
            {
                Battle *battle = gBattle;
                s32 id = battle->secondPick;

                for (j = 0; j < BATTLE_COLUMNS; j++) {
                    if (battle->units[id].position & (POSITION_FIRST >> j)) {
                        toColumn = j;
                        break;
                    }
                }
            }
            if (fromColumn != toColumn) {
                speedX.h.hi = (toColumn < fromColumn) ? -4 : 4;
                speedX.h.lo = 0;
                acrossY.w = 0;
                distance = gBattlePanelPlaces[toColumn].x;
                distance -= gBattlePanelPlaces[fromColumn].x;
                if (distance < 0) {
                    distance = -distance;
                }
                BattlePanel_Move(0, gBattle->firstPick, speedX, acrossY, distance / 4, 0);
                speedX.h.hi *= -1;
                distance = gBattlePanelPlaces[toColumn].x;
                distance -= gBattlePanelPlaces[fromColumn].x;
                if (distance < 0) {
                    distance = -distance;
                }
                BattlePanel_Move(0, gBattle->secondPick, speedX, acrossY, distance / 4, 0);
            }
            task->step = FORMATION_STEP_SWAP;
        }
        break;
    case FORMATION_STEP_SWAP:
        if (BattlePanel_IsStill(gBattle->firstPick) == 1) {
            s8 frontPlace;
            s32 j;

            for (i = 0; i < FRONT_UNITS; i++) {
                if (gBattle->firstPick == gBattle->formationList[i]) {
                    frontPlace = i;
                    break;
                }
            }
            for (j = FRONT_UNITS; j < OWN_UNITS; j++) {
                if (gBattle->secondPick == gBattle->formationList[j]) {
                    s8 comesIn;
                    u8 position;

                    comesIn = gBattle->formationList[j];
                    gBattle->formationList[j] = gBattle->formationList[frontPlace];
                    gBattle->formationList[frontPlace] = comesIn;
                    position = gBattle->units[comesIn].position;
                    gBattle->units[comesIn].position = gBattle->units[gBattle->firstPick].position;
                    gBattle->units[gBattle->firstPick].position = position;
                    break;
                }
            }
            {
                s8 goesOut = gBattle->firstPick;
                s8 comesIn = gBattle->secondPick;

                gBattle->firstPick = comesIn;
                gBattle->secondPick = goesOut;
            }
            {
                Battle *battle = gBattle;

                for (i = 0; i < BATTLE_COLUMNS; i++) {
                    if (battle->units[battle->firstPick].position & (POSITION_FIRST >> i)) {
                        battle->pickColumn = i;
                        break;
                    }
                }
            }
            for (i = 0; i <= FRONT_UNITS - 1; i++) {
                s32 id = gBattle->formationList[i];

                if (id != NO_UNIT && gBattle->units[id].core.hp > 0) {
                    break;
                }
            }
            if (i > FRONT_UNITS - 1) {
                gBattle->canConfirm = 0;
            } else {
                okX.w = 0;
                okY.w = 0;
                okX.h.hi = -8;
                QueuedSprite_Show(SPRITE_OK_BUTTON);
                QueuedSprite_Move(0, SPRITE_OK_BUTTON, okX, okY, 8, 0);
                gBattle->canConfirm = 1;
            }
            TargetFrame_Clear();
            TargetFrame_Draw(0, gBattle->units[gBattle->firstPick].position);
            gBattle->menuFrames = 8;
            task->step = FORMATION_STEP_FRONT;
        }
        break;
    case FORMATION_STEP_ASK:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        WindowGraphic_LoadFilesMain(Background_GetFiles(5), 0, NEW_TILES, 13);
        {
            YesNoWindow *yesNo = gBattle->yesNoWindows;
            WindowDesc *src = gYesNoWindowDescs;
            WindowDesc desc;

            for (i = 0; i < 2; src++, i++) {
                u16 *windowFlags;

                desc.flags = src->flags;
                desc.x = src->x;
                desc.y = src->y;
                desc.graphic = src->graphic;
                desc.graphicX = src->graphicX;
                desc.graphicY = src->graphicY;
                desc.width = src->width;
                desc.height = src->height;
                desc.textFill = src->textFill;
                desc.frameFill = src->frameFill;
                desc.textTiles = src->textTiles;
                desc.frameTiles = src->frameTiles;
                desc.objTiles = src->objTiles;
                desc.callback = src->callback;
                yesNo->window = Window_Open(&desc);
                windowFlags = Window_Get(yesNo->window);
                yesNo++;
                *windowFlags &= ~WINDOW_DRAW;
            }
        }
        task->step = FORMATION_STEP_ASK_OPEN;
        break;
    case FORMATION_STEP_ASK_OPEN:
        {
            YesNoWindow *yesNo = gBattle->yesNoWindows;

            for (i = 0; i < 2; yesNo++, i++) {
                Window *window;

                yesNo->mode = WINDOW_OPENS;
                yesNo->frames = 10;
                window = Window_Get(yesNo->window);
                Window_OpenTilesFromMiddle(window->frame, window->width, window->height, 0, 0);
                Window_Redraw(yesNo->window);
            }
        }
        task->step = FORMATION_STEP_ASK_OPENED;
        break;
    case FORMATION_STEP_ASK_OPENED:
        if (YesNoWindows_Update() != 0) {
            gBattle->yesNoCursor = Cursor_Create(0, 1, YesNoWindows_OnCursor);
            Cursor_AddRect(gYesNoWindowDescs[0].x * 8, gYesNoWindowDescs[0].y * 8, gYesNoWindowDescs[0].width * 8,
                           gYesNoWindowDescs[0].height * 8, 0, gBattle->yesNoCursor);
            Cursor_AddRect(gYesNoWindowDescs[1].x * 8, gYesNoWindowDescs[1].y * 8, gYesNoWindowDescs[1].width * 8,
                           gYesNoWindowDescs[1].height * 8, 0, gBattle->yesNoCursor);
            gBattle->yesNoRow = 1;
            Cursor_Select(gBattle->yesNoRow, gBattle->yesNoCursor);
            Window_DrawFrameGraphic(gBattle->yesNoWindows[1].window, 0, gYesNoGraphicParts[3], 0, 0);
            Window_Redraw(gBattle->yesNoWindows[1].window);
            task->step = FORMATION_STEP_ANSWER;
            gBattle->yesNoAnswer = 0;
        }
        break;
    case FORMATION_STEP_ANSWER:
        if (gBattle->yesNoAnswer != 0) {
            Cursor_End(gBattle->yesNoCursor);
            {
                YesNoWindow *yesNo = gBattle->yesNoWindows;

                for (i = 0; i < 2; yesNo++, i++) {
                    Window *window;

                    yesNo->mode = WINDOW_CLOSES;
                    yesNo->frames = 10;
                    window = Window_Get(yesNo->window);
                    Window_OpenTilesFromMiddle(window->frame, window->width, window->height, 0, 100);
                    Window_Redraw(yesNo->window);
                }
            }
            task->step = FORMATION_STEP_ANSWERED;
        }
        break;
    case FORMATION_STEP_ANSWERED:
        if (YesNoWindows_Update() != 0) {
            u8 answer;

            Window_Close(gBattle->yesNoWindows[0].window);
            Window_Close(gBattle->yesNoWindows[1].window);
            Graphic_Release(0);
            answer = gBattle->yesNoAnswer;
            if (answer == YES_CHOSEN) {
                action = PLAYER_CONFIRMS;
            }
            if (answer == NO_CHOSEN) {
                action = PLAYER_GOES_BACK;
            }
            if (action == PLAYER_CONFIRMS) {
                gBattle->barsAction = BARS_CLOSE;
                gBattle->barsKind = BARS_ALL_OWN;
                gBattle->cardsChange = CARDS_REBUILD;
                gBattle->cardsStep = 0;
                FrontPanels_Hide();
                FrontPanels_Show();
                gBattle->menuFrames = 16;
                task->step = FORMATION_STEP_FINISH;
            } else if (action == PLAYER_GOES_BACK) {
                TargetFrame_Clear();
                TargetFrame_Draw(0, gBattle->units[gBattle->firstPick].position);
                gBattle->menuFrames = 0;
                task->step = FORMATION_STEP_TO_FRONT;
            }
        }
        break;
    case FORMATION_STEP_TO_FRONT:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        if (gBattle->canConfirm == 1) {
            backToFrontX.w = 0;
            backToFrontX.h.hi = -8;
            backToFrontY.w = 0;
            QueuedSprite_Move(0, SPRITE_OK_BUTTON, backToFrontX, backToFrontY, 8, 0);
            gBattle->menuFrames = 8;
        }
        gBattle->pickColumn = gFormationChangeColumn;
        task->step = FORMATION_STEP_FRONT;
        break;
    case FORMATION_STEP_BLINK:
        if (gBattle->blinkFrames != 0) {
            gBattle->blinkFrames--;
            if (gBattle->blinkFrames % 3 == 0) {
                gBattle->blinkCount++;
                QueuedSprite_SetPalette(gBattle->blinkSprite, 14, 0);
                if (gBattle->blinkCount & 1) {
                    Palette_SetBrightnessMain(BLINK_COLORS, PALETTE_ROW, 15);
                } else {
                    Palette_SetBrightnessMain(BLINK_COLORS, PALETTE_ROW, 0);
                }
                Palette_MarkChangedMain();
            }
            if (gBattle->blinkFrames == 0) {
                QueuedSprite_SetPalette(gBattle->blinkSprite, 13, 0);
                task->step = task->nextStep;
            }
        }
        break;
    case FORMATION_STEP_FINISH:
        if (gBattle->menuFrames > 0) {
            gBattle->menuFrames--;
            break;
        }
        if (gBattle->cardsChange == CARDS_STAY) {
            Background_SetPrioritiesMain(1, 2, 0, 3);
            BattleSprite_SetAllPriorities(2, BATTLE_SPRITE_MAIN);
            QueuedSprite_Delete(SPRITE_OK_BUTTON);
            BattleVideo_ClearBlendMain();
            task->state = BATTLE_STATE_NEXT_TURN;
            task->step = 0;
        }
        break;
    }
    if (gBattle->menuTouched == 1) {
        BattleBg_DisableTouch();
        gBattle->menuTouched = 2;
    } else if (gBattle->menuTouched == 2) {
        BattleBg_EnableTouch();
        gBattle->menuTouched = 0;
    }
}

/* the next place of Battle.turns, which is a ring */
static inline u8 NextTurn(u8 turn) {
    turn++;
    if (turn >= TURNS) {
        turn = 0;
    }
    return turn;
}

/* 0x02243538 BATTLE_STATE_NEXT_TURN: goes on to the next turn in Battle.turns. Turns of units of the reserve and of units without HP are
   passed over. The places that are used up get new turns (Battle_PickNextTurn), so the ring always holds the same number of turns.
   The card of the unit whose turn it is comes in from above, the cards of the five after it drop into their places, and the camera
   goes to the enemy if it is an enemy's turn. Then the battle goes back to BATTLE_STATE_SEED_RANDOM */
void Battle_NextTurn(BattleTask *task) {
    Split32 leavingX;
    Split32 leavingY;
    Split32 dropY;
    Split32 shadeY;
    Split32 currentY;
    Split32 dropX;
    Split32 shadeX;
    Split32 currentX;
    s16 x;
    s16 y;
    Battle *battle;
    BattleUnit *unit;
    s8 id;
    s8 current;
    u8 turn;
    s32 i;
    u8 cards;
    s32 j;
    u8 used;
    u16 frames;
    BOOL skip;
    u16 wait;
    u8 usedCount;
    s32 firstPart;

    switch (task->step) {
    case TURN_STEP_CARD_LEAVES:
        leavingX.w = leavingY.w = 0;
        leavingY.h.hi = 4;
        y = gNextTurnCards[0].pos[CARD_FRAME].y.h.hi;
        frames = (gTurnCardRestY[0] - y) / leavingY.h.hi;
        TurnCard_MoveNext(CARD_MOVE_AND_STAY, gBattle->leavingCard, leavingX, leavingY, frames, 0);
        task->step = TURN_STEP_NEW_CARDS;
        break;

    case TURN_STEP_NEW_CARDS:
        if (TurnCard_IsNextStill(0) != 1) {
            return;
        }
        used = task->turnHead;
        turn = NextTurn(used);
        for (i = 0; i < TURNS; i++) {
            id = gBattle->turns[turn].unit;
            for (j = FRONT_UNITS; j < OWN_UNITS; j++) {
                if (id == gBattle->formationList[j]) {
                    break;
                }
            }
            if (j < OWN_UNITS || (gBattle->units[id].core.hp <= 0 && gBattle->units[id].core.maxHp > 0)) {
                turn = NextTurn(turn);
            } else {
                TurnCard_SetCurrentUnit(id);
                TurnCard_CreateCurrent(0, -16);
                currentX.w = 0;
                currentY.w = 8 * PIXEL;
                TurnCard_MoveCurrent(CARD_MOVE_WITHOUT_LEVEL, currentX, currentY, 22, 0);
                QueuedSprite_Create(BATTLE_IMAGE_CARD_BACK, -96, 192, 15, 0, SPRITE_CARD_BACK);
                QueuedSprite_Show(SPRITE_CARD_BACK);
                shadeX.w = 8 * PIXEL;
                shadeY.w = 0;
                QueuedSprite_Move(0, SPRITE_CARD_BACK, shadeX, shadeY, 12, 0);
                Battle_QueueSound(SOUND_CARD_MOVES, 0);
                Battle_QueueSound(SOUND_CARD_STOPS, 20);
                gBattle->unusedTurn = -1;
                task->turnHead = turn;
                break;
            }
        }
        if (turn < used) {
            usedCount = turn + TURNS - used;
        } else {
            usedCount = turn - used;
        }
        for (i = 0; i < usedCount; i++) {
            Battle_PickNextTurn(&gBattle->turns[used]);
            used = NextTurn(used);
        }
        turn++; /* NextTurn(turn) gives other registers here */
        if (turn >= TURNS) {
            turn = 0;
        }
        for (i = NEXT_CARDS - 1; i >= 0; i--) {
            TurnCard_DeleteNext(i);
        }
        cards = 0;
        wait = 1;
        for (i = 0; i < TURNS; i++) {
            battle = gBattle;
            for (j = FRONT_UNITS; j < OWN_UNITS; j++) {
                if (gBattle->turns[turn].unit == gBattle->formationList[j]) {
                    break;
                }
            }
            if (j >= OWN_UNITS && (gBattle->units[gBattle->turns[turn].unit].core.hp > 0 ||
                                   gBattle->units[gBattle->turns[turn].unit].core.maxHp < 0)) {
                /* the parts of a big enemy live as long as its first part */
                skip = FALSE;
                if (battle->isMultiEnemy == 1) {
                    firstPart = MultiEnemy_GetFirstPart(gBattle->units[gBattle->turns[turn].unit].core.species);
                    battle = gBattle;
                    unit = &battle->units[BATTLE_FIRST_ENEMY];
                    for (j = BATTLE_FIRST_ENEMY; j <= BATTLE_LAST_ENEMY; j++, unit++) {
                        if (unit->slot != NO_UNIT && unit->core.species == firstPart) {
                            if (unit->core.hp <= 0) {
                                skip = TRUE;
                            }
                            break;
                        }
                    }
                }
                if (!skip) {
                    x = gNextCardStartPlaces[cards].x;
                    y = gNextCardStartPlaces[cards].y;
                    TurnCard_SetNextUnit(cards, battle->turns[turn].unit);
                    TurnCard_CreateNext(cards, x, y);
                    dropY.w = 0;
                    dropX.w = 0;
                    dropY.h.hi = 4;
                    frames = (gTurnCardRestY[cards + 1] - y) / dropY.h.hi;
                    TurnCard_MoveNext(CARD_MOVE_AND_STAY, cards, dropX, dropY, frames, wait);
                    Battle_QueueSound(SOUND_CARD_STOPS, wait + frames);
                    wait += (u32)frames / 2;
                    cards++;
                }
            }
            turn = NextTurn(turn);
            if (cards == NEXT_CARDS) {
                break;
            }
        }
        for (;;) {
            battle = gBattle;
            for (j = FRONT_UNITS; j < OWN_UNITS; j++) {
                if (gBattle->turns[task->turnHead].unit == gBattle->formationList[j]) {
                    break;
                }
            }
            if (j == OWN_UNITS && (gBattle->units[gBattle->turns[task->turnHead].unit].core.hp > 0 ||
                                   gBattle->units[gBattle->turns[task->turnHead].unit].core.maxHp < 0)) {
                break;
            }
            task->turnHead++;
        }
        current = battle->turns[task->turnHead].unit;
        if (current >= BATTLE_FIRST_ENEMY) {
            battle = gBattle;
            unit = &battle->units[BATTLE_FIRST_ENEMY];
            if (battle->isMultiEnemy == 1) {
                for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
                    if (unit->slot != NO_UNIT && MultiEnemy_GetFirstPart(unit->id) == unit->id) {
                        for (j = 0; j < BATTLE_COLUMNS; j++) {
                            if (unit->position & (POSITION_FIRST >> j)) {
                                BattleSprite_GetAttackPoint(j, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                }
            } else {
                for (i = BATTLE_FIRST_ENEMY; i <= BATTLE_LAST_ENEMY; i++, unit++) {
                    if (unit->slot != NO_UNIT && unit->slot == current) {
                        for (j = 0; j < BATTLE_COLUMNS; j++) {
                            if (unit->position & (POSITION_FIRST >> j)) {
                                BattleSprite_GetAttackPoint(j, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            gBattle->cameraSpeedY.w = 0;
            gBattle->cameraSpeedX.w = gBattle->cameraSpeedY.w;
            gBattle->cameraSpeedX.h.hi = x - SCREEN_WIDTH / 2;
            gBattle->cameraSpeedX.w -= gBattleBgScroll.backX.w;
            gBattle->cameraSpeedX.w /= 22;
            gBattle->cameraSpeedY.h.hi = y - SCREEN_HEIGHT / 2;
            gBattle->cameraSpeedY.w -= gBattleBgScroll.backY.w;
            gBattle->cameraSpeedY.w /= 22;
            gBattle->cameraFrames = 22;
            gBattle->cameraMode = CAMERA_MOVES;
            BattleBg_DisableTouch();
        }
        task->step = TURN_STEP_WAIT;
        break;

    case TURN_STEP_WAIT:
        if (TurnCard_IsNextStill(NEXT_CARDS - 1) != 1) {
            return;
        }
        task->state = BATTLE_STATE_SEED_RANDOM;
        task->step = 0;
        break;
    }
}

/* 0x02243C78 CARDS_REBUILD: the turns to come have changed. The five cards slide out to the left, the turns are worked out again
   (Battle_RecomputeTurns), and five new cards drop in. Called in every frame until Battle.cardsChange is CARDS_STAY again */
void TurnCards_Rebuild(BattleTask *task) {
    static u16 sRebuildCardRestY[6] = {
        224, 176, 128, 96, 64, 32,
    };
    Split32 outX;
    Split32 outY;
    Split32 dropY;
    Split32 dropX;
    u16 wait;
    s32 n;
    u8 cards;
    u8 turn;
    s32 i;
    s32 j;
    s32 k;
    s32 firstPart;
    BOOL skip;
    u16 frames;
    u16 outWait;
    BattleUnit *unit;
    Battle *battle;

    switch (gBattle->cardsStep) {
    case CARDS_STEP_OUT:
        outX.w = 0;
        outY.w = 0;
        outX.h.hi = -8;
        outWait = 0;
        for (i = 0; i < NEXT_CARDS; i++) {
            TurnCard_MoveNext(CARD_MOVE_AND_STAY, i, outX, outY, 17, outWait);
            Battle_QueueSound(SOUND_CARD_MOVES, outWait);
            outWait += 2;
        }
        gBattle->cardsStep = CARDS_STEP_IN;
        break;

    case CARDS_STEP_IN:
        if (TurnCard_IsNextStill(NEXT_CARDS - 1) != 1) {
            return;
        }
        Battle_RecomputeTurns(task);
        for (i = NEXT_CARDS - 1; i >= 0; i--) {
            TurnCard_DeleteNext(i);
        }
        turn = task->turnHead;
        cards = 0;
        wait = 0;
        for (n = 0; n < TURNS; n++) {
            turn = NextTurn(turn);
            battle = gBattle;
            for (j = FRONT_UNITS; j < OWN_UNITS; j++) {
                if (gBattle->turns[turn].unit == gBattle->formationList[j]) {
                    break;
                }
            }
            if (j < OWN_UNITS) {
                continue;
            }
            unit = GetUnit(gBattle->turns[turn].unit);
            if (unit->slot != NO_UNIT && (unit->core.hp > 0 || unit->core.maxHp < 0)) {
                skip = FALSE;
                if (unit->slot >= BATTLE_FIRST_ENEMY && battle->isMultiEnemy == 1) {
                    firstPart = MultiEnemy_GetFirstPart(battle->units[gBattle->turns[turn].unit].core.species);
                    battle = gBattle;
                    unit = &battle->units[BATTLE_FIRST_ENEMY];
                    for (k = BATTLE_FIRST_ENEMY; k <= BATTLE_LAST_ENEMY; k++, unit++) {
                        if (unit->slot != NO_UNIT && unit->core.species == firstPart) {
                            if (unit->core.hp <= 0) {
                                skip = TRUE;
                            }
                            break;
                        }
                    }
                }
                if (!skip) {
                    TurnCard_SetNextUnit(cards, battle->turns[turn].unit);
                    TurnCard_CreateNext(cards, gNextCardStartPlaces[4].x, gNextCardStartPlaces[4].y);
                    dropY.w = 0;
                    dropX.w = 0;
                    dropY.h.hi = 4;
                    frames = (sRebuildCardRestY[cards + 1] - gNextCardStartPlaces[4].y) / dropY.h.hi;
                    TurnCard_MoveNext(CARD_MOVE_AND_STAY, cards, dropX, dropY, frames, wait);
                    Battle_QueueSound(SOUND_CARD_STOPS, wait + frames);
                    wait += (u32)frames / 2;
                    cards++;
                }
            }
            if (cards == NEXT_CARDS) {
                break;
            }
        }
        gBattle->cardsStep = CARDS_STEP_WAIT;
        break;

    case CARDS_STEP_WAIT:
        if (TurnCard_IsNextStill(NEXT_CARDS - 1) != 1) {
            return;
        }
        gBattle->cardsChange = CARDS_STAY;
        gBattle->cardsStep = CARDS_STEP_DONE;
        break;
    }
}

/* 0x02243FB8 CARDS_REMOVE_FALLEN: the cards of units that have no HP left, neither in the unit nor on the screen, slide out; the
   others move up, and the places that become free get the turns after them. Called in every frame until Battle.cardsChange is
   CARDS_STAY again */
void TurnCards_RemoveFallen(BattleTask *task) {
    static s16 sRemoveCardRestY[6] = {
        224, 176, 128, 96, 64, 32,
    };
    Split32 outX;
    Split32 outY;
    Split32 dropY;
    Split32 dropX;
    u8 unitOrCount;     /* first the unit of a card; then: turns that come before the one that is looked for */
    u16 frames;
    s32 i;
    s32 j;
    s32 k;
    BOOL skip;
    BOOL found;         /* a fallen unit; then: a card that still moves */
    s16 y;
    BattleUnit *unit;
    u8 card;
    UnitCore *core;
    BattleStat *stat;
    s8 slot;
    u16 wait;
    s16 x;
    s32 firstPart;
    BOOL moved;
    Battle *battle;

    switch (gBattle->cardsStep) {
    case CARDS_STEP_OUT:
        outX.w = 0;
        outY.w = 0;
        outX.h.hi = -8;
        found = FALSE;
        for (i = 0; i < NEXT_CARDS; i++) {
            unitOrCount = TurnCard_GetNextUnit(i);
            slot = unitOrCount;
            core = &GetUnit(unitOrCount)->core;
            stat = BattlePanel_GetStat(slot);
            if (unitOrCount >= BATTLE_FIRST_ENEMY && gBattle->isMultiEnemy == 1) {
                unit = &gBattle->units[BATTLE_FIRST_ENEMY];
                for (k = BATTLE_FIRST_ENEMY; k <= BATTLE_LAST_ENEMY; k++, unit++) {
                    if (unit->slot != NO_UNIT) {
                        core = &unit->core;
                        if (unit->core.species == MultiEnemy_GetFirstPart(unit->core.species)) {
                            stat = BattlePanel_GetStat(unit->slot);
                            break;
                        }
                    }
                }
            }
            if (core->hp == 0 && stat->hp == 0) {
                TurnCard_MoveNext(CARD_MOVE_AND_STAY, i, outX, outY, 17, 0);
                found = TRUE;
                gBattle->cardUnits[i] = NO_UNIT;
            } else {
                gBattle->cardUnits[i] = slot;
            }
        }
        if (!found) {
            gBattle->cardsChange = CARDS_STAY;
            gBattle->cardsStep = CARDS_STEP_DONE; /* overwritten below; nobody reads it after CARDS_STAY */
        } else {
            Battle_QueueSound(SOUND_CARD_MOVES, 2);
        }
        gBattle->cardsStep = CARDS_STEP_IN;
        break;

    case CARDS_STEP_IN:
        found = FALSE;
        for (i = 0; i < NEXT_CARDS; i++) {
            if (TurnCard_IsNextStill(i) == 0) {
                found = TRUE;
                break;
            }
        }
        if (found) {
            return;
        }
        moved = FALSE;
        wait = 0;
        for (card = 0; card < NEXT_CARDS; card++) {
            if (gBattle->cardUnits[card] == NO_UNIT || moved == TRUE) {
                QueuedSprite_Find(card + SPRITE_NEXT_FRAMES);
                TurnCard_DeleteNext(card);
                unitOrCount = 0;
                for (j = card + 1; j < NEXT_CARDS; j++) {
                    if (gBattle->cardUnits[j] != NO_UNIT) {
                        break;
                    }
                }
                if (j < NEXT_CARDS) {
                    x = gNextCardStartPlaces[j - 1].x;
                    y = gNextCardStartPlaces[j - 1].y;
                    TurnCard_SetNextUnit(card, gBattle->cardUnits[j]);
                    TurnCard_CreateNext(card, x, y);
                    gBattle->cardUnits[j] = NO_UNIT;
                } else {
                    gBattle->cardUnits[j] = NO_UNIT; /* as in the original: j is 5 here, one behind the list */
                    x = gNextCardStartPlaces[4].x;
                    y = gNextCardStartPlaces[4].y;
                    /* as in the original: stops at the end of the list instead of going on at its start */
                    for (i = task->turnHead + 1; i < TURNS; i++) {
                        battle = gBattle;
                        for (j = FRONT_UNITS; j < OWN_UNITS; j++) {
                            if (gBattle->turns[i].unit == gBattle->formationList[j]) {
                                break;
                            }
                        }
                        if (j < OWN_UNITS) {
                            continue;
                        }
                        unit = GetUnit(gBattle->turns[i].unit);
                        if (unit->core.hp > 0 || unit->core.maxHp < 0) {
                            skip = FALSE;
                            if (unit->slot >= BATTLE_FIRST_ENEMY && battle->isMultiEnemy == 1) {
                                firstPart = MultiEnemy_GetFirstPart(unit->core.species);
                                unit = &gBattle->units[BATTLE_FIRST_ENEMY];
                                for (j = BATTLE_FIRST_ENEMY; j <= BATTLE_LAST_ENEMY; unit++, j++) {
                                    if (unit->slot != NO_UNIT && unit->core.species == firstPart) {
                                        if (unit->core.hp <= 0) {
                                            skip = TRUE;
                                        }
                                        break;
                                    }
                                }
                            }
                            if (!skip) {
                                if (unitOrCount == card) {
                                    break;
                                }
                                unitOrCount++;
                            }
                        }
                    }
                    TurnCard_SetNextUnit(card, gBattle->turns[i].unit);
                    TurnCard_CreateNext(card, x, y);
                }
                dropY.w = 0;
                dropX.w = 0;
                dropY.h.hi = 4;
                frames = (sRemoveCardRestY[card + 1] - y) / dropY.h.hi;
                TurnCard_MoveNext(CARD_MOVE_AND_STAY, card, dropX, dropY, frames, wait);
                Battle_QueueSound(SOUND_CARD_STOPS, wait + frames);
                wait += (u32)frames / 2;
                moved = TRUE;
            }
        }
        gBattle->cardsStep = CARDS_STEP_WAIT;
        break;

    case CARDS_STEP_WAIT:
        if (TurnCard_IsNextStill(NEXT_CARDS - 1) != 1) {
            return;
        }
        gBattle->cardsChange = CARDS_STAY;
        gBattle->cardsStep = CARDS_STEP_DONE;
        break;
    }
}

/* 0x022444F4 BATTLE_STATE_END: what the player gets, the result screen, the level-up screens; then it frees everything.
   Steps: BATTLE_END_...
   Lost (all six own units have fallen): the message, no result screen, no rewards. Fled: no result screen, no rewards either.
   Won: every own unit that still has HP, those of the reserve too, gets the whole EXP of Battle_ComputeExpReward (it is not shared
   out), sorted by the families of the beaten enemies; fallen ones get none. Money and items come from Battle_ComputeDrops, but not
   with BATTLE_FLAG_NO_REWARDS. All this is given at once, the screen only counts it: one point per frame, or all of it when the
   player confirms. Scan data is not given here but at the start of the battle (Battle_PlayOpening) */
void BattleEnd_Run(BattleTask *task) {
    static TextTemplate sRewardTexts[13] = {
        { 10, 4, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 10, 6, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 10, 8, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 10, 10, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 10, 12, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 9, 17, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 7, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 4, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 8, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 8, 0, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 10, 0, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 12, 0, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 14, 0, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 16, 0, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    /* icon of each of the eight kinds of EXP */
    static u16 sExpImages[8] = {
        155, 156, 152, 157, 159, 154, 153, 158,
    };
    static TextTemplate sResultUnitTexts[18] = {
        { 2, 9, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 2, 11, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 5, 12, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 12, 9, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 12, 11, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 15, 12, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 9, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 11, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 25, 12, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 2, 17, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 2, 19, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 5, 20, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 12, 17, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 12, 19, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 15, 20, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 17, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 19, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 25, 20, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    static XY sResultFramePlaces[6] = {
        { 8, 72 }, { 88, 72 }, { 168, 72 }, { 8, 136 }, { 88, 136 }, { 168, 136 },
    };
    static XY sResultFigurePlaces[3] = {
        { 48, 72 }, { 128, 72 }, { 208, 72 },
    };
    u16 letters[10];
    ScreenCopy copy;
    WindowDesc desc;
    Split32 skipSignX;
    Split32 skipSignY;
    Split32 signY;
    Split32 signX;
    Battle *battle;
    u8 counter;             /* own units so far: their place on the screen and in expToNext, levelUps, levelGains */
    BattleLayer *bg;
    BattleUnit *unit;
    Character *figure;
    BattleText *text;
    long i;
    long j;
    long id;
    long sizeOrIcon;
    long expLeft;
    u8 textGroup;           /* three texts for each unit: name, level, EXP to the next one */
    TextTemplate *place;
    u16 image;
    u16 anim;
    s16 x;
    s16 y;

    switch (task->step) {
    case BATTLE_END_START:
        for (i = 0; i < 8; i++) {
            gBattle->expGain[i] = 0;
        }
        for (i = 0; i <= BATTLE_LAST_OWN; i++) {
            gBattle->levelUps[i] = 0;
            gBattle->levelUpDue[i] = 0;
        }
        for (i = 0; i < 3; i++) {
            gBattle->figureFrames[i] = -1;
        }
        gBattle->moneyReward = gBattle->scanRate[5] = 0;
        for (i = 0; i < 5; i++) {
            gBattle->itemRewards[i] = NO_ITEM;
        }
        if (gBattle->result == BATTLE_LOST) {
            Sound_StopMusic();
            Background_SetPrioritiesMain(1, 0, 2, 3);
            QueuedSprite_SetPriority(SPRITE_MESSAGE, 1);
            BattleSprite_SetAllPriorities(3, BATTLE_SPRITE_MAIN);
            Battle_ShowMessage(MESSAGE_LOST, 0);
            task->frames = 180;
            task->step = BATTLE_END_FADE_OUT;
            break;
        }
        if (gBattle->res.unit <= BATTLE_LAST_OWN && gBattle->res.move == COMMAND_FLEE &&
            gBattle->res.hits[0][0].result == HIT_ESCAPED) {
            Sound_StopMusic();
            task->frames = 30;
            task->step = BATTLE_END_FADE_OUT;
            break;
        }
        Sound_PlayMusic(MUSIC_RESULT);
        BattleBg_DisableTouch();
        Font_ReleaseSlotMain(2);
        Font_ReleaseSlotMain(3);
        Font_ReleaseSlotMain(4);
        bg = &gBattle->layers[0];
        BattleLayer_Release(bg);
        Video_FreeTilesMain(1, bg->tile);
        bg = &gBattle->layers[1];
        BattleLayer_Release(bg);
        Video_FreeTilesMain(0, bg->tile);
        bg = &gBattle->layers[2];
        BattleLayer_Release(bg);
        Video_FreeTilesMain(1, bg->tile);
        bg = &gBattle->layers[3];
        BattleLayer_Release(bg);
        Video_FreeTilesMain(1, bg->tile);
        bg = &gBattle->layers[7];
        BattleLayer_Release(bg);
        Video_FreeTilesMain(1, bg->tile);
        bg = &gBattle->layers[8];
        Video_FreeTilesSub(2, bg->tile);
        bg = &gBattle->subLayers[3];
        Video_FreeTilesSub(3, bg->tile);
        Background_FillSub(0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(1, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        FrontPanels_Hide();
        gBattle->patternState = PATTERN_AT_START;
        BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
        BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
        BattleSprite_End();
        gBattle->levelUpSigns = 0;
        FrontPanels_Free();
        TurnCard_DeleteCurrent();
        for (i = NEXT_CARDS - 1; i >= 0; i--) {
            TurnCard_DeleteNext(i);
        }
        for (i = 0; i < 8; i++) {
            BattlePanel_Delete(((TurnCard *)BattlePanel_Get(i))->unit);
        }
        TurnCards_Free();
        for (i = 0; i < QUEUED_SPRITES; i++) {
            if (QueuedSprite_Find(i) != 0) {
                QueuedSprite_Delete(i);
            }
        }
        if (gBattle->res.unit > BATTLE_LAST_OWN || gBattle->res.move != COMMAND_FLEE ||
            gBattle->res.hits[0][0].result != HIT_ESCAPED) {
            gBattle->totalExp = Battle_ComputeExpReward(gBattle);
            counter = 0;
            for (i = 0; i <= BATTLE_LAST_OWN; i++) {
                id = gBattle->formationList[i];
                if (id != NO_UNIT) {
                    unit = &gBattle->units[id];
                    gBattle->expToNext[counter] = Digimon_GetExpToNextById(unit->id);
                    if (unit->core.hp > 0) {
                        gBattle->levelUps[counter] = Digimon_CountLevelUpsById(unit->id, gBattle->totalExp);
                        if (gBattle->levelUps[counter] != 0) {
                            gBattle->levelUpDue[counter] = 1;
                        }
                        Digimon_AddExpById(unit->id, gBattle->expGain);
                    }
                    counter++;
                }
                for (j = 0; j < 6; j++) {
                    ((s16(*)[6])gBattle->levelGains)[i][j] = 0;
                }
            }
            if (LacksBattleFlag(BATTLE_FLAG_NO_REWARDS)) {
                Battle_ComputeDrops(gBattle);
            }
        }
        task->step = BATTLE_END_LOAD_MAP;
        break;
    case BATTLE_END_LOAD_MAP:
        /* takes the place of ov01, whose pictures and effects are no longer needed */
        Overlay_Load(OVERLAY_MAP);
        task->step = BATTLE_END_SHOW;
        break;
    case BATTLE_END_SHOW:
        battle = gBattle;
        bg = &battle->layers[5];
        BattleLayer_Load(19, bg);
        bg->tile = Video_LoadCharsSub(0, NEW_TILES, bg->out[1]);
        sizeOrIcon = Palette_GetSize(battle->layers[5].res[0], bg->out[0]);
        Palette_LoadSub(15 * PALETTE_ROW, (unsigned long)sizeOrIcon / sizeof(u16), bg->out[0]->data);
        copy.bg = 0;
        copy.firstTile = bg->tile;
        copy.palette = 15;
        copy.x = 0;
        copy.y = 0;
        copy.srcX = 0;
        copy.srcY = 0;
        copy.width = SCREEN_TILES_X;
        copy.height = SCREEN_TILES_Y + 1;
        copy.src = &bg->out[2]->data;
        copy.srcWidth = 64;
        copy.srcHeight = 32;
        Background_CopyScreenSub(&copy);
        Background_SetScrollSub(0, 0, 0);
        battle = gBattle;
        bg = &battle->layers[6];
        BattleLayer_Load(21, bg);
        bg->tile = Video_LoadCharsMain(1, NEW_TILES, bg->out[1]);
        sizeOrIcon = Palette_GetSize(battle->layers[6].res[0], bg->out[0]);
        Palette_LoadMain(15 * PALETTE_ROW, (unsigned long)sizeOrIcon / sizeof(u16), bg->out[0]->data);
        copy.bg = 1;
        copy.firstTile = bg->tile;
        copy.palette = 15;
        copy.x = 0;
        copy.y = 0;
        copy.srcX = 0;
        copy.srcY = 0;
        copy.width = SCREEN_TILES_X;
        copy.height = SCREEN_TILES_Y + 1;
        copy.src = &bg->out[2]->data;
        copy.srcWidth = 64;
        copy.srcHeight = 32;
        Background_CopyScreenMain(&copy);
        if (task->isTest == 1) {
            Character_InitAll();
        }
        Character_StartSub();
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetPrioritiesSub(1, 0, 2, 3);
        textGroup = 0;
        counter = 0;
        for (i = 0; i <= BATTLE_LAST_OWN; i++) {
            id = gBattle->formationList[i];
            if (id == NO_UNIT) {
                break;
            }
            unit = &gBattle->units[id];
            if (counter <= 2) {
                gBattle->figures[counter] = Character_CreateSub(Species_GetCharacter(unit->core.species),
                    sResultFigurePlaces[counter].x, sResultFigurePlaces[counter].y, counter + 2);
                figure = Character_GetSub(gBattle->figures[counter]);
                figure->priority = 1;
                if (unit->core.hp <= 0) {
                    Character_TurnOffSub(gBattle->figures[counter]);
                    Character_SetPose(figure, POSE_STILL_DOWN_LEFT);
                    Palette_SetBrightnessSub((counter + 2) * PALETTE_ROW + COLORS_OBJ, PALETTE_ROW, -11);
                    Palette_MarkChangedSub();
                }
            }
            text = &gBattle->texts[textGroup * 3];
            place = &sResultUnitTexts[textGroup * 3];
            Battle_CopyTextTemplate(place, text);
            Text_Init(text);
            Text_Draw(text, Digimon_GetNameById(unit->id), 0, TEXT_NO_LIMIT);
            Text_ShowOnBackground(place->x, place->y, text);
            text = &gBattle->texts[textGroup * 3 + 1];
            place = &sResultUnitTexts[textGroup * 3 + 1];
            Battle_CopyTextTemplate(place, text);
            Text_Init(text);
            /* no EXP can bring it to another level: the level in red, dashes for the EXP */
            if (gBattle->expToNext[counter] <= 0) {
                letters[0] = CODE_RED;
                Text_FromNumber(unit->core.level, 2, &letters[1], 0);
                if (letters[2] == LETTER_END) {
                    letters[3] = LETTER_END;
                    letters[2] = CODE_RED;
                } else {
                    letters[3] = CODE_RED;
                    letters[4] = LETTER_END;
                }
            } else {
                Text_FromNumber(unit->core.level, 2, letters, 0);
            }
            Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
            Text_ShowOnBackground(place->x, place->y, text);
            text = &gBattle->texts[textGroup * 3 + 2];
            place = &sResultUnitTexts[textGroup * 3 + 2];
            Battle_CopyTextTemplate(place, text);
            Text_Init(text);
            if (gBattle->expToNext[counter] <= 0) {
                letters[0] = CODE_RED;
                letters[1] = letters[2] = letters[3] = letters[4] = letters[5] = LETTER_MINUS;
                letters[6] = CODE_RED;
                letters[7] = LETTER_END;
            } else {
                Text_FromNumber(gBattle->expToNext[counter], 5, letters, 0);
            }
            Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
            Text_ShowOnBackground(place->x, place->y, text);
            textGroup++;
            QueuedSprite_Create(BATTLE_IMAGE_RESULT_FRAME, sResultFramePlaces[counter].x, sResultFramePlaces[counter].y, 5, 0,
                                counter + SPRITE_RESULT_FRAMES);
            QueuedSprite_Show(counter + SPRITE_RESULT_FRAMES);
            QueuedSprite_SetPriority(counter + SPRITE_RESULT_FRAMES, 1);
            counter++;
        }
        QueuedSprite_Create(BATTLE_IMAGE_RESULT_TITLES, 16, 16, 15, 0, SPRITE_EXP_TITLE);
        QueuedSprite_Show(SPRITE_EXP_TITLE);
        QueuedSprite_SetAnim(SPRITE_EXP_TITLE, 0);
        counter = 0;
        for (i = 0; i < 8; i++) {
            if (gBattle->expGain[i] > 0) {
                QueuedSprite_Create(sExpImages[i], 16, counter * 16 + 32, 15, 0, counter + SPRITE_EXP_ICONS);
                QueuedSprite_Show(counter + SPRITE_EXP_ICONS);
                place = &sRewardTexts[counter];
                text = &gBattle->texts[RESULT_TEXTS + counter];
                Battle_CopyTextTemplate(place, text);
                Text_Init(text);
                letters[0] = 0;
                Text_FromNumber(gBattle->expGain[i], 5, &letters[1], 0);
                for (j = 1; j < 6; j++) {
                    if (letters[j] != 0) {
                        letters[j - 1] = LETTER_PLUS;
                        break;
                    }
                }
                Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
                Text_ShowOnBackground(place->x, place->y, text);
                counter++;
                if (counter >= 5) {
                    break;
                }
            }
        }
        text = &gBattle->texts[RESULT_TEXTS + 5];
        place = &sRewardTexts[5];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        letters[0] = 0;
        Text_FromNumber(gBattle->totalExp, 6, &letters[1], 0);
        for (j = 1; j < 7; j++) {
            if (letters[j] != 0) {
                letters[j - 1] = LETTER_PLUS;
                break;
            }
        }
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(place->x, place->y, text);
        QueuedSprite_Create(BATTLE_IMAGE_RESULT_TITLES, 160, 16, 15, 0, SPRITE_MONEY_TITLE);
        QueuedSprite_Show(SPRITE_MONEY_TITLE);
        QueuedSprite_SetAnim(SPRITE_MONEY_TITLE, 1);
        text = &gBattle->texts[RESULT_TEXTS + 6];
        place = &sRewardTexts[6];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        letters[0] = 0;
        Text_FromNumber(gBattle->moneyReward, 5, &letters[1], 0);
        for (j = 1; j < 6; j++) {
            if (letters[j] != 0) {
                letters[j - 1] = LETTER_PLUS;
                break;
            }
        }
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(place->x, place->y, text);
        QueuedSprite_Create(BATTLE_IMAGE_RESULT_TITLES, 160, 48, 15, 0, SPRITE_ITEMS_TITLE);
        QueuedSprite_Show(SPRITE_ITEMS_TITLE);
        QueuedSprite_SetAnim(SPRITE_ITEMS_TITLE, 3);
        for (i = 0; i < 5; i++) {
            if (gBattle->itemRewards[i] == NO_ITEM) {
                break;
            }
            sizeOrIcon = Equip_GetIconAnim(gBattle->itemRewards[i]);
            if (sizeOrIcon == 0) {
                image = IMAGE_EQUIP_KIND;
                anim = 0;
            } else if (sizeOrIcon == 1) {
                image = IMAGE_EQUIP_KIND;
                anim = 1;
            } else if (sizeOrIcon == 2) {
                image = IMAGE_EQUIP_KIND;
                anim = 2;
            } else {
                image = IMAGE_BAG_ITEM;
                anim = 0;
            }
            QueuedSprite_Create(image, 160, i * 16 + 64, 3, 0, i + SPRITE_REWARD_ICONS);
            QueuedSprite_Show(i + SPRITE_REWARD_ICONS);
            QueuedSprite_SetAnim(i + SPRITE_REWARD_ICONS, anim);
            text = &gBattle->texts[RESULT_TEXTS + 8 + i];
            place = &sRewardTexts[8 + i];
            Battle_CopyTextTemplate(place, text);
            Text_Init(text);
            Text_Draw(text, Item_GetName(gBattle->itemRewards[i]), 0, TEXT_NO_LIMIT);
            Text_ShowOnBackground(place->x, place->y, text);
        }
        Sprite_SetAllPrioritiesMain(0);
        Sprite_SetAllPrioritiesSub(1);
        BattleVideo_SetBlendMain(PLANE_BG1, PLANE_BG3 | PLANE_SPRITES | PLANE_BACK_COLOR, 16, 2);
        BattleVideo_SetBlendSub(PLANE_BG0, PLANE_BG2 | PLANE_SPRITES | PLANE_BACK_COLOR, 16, 4);
        task->step = BATTLE_END_WAIT;
        task->frames = 60;
        break;
    case BATTLE_END_WAIT:
        if (--task->frames > 0) {
            /* darkens the figures of fallen units once more, but as in the original only the first two of the three */
            if (task->frames == 56) {
                counter = 0;
                for (i = 0; i <= BATTLE_LAST_OWN; i++) {
                    id = gBattle->formationList[i];
                    if (id != NO_UNIT) {
                        unit = &gBattle->units[id];
                        if (counter <= 2 && unit->core.hp <= 0) {
                            Palette_SetBrightnessSub((counter + 2) * PALETTE_ROW + COLORS_OBJ, PALETTE_ROW, -11);
                            Palette_MarkChangedSub();
                        }
                        counter++;
                    }
                    if (counter >= 2) {
                        break;
                    }
                }
            }
            break;
        }
        task->step = BATTLE_END_COUNT;
        QueuedSprite_Create(BATTLE_IMAGE_RESULT_OK, 184, 0, 15, 0, SPRITE_RESULT_OK);
        QueuedSprite_Show(SPRITE_RESULT_OK);
        Battle_QueueSound(SOUND_EXP_COUNTS, 0);
    case BATTLE_END_COUNT:
        if ((Keys_Pressed() & (KEY_L | KEY_A)) || Sprite_IsTapped(SPRITE_RESULT_OK) == 1) {
            Sound_StopEffect();
            if (gBattle->totalExp <= 0) {
                counter = 0;
                for (i = 0; i <= BATTLE_LAST_OWN; i++) {
                    id = gBattle->formationList[i];
                    if (id != NO_UNIT) {
                        if (gBattle->levelUpDue[counter] > 0) {
                            for (j = RESULT_TEXTS; j <= RESULT_TEXTS + 12; j++) {
                                Text_Free(&gBattle->texts[j]);
                            }
                            Background_FillMain(0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
                            for (j = 0; j <= SPRITE_RESULT_OK - 1; j++) {
                                QueuedSprite_Delete(j);
                            }
                            bg = &gBattle->layers[6];
                            BattleLayer_Release(bg);
                            Video_FreeTilesSub(1, bg->tile);
                            Background_FillMain(1, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
                            Font_LoadMain(FONT_DG, 2, 13);
                            Font_LoadMain(FONT_S, 3, 14);
                            Font_LoadMain(FONT_S2, 4, 12);
                            MenuPanels_Start();
                            Window_SetLayersMain(0, 1);
                            WindowGraphic_LoadFilesMain(Background_GetFiles(23), 15, NEW_TILES, 15);
                            desc.flags = 0;
                            desc.x = desc.y = 0;
                            desc.graphicX = desc.graphicY = 0;
                            desc.objTiles = 0;
                            desc.callback = 0;
                            desc.textFill = desc.frameFill = desc.textTiles = desc.frameTiles = 0;
                            desc.graphic = 15;
                            desc.width = SCREEN_TILES_X;
                            desc.height = SCREEN_TILES_Y;
                            gBattle->levelUpWindow = Window_Open(&desc);
                            Battle_QueueSound(SOUND_CHANGE, 0);
                            gBattle->statusPanelsOpen = 0;
                            gBattle->levelUpUnit = id;
                            task->step = BATTLE_END_LEVEL_UP;
                            break;
                        }
                        counter++;
                    }
                }
                if (i <= BATTLE_LAST_OWN) {
                    break;
                }
                Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
                Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
                Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
                Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
                Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
                Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
                task->frames = 60;
                task->step = BATTLE_END_FREE;
                break;
            }
            /* counts everything that is left at once */
            Sound_StopEffect();
            counter = 0;
            for (i = 0; i <= BATTLE_LAST_OWN; i++) {
                id = gBattle->formationList[i];
                if (id != NO_UNIT) {
                    unit = &gBattle->units[id];
                    if (unit->core.hp > 0) {
                        expLeft = gBattle->totalExp;
                        for (j = 0; j < gBattle->levelUps[counter]; j++) {
                            unit->core.level++;
                            Digimon_AddLevelUpGains(unit->id, &gBattle->levelGains[counter].hp);
                            expLeft -= gBattle->expToNext[counter];
                            gBattle->expToNext[counter] = Digimon_GetLevelExpById(unit->id, unit->core.level);
                        }
                        if (gBattle->expToNext[counter] > 0) {
                            gBattle->expToNext[counter] -= expLeft;
                            if (gBattle->expToNext[counter] < 0) {
                                gBattle->expToNext[counter] = 0;
                            }
                        }
                        if (gBattle->levelUps[counter] != 0) {
                            text = &gBattle->texts[counter * 3 + 1];
                            place = &sResultUnitTexts[counter * 3 + 1];
                            text->buffer = (u32)Video_AllocForFrame(text->width * text->height * 32);
                            text->map = (u32)Video_AllocForFrame(text->width * text->height * 2);
                            Text_Clear(text);
                            if (gBattle->expToNext[counter] <= 0) {
                                letters[0] = CODE_RED;
                                Text_FromNumber(unit->core.level, 2, &letters[1], 0);
                                if (letters[2] == LETTER_END) {
                                    letters[3] = LETTER_END;
                                    letters[2] = CODE_RED;
                                } else {
                                    letters[3] = CODE_RED;
                                    letters[4] = LETTER_END;
                                }
                            } else {
                                Text_FromNumber(unit->core.level, 2, letters, 0);
                            }
                            Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
                            Text_ShowOnBackground(place->x, place->y, text);
                            if (counter <= 2) {
                                x = sResultFigurePlaces[counter].x;
                                y = sResultFigurePlaces[counter].y - 16;
                            } else {
                                x = sResultFramePlaces[counter].x + 40;
                                y = sResultFramePlaces[counter].y + 16;
                            }
                            if (!(gBattle->levelUpSigns & (1 << counter))) {
                                QueuedSprite_Create(BATTLE_IMAGE_LEVEL_UP, x, y, 6, 0, counter + SPRITE_LEVEL_UP_SIGNS);
                                gBattle->levelUpSigns |= 1 << counter;
                                QueuedSprite_Show(counter + SPRITE_LEVEL_UP_SIGNS);
                            } else {
                                QueuedSprite_SetPos(counter + SPRITE_LEVEL_UP_SIGNS, x, y);
                            }
                            skipSignX.w = 0;
                            skipSignY.w = -PIXEL / 4;
                            QueuedSprite_Move(0, counter + SPRITE_LEVEL_UP_SIGNS, skipSignX, skipSignY, 30, 0);
                            Battle_QueueSound(SOUND_LEVEL_UP, 0);
                            if (counter <= 2) {
                                figure = Character_GetSub(gBattle->figures[counter]);
                                if (figure->pose != POSE_CHEER) {
                                    Character_TurnOffSub(gBattle->figures[counter]);
                                    Character_SetPose(figure, POSE_CHEER);
                                }
                                gBattle->figureFrames[counter] = 30;
                            }
                        }
                        text = &gBattle->texts[counter * 3 + 2];
                        place = &sResultUnitTexts[counter * 3 + 2];
                        text->buffer = (u32)Video_AllocForFrame(text->width * text->height * 32);
                        text->map = (u32)Video_AllocForFrame(text->width * text->height * 2);
                        Text_Clear(text);
                        if (gBattle->expToNext[counter] <= 0) {
                            letters[0] = CODE_RED;
                            letters[1] = letters[2] = letters[3] = letters[4] = letters[5] = LETTER_MINUS;
                            letters[6] = CODE_RED;
                            letters[7] = LETTER_END;
                        } else {
                            Text_FromNumber(gBattle->expToNext[counter], 5, letters, 0);
                        }
                        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
                        Text_ShowOnBackground(place->x, place->y, text);
                    }
                    counter++;
                }
            }
            gBattle->totalExp = 0;
            break;
        }
        if (gBattle->totalExp > 0) {
            counter = 0;
            for (i = 0; i <= BATTLE_LAST_OWN; i++) {
                id = gBattle->formationList[i];
                if (id == NO_UNIT) {
                    break;
                }
                unit = &gBattle->units[id];
                if (unit->core.hp > 0 && gBattle->expToNext[counter] > 0) {
                    gBattle->expToNext[counter]--;
                    if (gBattle->expToNext[counter] <= 0) {
                        if (gBattle->levelUps[counter] != 0) {
                            unit->core.level++;
                            Digimon_AddLevelUpGains(unit->id, &gBattle->levelGains[counter].hp);
                            gBattle->expToNext[counter] = Digimon_GetLevelExpById(unit->id, unit->core.level);
                            gBattle->levelUps[counter]--;
                            place = &sResultUnitTexts[counter * 3 + 1];
                            text = &gBattle->texts[counter * 3 + 1];
                            text->buffer = (u32)Video_AllocForFrame(text->width * text->height * 32);
                            text->map = (u32)Video_AllocForFrame(text->width * text->height * 2);
                            Text_Clear(text);
                            if (gBattle->expToNext[counter] <= 0) {
                                letters[0] = CODE_RED;
                                Text_FromNumber(unit->core.level, 2, &letters[1], 0);
                                if (letters[2] == LETTER_END) {
                                    letters[3] = LETTER_END;
                                    letters[2] = CODE_RED;
                                } else {
                                    letters[3] = CODE_RED;
                                    letters[4] = LETTER_END;
                                }
                            } else {
                                Text_FromNumber(unit->core.level, 2, letters, 0);
                            }
                            Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
                            Text_ShowOnBackground(place->x, place->y, text);
                            if (counter <= 2) {
                                x = sResultFigurePlaces[counter].x;
                                y = sResultFigurePlaces[counter].y - 16;
                            } else {
                                x = sResultFramePlaces[counter].x + 40;
                                y = sResultFramePlaces[counter].y + 16;
                            }
                            if (!(gBattle->levelUpSigns & (1 << counter))) {
                                QueuedSprite_Create(BATTLE_IMAGE_LEVEL_UP, x, y, 6, 0, counter + SPRITE_LEVEL_UP_SIGNS);
                                gBattle->levelUpSigns |= 1 << counter;
                                QueuedSprite_Show(counter + SPRITE_LEVEL_UP_SIGNS);
                            } else {
                                QueuedSprite_SetPos(counter + SPRITE_LEVEL_UP_SIGNS, x, y);
                            }
                            signX.w = 0;
                            signY.w = -PIXEL / 4;
                            QueuedSprite_Move(0, counter + SPRITE_LEVEL_UP_SIGNS, signX, signY, 30, 0);
                            Battle_QueueSound(SOUND_LEVEL_UP, 0);
                            if (counter <= 2) {
                                figure = Character_GetSub(gBattle->figures[counter]);
                                if (figure->pose != POSE_CHEER) {
                                    Character_TurnOffSub(gBattle->figures[counter]);
                                    Character_SetPose(figure, POSE_CHEER);
                                }
                                gBattle->figureFrames[counter] = 30;
                            }
                        } else {
                            gBattle->expToNext[counter] = 0;
                        }
                    }
                    text = &gBattle->texts[counter * 3 + 2];
                    place = &sResultUnitTexts[counter * 3 + 2];
                    text->buffer = (u32)Video_AllocForFrame(text->width * text->height * 32);
                    text->map = (u32)Video_AllocForFrame(text->width * text->height * 2);
                    Text_Clear(text);
                    if (gBattle->expToNext[counter] <= 0) {
                        letters[0] = CODE_RED;
                        letters[1] = letters[2] = letters[3] = letters[4] = letters[5] = LETTER_MINUS;
                        letters[6] = CODE_RED;
                        letters[7] = LETTER_END;
                    } else {
                        Text_FromNumber(gBattle->expToNext[counter], 5, letters, 0);
                    }
                    Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
                    Text_ShowOnBackground(place->x, place->y, text);
                }
                counter++;
            }
            gBattle->totalExp--;
            if (gBattle->totalExp == 0) {
                Sound_StopEffect();
            }
        }
        break;
    case BATTLE_END_LEVEL_UP:
        BattleEnd_ShowLevelUp(gBattle->levelUpUnit);
        task->step = BATTLE_END_NEXT_LEVEL_UP;
    case BATTLE_END_NEXT_LEVEL_UP:
        if ((Keys_Pressed() & (KEY_L | KEY_A)) || Sprite_IsTapped(SPRITE_RESULT_OK) == 1) {
            Sound_StopEffect();
            counter = 0;
            for (i = 0; i <= BATTLE_LAST_OWN; i++) {
                id = gBattle->formationList[i];
                if (id != NO_UNIT) {
                    if (gBattle->levelUpDue[counter] > 0) {
                        Battle_QueueSound(SOUND_CHANGE, 0);
                        BattleEnd_ShowLevelUp(id);
                        break;
                    }
                    counter++;
                }
            }
            if (i <= BATTLE_LAST_OWN) {
                break;
            }
            Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
            Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
            Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
            Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
            Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
            Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
            task->frames = 60;
            task->step = BATTLE_END_FREE;
        }
        break;
    case BATTLE_END_FREE:
        if (--task->frames > 0) {
            break;
        }
        Task_EndById(gBattleBgScroll.task);
        counter = 0;
        for (i = 0; i <= BATTLE_LAST_OWN; i++) {
            if (gBattle->formationList[i] == NO_UNIT) {
                break;
            }
            if (QueuedSprite_Find(counter + SPRITE_RESULT_FRAMES) != 0) {
                QueuedSprite_Delete(counter + SPRITE_RESULT_FRAMES);
            }
            counter++;
        }
        for (i = 0; i <= SPRITE_RESULT_OK - 1; i++) {
            QueuedSprite_Delete(i);
        }
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_RemoveAllSub();
        Character_StopSub();
        if (gBattle->statusPanelsOpen == 1) {
            StatusPanel_DeleteSprites(0);
            StatusPanel_DeleteSprites(1);
            StatusPanel_Close(0);
            StatusPanel_Close(1);
            MenuPanels_Stop();
            Window_Close(gBattle->levelUpWindow);
            Font_ReleaseMain(FONT_DG);
            Font_ReleaseMain(FONT_S);
            Font_ReleaseMain(FONT_S2);
        } else {
            bg = &gBattle->layers[6];
            BattleLayer_Release(bg);
            Video_FreeTilesSub(1, bg->tile);
            Background_FillMain(1, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        }
        bg = &gBattle->layers[5];
        BattleLayer_Release(bg);
        Video_FreeTilesSub(0, bg->tile);
        for (i = 0; i < BATTLE_TEXTS; i++) {
            Text_Free(&gBattle->texts[i]);
        }
        Font_ReleaseMain(FONT_B00);
        Font_ReleaseMain(FONT_00);
        Font_ReleaseMain(FONT_DG);
        Font_ReleaseSub(FONT_B00);
        Font_ReleaseSub(FONT_00);
        Font_ReleaseSub(FONT_DG);
        Font_ReleaseSub(FONT_S);
        Font_ReleaseSub(FONT_S2);
        TextFile_Close();
        Battle_SaveResults();
        Graphic_ReleaseAll();
        task->state = BATTLE_STATE_CLOSE;
        break;
    case BATTLE_END_FADE_OUT:
        if (task->frames > 0) {
            task->frames--;
            break;
        }
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        task->frames = 60;
        task->step = BATTLE_END_FREE_ALL;
        break;
    case BATTLE_END_FREE_ALL:
        if (task->frames > 0) {
            task->frames--;
            break;
        }
        Battle_FreeAll();
        Battle_SaveResults();
        task->state = BATTLE_STATE_CLOSE;
        break;
    }

    for (i = 0; i < 3; i++) {
        if (gBattle->figureFrames[i] >= 0) {
            gBattle->figureFrames[i]--;
            if (gBattle->figureFrames[i] < 0) {
                figure = Character_GetSub(gBattle->figures[i]);
                Character_TurnOffSub(gBattle->figures[i]);
                Character_SetPose(figure, POSE_DOWN);
            }
        }
    }
}

/* Adds the value before the level-up to the gain, which so becomes the new value */
static inline void AddStat(s16 *stat, s32 old) {
    *stat += old;
}

/* Not above max */
static inline void LimitStat(s16 *stat, s32 max) {
    if (*stat > max) {
        *stat = max;
    }
}

/* 0x022465E8 the level-up screen of an own unit: the values before and after, an arrow at each one that rose, and the text
   "Learned a new skill!" if there is one.
   The new value is the old one plus the gains of all levels reached, at most MAX_HP_MP or MAX_STAT; HP and MP are full again.
   levelGains holds the new values afterwards, not the gains any more; Battle_SaveResults writes them back */
void BattleEnd_ShowLevelUp(s32 id) {
    BattleText text;
    StatusPanelSetup beforePanel;
    StatusPanelSetup afterPanel;
    Battle *battle;
    BattleUnit *unit;
    DigimonData *digimon;
    void *message;
    s32 i;
    u8 place;

    battle = gBattle;
    place = 0;
    for (i = 0; i <= BATTLE_LAST_OWN; i++) {
        if (id == gBattle->formationList[i]) {
            break;
        }
        place++;
    }
    unit = &gBattle->units[id];
    Species_GetRecord(unit->core.species);
    digimon = Digimon_Find(unit->id);
    memcpy(&gBattle->before, digimon, sizeof(DigimonData));
    memcpy(&gBattle->after, digimon, sizeof(DigimonData));

    for (i = SPRITE_RAISED_SIGNS; i <= SPRITE_RAISED_SIGNS + 5; i++) {
        QueuedSprite_Delete(i);
    }
    Window_FillText(gBattle->levelUpWindow, gNewMovesText[0].x, gNewMovesText[0].y, gNewMovesText[0].width,
                    gNewMovesText[0].height, 0);

    gBattle->before.hp = unit->core.hp;
    gBattle->before.mp = unit->core.mp;
    gBattle->after.level = unit->core.level;

    AddStat(&gBattle->levelGains[place].hp, gBattle->before.hpMax);
    LimitStat(&gBattle->levelGains[place].hp, MAX_HP_MP);
    if (gBattle->after.hpMax < gBattle->levelGains[place].hp) {
        QueuedSprite_Create(IMAGE_VALUE_ARROW, 180, 64, 2, 0, SPRITE_RAISED_SIGNS);
        QueuedSprite_Show(SPRITE_RAISED_SIGNS);
    }
    gBattle->after.hpMax = gBattle->levelGains[place].hp;
    gBattle->after.hp = gBattle->after.hpMax;

    AddStat(&gBattle->levelGains[place].mp, gBattle->before.mpMax);
    LimitStat(&gBattle->levelGains[place].mp, MAX_HP_MP);
    if (gBattle->after.mpMax < gBattle->levelGains[place].mp) {
        QueuedSprite_Create(IMAGE_VALUE_ARROW, 236, 64, 2, 0, SPRITE_RAISED_SIGNS + 1);
        QueuedSprite_Show(SPRITE_RAISED_SIGNS + 1);
    }
    gBattle->after.mpMax = gBattle->levelGains[place].mp;
    gBattle->after.mp = gBattle->after.mpMax;

    AddStat(&gBattle->levelGains[place].attack, gBattle->before.stat[STAT_ATTACK]);
    LimitStat(&gBattle->levelGains[place].attack, MAX_STAT);
    if (gBattle->after.stat[STAT_ATTACK] < gBattle->levelGains[place].attack) {
        QueuedSprite_Create(IMAGE_VALUE_ARROW, 208, 80, 2, 0, SPRITE_RAISED_SIGNS + 2);
        QueuedSprite_Show(SPRITE_RAISED_SIGNS + 2);
    }
    gBattle->after.stat[STAT_ATTACK] = gBattle->levelGains[place].attack;

    AddStat(&gBattle->levelGains[place].defense, gBattle->before.stat[STAT_DEFENSE]);
    LimitStat(&gBattle->levelGains[place].defense, MAX_STAT);
    if (gBattle->after.stat[STAT_DEFENSE] < gBattle->levelGains[place].defense) {
        QueuedSprite_Create(IMAGE_VALUE_ARROW, 208, 96, 2, 0, SPRITE_RAISED_SIGNS + 3);
        QueuedSprite_Show(SPRITE_RAISED_SIGNS + 3);
    }
    gBattle->after.stat[STAT_DEFENSE] = gBattle->levelGains[place].defense;

    AddStat(&gBattle->levelGains[place].spirit, gBattle->before.stat[STAT_SPIRIT]);
    LimitStat(&gBattle->levelGains[place].spirit, MAX_STAT);
    if (gBattle->after.stat[STAT_SPIRIT] < gBattle->levelGains[place].spirit) {
        QueuedSprite_Create(IMAGE_VALUE_ARROW, 208, 112, 2, 0, SPRITE_RAISED_SIGNS + 4);
        QueuedSprite_Show(SPRITE_RAISED_SIGNS + 4);
    }
    gBattle->after.stat[STAT_SPIRIT] = gBattle->levelGains[place].spirit;

    AddStat(&gBattle->levelGains[place].speed, gBattle->before.stat[STAT_SPEED]);
    LimitStat(&gBattle->levelGains[place].speed, MAX_STAT);
    if (gBattle->after.stat[STAT_SPEED] < gBattle->levelGains[place].speed) {
        QueuedSprite_Create(IMAGE_VALUE_ARROW, 208, 128, 2, 0, SPRITE_RAISED_SIGNS + 5);
        QueuedSprite_Show(SPRITE_RAISED_SIGNS + 5);
    }
    gBattle->after.stat[STAT_SPEED] = gBattle->levelGains[place].speed;

    QueuedSprite_Create(BATTLE_IMAGE_LEVEL_ARROW, 120, 96, 2, 0, SPRITE_LEVEL_UP_ARROW);
    QueuedSprite_Show(SPRITE_LEVEL_UP_ARROW);

    if (gBattle->statusPanelsOpen == 0) {
        beforePanel.window = gBattle->levelUpWindow;
        beforePanel.x = 2;
        beforePanel.y = 10;
        beforePanel.nameX = 2;
        beforePanel.nameY = 6;
        beforePanel.digimon = &gBattle->before;
        beforePanel.labelPalette = 2;
        beforePanel.hpLabelPalette = 3;
        beforePanel.iconPalette = 4;
        beforePanel.gaugePalette = 11;
        beforePanel.priority = beforePanel.bg = 0;
        beforePanel.tile = gBattle->layers[6].tile;
        beforePanel.font = FONT_00;
        beforePanel.flags = 0;
        beforePanel.showBonuses = 0;
        StatusPanel_Open(0, &beforePanel);

        afterPanel.window = gBattle->levelUpWindow;
        afterPanel.x = 17;
        afterPanel.y = 10;
        afterPanel.nameX = 17;
        afterPanel.nameY = 6;
        afterPanel.digimon = &gBattle->after;
        afterPanel.labelPalette = 2;
        afterPanel.hpLabelPalette = 3;
        afterPanel.iconPalette = 4;
        afterPanel.gaugePalette = 11;
        afterPanel.priority = afterPanel.bg = 0;
        afterPanel.tile = gBattle->layers[6].tile + StatusPanel_GetTileCount(1);
        afterPanel.font = FONT_00;
        afterPanel.flags = 0;
        afterPanel.showBonuses = 0;
        StatusPanel_Open(1, &afterPanel);
        gBattle->statusPanelsOpen = 1;
    } else {
        StatusPanel_SetDigimon(0, &gBattle->before);
        StatusPanel_SetDigimon(1, &gBattle->after);
    }

    if (NewMoves_HasDigimon(unit->id) != 0) {
        TextFile_OpenAndLoad(0);
        message = TextFile_GetText(TEXT_NEW_MOVE);
        Battle_CopyTextTemplate(gNewMovesText, &text);
        text.tile = 250;
        Text_Init(&text);
        Text_Redraw(&text, message);
        Text_ShowInWindow(&text, gNewMovesText[0].x, gNewMovesText[0].y, gBattle->levelUpWindow);
    }

    gBattle->levelUpDue[place] = 0;
    gBattle->levelUps[place] = gBattle->levelUpDue[place];
}

/* 0x02246D8C writes the results of the battle back into the save data.
   Own units: HP and MP stay as they are, but one that has fallen gets 1 HP. After a level-up it gets the new values of
   BattleEnd_ShowLevelUp (HP and MP full) and learns the moves of the levels reached, each in its first free place of 7; without a
   free place the move is not learned here. Friendship: after a battle won +1, or -4 for one that has fallen.
   Every third battle (Battle_IsFriendshipDue) adds 1 more, but only to the battle's own copy, which is written back nowhere here.
   Party: the front goes to places 0 to 4 by its column, the reserve to places 5 to 7. With BATTLE_FLAG_ACTIVE_ONLY the reserve keeps
   its places.
   Items: the bag loses what was used up. Then the money and the items won are added; an equipment that finds no room is offered.
   levelGains is read by the place in the formation here, but BattleEnd_Run fills it by counting the units: the same only
   as long as the formation has no gap */
void Battle_SaveResults(void) {
    s32 i;
    s32 friendshipDue;
    BattleUnit *unit;
    DigimonData *digimon;
    s32 column;
    u16 moveIndex;
    Species *species;
    s32 j;
    s32 id;
    s32 party[PARTY_SIZE];
    BattleItem *item;
    BattleItem *itemAtStart;
    u16 reward;
    s32 *oldParty;

    friendshipDue = 0;
    if (Battle_IsFriendshipDue() == 1) {
        friendshipDue = 1;
    }
    Money_Add(gBattle->moneyReward);
    /* unit++ has no effect, but the ROM has it */
    for (i = 0; i <= BATTLE_LAST_OWN; unit++, i++) {
        id = gBattle->formationList[i];
        if (id != NO_UNIT) {
            unit = &gBattle->units[id];
            digimon = Digimon_Find(unit->id);
            if (unit->core.hp <= 0) {
                digimon->hp = 1;
            } else {
                digimon->hp = unit->core.hp;
            }
            digimon->mp = unit->core.mp;
            if (digimon->level < unit->core.level) {
                digimon->hp = digimon->hpMax = gBattle->levelGains[i].hp;
                digimon->mp = digimon->mpMax = gBattle->levelGains[i].mp;
                digimon->stat[STAT_ATTACK] = gBattle->levelGains[i].attack;
                digimon->stat[STAT_DEFENSE] = gBattle->levelGains[i].defense;
                digimon->stat[STAT_SPIRIT] = gBattle->levelGains[i].spirit;
                digimon->stat[STAT_SPEED] = gBattle->levelGains[i].speed;
                species = Species_GetRecord(unit->core.species);
                for (j = 0; j < 4; j++) {
                    u8 level = species->learnLevels[j];

                    if (digimon->level < level && level <= unit->core.level) {
                        u16 move = species->learnMoves[j];

                        for (moveIndex = 0; moveIndex < 7; moveIndex++) {
                            if (digimon->moves[moveIndex] == NO_MOVE) {
                                digimon->moves[moveIndex] = move;
                                break;
                            }
                        }
                    }
                }
                LevelUp_AddTamerPoints(digimon->level, unit->core.level);
                digimon->level = unit->core.level;
            }
            if (friendshipDue == 1) {
                unit->core.friendship++;
                if (unit->core.friendship > MAX_FRIENDSHIP) {
                    unit->core.friendship = MAX_FRIENDSHIP;
                }
            }
            if (unit->core.friendship > MAX_FRIENDSHIP) {
                unit->core.friendship = MAX_FRIENDSHIP;
            }
            if (gBattle->result == BATTLE_WON) {
                if (unit->core.hp != 0) {
                    Digimon_AddFriendship(digimon->id, 1);
                } else {
                    Digimon_LowerFriendship(digimon->id, 4);
                }
            }
        }
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        party[i] = 0;
    }
    for (i = 0; i < SIDE_UNITS; i++) {
        id = gBattle->formationList[i];
        if (id != NO_UNIT) {
            unit = &gBattle->units[id];
            for (column = 0; column < BATTLE_COLUMNS; column++) {
                if (unit->position & (POSITION_FIRST >> column)) {
                    if (i < FRONT_UNITS) {
                        party[column] = unit->id;
                    } else {
                        /* the reserve stands in columns 2 to 4 */
                        party[column + 3] = unit->id;
                    }
                    break;
                }
            }
        }
    }
    if (HasBattleFlag(BATTLE_FLAG_ACTIVE_ONLY)) {
        oldParty = Party_GetIds();
        for (i = PARTY_ACTIVE; i <= PARTY_RESERVE_END - 1; i++) {
            party[i] = oldParty[i];
        }
    }
    Party_SetAll(party);
    /* both lists have the same order; an item that was used up is missing in the first one */
    item = gBattle->items;
    itemAtStart = gBattle->itemsAtStart;
    for (i = 0; i < BATTLE_ITEM_KINDS; i++) {
        if (itemAtStart->id == NO_ITEM) {
            break;
        }
        if (item->id == itemAtStart->id) {
            Bag_ChangeStack(item->id, item->count - itemAtStart->count);
            item++;
            itemAtStart++;
        } else {
            Bag_ChangeStack(itemAtStart->id, -itemAtStart->count);
            itemAtStart++;
        }
    }
    for (i = 0; i < 5; i++) {
        reward = gBattle->itemRewards[i];
        if (reward != NO_ITEM) {
            if (reward < FIRST_EQUIP_ID) {
                Bag_AddItems(reward, 1);
            } else {
                Bag_AddOrOffer(reward);
            }
        }
    }
}

/* 0x02247174 frees everything a battle has loaded and drawn: layers, sprites, cards, panels, fonts, texts */
void Battle_FreeAll(void) {
    s32 i;
    BattleLayer *layer;

    layer = &gBattle->layers[0];
    BattleLayer_Release(layer);
    Video_FreeTilesMain(1, layer->tile);
    layer = &gBattle->layers[1];
    BattleLayer_Release(layer);
    Video_FreeTilesMain(0, layer->tile);
    layer = &gBattle->layers[2];
    BattleLayer_Release(layer);
    Video_FreeTilesMain(1, layer->tile);
    layer = &gBattle->layers[3];
    BattleLayer_Release(layer);
    Video_FreeTilesMain(1, layer->tile);
    layer = &gBattle->layers[7];
    BattleLayer_Release(layer);
    Video_FreeTilesMain(1, layer->tile);
    Video_FreeTilesSub(2, gBattle->layers[8].tile);
    BattleSubScreen_Close();
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
    BattleSprite_End();
    Task_EndById(gBattleBgScroll.task);
    for (i = 0; i < QUEUED_SPRITES; i++) {
        if (QueuedSprite_Find(i) != NULL) {
            QueuedSprite_Delete(i);
        }
    }
    TurnCard_DeleteCurrent();
    for (i = NEXT_CARDS - 1; i >= 0; i--) {
        TurnCard_DeleteNext(i);
    }
    for (i = 0; i < 8; i++) {
        BattlePanel_Delete(((TurnCard *)BattlePanel_Get(i))->unit);
    }
    TurnCards_Free();
    Font_ReleaseSlotMain(1);
    Font_ReleaseSlotMain(2);
    Font_ReleaseSlotMain(3);
    Font_ReleaseSlotMain(4);
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    for (i = 0; i < BATTLE_TEXTS; i++) {
        Text_Free(&gBattle->texts[i]);
    }
    TextFile_Close();
    Graphic_ReleaseAll();
}

/* 0x02247338 BATTLE_STATE_LINK_END: the result screen of a wireless battle, then the question for another one. Steps: LINK_END_...
   Tamer points: 15 for the loser; for the winner 50, 20 more for each point of the own handicap and 10 less for each one of the
   partner's. Twice as much when Link_IsLocal says no. No EXP, money or items.
   Another battle is fought only if both players say yes (playAgain); without a dialog window the answer is no.
   Battle_Task sets LINK_END_BROKEN when the connection breaks off */
void LinkBattleEnd_Run(BattleTask *task) {
    static TextTemplate sLinkResultTexts[11] = {
        { 10, 1, 8, 1, { 0, 0, 0, 0 }, 0xFFFF, 6, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 18, 1, 0, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 10, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 8, 4, 8, 1, { 0, 0, 0, 0 }, 0xFFFF, 6, { 0, 0, 0, 0 }, 8, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 18, 4, 0, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 10, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 1, 10, 8, 1, { 0, 0, 0, 0 }, 0xFFFF, 6, { 0, 0, 0, 0 }, 16, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 18, 10, 2, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 2, 0, 0, 0 }, 10, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 8, 13, 8, 1, { 0, 0, 0, 0 }, 0xFFFF, 6, { 0, 0, 0, 0 }, 8, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 18, 13, 0, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 8, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 23, 13, 10, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 18, 16, 0, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 8, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 23, 16, 10, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    s32 points;
    Battle *battle;
    BattleLayer *bg;
    BattleText *text;
    TextTemplate *place;
    s32 i;
    s32 j;
    u32 size;
    u16 letters[10];
    ScreenCopy copy;

    switch (task->step) {
    case LINK_END_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_WHITE, 0, 1);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_WHITE, 0, 1);
        Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_WHITE, 0, 1);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_WHITE, 0, 1);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_WHITE, 0, 1);
        Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_WHITE, 0, 1);
        gBattle->partnerRematchAnswer = 0;
        gBattle->ownRematchAnswer = 0;
        task->frames = 60;
        task->step++;
        return;
    case LINK_END_FREE_BATTLE: {
        BattleLayer *layer;

        if (task->frames > 0) {
            task->frames--;
            return;
        }
        Sound_PlayMusic(MUSIC_MENU);
        layer = &gBattle->layers[0];
        BattleLayer_Release(layer);
        Video_FreeTilesMain(1, layer->tile);
        layer = &gBattle->layers[1];
        BattleLayer_Release(layer);
        Video_FreeTilesMain(0, layer->tile);
        layer = &gBattle->layers[2];
        BattleLayer_Release(layer);
        Video_FreeTilesMain(1, layer->tile);
        layer = &gBattle->layers[3];
        BattleLayer_Release(layer);
        Video_FreeTilesMain(1, layer->tile);
        layer = &gBattle->layers[7];
        BattleLayer_Release(layer);
        Video_FreeTilesMain(1, layer->tile);
        Video_FreeTilesSub(2, gBattle->layers[8].tile);
        BattleSubScreen_Close();
        BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
        BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
        BattleSprite_End();
        Task_EndById(gBattleBgScroll.task);
        for (i = 0; i < QUEUED_SPRITES; i++) {
            if (QueuedSprite_Find(i) != NULL) {
                QueuedSprite_Delete(i);
            }
        }
        TurnCard_DeleteCurrent();
        for (i = NEXT_CARDS - 1; i >= 0; i--) {
            TurnCard_DeleteNext(i);
        }
        for (i = 0; i < 8; i++) {
            BattlePanel_Delete(((TurnCard *)BattlePanel_Get(i))->unit);
        }
        TurnCards_Free();
        Font_ReleaseSlotMain(2);
        Font_ReleaseSlotMain(3);
        Font_ReleaseSlotMain(4);
        task->step++;
        return;
    }
    case LINK_END_SHOW:
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        Window_SetLayersMain(0, 1);
        Backdrop_Start(gBattle->linkBattleLost == 0 ? 2 : 3, 14, 13);
        battle = gBattle;
        bg = &battle->layers[0];
        BattleLayer_Load(191, bg);
        bg->tile = Video_LoadCharsMain(2, NEW_TILES, bg->out[1]);
        size = Palette_GetSize(battle->layers[0].res[0], bg->out[0]);
        Palette_LoadMain(11 * PALETTE_ROW, size / sizeof(u16), bg->out[0]->data);
        copy.bg = 2;
        copy.firstTile = bg->tile;
        copy.palette = 11;
        copy.x = copy.y = copy.srcX = copy.srcY = 0;
        copy.width = SCREEN_TILES_X;
        copy.height = SCREEN_TILES_Y;
        copy.src = &bg->out[2]->data;
        copy.srcWidth = 64;
        copy.srcHeight = 32;
        Background_CopyScreenMain(&copy);
        QueuedSprite_Create(BATTLE_IMAGE_LINK_OK, 40, 168, 14, 0, SPRITE_LINK_OK);
        QueuedSprite_Hide(SPRITE_LINK_OK);
        QueuedSprite_SetPriority(SPRITE_LINK_OK, 1);
        Background_SetScrollMain(0, 0, 0);
        Background_SetScrollMain(1, 0, 0);
        Background_SetScrollMain(2, 0, 0);
        Background_SetScrollMain(3, 0, 0);
        Font_LoadMain(FONT_B00, 2, 12);
        Font_LoadMain(FONT_B01, 3, 13);
        Font_LoadSub(FONT_B00, 4, 11);
        Font_LoadSub(FONT_B01, 5, 12);
        TextFile_OpenAndLoad(0);
        if (gBattle->linkBattleLost == 1) {
            points = 15;
        } else {
            points = LinkBattle_GetHandicap(0) * 20 + 50 - LinkBattle_GetHandicap(1) * 10;
        }
        if (Link_IsLocal() == 0) {
            points *= 2;
        }
        TamerPoints_Add(points);

        /* the winner, the loser, the points of this player, all wins and losses of this player */
        text = &gBattle->texts[0];
        Battle_CopyTextTemplate(&sLinkResultTexts[0], text);
        Text_Init(text);
        Text_Draw(text, TextFile_GetText(TEXT_WIN), 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(sLinkResultTexts[0].x, sLinkResultTexts[0].y, text);

        text = &gBattle->texts[1];
        place = &sLinkResultTexts[1];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        if (gBattle->linkBattleLost == 0) {
            Text_Draw(text, (u16 *)gSaveData.name, 0, TEXT_NO_LIMIT);
        } else {
            Text_Draw(text, LinkPartner_GetName(), 0, TEXT_NO_LIMIT);
        }
        Text_ShowOnBackground(place->x, place->y, text);

        text = &gBattle->texts[2];
        place = &sLinkResultTexts[2];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        Text_Draw(text, TextFile_GetText(TEXT_LOSE), 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(place->x, place->y, text);

        text = &gBattle->texts[3];
        place = &sLinkResultTexts[3];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        if (gBattle->linkBattleLost == 1) {
            Text_Draw(text, (u16 *)gSaveData.name, 0, TEXT_NO_LIMIT);
        } else {
            Text_Draw(text, LinkPartner_GetName(), 0, TEXT_NO_LIMIT);
        }
        Text_ShowOnBackground(place->x, place->y, text);

        text = &gBattle->texts[4];
        place = &sLinkResultTexts[4];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        Text_Draw(text, TextFile_GetText(TEXT_TAMER_POINTS), 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(place->x, place->y, text);

        text = &gBattle->texts[5];
        place = &sLinkResultTexts[5];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        letters[0] = LETTER_PLUS;
        Text_FromNumber(points, 4, &letters[1], 0);
        /* moves the number to the left, right behind the plus */
        for (i = 0; i < 4; i++) {
            if (letters[i + 1] != LETTER_SPACE) {
                for (j = 0;; i++, j++) {
                    letters[j + 1] = letters[i + 1];
                    if (letters[i + 1] == LETTER_END) {
                        goto numberMoved;
                    }
                }
            }
        }
    numberMoved:
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(place->x, place->y, text);

        text = &gBattle->texts[6];
        place = &sLinkResultTexts[6];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        Text_Draw(text, TextFile_GetText(TEXT_RESULT), 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(place->x, place->y, text);

        text = &gBattle->texts[7];
        place = &sLinkResultTexts[7];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        Text_Draw(text, TextFile_GetText(TEXT_WIN), 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(place->x, place->y, text);

        text = &gBattle->texts[8];
        place = &sLinkResultTexts[8];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        Text_FromNumber(gBattle->wirelessWins, 3, letters, 0);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(place->x, place->y, text);

        text = &gBattle->texts[9];
        place = &sLinkResultTexts[9];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        Text_Draw(text, TextFile_GetText(TEXT_LOSE), 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(place->x, place->y, text);

        text = &gBattle->texts[10];
        place = &sLinkResultTexts[10];
        Battle_CopyTextTemplate(place, text);
        Text_Init(text);
        Text_FromNumber(gBattle->wirelessLosses, 3, letters, 0);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(place->x, place->y, text);

        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, COLOR_WHITE, 0, 1);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, COLOR_WHITE, 0, 1);
        Palette_FadeInMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_WHITE, 0, 1);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, COLOR_WHITE, 0, 1);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, COLOR_WHITE, 0, 1);
        Palette_FadeInSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_WHITE, 0, 1);
        task->frames = 60;
        task->step++;
        return;
    case LINK_END_WAIT:
        if (task->frames > 0) {
            task->frames--;
            return;
        }
        task->step++;
    case LINK_END_SEND_READY:
        task->toSend = LINK_SEND_READY;
        task->step++;
        return;
    case LINK_END_SENDING:
        if (Link_IsSending() == 1) {
            return;
        }
        task->step++;
    case LINK_END_WAIT_PARTNER:
        if (task->partnerReady == 0) {
            return;
        }
        QueuedSprite_Show(SPRITE_LINK_OK);
        task->step++;
        return;
    case LINK_END_CONFIRM:
        if (!(Keys_Pressed() & (KEY_L | KEY_A)) && Sprite_IsTapped(SPRITE_LINK_OK) != 1) {
            return;
        }
        Sound_PlayEffect(SOUND_CONFIRM);
        Dialog_OpenSystemText(SYSTEM_TEXT_ASK_REMATCH, 1, -1, 8, 15, DIALOG_MAIN);
        task->step++;
        return;
    case LINK_END_ASK:
        switch (Dialog_GetAnswer()) {
        case ANSWER_YES:
            Dialog_SetSystemText(SYSTEM_TEXT_WAITING, -1, DIALOG_NO_QUESTION);
            gBattle->ownRematchAnswer = REMATCH_YES;
            task->toSend = LINK_SEND_REMATCH_ANSWER;
            task->step++;
            return;
        case ANSWER_NO:
        case ANSWER_CANCELLED:
            Dialog_SetSystemText(SYSTEM_TEXT_WAITING, -1, DIALOG_NO_QUESTION);
            gBattle->ownRematchAnswer = REMATCH_NO;
            task->toSend = LINK_SEND_REMATCH_ANSWER;
            task->step++;
            return;
        }
        return;
    case LINK_END_WAIT_ANSWER: {
        Battle *battle = gBattle;

        if (battle->partnerRematchAnswer == 0) {
            return;
        }
        if (battle->partnerRematchAnswer == REMATCH_YES && battle->ownRematchAnswer == REMATCH_YES) {
            battle->playAgain[0] = 1;
            Dialog_SetSystemText(SYSTEM_TEXT_REMATCH, -1, DIALOG_NO_QUESTION);
        } else {
            battle->playAgain[0] = 0;
            Dialog_SetSystemText(SYSTEM_TEXT_NO_REMATCH, -1, DIALOG_NO_QUESTION);
        }
        task->frames = 180;
        task->step++;
        return;
    }
    case LINK_END_SHOW_ANSWER:
        if (task->frames > 0) {
            task->frames--;
            return;
        }
        Dialog_Close();
        task->frames = 30;
        task->step++;
        return;
    case LINK_END_CLOSE:
        if (task->frames > 0) {
            task->frames--;
            return;
        }
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 1);
        task->frames = 60;
        task->step++;
        return;
    case LINK_END_FREE: {
        BattleLayer *layer;

        if (task->frames == 2) {
            Backdrop_Stop();
        }
        if (task->frames > 0) {
            task->frames--;
            return;
        }
        LinkIcon_HideSub();
        for (i = 0; i < QUEUED_SPRITES; i++) {
            if (QueuedSprite_Find(i) != NULL) {
                QueuedSprite_Delete(i);
            }
        }
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        layer = &gBattle->layers[0];
        BattleLayer_Release(layer);
        Video_FreeTilesMain(2, layer->tile);
        for (i = 0; i < BATTLE_TEXTS; i++) {
            Text_Free(&gBattle->texts[i]);
        }
        Font_ReleaseSlotMain(1);
        Font_ReleaseSlotMain(2);
        Font_ReleaseSlotMain(3);
        Font_ReleaseSlotSub(4);
        Font_ReleaseSlotSub(5);
        TextFile_Close();
        PaletteEffect_EndMain(PALETTE_EFFECT_ALL);
        Graphic_ReleaseAll();
        task->state = BATTLE_STATE_CLOSE;
        return;
    }
    case LINK_END_BROKEN:
        task->step = LINK_END_BROKEN_CLOSE;
        return;
    case LINK_END_BROKEN_CLOSE:
        Dialog_Close();
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 1);
        task->frames = 60;
        task->step = LINK_END_FREE;
        return;
    }
}

/* 0x02248278 ends a wireless battle whose connection was lost: no results, it only fades out and frees everything */
void BattleEnd_FadeOut(BattleTask *task) {
    switch (task->step) {
    case 0:
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetScrollMain(0, 0, 0);
        Window_SetLayersMain(0, 1);
        task->step++;
        break;
    case 1:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 1);
        Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 1);
        task->frames = 60;
        task->step++;
        break;
    case 2:
        if (task->frames > 0) {
            task->frames--;
            return;
        }
        LinkIcon_HideSub();
        Battle_FreeAll();
        task->state = BATTLE_STATE_CLOSE;
        break;
    }
}
