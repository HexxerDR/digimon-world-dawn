/* arm9 0x0203E12C-0x020498A0: the scripts of the maps.
 * A script is a list of halfwords: the number of a command and its arguments. Up to 32 threads run at the same time; the
 * task Script_Task calls the commands of each one through the table sScriptCommands (385 entries) until a command ends its turn.
 * A command that has to wait puts pc back to its own number and ends the turn: it runs again in the next frame.
 *
 *   Script_...       the machine: threads, variables, arguments; the first ones are called from other files
 *   ScriptCmd_...    one command, with the words that tools_scripts\commands.txt uses in the script files
 *                    (ScriptCmd_CharNewMain = char_new_main). ...Main and ...Sub: for the main and the sub screen
 *   ScriptTask_...   a task that a command starts, mostly while its thread waits
 *   Speech_...       the parts of a message: arrow, face, name
 *
 * An argument from 0x8001 to 0x8008 stands for a register of the thread, from 0x8009 on for a variable of all scripts
 * (SCRIPT_VAR_...): Script_GetValue. The maps are played on the sub screen; many commands for it do nothing while
 * FLAG_MAP_RESTORED is set, because the map comes back out of the save data.
 *   .rodata 0x02118108-0x0211811C  .data 0x0211DA6C-0x0211E0E8  .bss 0x0214AFF8-0x0214C308, filler to 0x0214C320
 * Compiler flag: -ipa file. The .bss is one list sorted by size, and the ROM reaches its small variables from the address of its start. */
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
#include "shared/maps.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/quest.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/shop.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/title.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

enum {
    MAX_THREADS = 32,
    THREAD_CHILDREN = 16,
    THREAD_REGS = 8,
    THREAD_BIT_BYTES = 4,               /* 32 bits, thread_bit_on */
    THREAD_CALLS = 4,                   /* so many calls can stand inside each other */
    BACKGROUNDS = 4,                    /* of one screen */

    NO_SPRITE = 0xffff,
    NO_MUSIC = -1,
    MUSIC_SILENCE = 9999,               /* music: instead of a piece */
    NO_PATH = -1,                       /* Curve.step */
    NO_SCREEN = -1,                     /* Script_Task: the thread has no sprite */

    /* Slots of the player and the three Digimon behind, on both screens */
    SLOT_PLAYER = 0,
    SLOT_FOLLOWER_1 = 1,
    SLOT_FOLLOWER_2 = 2,
    SLOT_FOLLOWER_3 = 3,

    AT_ARRIVAL = -1,                    /* player_set: x and y, instead of a place */
    NOTHING_TOUCHED = -1,               /* SCRIPT_VAR_TOUCHED */
    SAVE_VERSION = 1000,                /* load_game refuses save data with another number */

    FADED_BG_COLORS = 0x90,             /* the first nine palettes of the backgrounds; the brightness of the others stays */
    FADE_IN_EXT_COLORS = 0x310,         /* extended colours of the sprites; the way out takes 16 less */
    FADE_OUT_EXT_COLORS = 0x300,
    FADE_STEP = 4                       /* usual speed of a fade */
};

/* ScriptThread.flags */
enum {
    THREAD_IN_USE = 1,
    THREAD_WAITS = 4,
    THREAD_ON_PATH = 8,                 /* its sprite moves along ScriptThread.path */
    THREAD_PARENT_SPRITE_MAIN = 0x20,   /* the sprite belongs to the parent */
    THREAD_PARENT_SPRITE_SUB = 0x40,
    THREAD_HAS_TURN = 0x80,             /* goes on with the next command in this frame */
    THREAD_ON_MAP = 0x100,              /* its sprite keeps its place on the map */
    THREAD_FOLLOWS = 0x200,             /* its sprite moves with a character */
    THREAD_MADE_SPRITE = 0x400          /* set by sprite_main only, nobody reads it */
};

/* ScriptTask.state */
enum {
    SCRIPT_STATE_RUNS = 300,
    SCRIPT_STATE_STOPPED = 500
};

/* states that the other tasks have in common */
enum {
    STATE_RUNS = 300,
    STATE_TRAINING_RUNS = 500,          /* farm_training, in place of STATE_RUNS */
    STATE_NEVER_ENDS = 500,             /* stage: nothing says that the screen is over */
    STATE_ENDS = 10000
};

/* goto_unless_reg: the upper byte of its first argument, with the register below it */
enum {
    COMPARE_EQUAL = 0,
    COMPARE_LESS = 0x100,
    COMPARE_GREATER = 0x200,
    COMPARE_LESS_EQUAL = 0x300,
    COMPARE_GREATER_EQUAL = 0x400,
    COMPARE_NOT_EQUAL = 0x500,
    COMPARE_KIND = 0xff00,
    COMPARE_REG = 0xff
};

/* The same for the commands that test variables, with the place in gScriptVars below it */
enum {
    VAR_TEST_INDEX = 0xfff,
    VAR_EQUAL = 0,
    VAR_LESS = 0x1000,
    VAR_GREATER = 0x2000,
    VAR_LESS_EQUAL = 0x3000,
    VAR_GREATER_EQUAL = 0x4000,
    VAR_NOT_EQUAL = 0x5000,
    VAR_TEST_KIND = 0xf000
};

/* goto_unless_keys: what the keys (KEY_) have to do */
enum {
    KEYS_TEST_HELD = 0,
    KEYS_TEST_PRESSED = 0x1000,
    KEYS_TEST_REPEATED = 0x2000,
    KEYS_TEST_DOUBLE = 0x3000,
    KEYS_TEST_RELEASED = 0x4000,
    KEYS_TEST_KIND = 0x7000,
    KEYS_TEST_EXACT = 0x8000            /* no other key may be down */
};

/* A flag in a script: its number, and in bit 15 whether it shall be set. Three commands take bit 15 out with (test << 1) >> 16 and not with
 * test >> 15, which would give other code */
enum {
    FLAG_TEST_NUMBER = 0x7fff
};

/* A value in a script (Script_GetValue): a register of the thread, a variable of all scripts, or any other number for itself */
enum {
    VALUE_FIRST_REG = 0x8001,
    VALUE_LAST_REG = 0x8008,
    VALUE_LAST_VAR = 0x8049
};

/* Answers of the task that reads the save data */
enum {
    LOAD_RUNS = 0,
    LOAD_OK = 1,
    LOAD_NO_GAME = 2,
    LOAD_FAILED = 3
};

/* reg_count: what it counts */
enum {
    COUNT_FARM_MEMBERS = 0,
    COUNT_TAMER_POINTS = 1,
    COUNT_OWNED_DIGIMON = 2,
    COUNT_SCAN_DATA = 3
};

/* Who speaks: below 1000 a species */
enum {
    SPEAKER_PERSON = 1000,
    SPEAKER_PLAYER = 1500,
    SPEAKER_OWN_DIGIMON = 1510,         /* plus the place in the list of the player's Digimon */
    NO_NAME = 0xffff,
    NO_FACE = 0xffff
};

enum {
    KIND_OWN_DIGIMON = 10000,           /* kind of a character: plus the place in the list of the player's Digimon */
    TOUCHED_CHARACTER = 100,            /* SCRIPT_VAR_TOUCHED: plus the number of the character, below it an area */
    SPEED_IS_TIME = 1000,               /* path_walk: a speed from here on is a number of frames */
    LAST_PRIORITY = 3,                  /* behind all backgrounds but those of the same priority */

    ICON_NO_WAIT = 0x100,               /* char_icon: the thread does not wait */
    ICON_FRAMES = 70,                   /* so long the sign stays */
    IMAGE_CHAR_ICONS = 0xe2,            /* the signs over the characters, one animation each */
    SOUND_CHAR_ICON = 0x15,             /* named from its place, not heard */

    FIRST_MESSAGE_FILE = 0x22,          /* a message is 100 * text file + text; this is the file of the messages 0 to 99 */
    NO_MESSAGE = -1,
    SCRIPT_ANSWER_CANCELLED = -1,       /* in SCRIPT_VAR_ANSWER */
    SPEECH_GOES_ON = 1,                 /* SpeechTask.flags: the text does not wait for the player */
    BOX_FIXED_PLACES = 0xfff0,          /* numbers of characters above it are fixed places of the message box */
    SPRITE_BOX_PARTS = 0x15b,           /* animations 0 and 1: the arrow at the upper and the lower edge */
    BOX_PART_NAME_FRAME = 2,            /* and the frame of the name */

    MENU_MESSAGE_BOX = 0x14,            /* Menu_SetOpen */
    MENU_QUESTION = 0x15,

    MAP_PLACE_MIN = 10000,              /* x and y of a sprite in this range are a place on the map and not on the screen */
    MAP_PLACE_ZERO = 11000,
    MAP_PLACE_MAX = 12000,
    SPRITE_AS_IT_IS = 0xffff,           /* sprite_main, sprite_sub: instead of an order or a priority */
    PATH_RELATIVE_1 = 0x100,            /* sprite_path: point 1 is given from the place of the sprite */
    PATH_RELATIVE_2 = 0x200,

    FOLLOW_MAP = -1,                    /* sprite_follow, instead of a character */
    FOLLOW_NOTHING = -2,

    COLOR_WHITE = 0x7fff,
    COLOR_STEP_GREY = 0x421,            /* char_blink_red: one step each of red, green and blue, so not red as the command is named */
    NO_HANDLE = -1,                     /* sWindowMain, sWindowGraphicMain, sColorCycleMain and those of the sub screen */
    FIRST_MAP_WITH_PLACE = 0xec,        /* the map of gMapPlaceNames[0] */
    FIRST_MAP_WITH_GATE_DISK = 0x35,    /* on the maps before it the gate disk can't be used */
    NO_ENCOUNTER_TABLE = 0xffff,
    FIRST_STAGE = 100,                  /* stage: the number of sStageStarts[0] */

    NO_REG = -1,
    BLEND_MAIN = 1,                     /* sBlendTasks */
    BLEND_SUB = 2,
    SLIDE_MAIN = 1,                     /* slide_begin */
    NO_DESTINATION = -1,
    MAX_CASES = 64                      /* call_switch, goto_switch */
};

/* ScriptTask.logoScreen */
enum {
    LOGO_SCREEN_NONE = 0,
    LOGO_SCREEN_OPENING = 1,
    LOGO_SCREEN_OPEN = 500,
    LOGO_SCREEN_CLOSING = 501
};

/* window_show, window_hide: how the window comes or goes, and the first state of the task */
enum {
    WINDOW_HOW_AT_ONCE = 0,
    WINDOW_HOW_SLIDE = 1,
    WINDOW_HOW_BLEND = 2,               /* window_show: half transparent; window_hide: at once */
    WINDOW_HOW_AT_ONCE_2 = 3,

    WINDOW_STATE_AT_ONCE = 500,
    WINDOW_STATE_SLIDE = 600,
    WINDOW_STATE_BLEND = 700,
    WINDOW_STATE_AT_ONCE_2 = 800
};

/* image_show, image_hide: how the picture comes or goes, and the first state of the task */
enum {
    IMAGE_HOW_BLACK = 0,                /* from or to black */
    IMAGE_HOW_WHITE = 1,
    IMAGE_HOW_WHITE_FAST = 2,           /* a step in every frame */
    IMAGE_HOW_WHITE_FASTEST = 3,        /* eight steps in every frame */
    IMAGE_HOW_AT_ONCE = 9,

    IMAGE_STATE_BLACK = 500,
    IMAGE_STATE_WHITE = 600,
    IMAGE_STATE_WHITE_FAST = 700,
    IMAGE_STATE_WHITE_FASTEST = 800,
    IMAGE_STATE_WAIT = 1200,
    IMAGE_STATE_AT_ONCE = 1300
};

/* ---- types ---- */

/* One running script (0x88 bytes) */
typedef struct ScriptThread {
    u16 flags;              /* 0x00: THREAD_ */
    u16 index;              /* 0x02 */
    u8 parent;              /* 0x04: NO_THREAD = none */
    u8 children[THREAD_CHILDREN];   /* 0x05: NO_THREAD = none */
    u16 *pc;                /* 0x18: the next halfword of the script */
    u16 random;             /* 0x1c: result of set_random */
    s16 wait;               /* 0x1e: frames, below 0 = for ever */
    u16 spriteMain;         /* 0x20: NO_SPRITE = none */
    u16 spriteSub;          /* 0x22 */
    Curve path;             /* 0x24: way of its sprite */
    u8 unused48[4];
    u16 *stack[THREAD_CALLS];       /* 0x4c: where the calls came from, the newest first */
    s16 regs[THREAD_REGS];  /* 0x5c */
    u8 bits[THREAD_BIT_BYTES];      /* 0x6c: bit array */
    u16 imageTiles[BACKGROUNDS];    /* 0x70: first tile of the picture that image_load put there; NO_TILES = none */
    s8 imagePalettes[BACKGROUNDS];  /* 0x78: its first palette */
    s8 imagePaletteCounts[BACKGROUNDS];     /* 0x7c */
    u16 target;             /* 0x80: number of the character that the sprite follows */
    s16 dx;                 /* 0x82: from there to the sprite; with THREAD_ON_MAP its place on the map */
    s16 dy;                 /* 0x84 */
} ScriptThread;

typedef void (*ScriptCommand)(ScriptThread *thread);

/* The task that runs them, Script_Task */
typedef struct ScriptTask {
    u8 task[0x1c];
    s32 state;              /* 0x1c: SCRIPT_STATE_ */
    u16 unusedA;            /* 0x20: only set to 0, as the other two */
    u16 unusedB;
    s32 slideTaskMain;      /* 0x24: ids of the tasks of slide_begin, 0 = none */
    s32 slideTaskSub;       /* 0x28 */
    s32 logoScreen;         /* 0x2c: LOGO_SCREEN_ */
    s16 loadStep;           /* 0x30: how far load_game is */
    s32 unusedC;            /* 0x34 */
    s16 lastPlaceName;      /* 0x38: what place_notice has shown last, -1 = nothing */
    u16 text[17];           /* 0x3a: new name of a farm; overlay 0 keeps the number of the enemies in the last one */
    u16 newItem;            /* 0x5c: for item_show, NO_ITEM = none */
} ScriptTask;

/* Map character (MapCharacter of characters.c, 0x130 bytes) and sprite (Sprite of sprites.c, 0x58 bytes), the fields read here */
typedef struct MapChar {
    Split32 x;              /* 0x00 */
    Split32 y;              /* 0x04 */
    u8 pad8[0x1c];
    u32 flags;              /* 0x24: CHARACTER_ */
    u8 pad28[0x52];
    s16 pose;               /* 0x7a: POSE_ */
    u8 pad7C[8];
    u16 priority;           /* 0x84 */
    u8 pad86[0x46];
    u16 shadowPriority;     /* 0xcc */
    u8 padCE[0x62];
} MapChar;

typedef struct MapSprite {
    Split32 x;              /* 0x00 */
    Split32 y;              /* 0x04 */
    u8 pad8[0x2c];
    s16 rounds;             /* 0x34: how often the animation shall run, ANIM_FOREVER */
    s16 roundsDone;         /* 0x36 */
    u8 pad38[0x20];
} MapSprite;

/* Script_BrightnessTaskMain, Script_BrightnessTaskSub */
typedef struct BrightnessTask {
    u8 task[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u8 pad24[0x44];
    s16 level;              /* 0x68: -16 = black, 0 = normal */
    s16 goal;               /* 0x6a */
    s16 step;               /* 0x6c */
    u8 thread;              /* 0x6e: waits for the end, NO_THREAD = nobody */
} BrightnessTask;

/* Small tasks that let the thread go on after some frames or when a box is open or gone */
typedef struct WaitTask {
    u8 task[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    s16 thread;             /* 0x24 */
    s16 time;               /* 0x26: frames */
    s16 sprite;             /* 0x28 */
    s16 icon;               /* 0x2a: animation of the sprite, ICON_NO_WAIT */
} WaitTask;

/* A window (windows.c), the fields read here */
typedef struct MessageWindow {
    u16 flags;              /* 0x00: WINDOW_ */
    u8 pad2[0xc];
    s16 x;                  /* 0x0e: tiles */
    s16 y;                  /* 0x10 */
} MessageWindow;

/* Result of MessageBox_GetPlaceMain and MessageBox_GetPlaceSub */
typedef struct BoxPlace {
    s16 x;                  /* tiles */
    s16 y;
    s16 targetX;            /* pixels, who speaks */
    s16 targetY;
} BoxPlace;

/* ScriptTask_SayMain, ScriptTask_SaySub: one text in a message box that is open */
typedef struct SpeechTask {
    u8 task[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u16 flags;              /* 0x24: SPEECH_GOES_ON */
    u16 message;            /* 0x26: 100 * file + text, FIRST_MESSAGE_FILE */
    u16 name;               /* 0x28: SPEAKER_, NO_NAME */
    u16 face;               /* 0x2a: image of a sprite, NO_FACE */
    u8 pad2C[4];
    u16 character;          /* 0x30: as in the MessageBox */
    u8 window;              /* 0x32 */
    u8 pad33;
    s32 typedText;          /* 0x34: task that writes the text */
    u16 thread;             /* 0x38 */
    u8 pad3A[0x2a];
    u16 side;               /* 0x64: as in the MessageBox */
} SpeechTask;

/* ScriptTask_AskTwo and ScriptTask_Ask: a question with two answers, or two answers alone */
typedef struct QuestionTask {
    u8 pad0[0x10];
    void (*onEnd)(void);    /* 0x10: the task system calls it at the end of the task */
    u8 pad14[8];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u16 digimonText;        /* 0x24: guess: which words the Digimon uses; only ask_digimon writes it, nobody reads it */
    s16 messages[3];        /* 0x26: 100 * file + text, NO_MESSAGE. AskTwo: two answers and the flags CHOICE_ */
    u16 flags;              /* 0x2c: CHOICE_; ask_digimon stores the number of the thread here */
    u8 pad2E[0x3a];
    u8 thread;              /* 0x68 */
    u16 *texts[3];          /* 0x6c */
} QuestionTask;

/* Tasks of the menus that a script opens (Scene_Task 0x020CB790 and others): they let the thread go on when they end */
typedef struct MenuTask {
    u8 task[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u8 pad24[0x40];
    u8 thread;              /* 0x64 */
} MenuTask;

/* ScriptTask_Blend: layers become more or less transparent */
typedef struct BlendTask {
    u8 pad0[0x68];
    u16 screen;             /* 0x68: BLEND_MAIN, BLEND_SUB */
    u16 layers;             /* 0x6a: bits 1 to 8 = the backgrounds */
    s16 step;               /* 0x6c */
    s16 level;              /* 0x6e: 0 to 100 percent */
    void (*setLevel)(s16 layers, s16 level); /* 0x70 */
} BlendTask;

/* ScriptTask_AskNotice: a question in the notice window */
typedef struct NoticeTask {
    u8 task[0x1c];
    s32 state;              /* 0x1c */
    u8 pad20[0x48];
    s16 textId;             /* 0x68: a system text */
    s16 choice;             /* 0x6a: where the cursor starts */
    u16 kind;               /* 0x6c: 0 = a question, else only a text */
    s16 thread;             /* 0x6e */
} NoticeTask;

/* ScriptTask_FarmTraining, ScriptTask_Scene and ScriptTask_ChooseDestination: the map ends, a menu runs, the map comes back */
typedef struct SceneTask {
    u8 task[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u8 pad24[0x44];
    s16 kind;               /* 0x68: which menu; the answer before a training; the destination of the quest */
} SceneTask;

/* ScriptTask_ShowWindowMain, ScriptTask_HideWindowMain and their sisters: a window at the lower edge comes or goes */
typedef struct WindowTask {
    u8 task[0x1c];
    s32 state;              /* 0x1c: WINDOW_STATE_ */
    u8 pad20[0x48];
    u8 thread;              /* 0x68 */
} WindowTask;

/* ScriptTask_ShowImageMain, ScriptTask_HideImageMain and their sisters: a picture in a background comes or goes */
typedef struct ImageTask {
    u8 task[0x1c];
    s32 state;              /* 0x1c: IMAGE_STATE_ */
    s32 wait;               /* 0x20 */
    u8 pad24[0x44];
    u8 thread;              /* 0x68 */
    u8 pad69[3];
    s16 bg;                 /* 0x6c */
    u16 tiles;              /* 0x6e: first tile */
    s16 palette;            /* 0x70 */
    s16 paletteCount;       /* 0x72 */
    s32 fade;               /* 0x74: number of the palette effect */
} ImageTask;

/* ScriptTask_Stage: another scene runs, then the scripts go on */
typedef struct StageTask {
    u8 task[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u8 pad24[0x44];
    s16 kind;               /* 0x68: place in sStageStarts */
    u8 thread;              /* 0x6a */
} StageTask;

/* Row of the table of places (8 bytes, enctbl.bin, 020CE7EC) */
typedef struct PlaceData {
    u16 encounterTable;     /* 0xffff = none; the next and the last count only with one */
    u16 battleBackground;
    u16 backColor;          /* place in gMapBackColors, from 1 */
    s16 battleMusic;
} PlaceData;

/* The files of one background, and the order to load it: the types of display.c, which has them in its own file */
typedef struct BgGraphics {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    void *palette;          /* 0x0c */
    void *chars;            /* 0x10 */
    void *screen;           /* 0x14 */
} BgGraphics;

typedef struct BgLoad {
    u8 bg;                  /* 0x00 */
    s16 firstTile;          /* 0x02 */
    s8 palette;             /* 0x04 */
    s8 paletteCount;        /* 0x05 */
    s16 x;                  /* 0x06 */
    s16 y;                  /* 0x08 */
    s16 w;                  /* 0x0a */
    s16 h;                  /* 0x0c */
    s16 srcX;               /* 0x0e */
    s16 srcY;               /* 0x10 */
    void *colors;           /* 0x14 */
    void *chars;            /* 0x18 */
    void *screen;           /* 0x1c */
} BgLoad;

/* The characters of the sub screen, from characters.c, where the type has more fields */
extern MapChar gCharactersSub[MAX_CHARACTERS];

/* ---- own data ---- */

/* 0x0211DA6C First message of each personality (PERSONALITY_) when a Digimon of the player speaks; the scripts give the message of
 * PERSONALITY_OBEDIENT */
u16 sPersonalityTexts[8] = { 5026, 5525, 6024, 6523, 7022, 7521, 8019, 8518 };
extern ScriptCommand sScriptCommands[385]; /* at the end of the file */

/* The compiler sorts them by size. The order among equal sizes is one that gives the places of the ROM; others do too, so which one
 * the original had cannot be known */
s8 sWindowGraphicSub;       /* 0x0214AFFC window_load_sub: slot of the graphic, -1 = none */
s8 sColorCycleSub;          /* 0x0214AFFA number of the palette effect of colors_cycle_sub, -1 = none */
s8 sWindowMain;             /* 0x0214AFF9 window_load_main: number of the window, -1 = none */
u8 sIsFadingInMain;         /* 0x0214AFFD wait_fade_main has to start the colour effects of the map */
s8 sColorCycleMain;         /* 0x0214AFFF number of the palette effect of colors_cycle_main, -1 = none */
s8 sWindowSub;              /* 0x0214AFFE window_load_sub: number of the window, -1 = none */
s8 sWindowGraphicMain;      /* 0x0214AFF8 window_load_main: slot of the graphic, -1 = none */
u8 sIsFadingInSub;          /* 0x0214AFFB wait_fade_sub has to start the colour effects of the map */
s16 sKeptMusic;             /* 0x0214B002 the music of music_keep, NO_MUSIC = none */
u16 sBlendTasks;            /* 0x0214B000 screens on which a ScriptTask_Blend runs, BLEND_MAIN and BLEND_SUB */
u16 gScriptBoxState;        /* 0x0214B004 state of the message boxes, SCRIPT_BOX_ */
u32 sScriptTask;            /* 0x0214B00C id of the task Script_Task */
s32 *sScriptFile;           /* 0x0214B014 the script file: first the place of the script of each map */
s32 gTypedTextTaskMain;     /* 0x0214B008 id of the task that writes a message, 0 = none */
s32 sTypedTextTaskSub;      /* 0x0214B010 the same for the sub screen */
s32 sUnusedWords4[4];       /* 0x0214B018 only set to 0, as the next */
s32 sUnusedWords8[8];       /* 0x0214B028 */
s32 sAreaScripts[MAX_AREAS];        /* 0x0214B0C8 script of each area of the sub screen, 0 = none */
s16 gScriptVars[64];        /* 0x0214B048 variables of all scripts, numbers 0x8009 to 0x8048: SCRIPT_VAR_ */
s32 sCharacterScripts[MAX_CHARACTERS];      /* 0x0214B148 script of each character of the sub screen, 0 = none */
ScriptThread sScriptThreads[MAX_THREADS];   /* 0x0214B208 */

/* Place in the script file. An addition of numbers: the ROM has the offset as its first operand, an address plus an offset would
 * have the address first */
#define SCRIPT_AT(offset) ((u16 *)((offset) + (s32)sScriptFile))

/* ---- prototypes ---- */

void Script_Task(void);
u8 Script_StartAt(u16 *pc, s32 i);
void Script_Wait(u8 id, s16 frames);
void Script_BrightnessTaskMain(void);
void Script_BrightnessTaskSub(void);
void ScriptCmd_Sound(ScriptThread *thread);
void ScriptTask_WaitPictureBox(void);
void ScriptTask_CharIconMain(void);
void ScriptTask_CharIconSub(void);
void Script_FadeInMain(s16 interval, s16 step);
void Script_FadeInSub(s16 interval, s16 step);
void Script_FadeOutMain(s16 interval, s16 step);
void Script_FadeOutSub(s16 interval, s16 step);
void Script_OpenBox(ScriptThread *thread, s32 slot);
void ScriptTask_WaitBoxOpenMain(void);
void ScriptTask_WaitBoxOpenSub(void);
void ScriptTask_WaitBoxClosedMain(void);
void ScriptTask_WaitBoxClosedSub(void);
void ScriptTask_SayMain(void);
void ScriptTask_SaySub(void);
void Speech_ShowArrowMain(SpeechTask *speech);
void Speech_ShowArrowSub(SpeechTask *speech);
void Speech_ShowFaceMain(SpeechTask *speech);
void Speech_ShowFaceSub(SpeechTask *speech);
void Speech_ShowNameMain(SpeechTask *speech);
void Speech_ShowNameSub(SpeechTask *speech);
u16 *Speech_GetName(s32 number);
void ScriptCmd_SpriteRemove(ScriptThread *thread);
void ScriptTask_AskTwo(void);
void ScriptTask_AskTwoEnd(void);
void ScriptTask_Ask(void);
void ScriptTask_AskEnd(void);
void ScriptTask_FarmPc(void);
void ScriptTask_TradeScreen(void);
void ScriptTask_MainMenu(void);
void ScriptTask_Blend(void);
void ScriptCmd_LogoScreenClose(ScriptThread *thread);
void ScriptTask_AskNotice(void);
void ScriptTask_FarmTraining(void);
void ScriptTask_ShowWindowMain(void);
void ScriptTask_ShowWindowSub(void);
void Script_ShowWindow(WindowTask *task, s8 *windowId);
void ScriptTask_HideWindowMain(void);
void ScriptTask_HideWindowSub(void);
void Script_HideWindow(WindowTask *task, s8 *windowId, s8 *graphic);
void Script_GoTo(ScriptThread *thread, s32 script);
void ScriptTask_Scene(void);
void ScriptTask_ShowImageMain(void);
void ScriptTask_ShowImageSub(void);
void ScriptTask_HideImageMain(void);
void ScriptTask_HideImageSub(void);
void ScriptTask_Stage(void);
void ScriptTask_ChooseDestination(void);
void Script_Call(ScriptThread *thread, s32 script);
s16 Script_GetValue(ScriptThread *thread, s16 value);
s16 Script_NextValue(ScriptThread *thread);
s32 Script_PeekWord(ScriptThread *thread, s32 i);
s32 Script_NextWord(ScriptThread *thread);

/* ---- the machine: threads, variables ---- */

/* 0x0203E12C Takes the script file, forgets all threads and starts the task that runs them */
void Script_Init(void)
{
    ScriptTask *task;
    s32 i;

    sScriptFile = gScriptFileData;
    task = Task_Create(Script_Task, 0x126);
    sScriptTask = Task_GetId(task);
    task->state = 0;
    task->unusedA = 0;
    task->unusedB = 0;
    task->lastPlaceName = -1;
    task->newItem = NO_ITEM;
    task->slideTaskMain = 0;
    task->slideTaskSub = 0;
    task->logoScreen = LOGO_SCREEN_NONE;
    task->loadStep = 0;
    task->unusedC = 0;
    for (i = 0; i < MAX_THREADS; i++) {
        sScriptThreads[i].flags = 0;
    }
    sKeptMusic = NO_MUSIC;
    gScriptBoxState = 0;
    for (i = 0; i < 4; i++) {
        sUnusedWords4[i] = 0;
    }
    gTypedTextTaskMain = 0;
    sTypedTextTaskSub = 0;
    for (i = 0; i < 8; i++) {
        sUnusedWords8[i] = 0;
    }
    sWindowGraphicMain = NO_HANDLE;
    sWindowGraphicSub = NO_HANDLE;
    sWindowMain = NO_HANDLE;
    sWindowSub = NO_HANDLE;
    sColorCycleMain = NO_HANDLE;
    sColorCycleSub = NO_HANDLE;
    sBlendTasks = 0;
}

/* 0x0203E238 Once per frame: moves the sprite of every thread and runs its commands until one of them ends the turn.
 * ROM bug: x and y are used without a value when the sprite of the thread does not exist any more */
void Script_Task(void)
{
    ScriptTask *task;
    Split32 scrollX[2];
    Split32 scrollY[2];
    s32 i;
    s16 x;
    s16 y;
    ScriptThread *thread;
    s32 screen;             /* 0 = main, 1 = sub, NO_SCREEN */
    MapChar *character;
    MapSprite *sprite;

    task = Task_GetCurrent();
    switch (task->state) {
    case 0:
        task->state = SCRIPT_STATE_RUNS;
        break;
    case SCRIPT_STATE_RUNS:
        break;
    case SCRIPT_STATE_STOPPED:
    default:
        return;
    }
    Map_GetScrollMain(&scrollX[0], &scrollY[0], 0, 0);
    Map_GetScrollSub(&scrollX[1], &scrollY[1], 0, 0);
    thread = sScriptThreads;
    for (i = 0; i < MAX_THREADS; i++, thread++) {
        if (task->state != SCRIPT_STATE_RUNS) {
            return;
        }
        if (thread->flags & THREAD_IN_USE) {
            if (thread->spriteMain != NO_SPRITE) {
                screen = 0;
            } else {
                screen = (thread->spriteSub != NO_SPRITE) ? 1 : NO_SCREEN;
            }
            if (screen != NO_SCREEN) {
                if (thread->flags & THREAD_ON_PATH) {
                    if (Curve_Step(&thread->path) == 0) {
                        thread->path.step = NO_PATH;
                        thread->flags &= ~(THREAD_WAITS | THREAD_ON_PATH);
                    }
                    x = thread->path.x;
                    y = thread->path.y;
                } else if (thread->flags & THREAD_ON_MAP) {
                    x = thread->dx - scrollX[screen].h.hi;
                    y = thread->dy - scrollY[screen].h.hi;
                } else if (thread->flags & THREAD_FOLLOWS) {
                    if (screen != 0) {
                        character = Character_GetSub(thread->target);
                    } else {
                        character = Character_GetMain(thread->target);
                    }
                    if (character == 0) {
                        ScriptCmd_SpriteRemove(thread);
                        screen = NO_SCREEN;
                    } else {
                        x = character->x.h.hi + thread->dx - scrollX[screen].h.hi;
                        y = character->y.h.hi + thread->dy - scrollY[screen].h.hi;
                    }
                } else {
                    if (screen != 0) {
                        sprite = Sprite_GetSub(thread->spriteSub);
                    } else {
                        sprite = Sprite_GetMain(thread->spriteMain);
                    }
                    if (sprite != 0) {
                        x = sprite->x.h.hi;
                        y = sprite->y.h.hi;
                    }
                }
                if (screen == 0) {
                    Sprite_SetPosMain(thread->spriteMain, (u16)x, (u16)y);
                } else if (screen == 1) {
                    Sprite_SetPosSub(thread->spriteSub, (u16)x, (u16)y);
                }
            }
            if ((thread->flags & THREAD_WAITS) == 0) {
                thread->flags |= THREAD_HAS_TURN;
                while (thread->flags & THREAD_HAS_TURN) {
                    sScriptCommands[*thread->pc++](thread);
                }
            } else if (thread->wait > 0) {
                thread->wait--;
                if (thread->wait < 1) {
                    thread->flags &= ~THREAD_WAITS;
                }
            }
        }
    }
}

/* 0x0203E4F4 The task that runs the scripts, a ScriptTask, or 0 */
void *Script_GetTask(void)
{
    return Task_GetById(sScriptTask);
}

/* 0x0203E50C Loads the overlays that the scripts of a map need: the map, the script file and two more */
void Script_LoadOverlays(void)
{
    Overlay_Load(OVERLAY_MAP);
    Overlay_Load(OVERLAY_OV04_ALIAS);
    Overlay_Load(OVERLAY_OV06);
    Overlay_Load(OVERLAY_OV15);
}

/* 0x0203E534 Stops all scripts until Script_Resume, for a menu that needs the memory of the script file */
void Script_Stop(void)
{
    ScriptTask *task = Script_GetTask();
    task->state = SCRIPT_STATE_STOPPED;
}

/* 0x0203E548 Loads the script file again and lets the scripts go on after Script_Stop */
void Script_Resume(void)
{
    ScriptTask *task = Script_GetTask();
    if (task == 0 || task->state != SCRIPT_STATE_STOPPED) {
        return;
    }
    Overlay_Load(OVERLAY_OV04_ALIAS);
    task->state = SCRIPT_STATE_RUNS;
}

/* 0x0203E578 Starts the script of a map in a new thread. Answers the number of the thread */
u8 Script_Start(s32 map)
{
    return Script_StartFrom(map, 0);
}

/* 0x0203E58C The map whose script stands at this place of the file. No end if there is none */
s32 Script_FindMap(s32 script)
{
    s32 map;
    s32 *file = sScriptFile;

    for (map = 0;; map++) {
        if (script == file[map]) {
            break;
        }
    }
    return map;
}

/* 0x0203E5B4 The place of a map's script in the file */
s32 Script_GetMapScript(s32 map)
{
    s32 *file = sScriptFile;
    return file[map];
}

/* 0x0203E5C8 Lets a thread go on at another place of the file */
void Script_SetPlace(void *p, s32 script)
{
    ScriptThread *thread = p;
    thread->pc = SCRIPT_AT(script);
}

/* 0x0203E5E0 Script_Start with the first free thread from number i on. The answer is an s32: the ROM cuts it to 8 bits here and once
 * more in Script_Start */
s32 Script_StartFrom(s32 map, s32 i)
{
    ScriptThread *thread;
    s32 k;
    s32 *file;

    for (; i < MAX_THREADS; i++) {
        if (sScriptThreads[i].flags == 0) {
            break;
        }
    }
    sScriptThreads[i].flags = THREAD_IN_USE;
    thread = &sScriptThreads[i];
    file = sScriptFile;
    thread->index = i;
    thread->pc = (u16 *)((u8 *)file + (file[map] & ~1));    /* an even address */
    thread->random = 0;
    thread->wait = 0;
    thread->spriteMain = NO_SPRITE;
    thread->spriteSub = NO_SPRITE;
    thread->parent = NO_THREAD;
    for (k = 0; k < THREAD_CHILDREN; k++) {
        thread->children[k] = NO_THREAD;
    }
    thread->path.step = NO_PATH;
    for (k = 0; k < THREAD_REGS; k++) {
        thread->regs[k] = 0;
    }
    for (k = 0; k < THREAD_BIT_BYTES; k++) {
        thread->bits[k] = 0;
    }
    return (u8)i;
}

/* 0x0203E6CC Starts a thread at an address, with the first free one from a number on. Answers the number of the thread */
u8 Script_StartAt(u16 *pc, s32 i)
{
    ScriptThread *thread;
    s32 k;

    for (; i < MAX_THREADS; i++) {
        if (sScriptThreads[i].flags == 0) {
            break;
        }
    }
    sScriptThreads[i].flags = THREAD_IN_USE;
    thread = &sScriptThreads[i];
    thread->index = i;
    thread->pc = pc;
    thread->random = 0;
    thread->wait = 0;
    thread->spriteMain = NO_SPRITE;
    thread->spriteSub = NO_SPRITE;
    thread->parent = NO_THREAD;
    for (k = 0; k < THREAD_CHILDREN; k++) {
        thread->children[k] = NO_THREAD;
    }
    thread->imageTiles[0] = NO_TILES;
    thread->imageTiles[1] = NO_TILES;
    thread->imageTiles[2] = NO_TILES;
    thread->imageTiles[3] = NO_TILES;
    thread->path.step = NO_PATH;
    for (k = 0; k < THREAD_REGS; k++) {
        thread->regs[k] = 0;
    }
    for (k = 0; k < THREAD_BIT_BYTES; k++) {
        thread->bits[k] = 0;
    }
    return (u8)i;
}

/* 0x0203E7B4 A thread by its number, but only the first 16 of the 32; 0 for the others */
ScriptThread *Script_GetThread(u32 i)
{
    if (i < 16) {
        return &sScriptThreads[i];
    }
    return 0;
}

/* 0x0203E7D4 Ends a thread and its children and deletes their sprites, but not those that belong to the parent */
void Script_EndThread(u8 id)
{
    ScriptThread *thread;
    s32 i;
    u8 parent;

    if (id >= MAX_THREADS) {
        return;
    }
    thread = &sScriptThreads[id];
    if (thread->flags == 0) {
        return;
    }
    for (i = 0; i < THREAD_CHILDREN; i++) {
        if (thread->children[i] != NO_THREAD) {
            Script_EndThread(thread->children[i]);
        }
    }
    parent = thread->parent;
    if (parent != NO_THREAD) {
        if ((thread->flags & THREAD_PARENT_SPRITE_MAIN) == 0 && thread->spriteMain != NO_SPRITE) {
            Sprite_DeleteMain(thread->spriteMain);
        }
        if ((thread->flags & THREAD_PARENT_SPRITE_SUB) == 0 && thread->spriteSub != NO_SPRITE) {
            Sprite_DeleteSub(thread->spriteSub);
        }
        for (i = 0;; i++) {
            if (id == sScriptThreads[parent].children[i]) {
                break;
            }
        }
        sScriptThreads[parent].children[i] = NO_THREAD;
    } else {
        if (thread->spriteMain != NO_SPRITE) {
            Sprite_DeleteMain(thread->spriteMain);
        }
        if (thread->spriteSub != NO_SPRITE) {
            Sprite_DeleteSub(thread->spriteSub);
        }
    }
    thread->flags = 0;
}

/* 0x0203E8EC Writes a variable of the scripts, number SCRIPT_VAR_ */
void Script_SetVar(s32 number, s16 value)
{
    gScriptVars[number + SCRIPT_VAR_OFFSET] = value;
}

/* 0x0203E908 Reads a variable of the scripts, number SCRIPT_VAR_ */
s32 Script_GetVar(s32 number)
{
    return gScriptVars[number + SCRIPT_VAR_OFFSET];
}

/* 0x0203E924 Is this thread in use? */
s16 Script_IsRunning(u8 id)
{
    return sScriptThreads[id].flags != 0;
}

/* 0x0203E950 Lets a thread wait until Script_Wake */
void Script_Sleep(u8 id)
{
    Script_Wait(id, -1);
}

/* 0x0203E960 Lets a thread wait so many frames; 0 = it goes on, below 0 = until Script_Wake */
void Script_Wait(u8 id, s16 frames)
{
    ScriptThread *thread = &sScriptThreads[id];
    u32 flags = thread->flags;
    if (flags == 0) {
        return;
    }
    if (frames == 0) {
        flags &= ~THREAD_WAITS;
    } else {
        flags |= THREAD_WAITS;
    }
    thread->flags = flags;
    thread->wait = frames;
}

/* ---- used by other files ---- */

/* 0x0203E998 Makes the sub screen darker in four frames, behind a box of another file */
void Script_DarkenSub(void)
{
    BrightnessTask *task = Task_Create(Script_BrightnessTaskSub, 0xf000);
    task->state = 0;
    task->wait = 0;
    task->step = -4;
    task->level = 0;
    task->goal = task->step * 4;
    task->thread = NO_THREAD;
}

/* 0x0203E9DC Changes the brightness of the main screen step by step up to the goal; the colour effects of the map stand still
 * meanwhile. Then the thread that waits goes on */
void Script_BrightnessTaskMain(void)
{
    BrightnessTask *task = Task_GetCurrent();

    switch (task->state) {
    case 0:
        Map_StopColorsMain();
        task->state = STATE_RUNS;
        break;
    case STATE_RUNS:
        task->level += task->step;
        Palette_SetBrightnessMain(COLORS_BG, FADED_BG_COLORS, task->level);
        Palette_SetBrightnessMain(COLORS_OBJ, PALETTE_COLORS, task->level);
        Palette_SetBrightnessMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, task->level);
        Palette_MarkChangedMain();
        if (task->level == task->goal) {
            task->state = STATE_ENDS;
        }
        break;
    case STATE_ENDS:
        Map_StartColorsMain();
        if (task->thread != NO_THREAD) {
            Script_Wake(task->thread);
        }
        Task_End(task);
        break;
    }
}

/* 0x0203EA9C The same for the sub screen */
void Script_BrightnessTaskSub(void)
{
    BrightnessTask *task = Task_GetCurrent();

    switch (task->state) {
    case 0:
        Map_StopColorsSub();
        task->state = STATE_RUNS;
        break;
    case STATE_RUNS:
        task->level += task->step;
        Palette_SetBrightnessSub(COLORS_BG, FADED_BG_COLORS, task->level);
        Palette_SetBrightnessSub(COLORS_OBJ, PALETTE_COLORS, task->level);
        Palette_SetBrightnessSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, task->level);
        Palette_MarkChangedSub();
        if (task->level == task->goal) {
            task->state = STATE_ENDS;
        }
        break;
    case STATE_ENDS:
        Map_StartColorsSub();
        if (task->thread != NO_THREAD) {
            Script_Wake(task->thread);
        }
        Task_End(task);
        break;
    }
}

/* 0x0203EB5C Takes Script_DarkenSub back in four frames */
void Script_BrightenSub(void)
{
    BrightnessTask *task = Task_Create(Script_BrightnessTaskSub, 0xf000);
    task->state = 0;
    task->wait = 0;
    task->step = 4;
    task->level = -(task->step * 4);
    task->goal = 0;
    task->thread = NO_THREAD;
}

/* 0x0203EBA0 The number by which the scenes 0x020D5BD8 and 0x020E5B38 choose what they do: the scripts give the kind of the quests,
 * 0 to 9, or 9999 */
s32 Script_GetSceneParameter(void)
{
    return Script_GetVar(SCRIPT_VAR_SCENE_PARAMETER);
}

/* 0x0203EBB4 Do the colours of the main screen change? */
s32 Script_IsFadingMain(void)
{
    return Palette_IsFadingMain(PALETTE_EFFECT_ALL);
}

/* 0x0203EBC4 Lets a thread that waits go on */
void Script_Wake(u8 id)
{
    ScriptThread *thread = &sScriptThreads[id];
    if (thread->flags == 0) {
        return;
    }
    thread->flags &= ~THREAD_WAITS;
    thread->wait = 0;
}

/* 0x0203EBF8 Writes a register of a thread (only of the first 16) */
void Script_SetReg(s32 id, s32 reg, s16 value)
{
    ScriptThread *thread = Script_GetThread(id);
    thread->regs[reg] = value;
}

/* 0x0203EC14 Gives a thread a sprite of the sub screen that another file made */
void Script_SetSpriteSub(s32 id, u16 sprite)
{
    ScriptThread *thread = Script_GetThread(id);
    thread->spriteSub = sprite;
}

/* 0x0203EC28 Keeps an item that is new for the command item_show; not the key items */
void Script_SetNewItem(u16 item)
{
    ScriptTask *task;

    if (item > FIRST_KEY_ITEM_ID - 1) {
        return;
    }
    task = Script_GetTask();
    task->newItem = item;
    Flag_Set(FLAG_NEW_ITEM);
}

/* 0x0203EC50 Ends the turn of a thread: Script_Task goes on with the next one */
void Script_Yield(ScriptThread *thread)
{
    thread->flags &= ~THREAD_HAS_TURN;
}

/* ---- commands: jumps, flags, registers ---- */

/* 0x0203EC60 Command 0 goto_back: jumps back; the thread goes on in the next frame */
void ScriptCmd_GotoBack(ScriptThread *thread)
{
    u16 *pc = thread->pc;
    thread->pc = pc - *pc;
    Script_Yield(thread);
}

/* 0x0203EC7C Command 1 goto_next_frame: jumps; the thread goes on in the next frame */
void ScriptCmd_GotoNextFrame(ScriptThread *thread)
{
    u16 *pc = thread->pc;
    thread->pc = pc + *pc;
    Script_Yield(thread);
}

/* 0x0203EC98 Command 177 goto_if_reg: jumps when a register has a value, and goes on in the next frame then */
void ScriptCmd_GotoIfReg(ScriptThread *thread)
{
    s32 reg = Script_GetValue(thread, (s16)thread->pc[1]);
    s32 value = Script_GetValue(thread, (s16)thread->pc[2]);
    if (value == thread->regs[reg]) {
        thread->pc += thread->pc[0];
        Script_Yield(thread);
        return;
    }
    thread->pc += 3;
}

/* 0x0203ECF8 Command 313 goto_if_flag: jumps when a flag is set, and goes on in the next frame then */
void ScriptCmd_GotoIfFlag(ScriptThread *thread)
{
    if (Flag_Test(Script_GetValue(thread, (s16)thread->pc[1])) != 0) {
        thread->pc += thread->pc[0];
        Script_Yield(thread);
        return;
    }
    thread->pc += 2;
}

/* 0x0203ED40 Command 7 goto */
void ScriptCmd_Goto(ScriptThread *thread)
{
    thread->pc += thread->pc[0];
}

/* 0x0203ED54 Command 2 call: runs a script of the file and comes back */
void ScriptCmd_Call(ScriptThread *thread)
{
    Script_Call(thread, Script_NextWord(thread));
}

/* 0x0203ED70 Command 3 return: back behind the last call */
void ScriptCmd_Return(ScriptThread *thread)
{
    s32 i;

    thread->pc = thread->stack[0];
    for (i = 0; i < THREAD_CALLS - 1; i++) {
        thread->stack[i] = thread->stack[i + 1];
    }
}

/* 0x0203ED98 Command 4 goto_script: goes on at another place of the file */
void ScriptCmd_GotoScript(ScriptThread *thread)
{
    s32 script = Script_NextWord(thread);
    thread->pc = SCRIPT_AT(script);
}

/* 0x0203EDBC Command 285 thread_goto: another thread goes on at another place of the file */
void ScriptCmd_ThreadGoto(ScriptThread *thread)
{
    s32 id = Script_NextValue(thread);
    s32 script = Script_NextWord(thread);
    ScriptThread *other = Script_GetThread((u8)id);
    other->pc = SCRIPT_AT(script);
}

/* 0x0203EDF8 Command 5 wait: so many frames, below 0 = until another thread or a task wakes this one */
void ScriptCmd_Wait(ScriptThread *thread)
{
    s16 frames = Script_NextValue(thread);
    Script_Wait(thread->index, frames);
    Script_Yield(thread);
}

/* 0x0203EE20 Command 8 set_random: a random number below the argument */
void ScriptCmd_SetRandom(ScriptThread *thread)
{
    u16 below = Script_NextValue(thread);
    thread->random = Random_Below(below);
}

/* 0x0203EE40 Command 298 random_to_reg: a random number below the first argument into a register */
void ScriptCmd_RandomToReg(ScriptThread *thread)
{
    u16 below = Script_NextValue(thread);
    s32 reg = Script_NextValue(thread);
    thread->regs[reg] = Random_Below(below);
}

/* 0x0203EE74 Command 9 flag_on */
void ScriptCmd_FlagOn(ScriptThread *thread)
{
    Flag_Set(Script_NextValue(thread));
}

/* 0x0203EE84 Command 10 flag_off */
void ScriptCmd_FlagOff(ScriptThread *thread)
{
    Flag_Clear(Script_NextValue(thread));
}

/* 0x0203EE94 Command 11 thread_bit_on: sets one of the 32 bits that belong to the thread */
void ScriptCmd_ThreadBitOn(ScriptThread *thread)
{
    Bits_Set(thread->pc[0], thread->bits);
    thread->pc += 1;
}

/* 0x0203EEBC Command 12 thread_bit_off */
void ScriptCmd_ThreadBitOff(ScriptThread *thread)
{
    Bits_Clear(thread->pc[0], thread->bits);
    thread->pc += 1;
}

/* 0x0203EEE4 Command 6 goto_unless_flag: goes on when the flag is as bit 15 of the argument says, else it jumps */
void ScriptCmd_GotoUnlessFlag(ScriptThread *thread)
{
    u16 test = thread->pc[1];
    u16 isSet = Flag_Test((s16)(test & FLAG_TEST_NUMBER));
    if (isSet == (u16)(test >> 15)) {
        thread->pc += 2;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x0203EF38 Command 13 goto_unless_thread_bit */
void ScriptCmd_GotoUnlessThreadBit(ScriptThread *thread)
{
    s32 bit = Script_GetValue(thread, (s16)thread->pc[1]);
    s32 isSet = Bits_Test(bit, thread->bits);
    if (isSet == thread->pc[2]) {
        thread->pc += 3;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x0203EF74 Command 14 music: plays it, or MUSIC_SILENCE */
void ScriptCmd_Music(ScriptThread *thread)
{
    s32 music = Script_NextValue(thread);
    if (music == MUSIC_SILENCE) {
        Sound_StopMusic();
    } else {
        Sound_PlayMusic(music);
    }
}

/* 0x0203EF9C Command 15 sound: plays a sound, a negative number stops it. The ROM hands the number to Sound_StopEffect, which does not
 * take one */
void ScriptCmd_Sound(ScriptThread *thread)
{
    s32 sound = Script_NextValue(thread);
    if (sound < 0) {
        Sound_StopEffect(-sound);
    } else {
        Sound_PlayEffect(sound);
    }
}

/* 0x0203EFC0 Command 16 reg_inc */
void ScriptCmd_RegInc(ScriptThread *thread)
{
    s32 reg = Script_NextValue(thread);
    thread->regs[reg]++;
}

/* 0x0203EFE4 Command 18 reg_add */
void ScriptCmd_RegAdd(ScriptThread *thread)
{
    s32 reg = Script_NextValue(thread);
    s32 value = Script_NextValue(thread);
    thread->regs[reg] += value;
}

/* 0x0203F014 Command 19 reg_neg */
void ScriptCmd_RegNeg(ScriptThread *thread)
{
    s32 reg = Script_NextValue(thread);
    thread->regs[reg] = -thread->regs[reg];
}

/* 0x0203F034 Command 20 reg_sub */
void ScriptCmd_RegSub(ScriptThread *thread)
{
    s32 reg = Script_NextValue(thread);
    s32 value = Script_NextValue(thread);
    thread->regs[reg] = thread->regs[reg] - value;
}

/* 0x0203F060 Command 17 reg_dec */
void ScriptCmd_RegDec(ScriptThread *thread)
{
    s32 reg = Script_NextValue(thread);
    thread->regs[reg]--;
}

/* 0x0203F084 Command 21 reg_set */
void ScriptCmd_RegSet(ScriptThread *thread)
{
    s32 reg = Script_NextValue(thread);
    thread->regs[reg] = Script_NextValue(thread);
}

/* 0x0203F0A8 Command 22 goto_unless_reg: compares a register with a number; the way stands in the upper byte with the register */
void ScriptCmd_GotoUnlessReg(ScriptThread *thread)
{
    s32 isTrue = 0;
    u16 *pc = thread->pc;

    switch (pc[1] & COMPARE_KIND) {
    case COMPARE_EQUAL:
        if (thread->regs[pc[1] & COMPARE_REG] == (s16)pc[2]) {
            isTrue = 1;
        }
        break;
    case COMPARE_LESS:
        if (thread->regs[pc[1] & COMPARE_REG] < (s16)pc[2]) {
            isTrue = 1;
        }
        break;
    case COMPARE_GREATER:
        if (thread->regs[pc[1] & COMPARE_REG] > (s16)pc[2]) {
            isTrue = 1;
        }
        break;
    case COMPARE_LESS_EQUAL:
        if (thread->regs[pc[1] & COMPARE_REG] <= (s16)pc[2]) {
            isTrue = 1;
        }
        break;
    case COMPARE_GREATER_EQUAL:
        if (thread->regs[pc[1] & COMPARE_REG] >= (s16)pc[2]) {
            isTrue = 1;
        }
        break;
    case COMPARE_NOT_EQUAL:
        if (thread->regs[pc[1] & COMPARE_REG] != (s16)pc[2]) {
            isTrue = 1;
        }
        break;
    }
    if (isTrue == 1) {
        thread->pc += 3;
    } else {
        thread->pc += pc[0];
    }
}

/* 0x0203F1C8 Command 23 goto_unless_keys: goes on when one of the keys is down, was just pressed and so on (KEYS_TEST_). ROM bug: 0x2fff
 * keeps the bit 0x2000 of the kind, so "exactly these" (0x8000) never holds with the kinds 0x2000 and 0x3000 */
void ScriptCmd_GotoUnlessKeys(ScriptThread *thread)
{
    u32 isTrue = 0;
    u32 held = Keys_Held();
    u16 *pc = thread->pc;
    s32 keys = pc[1];

    if ((keys & KEYS_TEST_EXACT) && held != (keys & KEYS_ALL)) {
        thread->pc = pc + pc[0];
        return;
    }
    switch (keys & KEYS_TEST_KIND) {
    case KEYS_TEST_HELD:
        if (keys & Keys_Held()) {
            isTrue = 1;
        }
        break;
    case KEYS_TEST_PRESSED:
        if (keys & Keys_Pressed()) {
            isTrue = 1;
        }
        break;
    case KEYS_TEST_REPEATED:
        if (keys & Keys_FastRepeated()) {
            isTrue = 1;
        }
        break;
    case KEYS_TEST_DOUBLE:
        if (keys & Keys_DoublePressed()) {
            isTrue = 1;
        }
        break;
    case KEYS_TEST_RELEASED:
        if (keys & Keys_Released()) {
            isTrue = 1;
        }
        break;
    }
    if (isTrue == 1) {
        thread->pc += 2;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x0203F2C8 Command 24 end: ends the thread, but not before its sprite is at the end of its path */
void ScriptCmd_End(ScriptThread *thread)
{
    if (thread->path.step != NO_PATH) {
        thread->pc -= 1;
    } else {
        Script_EndThread(thread->index);
    }
    Script_Yield(thread);
}

/* 0x0203F308 Command 209 end_child: ends one of the thread's children */
void ScriptCmd_EndChild(ScriptThread *thread)
{
    if (thread->path.step != NO_PATH) {
        thread->pc -= 1;
    } else {
        s32 child = Script_NextValue(thread);
        u8 *children = thread->children;
        if (children[child] != NO_THREAD) {
            Script_EndThread(children[child]);
            children[child] = NO_THREAD;
        }
    }
    Script_Yield(thread);
}

/* ---- commands: the map, its areas and characters ---- */

/* Scenes that a script can start: number of the overlay, its function, and whether the scripts stop */
extern const s32 sSpecialSceneOverlays[4];
extern void (*sSpecialScenes[4])(void *thread);
extern const s8 sSpecialSceneStops[4];

/* 0x0203F360 Command 25 special_scene: 1 = the title menu, 2 = all Digimon degenerate, 3 = the choices of a new game */
void ScriptCmd_SpecialScene(ScriptThread *thread)
{
    s32 kind = Script_NextValue(thread);
    if (sSpecialSceneOverlays[kind] != OVERLAY_NONE) {
        Overlay_Load(sSpecialSceneOverlays[kind]);
    }
    sSpecialScenes[kind](thread);
    if (sSpecialSceneStops[kind] != 0) {
        Script_Stop();
        Script_Yield(thread);
    }
}

/* 0x0203F3C0 Command 269 map_task_end_main */
void ScriptCmd_MapTaskEndMain(ScriptThread *thread)
{
    Map_EndTaskMain();
}

/* 0x0203F3CC Command 270 map_task_end_sub */
void ScriptCmd_MapTaskEndSub(ScriptThread *thread)
{
    Map_EndTaskSub();
}

/* 0x0203F3D8 Command 271 screens_clear: both screens black and empty */
void ScriptCmd_ScreensClear(ScriptThread *thread)
{
    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(0xe);
    Palette_ClearMain();
    Palette_ClearSub();
    Window_SetLayersMain(1, 0);
    Window_SetLayersSub(1, 0);
    Palette_UnlockMain();
    Palette_UnlockSub();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Script_Yield(thread);
}

/* 0x0203F42C Command 232 map_restart: the thread goes on with the script of the saved map. Until map_begin the commands that would set
 * up the sub screen do nothing, since the save data has brought everything back */
void ScriptCmd_MapRestart(ScriptThread *thread)
{
    ScriptTask *task = Script_GetTask();
    Map_RestoreScript(thread);
    Flag_ClearTemporary();
    Flag_Set(FLAG_MAP_RESTORED);
    Flag_Set(FLAG_LOADING_DONE);
    Flag_Set(FLAG_PLAYER_STOPPED);
    task->loadStep = 0;
    Script_Yield(thread);
}

/* 0x0203F480 Command 234 load_game: reads the save data and waits. FLAG_SAVE_EXISTS and the variable of the menu tell the result: 1 =
 * there is a game, 0 = none (or one that cannot be used: flag 0x46, another version), -1 = the card could not be read */
void ScriptCmd_LoadGame(ScriptThread *thread)
{
    ScriptTask *task = Script_GetTask();
    s32 result;

    switch (task->loadStep) {
    case 0:
        LoadGame_Start(thread);
        task->loadStep++;
        break;
    case 1:
        result = LoadGame_GetResult();
        if (result != LOAD_RUNS) {
            Flag_ClearTemporary();
            if (result == LOAD_OK) {
                if (Flag_Test(0x46) != 0) {
                    result = LOAD_NO_GAME;
                }
                if (gSaveData.version != SAVE_VERSION) {
                    result = LOAD_NO_GAME;
                }
            }
            switch (result) {
            case LOAD_OK:
                Flag_Set(FLAG_SAVE_EXISTS);
                Script_SetVar(SCRIPT_VAR_MENU, 1);
                break;
            case LOAD_NO_GAME:
                Flag_Clear(FLAG_SAVE_EXISTS);
                Script_SetVar(SCRIPT_VAR_MENU, 0);
                break;
            case LOAD_FAILED:
                Flag_Clear(FLAG_SAVE_EXISTS);
                Script_SetVar(SCRIPT_VAR_MENU, -1);
                break;
            }
            Flag_Set(FLAG_LOADING_DONE);
            task->loadStep = 0;
            Script_Yield(thread);
            return;
        }
        break;
    }
    thread->pc -= 1;
    Script_Yield(thread);
}

/* 0x0203F59C Command 233 map_begin: the map is set up and the player can walk. Characters of the saved map that the script did not give a
 * script again go away */
void ScriptCmd_MapBegin(ScriptThread *thread)
{
    s32 i;
    MapChar *character = gCharactersSub;
    for (i = 0; i < MAX_CHARACTERS; i++, character++) {
        if ((character->flags & CHARACTER_HAS_SCRIPT) != 0 && sCharacterScripts[i] == 0) {
            Character_RemoveSub(i);
        }
    }
    Map_EndRestore();
    Flag_Clear(FLAG_NO_MENU);
    PlayTime_StartCounting();
}

/* 0x0203F5FC Command 228 map_colors_go_main: starts the colour effects of the map */
void ScriptCmd_MapColorsGoMain(ScriptThread *thread)
{
    Map_StartColorsMain();
}

/* 0x0203F608 Command 229 map_colors_go_sub */
void ScriptCmd_MapColorsGoSub(ScriptThread *thread)
{
    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        Map_StartColorsSub();
    }
}

/* 0x0203F628 Command 26 area_set_main: an area of the map, in units of 8 pixels, and the sides from which the player comes in. The script
 * is read and forgotten: only the sub screen has a player */
void ScriptCmd_AreaSetMain(ScriptThread *thread)
{
    u16 area = Script_NextValue(thread);
    s16 left = Script_NextValue(thread);
    s16 top = Script_NextValue(thread);
    s16 right = Script_NextValue(thread);
    s16 bottom = Script_NextValue(thread);
    u16 sides = Script_NextValue(thread);
    Script_NextWord(thread);
    Areas_SetMain(area, left, top, right, bottom, sides);
}

/* 0x0203F6A8 Command 27 area_set_sub: the same with the script that runs when the player comes in */
void ScriptCmd_AreaSetSub(ScriptThread *thread)
{
    u16 area = Script_NextValue(thread);
    s16 left = Script_NextValue(thread);
    s16 top = Script_NextValue(thread);
    s16 right = Script_NextValue(thread);
    s16 bottom = Script_NextValue(thread);
    u16 sides = Script_NextValue(thread);
    s32 script = Script_NextWord(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        Areas_SetSub(area, left, top, right, bottom, sides);
    }
    sAreaScripts[area] = script;
}

/* 0x0203F74C Command 28 char_new_main: makes a character in a free slot. Kinds from 10000 on are the Digimon of the player */
void ScriptCmd_CharNewMain(ScriptThread *thread)
{
    u16 kind;
    u16 palette;
    s32 flags;
    s16 x;
    s16 y;

    kind = Script_NextValue(thread);
    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    palette = Script_NextValue(thread);
    flags = Script_NextWord(thread);
    if (kind >= KIND_OWN_DIGIMON) {
        DigimonData *digimon = Digimon_GetByIndex(kind - KIND_OWN_DIGIMON);
        kind = digimon->species;
    }
    Character_AddFlagsMain(Character_CreateMain(kind, x, y, palette), flags);
}

/* 0x0203F7DC Command 29 char_new_sub */
void ScriptCmd_CharNewSub(ScriptThread *thread)
{
    u16 kind;
    u16 palette;
    s32 flags;
    s16 x;
    s16 y;

    kind = Script_NextValue(thread);
    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    palette = Script_NextValue(thread);
    flags = Script_NextWord(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        if (kind >= KIND_OWN_DIGIMON) {
            DigimonData *digimon = Digimon_GetByIndex(kind - KIND_OWN_DIGIMON);
            kind = digimon->species;
        }
        Character_AddFlagsSub(Character_CreateSub(kind, x, y, palette), flags);
    }
}

/* 0x0203F880 Command 30 char_set_main: makes a character in the slot of the last argument */
void ScriptCmd_CharSetMain(ScriptThread *thread)
{
    u16 kind;
    u16 palette;
    u16 slot;
    s32 flags;
    s16 x;
    s16 y;

    kind = Script_NextValue(thread);
    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    palette = Script_NextValue(thread);
    flags = Script_NextWord(thread);
    slot = Script_NextValue(thread);
    if (kind >= KIND_OWN_DIGIMON) {
        DigimonData *digimon = Digimon_GetByIndex(kind - KIND_OWN_DIGIMON);
        kind = Species_GetCharacter(digimon->species);
    }
    Character_CreateAtMain(kind, x, y, palette, slot);
    Character_AddFlagsMain(slot, flags);
}

/* 0x0203F934 Command 31 char_set_sub */
void ScriptCmd_CharSetSub(ScriptThread *thread)
{
    u16 kind;
    u16 palette;
    u16 slot;
    s32 flags;
    s16 x;
    s16 y;

    kind = Script_NextValue(thread);
    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    palette = Script_NextValue(thread);
    flags = Script_NextWord(thread);
    slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    if (kind >= KIND_OWN_DIGIMON) {
        DigimonData *digimon = Digimon_GetByIndex(kind - KIND_OWN_DIGIMON);
        kind = Species_GetCharacter(digimon->species);
    }
    Character_CreateAtSub(kind, x, y, palette, slot);
    Character_AddFlagsSub(slot, flags);
}

/* 0x0203F9F4 Command 335 char_talk_main: char_set_main with a script, which is read and forgotten */
void ScriptCmd_CharTalkMain(ScriptThread *thread)
{
    u16 kind;
    u16 palette;
    u16 slot;
    s32 flags;
    s16 x;
    s16 y;

    kind = Script_NextValue(thread);
    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    palette = Script_NextValue(thread);
    flags = Script_NextWord(thread);
    slot = Script_NextValue(thread);
    Script_NextWord(thread);
    if (kind >= KIND_OWN_DIGIMON) {
        DigimonData *digimon = Digimon_GetByIndex(kind - KIND_OWN_DIGIMON);
        kind = Species_GetCharacter(digimon->species);
    }
    Character_CreateAtMain(kind, x, y, palette, slot);
    Character_AddFlagsMain(slot, flags);
}

/* 0x0203FAA8 Command 336 char_talk_sub: char_set_sub with the script that runs when the player speaks to the character */
void ScriptCmd_CharTalkSub(ScriptThread *thread)
{
    u16 kind;
    u16 palette;
    u16 slot;
    s32 flags;
    s16 x;
    s16 y;
    s32 script;

    kind = Script_NextValue(thread);
    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    palette = Script_NextValue(thread);
    flags = Script_NextWord(thread);
    slot = Script_NextValue(thread);
    script = Script_NextWord(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        if (kind >= KIND_OWN_DIGIMON) {
            DigimonData *digimon = Digimon_GetByIndex(kind - KIND_OWN_DIGIMON);
            kind = Species_GetCharacter(digimon->species);
        }
        Character_CreateAtSub(kind, x, y, palette, slot);
        Character_AddFlagsSub(slot, flags);
        if (script != 0) {
            Character_AddFlagsSub(slot, CHARACTER_HAS_SCRIPT);
        }
    }
    sCharacterScripts[slot] = script;
}

/* 0x0203FB9C Command 123 char_remove_main */
void ScriptCmd_CharRemoveMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_RemoveMain(slot);
}

/* 0x0203FBB4 Command 124 char_remove_sub. ROM bug: on a restored map its argument is not read and would run as a command */
void ScriptCmd_CharRemoveSub(ScriptThread *thread)
{
    u16 slot;
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    slot = Script_NextValue(thread);
    Character_RemoveSub(slot);
}

/* 0x0203FBE8 Command 33 call_touched: runs the script of the area (0 to 99) or character (from 100) that the player has touched */
void ScriptCmd_CallTouched(ScriptThread *thread)
{
    s32 number;
    s32 *scripts;

    Areas_OnSub();
    number = Script_GetVar(SCRIPT_VAR_TOUCHED);
    if (number == NOTHING_TOUCHED) {
        return;
    }
    if (number < TOUCHED_CHARACTER) {
        scripts = sAreaScripts;
    } else {
        number -= TOUCHED_CHARACTER;
        scripts = sCharacterScripts;
    }
    if (scripts[number] != 0) {
        Script_Call(thread, scripts[number]);
    }
    Script_SetVar(SCRIPT_VAR_TOUCHED, NOTHING_TOUCHED);
}

/* 0x0203FC48 Command 49 areas_off_main: nothing happens in the areas any more */
void ScriptCmd_AreasOffMain(ScriptThread *thread)
{
    Areas_OffMain();
}

/* 0x0203FC54 Command 50 areas_off_sub */
void ScriptCmd_AreasOffSub(ScriptThread *thread)
{
    Areas_OffSub();
    TextFile_EndNothing();
}

/* 0x0203FC64 Command 34 player_set_main: makes the player's character at x, y, or at -1, -1 in the area of arrival, looking away from the
 * side by which one goes into that area */
void ScriptCmd_PlayerSetMain(ScriptThread *thread)
{
    s32 x;
    s32 y;
    u16 area;
    u16 looks;
    u16 sides;
    void *player;

    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    area = Script_GetVar(SCRIPT_VAR_ARRIVAL_MAIN);
    gLastAreaMain = area;
    if (x == AT_ARRIVAL && y == AT_ARRIVAL) {
        s16 width = (gMapAreasMain[area].x1 - gMapAreasMain[area].x0) * 8;
        s16 height = (gMapAreasMain[area].y1 - gMapAreasMain[area].y0) * 8;
        x = (s16)(gMapAreasMain[area].x0 * 8 + width);
        y = (s16)(gMapAreasMain[area].y0 * 8 + height);
    }
    Character_CreateAtMain(Player_GetCharacter(0), x, y, 0, SLOT_PLAYER);
    player = Character_GetMain(SLOT_PLAYER);
    looks = 0;
    sides = gMapAreasMain[area].sides;
    if (sides & SIDE_UP) {
        looks |= SIDE_DOWN;
    }
    if (sides & SIDE_DOWN) {
        looks |= SIDE_UP;
    }
    if (sides & SIDE_LEFT) {
        looks |= SIDE_RIGHT;
    }
    if (sides & SIDE_RIGHT) {
        looks |= SIDE_LEFT;
    }
    if (looks != 0) {
        Character_SetSides(player, looks);
    }
    Character_AddFlagsMain(SLOT_PLAYER, CHARACTER_STEP_EFFECTS | CHARACTER_COLLIDES | CHARACTER_PLAYER);
}

/* 0x0203FDC0 Command 35 player_set_sub */
void ScriptCmd_PlayerSetSub(ScriptThread *thread)
{
    s32 x;
    s32 y;
    u16 area;
    u16 looks;
    u16 sides;
    void *player;

    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    area = Script_GetVar(SCRIPT_VAR_ARRIVAL);
    gLastAreaSub = area;
    if (x == AT_ARRIVAL && y == AT_ARRIVAL) {
        s16 width = (gMapAreasSub[area].x1 - gMapAreasSub[area].x0) * 8;
        s16 height = (gMapAreasSub[area].y1 - gMapAreasSub[area].y0) * 8;
        x = (s16)(gMapAreasSub[area].x0 * 8 + width);
        y = (s16)(gMapAreasSub[area].y0 * 8 + height);
    }
    Character_CreateAtSub(Player_GetCharacter(0), x, y, 0, SLOT_PLAYER);
    player = Character_GetSub(SLOT_PLAYER);
    looks = 0;
    sides = gMapAreasSub[area].sides;
    if (sides & SIDE_UP) {
        looks |= SIDE_DOWN;
    }
    if (sides & SIDE_DOWN) {
        looks |= SIDE_UP;
    }
    if (sides & SIDE_LEFT) {
        looks |= SIDE_RIGHT;
    }
    if (sides & SIDE_RIGHT) {
        looks |= SIDE_LEFT;
    }
    if (looks != 0) {
        Character_SetSides(player, looks);
    }
    Character_AddFlagsSub(SLOT_PLAYER, CHARACTER_STEP_EFFECTS | CHARACTER_COLLIDES | CHARACTER_PLAYER);
}

/* 0x0203FF34 Command 36 party_set_main: makes the three Digimon of the active party, which follow the player */
void ScriptCmd_PartySetMain(ScriptThread *thread)
{
    MapChar *player = Character_FindByFlagsMain(CHARACTER_PLAYER);
    s32 pose = player->pose;
    DigimonData *digimon;
    u32 id;

    id = Party_GetActive(0);
    if (id == 0) {
        return;
    }
    digimon = Digimon_Find(id);
    Character_CreateAtMain(Species_GetCharacter(digimon->species), player->x.h.hi, player->y.h.hi - 1, 1, SLOT_FOLLOWER_1);
    Character_AddFlagsMain(SLOT_FOLLOWER_1, CHARACTER_COLLIDES | CHARACTER_FOLLOWER_1);
    Character_SetPose(Character_GetMain(SLOT_FOLLOWER_1), pose);

    id = Party_GetActive(1);
    if (id == 0) {
        return;
    }
    digimon = Digimon_Find(id);
    Character_CreateAtMain(Species_GetCharacter(digimon->species), player->x.h.hi, player->y.h.hi - 1, 2, SLOT_FOLLOWER_2);
    Character_AddFlagsMain(SLOT_FOLLOWER_2, CHARACTER_COLLIDES | CHARACTER_FOLLOWER_2);
    Character_SetPose(Character_GetMain(SLOT_FOLLOWER_2), pose);

    id = Party_GetActive(2);
    if (id == 0) {
        return;
    }
    digimon = Digimon_Find(id);
    Character_CreateAtMain(Species_GetCharacter(digimon->species), player->x.h.hi, player->y.h.hi - 1, 3, SLOT_FOLLOWER_3);
    Character_AddFlagsMain(SLOT_FOLLOWER_3, CHARACTER_STEP_EFFECTS | CHARACTER_COLLIDES | CHARACTER_FOLLOWER_3);
    Character_SetPose(Character_GetMain(SLOT_FOLLOWER_3), pose);
}

/* 0x02040054 Command 37 party_set_sub */
void ScriptCmd_PartySetSub(ScriptThread *thread)
{
    MapChar *player;
    s32 pose;
    DigimonData *digimon;
    u32 id;

    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    player = Character_FindByFlagsSub(CHARACTER_PLAYER);
    pose = player->pose;
    id = Party_GetActive(0);
    if (id == 0) {
        return;
    }
    digimon = Digimon_Find(id);
    Character_CreateAtSub(Species_GetCharacter(digimon->species), player->x.h.hi, player->y.h.hi - 1, 1, SLOT_FOLLOWER_1);
    Character_AddFlagsSub(SLOT_FOLLOWER_1, CHARACTER_COLLIDES | CHARACTER_FOLLOWER_1);
    Character_SetPose(Character_GetSub(SLOT_FOLLOWER_1), pose);

    id = Party_GetActive(1);
    if (id == 0) {
        return;
    }
    digimon = Digimon_Find(id);
    Character_CreateAtSub(Species_GetCharacter(digimon->species), player->x.h.hi, player->y.h.hi - 1, 2, SLOT_FOLLOWER_2);
    Character_AddFlagsSub(SLOT_FOLLOWER_2, CHARACTER_COLLIDES | CHARACTER_FOLLOWER_2);
    Character_SetPose(Character_GetSub(SLOT_FOLLOWER_2), pose);

    id = Party_GetActive(2);
    if (id == 0) {
        return;
    }
    digimon = Digimon_Find(id);
    Character_CreateAtSub(Species_GetCharacter(digimon->species), player->x.h.hi, player->y.h.hi - 1, 3, SLOT_FOLLOWER_3);
    Character_AddFlagsSub(SLOT_FOLLOWER_3, CHARACTER_STEP_EFFECTS | CHARACTER_COLLIDES | CHARACTER_FOLLOWER_3);
    Character_SetPose(Character_GetSub(SLOT_FOLLOWER_3), pose);
}

/* 0x02040188 Command 286 party_to_player_main: puts the three Digimon on the place of the player */
void ScriptCmd_PartyToPlayerMain(ScriptThread *thread)
{
    MapChar *player;
    MapChar *follower;

    player = Character_FindByFlagsMain(CHARACTER_PLAYER);
    if (player == 0 || Party_GetActive(0) == 0) {
        return;
    }
    follower = Character_GetMain(SLOT_FOLLOWER_1);
    follower->x.w = player->x.w;
    follower->y.w = player->y.w;
    if (Party_GetActive(1) == 0) {
        return;
    }
    follower = Character_GetMain(SLOT_FOLLOWER_2);
    follower->x.w = player->x.w;
    follower->y.w = player->y.w;
    if (Party_GetActive(2) == 0) {
        return;
    }
    follower = Character_GetMain(SLOT_FOLLOWER_3);
    follower->x.w = player->x.w;
    follower->y.w = player->y.w;
}

/* 0x02040218 Command 287 party_to_player_sub */
void ScriptCmd_PartyToPlayerSub(ScriptThread *thread)
{
    MapChar *player;
    MapChar *follower;

    player = Character_FindByFlagsSub(CHARACTER_PLAYER);
    if (player == 0 || Party_GetActive(0) == 0) {
        return;
    }
    follower = Character_GetSub(SLOT_FOLLOWER_1);
    follower->x.w = player->x.w;
    follower->y.w = player->y.w;
    if (Party_GetActive(1) == 0) {
        return;
    }
    follower = Character_GetSub(SLOT_FOLLOWER_2);
    follower->x.w = player->x.w;
    follower->y.w = player->y.w;
    if (Party_GetActive(2) == 0) {
        return;
    }
    follower = Character_GetSub(SLOT_FOLLOWER_3);
    follower->x.w = player->x.w;
    follower->y.w = player->y.w;
}

/* 0x020402A8 Command 46 map_end_main */
void ScriptCmd_MapEndMain(ScriptThread *thread)
{
    Map_EndMain();
    Script_Yield(thread);
}

/* 0x020402C0 Command 47 map_end_sub */
void ScriptCmd_MapEndSub(ScriptThread *thread)
{
    Map_EndSub();
    Script_Yield(thread);
}

/* 0x020402D8 Command 48 goto_map: goes on with the script of another map, where the player arrives in the given area */
void ScriptCmd_GotoMap(ScriptThread *thread)
{
    s32 script = Script_NextWord(thread);
    u16 area = Script_NextValue(thread);
    Map_SaveScript(script);
    Script_GoTo(thread, script);
    Script_SetVar(SCRIPT_VAR_ARRIVAL, area);
}

/* 0x02040324 Command 51 char_wander_main: walks about by itself in a rectangle around its place */
void ScriptCmd_CharWanderMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    s32 width = Script_NextValue(thread);
    s32 height = Script_NextValue(thread);
    Character_WanderMain(slot, width, height);
}

/* 0x02040360 Command 52 char_wander_sub */
void ScriptCmd_CharWanderSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    s32 width = Script_NextValue(thread);
    s32 height = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_WanderSub(slot, width, height);
}

/* 0x020403B4 Command 53 char_wander_stop_main */
void ScriptCmd_CharWanderStopMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_StopWanderMain(slot);
}

/* 0x020403CC Command 54 char_wander_stop_sub */
void ScriptCmd_CharWanderStopSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_StopWanderSub(slot);
}

/* 0x020403FC Command 55 char_wander_go_main */
void ScriptCmd_CharWanderGoMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_ResumeWanderMain(slot);
}

/* 0x02040414 Command 56 char_wander_go_sub */
void ScriptCmd_CharWanderGoSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_ResumeWanderSub(slot);
}

/* 0x02040444 Command 57 char_wander_end_main */
void ScriptCmd_CharWanderEndMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_EndWanderMain(slot);
}

/* 0x0204045C Command 58 char_wander_end_sub */
void ScriptCmd_CharWanderEndSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_EndWanderSub(slot);
}

/* 0x0204048C Command 59 char_walk_main: walks to x, y; mode and speed: WALK_ */
void ScriptCmd_CharWalkMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u8 mode = Script_NextValue(thread);
    s16 x = Script_NextValue(thread);
    s16 y = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    Character_WalkToMain(slot, mode, x, y, speed);
}

/* 0x020404F8 Command 60 char_walk_sub */
void ScriptCmd_CharWalkSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u8 mode = Script_NextValue(thread);
    s16 x = Script_NextValue(thread);
    s16 y = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_WalkToSub(slot, mode, x, y, speed);
}

/* 0x0204057C Command 119 char_walk_by_main: walks so far from where it stands */
void ScriptCmd_CharWalkByMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u8 mode = Script_NextValue(thread);
    s16 dx = Script_NextValue(thread);
    s16 dy = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    Character_WalkByMain(slot, mode, dx, dy, speed);
}

/* 0x020405E8 Command 120 char_walk_by_sub */
void ScriptCmd_CharWalkBySub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u8 mode = Script_NextValue(thread);
    s16 dx = Script_NextValue(thread);
    s16 dy = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_WalkBySub(slot, mode, dx, dy, speed);
}

/* 0x0204066C Command 121 char_walk_to_char_main: walks to where another character stands now */
void ScriptCmd_CharWalkToCharMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u8 mode = Script_NextValue(thread);
    u16 goalSlot = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    MapChar *goal = Character_GetMain(goalSlot);
    if (goal != 0) {
        Character_WalkToMain(slot, mode, goal->x.h.hi, goal->y.h.hi, speed);
    }
}

/* 0x020406E4 Command 122 char_walk_to_char_sub */
void ScriptCmd_CharWalkToCharSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u8 mode = Script_NextValue(thread);
    u16 goalSlot = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    MapChar *goal;
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    goal = Character_GetSub(goalSlot);
    if (goal == 0) {
        return;
    }
    Character_WalkToSub(slot, mode, goal->x.h.hi, goal->y.h.hi, speed);
}

/* 0x02040764 Command 147 char_walk_to_area_main: walks to the middle of an area */
void ScriptCmd_CharWalkToAreaMain(ScriptThread *thread)
{
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    u16 slot = Script_NextValue(thread);
    u8 mode = Script_NextValue(thread);
    u16 area = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);

    Areas_GetMain(area, &left, &top, &right, &bottom, 0);
    left *= 8;
    top *= 8;
    right *= 8;
    bottom *= 8;
    right += 8;
    bottom += 8;
    Character_WalkToMain(slot, mode, (right + left) / 2, (bottom + top) / 2, speed);
}

/* 0x0204085C Command 148 char_walk_to_area_sub */
void ScriptCmd_CharWalkToAreaSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u8 mode = Script_NextValue(thread);
    u16 area = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;

    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        Areas_GetSub(area, &left, &top, &right, &bottom, 0);
        right *= 8;
        bottom *= 8;
        left *= 8;
        top *= 8;
        right += 8;
        bottom += 8;
        Character_WalkToSub(slot, mode, (right + left) / 2, (bottom + top) / 2, speed);
    }
}

/* 0x0204096C Command 183 char_walk_near_char_main: walks to a place beside another character */
void ScriptCmd_CharWalkNearCharMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u8 mode = Script_NextValue(thread);
    u16 goalSlot = Script_NextValue(thread);
    s32 dx = Script_NextValue(thread);
    s32 dy = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    MapChar *goal = Character_GetMain(goalSlot);
    if (goal == 0) {
        return;
    }
    Character_WalkToMain(slot, mode, goal->x.h.hi + dx, goal->y.h.hi + dy, speed);
}

/* 0x02040A08 Command 184 char_walk_near_char_sub */
void ScriptCmd_CharWalkNearCharSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u8 mode = Script_NextValue(thread);
    u16 goalSlot = Script_NextValue(thread);
    s32 dx = Script_NextValue(thread);
    s32 dy = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    MapChar *goal;

    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    goal = Character_GetSub(goalSlot);
    if (goal != 0) {
        Character_WalkToSub(slot, mode, goal->x.h.hi + dx, goal->y.h.hi + dy, speed);
    }
}

/* 0x02040AB8 Command 61 wait_walk_main: waits until the character has arrived */
void ScriptCmd_WaitWalkMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Character_IsWalkDoneMain(slot) != 0) {
        return;
    }
    thread->pc -= 2;
    Script_Yield(thread);
}

/* 0x02040AF0 Command 62 wait_walk_sub */
void ScriptCmd_WaitWalkSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    if (Character_IsWalkDoneSub(slot) != 0) {
        return;
    }
    thread->pc -= 2;
    Script_Yield(thread);
}

/* 0x02040B40 Command 63 camera_to_char_main: the map follows a character from now on */
void ScriptCmd_CameraToCharMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    s32 speed = Script_NextValue(thread);
    Camera_FollowCharacterMain(slot, speed);
}

/* 0x02040B6C Command 64 camera_to_char_sub */
void ScriptCmd_CameraToCharSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    s32 speed = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Camera_FollowCharacterSub(slot, speed);
}

/* 0x02040BB0 Command 65 camera_free_main: the map does not follow the character any more */
void ScriptCmd_CameraFreeMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Camera_LeaveCharacterMain(slot);
}

/* 0x02040BC8 Command 66 camera_free_sub */
void ScriptCmd_CameraFreeSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Camera_LeaveCharacterSub(slot);
}

/* 0x02040BF8 Command 193 camera_move_main: the map moves to a place */
void ScriptCmd_CameraMoveMain(ScriptThread *thread)
{
    s16 x = Script_NextValue(thread);
    s16 y = Script_NextValue(thread);
    s32 speed = Script_NextValue(thread);
    Map_ScrollToMain(x, y, speed);
}

/* 0x02040C30 Command 194 camera_move_sub */
void ScriptCmd_CameraMoveSub(ScriptThread *thread)
{
    s16 x = Script_NextValue(thread);
    s16 y = Script_NextValue(thread);
    s32 speed = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Map_ScrollToSub(x, y, speed);
}

/* 0x02040C80 Command 195 camera_move_by_main: the map moves so far from where it stands */
void ScriptCmd_CameraMoveByMain(ScriptThread *thread)
{
    s16 dx = Script_NextValue(thread);
    s16 dy = Script_NextValue(thread);
    s32 speed = Script_NextValue(thread);
    Map_ScrollByMain(dx, dy, speed);
}

/* 0x02040CB8 Command 196 camera_move_by_sub */
void ScriptCmd_CameraMoveBySub(ScriptThread *thread)
{
    s16 dx = Script_NextValue(thread);
    s16 dy = Script_NextValue(thread);
    s32 speed = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Map_ScrollBySub(dx, dy, speed);
}

/* 0x02040D08 Command 197 wait_camera_main: waits until the map stands still */
void ScriptCmd_WaitCameraMain(ScriptThread *thread)
{
    if (Map_IsScrollDoneMain() != 0) {
        return;
    }
    thread->pc -= 1;
    Script_Yield(thread);
}

/* 0x02040D34 Command 198 wait_camera_sub */
void ScriptCmd_WaitCameraSub(ScriptThread *thread)
{
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    if (Map_IsScrollDoneSub() != 0) {
        return;
    }
    thread->pc -= 1;
    Script_Yield(thread);
}

/* ---- commands: paths. path_begin opens the list of one character, the next commands fill it, path_end starts it ---- */

/* 0x02040D74 Command 67 path_begin_main: character, how often it goes the path, which of the eight lists */
void ScriptCmd_PathBeginMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    s16 loops = Script_NextValue(thread);
    u8 list = Script_NextValue(thread);
    Character_BeginPathMain(slot, loops, list);
}

/* 0x02040DB0 Command 68 path_begin_sub */
void ScriptCmd_PathBeginSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    s16 loops = Script_NextValue(thread);
    u8 list = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_BeginPathSub(slot, loops, list);
}

/* 0x02040E04 Command 151 path_stop_main */
void ScriptCmd_PathStopMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_StopPathMain(slot);
}

/* 0x02040E1C Command 152 path_stop_sub */
void ScriptCmd_PathStopSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_StopPathSub(slot);
}

/* 0x02040E4C Command 69 wait_path_main: waits until the character is at the end of its path */
void ScriptCmd_WaitPathMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Character_IsPathDoneMain(slot) != 0) {
        return;
    }
    thread->pc -= 2;
    Script_Yield(thread);
}

/* 0x02040E84 Command 70 wait_path_sub */
void ScriptCmd_WaitPathSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    if (Character_IsPathDoneSub(slot) != 0) {
        return;
    }
    thread->pc -= 2;
    Script_Yield(thread);
}

/* 0x02040ED4 Command 71 path_end_main */
void ScriptCmd_PathEndMain(ScriptThread *thread)
{
    CharacterPath_EndMain();
}

/* 0x02040EE0 Command 72 path_end_sub */
void ScriptCmd_PathEndSub(ScriptThread *thread)
{
    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        CharacterPath_EndSub();
    }
}

/* 0x02040F00 Command 73 path_walk_main: walk to a place; a speed from 1000 on is a number of frames */
void ScriptCmd_PathWalkMain(ScriptThread *thread)
{
    u16 mode = Script_NextValue(thread);
    s16 x = Script_NextValue(thread);
    s16 y = Script_NextValue(thread);
    s16 speed = Script_NextValue(thread);
    if (speed >= SPEED_IS_TIME) {
        CharacterPath_AddTimedWalkMain(mode, x, y, speed - SPEED_IS_TIME);
        return;
    }
    CharacterPath_AddWalkMain(mode, x, y, speed);
}

/* 0x02040F78 Command 74 path_walk_sub */
void ScriptCmd_PathWalkSub(ScriptThread *thread)
{
    u16 mode = Script_NextValue(thread);
    s16 x = Script_NextValue(thread);
    s16 y = Script_NextValue(thread);
    s16 speed = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    if (speed >= SPEED_IS_TIME) {
        CharacterPath_AddTimedWalkSub(mode, x, y, speed - SPEED_IS_TIME);
    } else {
        CharacterPath_AddWalkSub(mode, x, y, speed);
    }
}

/* 0x02041008 Command 75 path_walk_by_main */
void ScriptCmd_PathWalkByMain(ScriptThread *thread)
{
    u16 mode = Script_NextValue(thread);
    s16 dx = Script_NextValue(thread);
    s16 dy = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    CharacterPath_AddWalkByMain(mode, dx, dy, speed);
}

/* 0x02041058 Command 76 path_walk_by_sub */
void ScriptCmd_PathWalkBySub(ScriptThread *thread)
{
    u16 mode = Script_NextValue(thread);
    s16 dx = Script_NextValue(thread);
    s16 dy = Script_NextValue(thread);
    s8 speed = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    CharacterPath_AddWalkBySub(mode, dx, dy, speed);
}

/* 0x020410C0 Command 77 path_wait_walk_main: the path goes on when the walk is over */
void ScriptCmd_PathWaitWalkMain(ScriptThread *thread)
{
    CharacterPath_AddWaitWalkMain();
}

/* 0x020410CC Command 78 path_wait_walk_sub */
void ScriptCmd_PathWaitWalkSub(ScriptThread *thread)
{
    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        CharacterPath_AddWaitWalkSub();
    }
}

/* 0x020410EC Command 79 path_wait_main: so many frames */
void ScriptCmd_PathWaitMain(ScriptThread *thread)
{
    CharacterPath_AddWaitMain(Script_NextValue(thread));
}

/* 0x020410FC Command 80 path_wait_sub */
void ScriptCmd_PathWaitSub(ScriptThread *thread)
{
    s16 frames = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    CharacterPath_AddWaitSub(frames);
}

/* 0x02041128 Command 81 path_sides_main: look to a side (SIDE_, two of them for a slanting way) */
void ScriptCmd_PathSidesMain(ScriptThread *thread)
{
    CharacterPath_AddSidesMain(Script_NextValue(thread));
}

/* 0x0204113C Command 82 path_sides_sub */
void ScriptCmd_PathSidesSub(ScriptThread *thread)
{
    u8 sides = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    CharacterPath_AddSidesSub(sides);
}

/* 0x02041168 Command 83 path_turn_on_main: from here on the character looks where it goes */
void ScriptCmd_PathTurnOnMain(ScriptThread *thread)
{
    CharacterPath_AddTurnOnMain();
}

/* 0x02041174 Command 84 path_turn_on_sub */
void ScriptCmd_PathTurnOnSub(ScriptThread *thread)
{
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    CharacterPath_AddTurnOnSub();
}

/* 0x02041194 Command 85 path_turn_off_main: it keeps its pose while it goes */
void ScriptCmd_PathTurnOffMain(ScriptThread *thread)
{
    CharacterPath_AddTurnOffMain();
}

/* 0x020411A0 Command 86 path_turn_off_sub */
void ScriptCmd_PathTurnOffSub(ScriptThread *thread)
{
    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        CharacterPath_AddTurnOffSub();
    }
}

/* 0x020411C0 Command 87 path_dir_main: takes a pose (POSE_) */
void ScriptCmd_PathDirMain(ScriptThread *thread)
{
    CharacterPath_AddPoseMain(Script_NextValue(thread));
}

/* 0x020411D0 Command 88 path_dir_sub */
void ScriptCmd_PathDirSub(ScriptThread *thread)
{
    s16 pose = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    CharacterPath_AddPoseSub(pose);
}

/* 0x020411FC Command 89 path_anim_on_main: its animation runs again */
void ScriptCmd_PathAnimOnMain(ScriptThread *thread)
{
    CharacterPath_AddAnimOnMain();
}

/* 0x02041208 Command 90 path_anim_on_sub */
void ScriptCmd_PathAnimOnSub(ScriptThread *thread)
{
    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        CharacterPath_AddAnimOnSub();
    }
}

/* 0x02041228 Command 91 path_anim_off_main: its animation stands still */
void ScriptCmd_PathAnimOffMain(ScriptThread *thread)
{
    CharacterPath_AddAnimOffMain();
}

/* 0x02041234 Command 92 path_anim_off_sub */
void ScriptCmd_PathAnimOffSub(ScriptThread *thread)
{
    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        CharacterPath_AddAnimOffSub();
    }
}

/* 0x02041254 Command 93 path_frame_main: shows one picture of the animation */
void ScriptCmd_PathFrameMain(ScriptThread *thread)
{
    CharacterPath_AddFrameMain(Script_NextValue(thread));
}

/* 0x02041264 Command 94 path_frame_sub */
void ScriptCmd_PathFrameSub(ScriptThread *thread)
{
    s16 frame = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    CharacterPath_AddFrameSub(frame);
}

/* ---- commands: how a character looks and behaves ---- */

/* 0x02041290 Command 95 char_turn_on_main: the character looks where it goes */
void ScriptCmd_CharTurnOnMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_TurnOnMain(slot);
}

/* 0x020412A8 Command 96 char_turn_on_sub */
void ScriptCmd_CharTurnOnSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_TurnOnSub(slot);
}

/* 0x020412D8 Command 97 char_turn_off_main */
void ScriptCmd_CharTurnOffMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_TurnOffMain(slot);
}

/* 0x020412F0 Command 98 char_turn_off_sub */
void ScriptCmd_CharTurnOffSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_TurnOffSub(slot);
}

/* 0x02041320 Command 99 char_dir_main: the character takes a pose (POSE_ or one of its own) */
void ScriptCmd_CharDirMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    s32 pose = Script_NextValue(thread);
    void *character = Character_GetMain(slot);
    if (character == 0) {
        return;
    }
    Character_SetPose(character, pose);
}

/* 0x0204135C Command 100 char_dir_sub */
void ScriptCmd_CharDirSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    s32 pose = Script_NextValue(thread);
    void *character;
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    character = Character_GetSub(slot);
    if (character == 0) {
        return;
    }
    Character_SetPose(character, pose);
}

/* 0x020413AC Command 101 char_anim_on_main */
void ScriptCmd_CharAnimOnMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_AnimOnMain(slot);
}

/* 0x020413C4 Command 102 char_anim_on_sub */
void ScriptCmd_CharAnimOnSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_AnimOnSub(slot);
}

/* 0x020413F4 Command 103 char_anim_off_main */
void ScriptCmd_CharAnimOffMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_AnimOffMain(slot);
}

/* 0x0204140C Command 104 char_anim_off_sub */
void ScriptCmd_CharAnimOffSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_AnimOffSub(slot);
}

/* 0x0204143C Command 105 char_frame_main: shows one picture of the animation */
void ScriptCmd_CharFrameMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    s32 frame = Script_NextValue(thread);
    void *character = Character_GetMain(slot);
    if (character == 0) {
        return;
    }
    Character_SetFrame(character, frame);
}

/* 0x02041478 Command 106 char_frame_sub */
void ScriptCmd_CharFrameSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    s32 frame = Script_NextValue(thread);
    void *character;
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    character = Character_GetSub(slot);
    if (character == 0) {
        return;
    }
    Character_SetFrame(character, frame);
}

/* 0x020414C8 Command 107 char_action_on_main: the character walks, follows or wanders again */
void ScriptCmd_CharActionOnMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_ActionOnMain(slot);
}

/* 0x020414E0 Command 108 char_action_on_sub */
void ScriptCmd_CharActionOnSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_ActionOnSub(slot);
}

/* 0x02041510 Command 109 char_action_off_main */
void ScriptCmd_CharActionOffMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_ActionOffMain(slot);
}

/* 0x02041528 Command 110 char_action_off_sub */
void ScriptCmd_CharActionOffSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_ActionOffSub(slot);
}

/* 0x02041558 Command 111 char_show_main */
void ScriptCmd_CharShowMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_ShowMain(slot);
}

/* 0x02041570 Command 112 char_show_sub */
void ScriptCmd_CharShowSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_ShowSub(slot);
}

/* 0x020415A0 Command 113 char_hide_main */
void ScriptCmd_CharHideMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_HideMain(slot);
}

/* 0x020415B8 Command 114 char_hide_sub */
void ScriptCmd_CharHideSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_HideSub(slot);
}

/* 0x020415E8 Command 115 char_solid_on_main: others cannot walk through the character */
void ScriptCmd_CharSolidOnMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_SolidOnMain(slot);
}

/* 0x02041600 Command 116 char_solid_on_sub */
void ScriptCmd_CharSolidOnSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_SolidOnSub(slot);
}

/* 0x02041630 Command 117 char_solid_off_main */
void ScriptCmd_CharSolidOffMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_SolidOffMain(slot);
}

/* 0x02041648 Command 118 char_solid_off_sub */
void ScriptCmd_CharSolidOffSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_SolidOffSub(slot);
}

/* 0x02041678 Command 251 char_shadow_on_main */
void ScriptCmd_CharShadowOnMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_ShadowOnMain(slot);
}

/* 0x02041690 Command 252 char_shadow_on_sub */
void ScriptCmd_CharShadowOnSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_ShadowOnSub(slot);
}

/* 0x020416C0 Command 253 char_shadow_off_main */
void ScriptCmd_CharShadowOffMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    Character_ShadowOffMain(slot);
}

/* 0x020416D8 Command 254 char_shadow_off_sub */
void ScriptCmd_CharShadowOffSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_ShadowOffSub(slot);
}

/* 0x02041708 Command 125 back_color_main: the colour behind the map; red, green, blue 0 to 31 */
void ScriptCmd_BackColorMain(ScriptThread *thread)
{
    u16 red = Script_NextValue(thread);
    u16 green = Script_NextValue(thread);
    u16 blue = Script_NextValue(thread);
    gMapScrollMain.backColor = red | (green << 5) | (blue << 10);
    Palette_LoadMain(COLORS_BG | PALETTE_KEEP_FIRST_COLOR, 1, &gMapScrollMain.backColor);
}

/* 0x02041760 Command 126 back_color_sub */
void ScriptCmd_BackColorSub(ScriptThread *thread)
{
    u16 red = Script_NextValue(thread);
    u16 green = Script_NextValue(thread);
    u16 blue = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    gMapScrollSub.backColor = red | (green << 5) | (blue << 10);
    Palette_LoadSub(COLORS_BG | PALETTE_KEEP_FIRST_COLOR, 1, &gMapScrollSub.backColor);
}

/* 0x020417D4 Command 127 char_map_priority_main: puts the character behind or in front of the layers of the map */
void ScriptCmd_CharMapPriorityMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u16 place = Script_NextValue(thread);
    Character_SetMapPriorityMain(slot, place);
}

/* 0x02041804 Command 128 char_map_priority_sub */
void ScriptCmd_CharMapPrioritySub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u16 place = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_SetMapPrioritySub(slot, place);
}

/* 0x0204184C Command 296 char_priority_main: priority of the character and its shadow against the backgrounds, 0 to 3 */
void ScriptCmd_CharPriorityMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u16 priority = Script_NextValue(thread);
    MapChar *character = Character_GetMain(slot);
    if (character != 0) {
        character->priority = priority;
        character->shadowPriority = priority;
        if (character->priority > LAST_PRIORITY) {
            character->priority = LAST_PRIORITY;
            character->shadowPriority = LAST_PRIORITY;
        }
    }
}

/* 0x020418A0 Command 297 char_priority_sub */
void ScriptCmd_CharPrioritySub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u16 priority = Script_NextValue(thread);
    MapChar *character;
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    character = Character_GetSub(slot);
    if (character != 0) {
        character->priority = priority;
        character->shadowPriority = priority;
        if (character->priority > LAST_PRIORITY) {
            character->priority = LAST_PRIORITY;
            character->shadowPriority = LAST_PRIORITY;
        }
    }
}

/* 0x02041908 Command 129 char_order_main: place among the sprites */
void ScriptCmd_CharOrderMain(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u16 order = Script_NextValue(thread);
    Character_SetOrderMain(slot, order);
}

/* 0x02041938 Command 130 char_order_sub */
void ScriptCmd_CharOrderSub(ScriptThread *thread)
{
    u16 slot = Script_NextValue(thread);
    u16 order = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_SetOrderSub(slot, order);
}

/* ---- commands: Digimon, items, variables ---- */

/* 0x02041980 Command 149 encounters_main: which random enemies the map has, 0xffff = none */
void ScriptCmd_EncountersMain(ScriptThread *thread)
{
    Map_SetEncounterTableMain(Script_NextValue(thread));
}

/* 0x02041998 Command 150 encounters_sub */
void ScriptCmd_EncountersSub(ScriptThread *thread)
{
    u16 table = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Map_SetEncounterTableSub(table);
}

/* 0x020419C8 Command 179 digimon_new: the player gets a Digimon of a species and level, and can give it a name next */
void ScriptCmd_DigimonNew(ScriptThread *thread)
{
    u16 species = Script_NextValue(thread);
    s32 level = Script_NextValue(thread);
    DigimonData *digimon = Digimon_GetByIndex(Digimon_Create(species));
    Party_Add(digimon->id);
    NameEntry_SetDigimonId(digimon->id);
    Digimon_RaiseToLevel(digimon, level);
}

/* 0x02041A18 Command 324 reg_count: a number of the game into a register (COUNT_). COUNT_SCAN_DATA has the species as a third argument;
 * COUNT_TAMER_POINTS goes up to 10000 and also into the next text */
void ScriptCmd_RegCount(ScriptThread *thread)
{
    s32 what;
    s32 reg;
    s32 value;
    s32 i;
    s32 farms;

    what = Script_NextValue(thread);
    reg = Script_NextValue(thread);
    switch (what) {
    case COUNT_FARM_MEMBERS:
        farms = Farm_Count();
        value = 0;
        for (i = 0; i < farms; i++) {
            value = (s16)(value + Farm_CountMembers(Farm_Get(i)));
        }
        thread->regs[reg] = value;
        break;
    case COUNT_TAMER_POINTS:
        value = TamerPoints_Add(0);
        if (value > 10000) {
            value = 10000;
        }
        TextInsert_SetNumber(0, value, 6);
        thread->regs[reg] = value;
        break;
    case COUNT_OWNED_DIGIMON:
        thread->regs[reg] = Digimon_CountOwned();
        break;
    case COUNT_SCAN_DATA:
        thread->regs[reg] = ScanData_Get(Script_NextValue(thread));
        break;
    }
}

/* 0x02041AF8 Command 329 input_clear: with 0, forgets the keys and the pen; the second argument is not used */
void ScriptCmd_InputClear(ScriptThread *thread)
{
    s32 kind = Script_NextValue(thread);
    Script_NextValue(thread);
    if (kind != 0) {
        return;
    }
    Keys_Reset();
    Touch_Reset();
}

/* 0x02041B24 Command 330 save_at_area: saves the game, with the area in which the player will arrive */
void ScriptCmd_SaveAtArea(ScriptThread *thread)
{
    s16 area = Script_NextValue(thread);
    Overlay_Load(OVERLAY_OV15);
    AreaSave_Start(thread->index, area);
    Script_Yield(thread);
}

/* 0x02041B58 Command 180 item_add: gives one item and puts its name into the next text. What does not fit is kept for item_show, except
 * the items that come in stacks (FIRST_ITEM_ID up to FIRST_EQUIP_ID) */
void ScriptCmd_ItemAdd(ScriptThread *thread)
{
    s16 number;
    u16 item;

    Script_GetTask();   /* its answer is not used */
    number = Script_NextValue(thread);
    Flag_Clear(FLAG_NEW_ITEM);
    item = number;
    if (Bag_AddItems(item, 1) != 0 && (number < FIRST_ITEM_ID || number > FIRST_EQUIP_ID - 1)) {
        Script_SetNewItem(item);
    }
    TextInsert_SetText(0, Item_GetName(number));
}

/* 0x02041BC8 Command 241 item_remove */
void ScriptCmd_ItemRemove(ScriptThread *thread)
{
    s16 item = Script_NextValue(thread);
    Bag_AddItems(item, -1);
    TextInsert_SetText(0, Item_GetName(item));
}

/* 0x02041BFC Command 181 goto_unless_item_fits */
void ScriptCmd_GotoUnlessItemFits(ScriptThread *thread)
{
    s16 item = Script_GetValue(thread, (s16)thread->pc[1]);
    TextInsert_SetText(0, Item_GetName(item));
    if (Bag_HasRoom((u16)item, 1) == 1) {
        thread->pc += 2;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02041C54 Command 182 goto_unless_item: does the player own an item, or (second argument 0) not? */
void ScriptCmd_GotoUnlessItem(ScriptThread *thread)
{
    u16 item = Script_GetValue(thread, (s16)thread->pc[1]);
    u16 owned = Script_GetValue(thread, (s16)thread->pc[2]);
    if (owned == 0) {
        if (Bag_HasItem(item) == 0) {
            thread->pc += 3;
        } else {
            thread->pc += thread->pc[0];
        }
    } else {
        if (Bag_HasItem(item) != 0) {
            thread->pc += 3;
        } else {
            thread->pc += thread->pc[0];
        }
    }
}

/* 0x02041CF0 Command 38 var_set. The commands from here on work with the variables 0x8009 to 0x8048 */
void ScriptCmd_VarSet(ScriptThread *thread)
{
    s16 number = thread->pc[0];
    s16 value = Script_GetValue(thread, (s16)thread->pc[1]);
    Script_SetVar(number, value);
    thread->pc += 2;
}

/* 0x02041D24 Command 39 wait_var: waits until a variable has a value */
void ScriptCmd_WaitVar(ScriptThread *thread)
{
    s16 number = thread->pc[0];
    s16 value = Script_GetValue(thread, (s16)thread->pc[1]);
    if (value == gScriptVars[number + SCRIPT_VAR_OFFSET]) {
        thread->pc += 2;
        return;
    }
    thread->pc -= 1;
    Script_Yield(thread);
}

/* 0x02041D84 Command 40 var_add */
void ScriptCmd_VarAdd(ScriptThread *thread)
{
    s16 number = thread->pc[0];
    s16 value = Script_GetValue(thread, (s16)thread->pc[1]);
    gScriptVars[number + SCRIPT_VAR_OFFSET] += value;
    thread->pc += 2;
}

/* 0x02041DCC Command 41 var_sub */
void ScriptCmd_VarSub(ScriptThread *thread)
{
    s16 number = thread->pc[0];
    s16 value = Script_GetValue(thread, (s16)thread->pc[1]);
    gScriptVars[number + SCRIPT_VAR_OFFSET] -= value;
    thread->pc += 2;
}

/* 0x02041E14 Command 42 goto_unless_var: compares a variable with a number; its index stands in the lower 12 bits, the way in the others */
void ScriptCmd_GotoUnlessVar(ScriptThread *thread)
{
    s32 isTrue = 0;
    s16 index = thread->pc[1] & VAR_TEST_INDEX;
    s16 value = Script_GetValue(thread, (s16)thread->pc[2]);

    switch (thread->pc[1] & VAR_TEST_KIND) {
    case VAR_EQUAL:
        if (gScriptVars[index] == value) {
            isTrue = 1;
        }
        break;
    case VAR_LESS:
        if (gScriptVars[index] < value) {
            isTrue = 1;
        }
        break;
    case VAR_GREATER:
        if (gScriptVars[index] > value) {
            isTrue = 1;
        }
        break;
    case VAR_LESS_EQUAL:
        if (gScriptVars[index] <= value) {
            isTrue = 1;
        }
        break;
    case VAR_GREATER_EQUAL:
        if (gScriptVars[index] >= value) {
            isTrue = 1;
        }
        break;
    case VAR_NOT_EQUAL:
        if (gScriptVars[index] != value) {
            isTrue = 1;
        }
        break;
    }
    if (isTrue == 1) {
        thread->pc += 3;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02041F4C Command 43 goto_unless_var_and: has the variable one of these bits? ROM bug: the number is cut to 12 bits, but
 * SCRIPT_VAR_OFFSET is added to it as to a whole one (0x8009 and up), so the place lies far behind the table. The next two commands do
 * the same; goto_unless_var does it right */
void ScriptCmd_GotoUnlessVarAnd(ScriptThread *thread)
{
    s16 index = thread->pc[1] & VAR_TEST_INDEX;
    s16 value = Script_GetValue(thread, (s16)thread->pc[2]);
    if ((value & gScriptVars[index + SCRIPT_VAR_OFFSET]) != 0) {
        thread->pc += 3;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02041FB0 Command 44 goto_unless_var_or, with the same bug */
void ScriptCmd_GotoUnlessVarOr(ScriptThread *thread)
{
    s16 index = thread->pc[1] & VAR_TEST_INDEX;
    s16 value = Script_GetValue(thread, (s16)thread->pc[2]);
    if ((value | gScriptVars[index + SCRIPT_VAR_OFFSET]) != 0) {
        thread->pc += 3;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02042014 Command 45 goto_if_var: jumps when a variable has a value, and goes on in the next frame then; with the same bug */
void ScriptCmd_GotoIfVar(ScriptThread *thread)
{
    s16 index = thread->pc[1] & VAR_TEST_INDEX;
    s16 value = Script_GetValue(thread, (s16)thread->pc[2]);
    if (value == gScriptVars[index + SCRIPT_VAR_OFFSET]) {
        thread->pc += thread->pc[0];
        Script_Yield(thread);
    } else {
        thread->pc += 3;
    }
}

/* 0x02042088 Command 131 reg_random: a random number below the second argument into a register */
void ScriptCmd_RegRandom(ScriptThread *thread)
{
    s16 reg = Script_NextValue(thread);
    thread->regs[reg] = Random_Below(Script_NextValue(thread));
}

/* ---- commands: pictures and signs at a character ---- */

/* 0x020420B0 Command 132 picture_box: shows a picture in a small box at a character and waits until it is gone */
void ScriptCmd_PictureBox(ScriptThread *thread)
{
    s16 picture = Script_NextValue(thread);
    s16 slot = Script_NextValue(thread);
    WaitTask *task;
    PictureBox_Open(picture, 0xffff, 0xffff, slot, BOX_AUTO);
    task = Task_Create(ScriptTask_WaitPictureBox, 0xf000);
    task->state = 0;
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02042128 Command 134 picture_box_side: the same with the side of the box: 0 = above, 1 = below the character */
void ScriptCmd_PictureBoxSide(ScriptThread *thread)
{
    s16 picture = Script_NextValue(thread);
    s16 slot = Script_NextValue(thread);
    s16 side = Script_NextValue(thread);
    WaitTask *task;
    PictureBox_Open(picture, 0xffff, 0xffff, slot, side + BOX_ABOVE);
    task = Task_Create(ScriptTask_WaitPictureBox, 0xf000);
    task->state = 0;
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x020421BC Lets the thread go on when the box with the picture is gone */
void ScriptTask_WaitPictureBox(void)
{
    WaitTask *task = Task_GetCurrent();
    ScriptThread *thread;
    if (PictureBox_IsOpen() != 0) {
        return;
    }
    thread = Script_GetThread((u8)task->thread);
    Script_Wake(thread->index);
    Task_End(task);
}

/* 0x020421F8 Command 133 char_icon_main: a sign over a character for ICON_FRAMES. The thread waits, except with ICON_NO_WAIT */
void ScriptCmd_CharIconMain(ScriptThread *thread)
{
    s16 icon = Script_NextValue(thread);
    s16 slot = Script_NextValue(thread);
    Rect16 rect;
    WaitTask *task;

    rect = Character_GetBoxMain(slot);
    task = Task_Create(ScriptTask_CharIconMain, 0xf000);
    task->state = 0;
    task->thread = thread->index;
    task->time = ICON_FRAMES;
    task->sprite = Sprite_CreateMain(IMAGE_CHAR_ICONS, rect.x + rect.w, rect.y, 15, 0);
    task->icon = icon;
    Sprite_SetAnimMain(task->sprite, icon & ~ICON_NO_WAIT, 1);
    if ((icon & ICON_NO_WAIT) == 0) {
        Script_Sleep(thread->index);
        Script_Yield(thread);
    }
}

/* 0x020422AC Command 192 char_icon_sub: here a sound comes with it when the thread waits */
void ScriptCmd_CharIconSub(ScriptThread *thread)
{
    s16 icon = Script_NextValue(thread);
    s16 slot = Script_NextValue(thread);
    Rect16 rect;
    WaitTask *task;

    rect = Character_GetBoxSub(slot);
    task = Task_Create(ScriptTask_CharIconSub, 0xf000);
    task->state = 0;
    task->thread = thread->index;
    task->time = ICON_FRAMES;
    task->sprite = Sprite_CreateSub(IMAGE_CHAR_ICONS, rect.x + rect.w, rect.y, 15, 0);
    task->icon = icon;
    Sprite_SetAnimSub(task->sprite, icon & ~ICON_NO_WAIT, 1);
    if ((icon & ICON_NO_WAIT) == 0) {
        Script_Sleep(thread->index);
        Sound_PlayEffect(SOUND_CHAR_ICON);
        Script_Yield(thread);
    }
}

/* 0x02042368 Takes the sign away when its time is over or the event of the farm has to stop */
void ScriptTask_CharIconMain(void)
{
    WaitTask *task = Task_GetCurrent();
    task->time--;
    if (task->time >= 1 && Flag_Test(FLAG_FARM_EVENT_STOP) == 0) {
        return;
    }
    Sprite_DeleteMain(task->sprite);
    if ((task->icon & ICON_NO_WAIT) == 0) {
        ScriptThread *thread = Script_GetThread((u8)task->thread);
        Script_Wake(thread->index);
    }
    Task_End(task);
}

/* 0x020423D8 The same for the sub screen, where there is no farm */
void ScriptTask_CharIconSub(void)
{
    WaitTask *task = Task_GetCurrent();
    task->time--;
    if (task->time >= 1) {
        return;
    }
    Sprite_DeleteSub(task->sprite);
    if ((task->icon & ICON_NO_WAIT) == 0) {
        ScriptThread *thread = Script_GetThread((u8)task->thread);
        Script_Wake(thread->index);
    }
    Task_End(task);
}

/* ---- commands: other threads ---- */

/* 0x02042434 Command 135 start: starts a thread that belongs to nobody. A thread that Script_Task comes to later in this frame begins one
 * frame later */
void ScriptCmd_Start(ScriptThread *thread)
{
    s32 id = Script_StartAt(SCRIPT_AT(Script_NextWord(thread)), 0);
    if (thread->index >= id) {
        return;
    }
    Script_Wait(id, 1);
}

/* 0x02042474 Command 136 start_address: starts a thread, its number goes into a register. ROM bug: the thread gets the place in the script
 * file as its address; start_child_at adds the start of the file */
void ScriptCmd_StartAddress(ScriptThread *thread)
{
    s32 script = Script_NextWord(thread);
    s16 reg = Script_NextValue(thread);
    thread->regs[reg] = Script_StartAt((u16 *)script, 0);
}

/* 0x020424A8 Command 137 start_child: starts a thread as the first free child; it ends with its parent */
void ScriptCmd_StartChild(ScriptThread *thread)
{
    u8 id = Script_StartAt(SCRIPT_AT(Script_NextWord(thread)), 0);
    s16 i = 0;
    ScriptThread *child = &sScriptThreads[id];

    for (;; i++) {
        if (thread->children[i] == NO_THREAD) {
            break;
        }
    }
    thread->children[i] = id;
    child->parent = thread->index;
    if (thread->index < id) {
        Script_Wait(id, 1);
    }
}

/* 0x02042520 Command 138 start_child_at: starts a thread as the child of a number; it can move the sprite of its parent */
void ScriptCmd_StartChildAt(ScriptThread *thread)
{
    u16 *pc = SCRIPT_AT(Script_NextWord(thread));
    s16 i = Script_NextValue(thread);
    u8 id = Script_StartAt(pc, 0);
    ScriptThread *child;

    thread->children[i] = id;
    child = &sScriptThreads[id];
    child->parent = thread->index;
    if (thread->spriteMain != NO_SPRITE) {
        child->spriteMain = thread->spriteMain;
        child->flags |= THREAD_PARENT_SPRITE_MAIN;
    }
    if (thread->spriteSub != NO_SPRITE) {
        child->spriteSub = thread->spriteSub;
        child->flags |= THREAD_PARENT_SPRITE_SUB;
    }
    if (thread->index < id) {
        Script_Wait(id, 1);
    }
}

/* 0x020425D0 Command 139 wait_child: waits until a child has ended */
void ScriptCmd_WaitChild(ScriptThread *thread)
{
    s16 i = Script_NextValue(thread);
    if (thread->children[i] == NO_THREAD) {
        return;
    }
    thread->pc -= 2;
    Script_Yield(thread);
}

/* 0x02042604 Command 140 wait_thread: waits while a thread does not run, so until it is started */
void ScriptCmd_WaitThread(ScriptThread *thread)
{
    if (Script_IsRunning(Script_NextValue(thread)) == 1) {
        return;
    }
    thread->pc -= 2;
    Script_Yield(thread);
}

/* ---- commands: fades. interval = frames between two steps, step = how much of the 31 levels ---- */

/* 0x02042638 Command 141 fade_in_main */
void ScriptCmd_FadeInMain(ScriptThread *thread)
{
    Script_FadeInMain(0, FADE_STEP);
}

/* 0x0204264C Command 142 fade_in_sub */
void ScriptCmd_FadeInSub(ScriptThread *thread)
{
    Script_FadeInSub(0, FADE_STEP);
}

/* 0x02042660 Fades the main screen in from black. wait_fade_main starts the colour effects of the map after it */
void Script_FadeInMain(s16 interval, s16 step)
{
    Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, 0, interval, step);
    Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, 0, interval, step);
    Palette_FadeInMain(COLORS_OBJ_EXT, FADE_IN_EXT_COLORS, 0, interval, step);
    sIsFadingInMain = 1;
}

/* 0x020426C8 The same for the sub screen */
void Script_FadeInSub(s16 interval, s16 step)
{
    Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, 0, interval, step);
    Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, 0, interval, step);
    Palette_FadeInSub(COLORS_OBJ_EXT, FADE_IN_EXT_COLORS, 0, interval, step);
    sIsFadingInSub = 1;
}

/* 0x02042730 Command 325 fade_in_speed_main */
void ScriptCmd_FadeInSpeedMain(ScriptThread *thread)
{
    s16 interval = Script_NextValue(thread);
    s16 step = Script_NextValue(thread);
    Script_FadeInMain(interval, step);
}

/* 0x02042758 Command 326 fade_in_speed_sub */
void ScriptCmd_FadeInSpeedSub(ScriptThread *thread)
{
    s16 interval = Script_NextValue(thread);
    s16 step = Script_NextValue(thread);
    Script_FadeInSub(interval, step);
}

/* 0x02042780 Command 143 fade_out_main */
void ScriptCmd_FadeOutMain(ScriptThread *thread)
{
    Map_StopColorsMain();
    Script_FadeOutMain(0, FADE_STEP);
}

/* 0x02042798 Command 144 fade_out_sub */
void ScriptCmd_FadeOutSub(ScriptThread *thread)
{
    Map_StopColorsSub();
    Script_FadeOutSub(0, FADE_STEP);
}

/* 0x020427B0 Fades the main screen out to black */
void Script_FadeOutMain(s16 interval, s16 step)
{
    Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, interval, step);
    Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, interval, step);
    Palette_FadeOutMain(COLORS_OBJ_EXT, FADE_OUT_EXT_COLORS, 0, interval, step);
    sIsFadingInMain = 0;
}

/* 0x02042818 The same for the sub screen */
void Script_FadeOutSub(s16 interval, s16 step)
{
    Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, interval, step);
    Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, interval, step);
    Palette_FadeOutSub(COLORS_OBJ_EXT, FADE_OUT_EXT_COLORS, 0, interval, step);
    sIsFadingInSub = 0;
}

/* 0x02042880 Command 327 fade_out_speed_main */
void ScriptCmd_FadeOutSpeedMain(ScriptThread *thread)
{
    s16 interval = Script_NextValue(thread);
    s16 step = Script_NextValue(thread);
    Map_StopColorsMain();
    Script_FadeOutMain(interval, step);
}

/* 0x020428B0 Command 328 fade_out_speed_sub */
void ScriptCmd_FadeOutSpeedSub(ScriptThread *thread)
{
    s16 interval = Script_NextValue(thread);
    s16 step = Script_NextValue(thread);
    Map_StopColorsSub();
    Script_FadeOutSub(interval, step);
}

/* 0x020428E0 Command 292 colors_to_main: fades the whole screen to a colour, for example white */
void ScriptCmd_ColorsToMain(ScriptThread *thread)
{
    s16 color = Script_NextValue(thread);
    s16 interval = Script_NextValue(thread);
    s16 step = Script_NextValue(thread);
    sIsFadingInMain = 0;
    Map_StopColorsMain();
    Screen_FadeOutMain(color, interval, step);
}

/* 0x02042934 Command 293 colors_to_sub */
void ScriptCmd_ColorsToSub(ScriptThread *thread)
{
    s16 color = Script_NextValue(thread);
    s16 interval = Script_NextValue(thread);
    s16 step = Script_NextValue(thread);
    sIsFadingInSub = 0;
    Map_StopColorsSub();
    Screen_FadeOutSub(color, interval, step);
}

/* 0x02042988 Command 275 picture_brighter_main: takes picture_darker_main back in four frames; the thread waits */
void ScriptCmd_PictureBrighterMain(ScriptThread *thread)
{
    BrightnessTask *task = Task_Create(Script_BrightnessTaskMain, 0xf000);
    task->state = 0;
    task->wait = 0;
    task->step = 4;
    task->level = -(task->step * 4);
    task->goal = 0;
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x020429E4 Command 276 picture_brighter_sub */
void ScriptCmd_PictureBrighterSub(ScriptThread *thread)
{
    BrightnessTask *task = Task_Create(Script_BrightnessTaskSub, 0xf000);
    task->state = 0;
    task->wait = 0;
    task->step = 4;
    task->level = -(task->step * 4);
    task->goal = 0;
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02042A40 Command 277 picture_darker_main: makes the screen half dark in four frames; the thread waits */
void ScriptCmd_PictureDarkerMain(ScriptThread *thread)
{
    BrightnessTask *task = Task_Create(Script_BrightnessTaskMain, 0xf000);
    task->state = 0;
    task->wait = 0;
    task->step = -4;
    task->level = 0;
    task->goal = task->step * 4;
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02042A9C Command 278 picture_darker_sub */
void ScriptCmd_PictureDarkerSub(ScriptThread *thread)
{
    BrightnessTask *task = Task_Create(Script_BrightnessTaskSub, 0xf000);
    task->state = 0;
    task->wait = 0;
    task->step = -4;
    task->level = 0;
    task->goal = task->step * 4;
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02042AF8 Command 145 wait_fade_main: waits for the end of the fade; after a fade-in the colour effects of the map start */
void ScriptCmd_WaitFadeMain(ScriptThread *thread)
{
    if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 0) {
        if (sIsFadingInMain != 0) {
            sIsFadingInMain = 0;
            Map_StartColorsMain();
        }
        return;
    }
    thread->pc -= 1;
    Script_Yield(thread);
}

/* 0x02042B4C Command 146 wait_fade_sub */
void ScriptCmd_WaitFadeSub(ScriptThread *thread)
{
    if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 0) {
        if (sIsFadingInSub != 0) {
            sIsFadingInSub = 0;
            Map_StartColorsSub();
        }
        return;
    }
    thread->pc -= 1;
    Script_Yield(thread);
}

/* ---- the message box and who speaks ---- */

/* 0x02042BA0 Command 153 box_open_main: opens the message box at a character. When a Digimon of the farm speaks, its box has to go first */
void ScriptCmd_BoxOpenMain(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    Flag_Set(FLAG_EVENT_NEEDS_BOX);
    if (Flag_Test(FLAG_BOX_OF_DIGIMON) != 0) {
        thread->pc -= 2;
        Script_Yield(thread);
        return;
    }
    if (gScriptBoxState & SCRIPT_BOX_MAIN) {
        return;
    }
    gScriptBoxState |= SCRIPT_BOX_MAIN;
    Script_OpenBox(thread, slot);
    Flag_Set(FLAG_BOX_OF_EVENT);
}

/* 0x02042C20 Command 154 box_open_sub */
void ScriptCmd_BoxOpenSub(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    Menu_SetOpen(MENU_MESSAGE_BOX);
    Flag_Set(FLAG_EVENT_NEEDS_BOX);
    if (Flag_Test(FLAG_BOX_OF_DIGIMON) != 0) {
        thread->pc -= 2;
        Script_Yield(thread);
        return;
    }
    if ((gScriptBoxState & SCRIPT_BOX_SUB) == 0) {
        gScriptBoxState |= SCRIPT_BOX_SUB;
        Script_OpenBox(thread, slot);
        Flag_Set(FLAG_BOX_OF_EVENT);
    }
}

/* 0x02042CA8 Opens the box of the screen whose bit is set and lets the thread wait until it is open. slot: the character that speaks,
 * above BOX_FIXED_PLACES a fixed place */
void Script_OpenBox(ScriptThread *thread, s32 slot)
{
    WaitTask *task;

    if (gScriptBoxState & SCRIPT_BOX_MAIN) {
        MessageBox_OpenMain(slot, BOX_AUTO);
        task = Task_Create(ScriptTask_WaitBoxOpenMain, 0x106);
        gScriptBoxState |= SCRIPT_BOX_OPENING_MAIN;
    } else if (gScriptBoxState & SCRIPT_BOX_SUB) {
        MessageBox_OpenSub(slot, BOX_AUTO);
        task = Task_Create(ScriptTask_WaitBoxOpenSub, 0x106);
        gScriptBoxState |= SCRIPT_BOX_OPENING_SUB;
    }
    TextFile_Open();
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02042D60 Lets the thread go on when the box is open */
void ScriptTask_WaitBoxOpenMain(void)
{
    WaitTask *task = Task_GetCurrent();
    if (gScriptBoxState & SCRIPT_BOX_OPENING_MAIN) {
        return;
    }
    Script_Wake(task->thread);
    Task_End(task);
}

/* 0x02042D98 The same for the sub screen */
void ScriptTask_WaitBoxOpenSub(void)
{
    WaitTask *task = Task_GetCurrent();
    if (gScriptBoxState & SCRIPT_BOX_OPENING_SUB) {
        return;
    }
    Script_Wake(task->thread);
    Task_End(task);
}

/* 0x02042DD0 Command 155 box_close_main: closes the box and waits until it is gone */
void ScriptCmd_BoxCloseMain(ScriptThread *thread)
{
    MessageBox *box;
    WaitTask *task;

    if ((gScriptBoxState & SCRIPT_BOX_MAIN) == 0) {
        return;
    }
    box = Task_GetById(gMessageBoxMainTaskId);
    box->state = STATE_ENDS;
    task = Task_Create(ScriptTask_WaitBoxClosedMain, 0x105);
    task->thread = thread->index;
    TextFile_Close();
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02042E40 Command 156 box_close_sub */
void ScriptCmd_BoxCloseSub(ScriptThread *thread)
{
    MessageBox *box;
    WaitTask *task;

    if ((gScriptBoxState & SCRIPT_BOX_SUB) == 0) {
        return;
    }
    box = Task_GetById(gMessageBoxSubTaskId);
    box->state = STATE_ENDS;
    task = Task_Create(ScriptTask_WaitBoxClosedSub, 0x105);
    task->thread = thread->index;
    TextFile_Close();
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02042EB0 Lets the thread go on when the box is gone */
void ScriptTask_WaitBoxClosedMain(void)
{
    WaitTask *task = Task_GetCurrent();
    if (gMessageBoxMainTaskId != 0) {
        return;
    }
    Script_Wake(task->thread);
    Task_End(task);
    Flag_Clear(FLAG_BOX_AT_ONCE);
    Flag_Clear(FLAG_BOX_OF_EVENT);
    Flag_Clear(FLAG_BOX_UNUSED);
    Flag_Clear(FLAG_BOX_OF_DIGIMON);
}

/* 0x02042F18 The same for the sub screen */
void ScriptTask_WaitBoxClosedSub(void)
{
    WaitTask *task = Task_GetCurrent();
    if (gMessageBoxSubTaskId != 0) {
        return;
    }
    Script_Wake(task->thread);
    Task_End(task);
    Flag_Clear(FLAG_BOX_AT_ONCE);
    Flag_Clear(FLAG_BOX_OF_EVENT);
    Flag_Clear(FLAG_BOX_UNUSED);
    Flag_Clear(FLAG_BOX_OF_DIGIMON);
    Menu_SetClosed(MENU_MESSAGE_BOX);
}

/* 0x02042F88 Moves the open box to who speaks, writes a text letter by letter with arrow, face and name, and lets the thread go on when
 * the player has read it */
void ScriptTask_SayMain(void)
{
    SpeechTask *speech;
    MessageBox *box;
    BoxPlace place;
    u16 typedFlags;

    speech = Task_GetCurrent();
    box = Task_GetById(gMessageBoxMainTaskId);
    if (box == 0) {
        speech->state = STATE_ENDS;
    }
    switch (speech->state) {
    case 0:
        MessageBox_GetPlaceMain(&place, speech->character, speech->side);
        Window_MoveTo(box->window, place.x, place.y);
        if (speech->flags & SPEECH_GOES_ON) {
            typedFlags = TYPED_ON_FRAME | TYPED_ALONE;
        } else {
            typedFlags = TYPED_ON_FRAME;
        }
        TextFile_Load(speech->message / 100 + FIRST_MESSAGE_FILE);
        gTypedTextTaskMain = speech->typedText =
            TypedText_Start(TextFile_GetText(speech->message % 100), speech->window, 5, 2, 16, 4, FONT_00, typedFlags);
        Speech_ShowArrowMain(speech);
        Speech_ShowFaceMain(speech);
        Speech_ShowNameMain(speech);
        speech->state = STATE_RUNS;
        return;
    case STATE_RUNS:
        if (TypedText_IsRunning(speech->typedText) == 1) {
            return;
        }
        break;
    case STATE_ENDS:
        break;
    default:
        return;
    }
    Script_Wake(speech->thread);
    gTypedTextTaskMain = 0;
    Task_End(speech);
}

/* 0x020430F0 The same for the sub screen; arrow, face and name come one frame later */
void ScriptTask_SaySub(void)
{
    SpeechTask *speech;
    MessageBox *box;
    BoxPlace place;
    u16 typedFlags;

    speech = Task_GetCurrent();
    box = Task_GetById(gMessageBoxSubTaskId);
    if (box == 0) {
        speech->state = STATE_ENDS;
    }
    switch (speech->state) {
    case 0:
        MessageBox_GetPlaceSub(&place, speech->character, speech->side);
        Window_MoveTo(box->window, place.x, place.y);
        if (speech->flags & SPEECH_GOES_ON) {
            typedFlags = TYPED_ON_FRAME | TYPED_ALONE;
        } else {
            typedFlags = TYPED_ON_FRAME;
        }
        TextFile_Load(speech->message / 100 + FIRST_MESSAGE_FILE);
        sTypedTextTaskSub = speech->typedText =
            TypedText_Start(TextFile_GetText(speech->message % 100), speech->window, 5, 2, 16, 4, FONT_00, typedFlags);
        speech->state++;
        return;
    case 1:
        Speech_ShowArrowSub(speech);
        Speech_ShowFaceSub(speech);
        Speech_ShowNameSub(speech);
        speech->state = STATE_RUNS;
        return;
    case STATE_RUNS:
        if (TypedText_IsRunning(speech->typedText) == 1) {
            return;
        }
        break;
    case STATE_ENDS:
        break;
    default:
        return;
    }
    Script_Wake(speech->thread);
    sTypedTextTaskSub = 0;
    Task_End(speech);
}

/* 0x02043294 The arrow of the message box, at its upper or lower edge, pointing at who speaks; none for a box at a fixed place */
void Speech_ShowArrowMain(SpeechTask *speech)
{
    MessageBox *box;
    MessageWindow *window;
    BoxPlace place;
    u32 character;
    s16 top;
    s16 left;
    s32 line;
    s16 y;
    s16 x;
    s16 isBelow;            /* the character stands below the box */

    box = Task_GetById(gMessageBoxMainTaskId);
    window = Window_Get(speech->window);
    if (box->arrow != NO_SPRITE) {
        Sprite_DeleteMain(box->arrow);
        box->arrow = NO_SPRITE;
    }
    character = speech->character;
    if (character > BOX_FIXED_PLACES) {
        return;
    }
    MessageBox_GetPlaceMain(&place, character, speech->side);
    top = place.y * 8;
    left = place.x * 8;
    line = window->y;
    if (place.targetY < top) {
        isBelow = 0;
    } else {
        line += 6;
        isBelow = 1;
    }
    y = line * 8;
    if (place.targetX - left < 64) {
        x = window->x * 8 + 41;
    } else if (place.targetX - left > 119) {
        x = window->x * 8 + 111;
    } else {
        x = place.targetX - 8;
    }
    box->arrow = Sprite_CreateMain(SPRITE_BOX_PARTS, x, y, 11, 0);
    Sprite_SetAnimMain(box->arrow, isBelow, ANIM_FOREVER);
    Sprite_SetPriorityMain(box->arrow, 0);
    Sprite_SetOrderMain(box->arrow, 128);
}

/* 0x020433D8 The same for the sub screen */
void Speech_ShowArrowSub(SpeechTask *speech)
{
    MessageBox *box;
    MessageWindow *window;
    BoxPlace place;
    u32 character;
    s16 top;
    s16 left;
    s32 line;
    s16 y;
    s16 x;
    s16 isBelow;

    box = Task_GetById(gMessageBoxSubTaskId);
    window = Window_Get(speech->window);
    if (box->arrow != NO_SPRITE) {
        Sprite_DeleteSub(box->arrow);
        box->arrow = NO_SPRITE;
    }
    character = speech->character;
    if (character > BOX_FIXED_PLACES) {
        return;
    }
    MessageBox_GetPlaceSub(&place, character, speech->side);
    top = place.y * 8;
    left = place.x * 8;
    line = window->y;
    if (place.targetY < top) {
        isBelow = 0;
    } else {
        line += 6;
        isBelow = 1;
    }
    y = line * 8;
    if (place.targetX - left < 64) {
        x = window->x * 8 + 41;
    } else if (place.targetX - left > 119) {
        x = window->x * 8 + 111;
    } else {
        x = place.targetX - 8;
    }
    box->arrow = Sprite_CreateSub(SPRITE_BOX_PARTS, x, y, 11, 0);
    Sprite_SetAnimSub(box->arrow, isBelow, ANIM_FOREVER);
    Sprite_SetPrioritySub(box->arrow, 0);
    Sprite_SetOrderSub(box->arrow, 128);
}

/* 0x0204351C The face of who speaks, at the left side of the box. ROM bug, for both screens: it compares with 0xfff, but "none" is
 * NO_SPRITE, 0xffff */
void Speech_ShowFaceMain(SpeechTask *speech)
{
    MessageBox *box = Task_GetById(gMessageBoxMainTaskId);
    MessageWindow *window = Window_Get(speech->window);

    if (box->face != 0xfff) {
        Sprite_DeleteMain(box->face);
        box->face = NO_SPRITE;
    }
    if (speech->face == NO_FACE) {
        return;
    }
    box->face = Sprite_CreateMain(speech->face, (window->x + 1) * 8, (window->y + 2) * 8, 12, 0);
    Sprite_SetPriorityMain(box->face, 0);
    Sprite_SetOrderMain(box->face, 0);
}

/* 0x020435CC The same for the sub screen */
void Speech_ShowFaceSub(SpeechTask *speech)
{
    MessageBox *box = Task_GetById(gMessageBoxSubTaskId);
    MessageWindow *window = Window_Get(speech->window);

    if (box->face != 0xfff) {
        Sprite_DeleteSub(box->face);
        box->face = NO_SPRITE;
    }
    if (speech->face == NO_FACE) {
        return;
    }
    box->face = Sprite_CreateSub(speech->face, (window->x + 1) * 8, (window->y + 2) * 8, 12, 0);
    Sprite_SetPrioritySub(box->face, 0);
    Sprite_SetOrderSub(box->face, 0);
}

/* 0x0204367C The name of who speaks and its frame, on the upper edge of the box */
void Speech_ShowNameMain(SpeechTask *speech)
{
    MessageBox *box = Task_GetById(gMessageBoxMainTaskId);
    MessageWindow *window = Window_Get(speech->window);

    if (box->name != 0) {
        Sprite_DeleteMain(box->nameFrame);
        SpriteText_DeleteMain(box->name);
        box->nameFrame = NO_SPRITE;
        box->name = 0;
    }
    if (speech->name != NO_NAME) {
        box->name = SpriteText_CreateMain(Speech_GetName((s16)speech->name), (window->x + 3) * 8 - 8, window->y * 8,
                                          13, 1, 0, 1, 0);
        box->nameFrame = Sprite_CreateMain(SPRITE_BOX_PARTS, (window->x + 2) * 8 - 8, window->y * 8 - 2, 11, 0);
        Sprite_SetAnimMain(box->nameFrame, BOX_PART_NAME_FRAME, ANIM_FOREVER);
        Sprite_SetPriorityMain(box->nameFrame, 0);
        Sprite_SetOrderMain(box->nameFrame, 126);
    }
}

/* 0x02043798 The same for the sub screen */
void Speech_ShowNameSub(SpeechTask *speech)
{
    MessageBox *box = Task_GetById(gMessageBoxSubTaskId);
    MessageWindow *window = Window_Get(speech->window);

    if (box->name != 0) {
        Sprite_DeleteSub(box->nameFrame);
        SpriteText_DeleteSub(box->name);
        box->nameFrame = NO_SPRITE;
        box->name = 0;
    }
    if (speech->name != NO_NAME) {
        box->name = SpriteText_CreateSub(Speech_GetName((s16)speech->name), (window->x + 3) * 8 - 8, window->y * 8,
                                         13, 1, 0, 1, 0);
        box->nameFrame = Sprite_CreateSub(SPRITE_BOX_PARTS, (window->x + 2) * 8 - 8, window->y * 8 - 2, 11, 0);
        Sprite_SetAnimSub(box->nameFrame, BOX_PART_NAME_FRAME, ANIM_FOREVER);
        Sprite_SetPrioritySub(box->nameFrame, 0);
        Sprite_SetOrderSub(box->nameFrame, 126);
    }
}

/* 0x020438B4 The name of who speaks, by the number in the script (SPEAKER_): a species, a person, the player, a Digimon of the player. ROM
 * bug: nothing is returned for 1610 and above, the caller takes the number itself for the address of the text */
u16 *Speech_GetName(s32 number)
{
    if (number < SPEAKER_PERSON) {
        return Species_GetName(number);
    }
    if (number < SPEAKER_PLAYER) {
        return Person_GetName(number - SPEAKER_PERSON);
    }
    if (number < SPEAKER_OWN_DIGIMON) {
        return (u16 *)gSaveData.name;
    }
    if (number < SPEAKER_OWN_DIGIMON + 100) {
        return Digimon_GetNameByIndex(number - SPEAKER_OWN_DIGIMON);
    }
}

/* 0x02043930 Command 222 digimon_say_main: a Digimon of the player speaks (who = KIND_OWN_DIGIMON + index), with the text that fits its
 * personality; the script gives the text of the obedient ones. Nothing when an event needs the box */
void ScriptCmd_DigimonSayMain(ScriptThread *thread)
{
    s16 message = Script_NextValue(thread);
    s16 who = Script_NextValue(thread);
    SpeechTask *speech;
    MessageBox *box;
    DigimonData *digimon;
    s32 personality;

    if (Flag_Test(FLAG_EVENT_NEEDS_BOX) != 0) {
        return;
    }
    speech = Task_Create(ScriptTask_SayMain, 0x107);
    box = Task_GetById(gMessageBoxMainTaskId);
    digimon = Digimon_GetByIndex(who - KIND_OWN_DIGIMON);
    personality = digimon->personality;
    message -= sPersonalityTexts[PERSONALITY_OBEDIENT];
    message += sPersonalityTexts[personality];
    speech->state = 0;
    speech->wait = 0;
    speech->flags = SPEECH_GOES_ON;
    speech->message = message;
    speech->name = who - (KIND_OWN_DIGIMON - SPEAKER_OWN_DIGIMON);
    speech->face = Species_GetFace(digimon->species);
    speech->window = box->window;
    speech->character = box->character;
    speech->side = box->side;
    speech->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02043A34 Command 223 digimon_say_sub */
void ScriptCmd_DigimonSaySub(ScriptThread *thread)
{
    s16 message = Script_NextValue(thread);
    s16 who = Script_NextValue(thread);
    SpeechTask *speech;
    MessageBox *box;
    DigimonData *digimon;
    s32 personality;

    if (Flag_Test(FLAG_EVENT_NEEDS_BOX) != 0) {
        return;
    }
    speech = Task_Create(ScriptTask_SaySub, 0x107);
    box = Task_GetById(gMessageBoxSubTaskId);
    digimon = Digimon_GetByIndex(who - KIND_OWN_DIGIMON);
    personality = digimon->personality;
    message -= sPersonalityTexts[PERSONALITY_OBEDIENT];
    message += sPersonalityTexts[personality];
    speech->state = 0;
    speech->wait = 0;
    speech->flags = SPEECH_GOES_ON;
    speech->message = message;
    speech->name = who - (KIND_OWN_DIGIMON - SPEAKER_OWN_DIGIMON);
    speech->face = Species_GetFace(digimon->species);
    speech->window = box->window;
    speech->character = box->character;
    speech->side = box->side;
    speech->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02043B38 Command 226 digimon_box_open_main: opens the box for a Digimon of the farm, but not when an event needs it */
void ScriptCmd_DigimonBoxOpenMain(ScriptThread *thread)
{
    s16 who = Script_NextValue(thread);
    s16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_EVENT_NEEDS_BOX) != 0 || (gScriptBoxState & SCRIPT_BOX_MAIN)) {
        return;
    }
    gScriptBoxState |= SCRIPT_BOX_MAIN;
    Digimon_GetByIndex(who - KIND_OWN_DIGIMON);
    Script_OpenBox(thread, slot);
    Flag_Set(FLAG_BOX_OF_DIGIMON);
}

/* 0x02043BB0 Command 227 digimon_box_open_sub */
void ScriptCmd_DigimonBoxOpenSub(ScriptThread *thread)
{
    s16 who = Script_NextValue(thread);
    s16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_EVENT_NEEDS_BOX) != 0 || (gScriptBoxState & SCRIPT_BOX_SUB)) {
        return;
    }
    gScriptBoxState |= SCRIPT_BOX_SUB;
    Digimon_GetByIndex(who - KIND_OWN_DIGIMON);
    Script_OpenBox(thread, slot);
    Flag_Set(FLAG_BOX_OF_DIGIMON);
}

/* 0x02043C28 Command 237 box_open_now_sub: opens the box without a look at the Digimon of the farm */
void ScriptCmd_BoxOpenNowSub(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    if (gScriptBoxState & SCRIPT_BOX_SUB) {
        return;
    }
    gScriptBoxState |= SCRIPT_BOX_SUB;
    Script_OpenBox(thread, slot);
    Flag_Set(FLAG_BOX_AT_ONCE);
}

/* ---- commands: registers of children and of the parent, waiting ---- */

/* 0x02043C6C Command 360 child_reg_set: writes a register of a child */
void ScriptCmd_ChildRegSet(ScriptThread *thread)
{
    s16 i = Script_NextValue(thread);
    s16 reg = Script_NextValue(thread);
    s16 value = Script_NextValue(thread);
    ScriptThread *child = Script_GetThread(thread->children[i]);
    if (child != 0) {
        child->regs[reg] = value;
    }
}

/* 0x02043CB0 Command 361 reg_from_child: copies a register of a child into one of this thread */
void ScriptCmd_RegFromChild(ScriptThread *thread)
{
    s16 reg = Script_NextValue(thread);
    s16 i = Script_NextValue(thread);
    s16 childReg = Script_NextValue(thread);
    ScriptThread *child = Script_GetThread(thread->children[i]);
    if (child != 0) {
        thread->regs[reg] = child->regs[childReg];
    }
}

/* 0x02043D00 Command 362 child_reg_add */
void ScriptCmd_ChildRegAdd(ScriptThread *thread)
{
    s16 i = Script_NextValue(thread);
    s16 reg = Script_NextValue(thread);
    s16 value = Script_NextValue(thread);
    ScriptThread *child = Script_GetThread(thread->children[i]);
    if (child != 0) {
        child->regs[reg] += value;
    }
}

/* 0x02043D54 Command 363 child_reg_sub */
void ScriptCmd_ChildRegSub(ScriptThread *thread)
{
    s16 i = Script_NextValue(thread);
    s16 reg = Script_NextValue(thread);
    s16 value = Script_NextValue(thread);
    ScriptThread *child = Script_GetThread(thread->children[i]);
    if (child != 0) {
        child->regs[reg] -= value;
    }
}

/* 0x02043DA8 Command 364 parent_reg_set */
void ScriptCmd_ParentRegSet(ScriptThread *thread)
{
    s16 reg = Script_NextValue(thread);
    s16 value = Script_NextValue(thread);
    ScriptThread *parent = Script_GetThread(thread->parent);
    if (parent != 0) {
        parent->regs[reg] = value;
    }
}

/* 0x02043DDC Command 365 parent_reg_from: copies a register of this thread into one of the parent */
void ScriptCmd_ParentRegFrom(ScriptThread *thread)
{
    s16 reg = Script_NextValue(thread);
    s16 parentReg = Script_NextValue(thread);
    ScriptThread *parent = Script_GetThread(thread->parent);
    if (parent != 0) {
        parent->regs[parentReg] = thread->regs[reg];
    }
}

/* 0x02043E1C Command 366 wait_reg: waits until a register has a value, which another thread has to write */
void ScriptCmd_WaitReg(ScriptThread *thread)
{
    s16 reg = Script_NextValue(thread);
    s16 value = Script_NextValue(thread);
    if (value != thread->regs[reg]) {
        thread->pc -= 3;
        Script_Yield(thread);
    }
}

/* 0x02043E5C Command 159 wait_keys: waits until one of the keys is pressed */
void ScriptCmd_WaitKeys(ScriptThread *thread)
{
    u16 keys = Script_NextValue(thread);
    if ((Keys_Pressed() & keys) == 0) {
        thread->pc -= 2;
    }
    Script_Yield(thread);
}

/* 0x02043E8C Command 230 wait_flag: waits until a flag is set (1) or cleared (0) */
void ScriptCmd_WaitFlag(ScriptThread *thread)
{
    s16 flag = Script_NextValue(thread);
    s16 state = Script_NextValue(thread);
    if (state != Flag_Test(flag)) {
        thread->pc -= 3;
    }
    Script_Yield(thread);
}

/* 0x02043ECC Command 160 child_wait: lets a child wait until child_go */
void ScriptCmd_ChildWait(ScriptThread *thread)
{
    u16 i = Script_NextValue(thread);
    Script_Sleep(thread->children[i]);
}

/* 0x02043EEC Command 161 child_go */
void ScriptCmd_ChildGo(ScriptThread *thread)
{
    u16 i = Script_NextValue(thread);
    Script_Wake(thread->children[i]);
}

/* 0x02043F0C Command 162 color_effects_stop_main: all palette effects stand still. ROM bug: PaletteEffect_PauseMain tests for 0xff and
 * not for -1 */
void ScriptCmd_ColorEffectsStopMain(ScriptThread *thread)
{
    PaletteEffect_PauseMain(PALETTE_EFFECT_ALL);
}

/* 0x02043F1C Command 163 color_effects_stop_sub. ROM bug: as above */
void ScriptCmd_ColorEffectsStopSub(ScriptThread *thread)
{
    PaletteEffect_PauseSub(PALETTE_EFFECT_ALL);
}

/* 0x02043F2C Command 164 color_effects_go_main: they go on */
void ScriptCmd_ColorEffectsGoMain(ScriptThread *thread)
{
    PaletteEffect_ResumeMain(PALETTE_EFFECT_ALL);
}

/* 0x02043F3C Command 165 color_effects_go_sub */
void ScriptCmd_ColorEffectsGoSub(ScriptThread *thread)
{
    PaletteEffect_ResumeSub(PALETTE_EFFECT_ALL);
}

/* 0x02043F4C Command 166 goto_unless_flags: goes on when all flags of the list are as bit 15 says, else it jumps */
void ScriptCmd_GotoUnlessFlags(ScriptThread *thread)
{
    s16 i;
    s16 count = thread->pc[1];

    for (i = 0; i < count; i++) {
        u16 test = thread->pc[i + 2];
        if (Flag_Test((s16)(test & FLAG_TEST_NUMBER)) != (test << 1) >> 16) {
            break;
        }
    }
    if (i == count) {
        thread->pc += count + 2;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02043FC8 Command 167 goto_unless_any_flag: goes on when one of them is */
void ScriptCmd_GotoUnlessAnyFlag(ScriptThread *thread)
{
    s16 i;
    s16 count = thread->pc[1];

    for (i = 0; i < count; i++) {
        u16 test = thread->pc[i + 2];
        if (Flag_Test((s16)(test & FLAG_TEST_NUMBER)) == (test << 1) >> 16) {
            break;
        }
    }
    if (i != count) {
        thread->pc += count + 2;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* ---- commands: the sprite of the thread. x and y from MAP_PLACE_MIN to MAP_PLACE_MAX are places on the map, MAP_PLACE_ZERO = 0 ---- */

/* 0x02044048 Command 168 sprite_main: gives the thread a sprite. order and priority can be SPRITE_AS_IT_IS */
void ScriptCmd_SpriteMain(ScriptThread *thread)
{
    Split32 scrollX;
    Split32 scrollY;
    u16 image;
    u16 palette;
    u16 order;
    u16 priority;
    s16 x;
    s16 y;

    image = Script_NextValue(thread);
    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    palette = Script_NextValue(thread);
    order = Script_NextValue(thread);
    priority = Script_NextValue(thread);
    if ((thread->flags & THREAD_PARENT_SPRITE_MAIN) == 0 && thread->spriteMain != NO_SPRITE) {
        Sprite_DeleteMain(thread->spriteMain);
    }
    Map_GetScrollMain(&scrollX, &scrollY, 0, 0);
    if (x >= MAP_PLACE_MIN && x <= MAP_PLACE_MAX) {
        x = x - scrollX.h.hi - MAP_PLACE_ZERO;
    }
    if (y >= MAP_PLACE_MIN && y <= MAP_PLACE_MAX) {
        y = y - scrollY.h.hi - MAP_PLACE_ZERO;
    }
    thread->flags &= ~THREAD_PARENT_SPRITE_MAIN;
    thread->flags |= THREAD_MADE_SPRITE;
    thread->spriteMain = Sprite_CreateMain(image, x, y, palette, 0);
    if (order != SPRITE_AS_IT_IS) {
        Sprite_SetOrderMain(thread->spriteMain, order);
    }
    if (priority != SPRITE_AS_IT_IS) {
        Sprite_SetPriorityMain(thread->spriteMain, priority);
    }
    thread->dx = 0;
    thread->dy = 0;
}

/* 0x020441C4 Command 169 sprite_sub. ROM bug: takes away the flag of the main screen instead of THREAD_PARENT_SPRITE_SUB */
void ScriptCmd_SpriteSub(ScriptThread *thread)
{
    Split32 scrollX;
    Split32 scrollY;
    u16 image;
    u16 palette;
    u16 order;
    u16 priority;
    s16 x;
    s16 y;

    image = Script_NextValue(thread);
    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    palette = Script_NextValue(thread);
    order = Script_NextValue(thread);
    priority = Script_NextValue(thread);
    if ((thread->flags & THREAD_PARENT_SPRITE_SUB) == 0 && thread->spriteSub != NO_SPRITE) {
        Sprite_DeleteSub(thread->spriteSub);
    }
    Map_GetScrollSub(&scrollX, &scrollY, 0, 0);
    if (x >= MAP_PLACE_MIN && x <= MAP_PLACE_MAX) {
        x = x - scrollX.h.hi - MAP_PLACE_ZERO;
    }
    if (y >= MAP_PLACE_MIN && y <= MAP_PLACE_MAX) {
        y = y - scrollY.h.hi - MAP_PLACE_ZERO;
    }
    thread->flags &= ~THREAD_PARENT_SPRITE_MAIN;
    thread->spriteSub = Sprite_CreateSub(image, x, y, palette, 0);
    if (order != SPRITE_AS_IT_IS) {
        Sprite_SetOrderSub(thread->spriteSub, order);
    }
    if (priority != SPRITE_AS_IT_IS) {
        Sprite_SetPrioritySub(thread->spriteSub, priority);
    }
    thread->dx = 0;
    thread->dy = 0;
}

/* 0x02044334 Command 170 sprite_move */
void ScriptCmd_SpriteMove(ScriptThread *thread)
{
    Split32 scrollX;
    Split32 scrollY;
    s16 x;
    s16 y;

    x = Script_NextValue(thread);
    y = Script_NextValue(thread);
    if (thread->spriteMain != NO_SPRITE) {
        Map_GetScrollMain(&scrollX, &scrollY, 0, 0);
        if (x >= MAP_PLACE_MIN && x <= MAP_PLACE_MAX) {
            x = x - scrollX.h.hi - MAP_PLACE_ZERO;
        }
        if (y >= MAP_PLACE_MIN && y <= MAP_PLACE_MAX) {
            y = y - scrollY.h.hi - MAP_PLACE_ZERO;
        }
        Sprite_SetPosMain(thread->spriteMain, x, y);
        return;
    }
    if (thread->spriteSub != NO_SPRITE) {
        Map_GetScrollSub(&scrollX, &scrollY, 0, 0);
        if (x >= MAP_PLACE_MIN && x <= MAP_PLACE_MAX) {
            x = x - scrollX.h.hi - MAP_PLACE_ZERO;
        }
        if (y >= MAP_PLACE_MIN && y <= MAP_PLACE_MAX) {
            y = y - scrollY.h.hi - MAP_PLACE_ZERO;
        }
        Sprite_SetPosSub(thread->spriteSub, x, y);
    }
}

/* 0x02044498 Command 171 sprite_move_by */
void ScriptCmd_SpriteMoveBy(ScriptThread *thread)
{
    s16 dx = Script_NextValue(thread);
    s16 dy = Script_NextValue(thread);
    if (thread->spriteMain != NO_SPRITE) {
        MapSprite *sprite = Sprite_GetMain(thread->spriteMain);
        Sprite_SetPosMain(thread->spriteMain, sprite->x.h.hi + dx, sprite->y.h.hi + dy);
    }
    if (thread->spriteSub != NO_SPRITE) {
        MapSprite *sprite = Sprite_GetSub(thread->spriteSub);
        Sprite_SetPosSub(thread->spriteSub, sprite->x.h.hi + dx, sprite->y.h.hi + dy);
    }
}

/* 0x02044514 Command 172 sprite_remove */
void ScriptCmd_SpriteRemove(ScriptThread *thread)
{
    if (thread->spriteMain != NO_SPRITE) {
        Sprite_DeleteMain(thread->spriteMain);
        thread->spriteMain = NO_SPRITE;
    }
    if (thread->spriteSub != NO_SPRITE) {
        Sprite_DeleteSub(thread->spriteSub);
        thread->spriteSub = NO_SPRITE;
    }
    thread->flags &= ~(THREAD_ON_PATH | THREAD_ON_MAP | THREAD_FOLLOWS);
}

/* 0x02044568 Command 173 sprite_path: the sprite flies along a curve over point 1 to point 2, in so many frames (lower byte of the last
 * argument, with PATH_RELATIVE_1 and _2); the thread waits. ROM bug: the loop takes the points 0 and 1 instead of 1 and 2: point 0 has no
 * value yet, point 2 stays as it is */
void ScriptCmd_SpritePath(ScriptThread *thread)
{
    Split32 scrollX;
    Split32 scrollY;
    s16 points[6][2];
    s32 frames;
    MapSprite *sprite;
    s32 i;

    points[1][0] = Script_NextValue(thread);
    points[1][1] = Script_NextValue(thread);
    points[2][0] = Script_NextValue(thread);
    points[2][1] = Script_NextValue(thread);
    frames = Script_NextValue(thread);
    if (thread->spriteMain != NO_SPRITE) {
        Map_GetScrollMain(&scrollX, &scrollY, 0, 0);
        sprite = Sprite_GetMain(thread->spriteMain);
    } else {
        if (thread->spriteSub == NO_SPRITE) {
            return;
        }
        Map_GetScrollSub(&scrollX, &scrollY, 0, 0);
        sprite = Sprite_GetSub(thread->spriteSub);
    }
    for (i = 0; i < 2; i++) {
        if (points[i][0] >= MAP_PLACE_MIN && points[i][0] <= MAP_PLACE_MAX) {
            points[i][0] = points[i][0] - scrollX.h.hi - MAP_PLACE_ZERO;
        }
        if (points[i][1] >= MAP_PLACE_MIN && points[i][1] <= MAP_PLACE_MAX) {
            points[i][1] = points[i][1] - scrollY.h.hi - MAP_PLACE_ZERO;
        }
    }
    points[0][0] = sprite->x.h.hi;
    points[0][1] = sprite->y.h.hi;
    if (frames & PATH_RELATIVE_1) {
        points[1][0] += sprite->x.h.hi;
        points[1][1] += sprite->y.h.hi;
    }
    if (frames & PATH_RELATIVE_2) {
        points[2][0] += sprite->x.h.hi;
        points[2][1] += sprite->y.h.hi;
    }
    Curve_Start(frames & 0xff, points[0], &thread->path);
    thread->flags |= THREAD_WAITS | THREAD_ON_PATH;
    Script_Yield(thread);
}

/* 0x0204470C Command 174 sprite_anim: which animation and how often, ANIM_FOREVER */
void ScriptCmd_SpriteAnim(ScriptThread *thread)
{
    u16 anim = Script_NextValue(thread);
    s16 rounds = Script_NextValue(thread);
    if (thread->spriteMain != NO_SPRITE) {
        Sprite_SetAnimMain(thread->spriteMain, anim, rounds);
    }
    if (thread->spriteSub != NO_SPRITE) {
        Sprite_SetAnimSub(thread->spriteSub, anim, rounds);
    }
}

/* 0x0204476C Command 340 wait_sprite_anim: waits until the animation has run as often as wanted */
void ScriptCmd_WaitSpriteAnim(ScriptThread *thread)
{
    MapSprite *sprite;

    if (thread->spriteMain != NO_SPRITE) {
        sprite = Sprite_GetMain(thread->spriteMain);
    } else if (thread->spriteSub == NO_SPRITE) {
        sprite = 0;
    } else {
        sprite = Sprite_GetSub(thread->spriteSub);
    }
    if (sprite != 0 && sprite->rounds != ANIM_FOREVER && sprite->rounds > sprite->roundsDone) {
        thread->pc -= 1;
        Script_Yield(thread);
    }
}

/* 0x020447DC Command 341 sprite_order: place among the sprites */
void ScriptCmd_SpriteOrder(ScriptThread *thread)
{
    u16 order = Script_NextValue(thread);
    if (thread->spriteMain != NO_SPRITE) {
        Sprite_SetOrderMain(thread->spriteMain, order);
    }
    if (thread->spriteSub != NO_SPRITE) {
        Sprite_SetOrderSub(thread->spriteSub, order);
    }
}

/* 0x02044828 Command 175 wait_sprite_gone: waits while the thread has a sprite on the main screen */
void ScriptCmd_WaitSpriteGone(ScriptThread *thread)
{
    if (thread->spriteMain == NO_SPRITE) {
        return;
    }
    thread->pc -= 1;
    Script_Yield(thread);
}

/* 0x02044854 Command 176 sprite_forget: the sprite stays on the screen, but the thread does not own it any more */
void ScriptCmd_SpriteForget(ScriptThread *thread)
{
    thread->spriteMain = NO_SPRITE;
    thread->spriteSub = NO_SPRITE;
}

/* ---- commands: questions ---- */

/* 0x02044868 Command 239 ask_digimon: a question in the words of a Digimon. ROM bug: the task gets no memory for its texts and no function
 * for its end, so nothing lets the thread go on */
void ScriptCmd_AskDigimon(ScriptThread *thread)
{
    QuestionTask *question = Task_Create(ScriptTask_AskTwo, 0x107);
    s16 who;
    s16 part;
    DigimonData *digimon;

    question->state = 0;
    who = Script_NextValue(thread);
    part = Script_NextValue(thread);
    digimon = Digimon_GetByIndex(who);
    question->digimonText = digimon->personality * 6 + part / 10;
    question->messages[0] = Script_NextValue(thread);
    question->messages[1] = Script_NextValue(thread);
    question->messages[2] = Script_NextValue(thread);
    question->flags = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02044918 Command 178 ask_two: two answers on the sub screen, without a question; the answer goes to SCRIPT_VAR_ANSWER */
void ScriptCmd_AskTwo(ScriptThread *thread)
{
    QuestionTask *question;

    Menu_SetOpen(MENU_QUESTION);
    Flag_Set(FLAG_EVENT_NEEDS_BOX);
    if (Flag_Test(FLAG_BOX_OF_DIGIMON) != 0) {
        thread->pc -= 1;
    } else {
        question = Task_Create(ScriptTask_AskTwo, 0x107);
        question->onEnd = ScriptTask_AskTwoEnd;
        question->state = 0;
        question->messages[0] = Script_NextValue(thread);
        question->messages[1] = Script_NextValue(thread);
        question->messages[2] = Script_NextValue(thread);
        question->thread = thread->index;
        question->texts[0] = HeapAlloc(256, 4);
        question->texts[1] = HeapAlloc(256, 4);
        Script_Sleep(thread->index);
    }
    Script_Yield(thread);
}

/* 0x02044A68 Shows the two answers and waits for the player */
void ScriptTask_AskTwo(void)
{
    QuestionTask *question = Task_GetCurrent();

    switch (question->state) {
    case 0:
        TextFile_Load(question->messages[0] / 100 + FIRST_MESSAGE_FILE);
        TextFile_CopyText(question->messages[0] % 100, question->texts[0]);
        TextFile_Load(question->messages[1] / 100 + FIRST_MESSAGE_FILE);
        TextFile_CopyText(question->messages[1] % 100, question->texts[1]);
        ChoiceBox_OpenOnSub(question->messages[2], question->texts[0], question->texts[1]);
        question->state = STATE_RUNS;
        break;
    case STATE_RUNS:
        if (ChoiceBox_GetResult() == ANSWER_WAITING) {
            return;
        }
        Task_End(question);
        break;
    }
}

/* 0x02044B50 The end of the task: hands the answer to the scripts */
void ScriptTask_AskTwoEnd(void)
{
    QuestionTask *question = Task_GetCurrent();
    s32 answer = ChoiceBox_GetResult();
    HeapFree(question->texts[0]);
    HeapFree(question->texts[1]);
    if (answer == ANSWER_CANCELLED) {
        answer = SCRIPT_ANSWER_CANCELLED;
    }
    Script_SetVar(SCRIPT_VAR_ANSWER, answer);
    Script_Wake(question->thread);
    Menu_SetClosed(MENU_QUESTION);
}

/* 0x02044BE0 Command 342 ask: a question with two answers, each of them NO_MESSAGE = none, and flags CHOICE_ */
void ScriptCmd_Ask(ScriptThread *thread)
{
    QuestionTask *question;

    Menu_SetOpen(MENU_QUESTION);
    Flag_Set(FLAG_EVENT_NEEDS_BOX);
    if (Flag_Test(FLAG_BOX_OF_DIGIMON) != 0) {
        thread->pc -= 1;
    } else {
        question = Task_Create(ScriptTask_Ask, 0x107);
        question->onEnd = ScriptTask_AskEnd;
        question->state = 0;
        question->messages[0] = Script_NextValue(thread);
        question->messages[1] = Script_NextValue(thread);
        question->messages[2] = Script_NextValue(thread);
        question->flags = Script_NextValue(thread);
        question->thread = thread->index;
        Script_Sleep(thread->index);
    }
    Script_Yield(thread);
}

/* 0x02044C9C Shows the question and waits for the player */
void ScriptTask_Ask(void)
{
    QuestionTask *question = Task_GetCurrent();

    switch (question->state) {
    case 0:
        TextFile_BeginNothing();
        if (question->messages[0] == NO_MESSAGE) {
            question->texts[0] = 0;
        } else {
            question->texts[0] = Video_AllocForFrame(512);
            TextFile_Load(question->messages[0] / 100 + FIRST_MESSAGE_FILE);
            TextFile_CopyText(question->messages[0] % 100, question->texts[0]);
        }
        if (question->messages[1] == NO_MESSAGE) {
            question->texts[1] = 0;
        } else {
            question->texts[1] = Video_AllocForFrame(512);
            TextFile_Load(question->messages[1] / 100 + FIRST_MESSAGE_FILE);
            TextFile_CopyText(question->messages[1] % 100, question->texts[1]);
        }
        if (question->messages[2] == NO_MESSAGE) {
            question->texts[2] = 0;
        } else {
            question->texts[2] = Video_AllocForFrame(512);
            TextFile_Load(question->messages[2] / 100 + FIRST_MESSAGE_FILE);
            TextFile_CopyText(question->messages[2] % 100, question->texts[2]);
        }
        ChoiceBox_Open(question->flags, question->texts[0], question->texts[1], question->texts[2], 14, 15, 15);
        question->state = STATE_RUNS;
        break;
    case STATE_RUNS:
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Task_End(question);
        }
        break;
    }
}

/* 0x02044E64 The end of the task: hands the answer to the scripts */
void ScriptTask_AskEnd(void)
{
    QuestionTask *question = Task_GetCurrent();
    s32 answer = ChoiceBox_GetAnswer();
    if (answer == ANSWER_CANCELLED) {
        answer = SCRIPT_ANSWER_CANCELLED;
    }
    Script_SetVar(SCRIPT_VAR_ANSWER, answer);
    Script_Wake(question->thread);
    TextFile_EndNothing();
    Menu_SetClosed(MENU_QUESTION);
}

/* ---- commands: the farm on the main screen, blinking characters ---- */

/* 0x02044EB0 Command 199 farm_view_open: shows a farm on the main screen, unless a map or the logo screen is there. The scripts stop: the
 * farm view lets them go on */
void ScriptCmd_FarmViewOpen(ScriptThread *thread)
{
    s16 farm = Script_NextValue(thread);
    ScriptTask *task = Script_GetTask();
    if (gMapScrollMain.task == NO_TASK && task->logoScreen == LOGO_SCREEN_NONE) {
        Overlay_Load(OVERLAY_OV06);
        FarmView_Open(farm);
        Script_Stop();
        Script_Yield(thread);
    }
}

/* 0x02044F04 Command 200 farm_view_close: ends an event on the farm first, then the farm view */
void ScriptCmd_FarmViewClose(ScriptThread *thread)
{
    if (Flag_Test(FLAG_FARM_EVENT_RUNS) != 0) {
        Flag_Set(FLAG_FARM_EVENT_STOP);
        thread->pc -= 1;
    } else {
        FarmView_Close();
        Script_Wait(thread->index, 16);
    }
    Script_Yield(thread);
}

/* 0x02044F5C Command 201 nop_201: does nothing */
void ScriptCmd_Nop201(ScriptThread *thread)
{
}

/* 0x02044F60 Command 202 nop_202: does nothing */
void ScriptCmd_Nop202(ScriptThread *thread)
{
}

/* 0x02044F64 Command 282 nop_282: only steps over its argument */
void ScriptCmd_Nop282(ScriptThread *thread)
{
    Script_NextValue(thread);
}

/* 0x02044F70 Command 294 farm_new: the player gets another farm; its number goes to SCRIPT_VAR_FARM */
void ScriptCmd_FarmNew(ScriptThread *thread)
{
    Script_SetVar(SCRIPT_VAR_FARM, Farm_Create());
}

/* 0x02044F90 Command 203 char_blink_red_main */
void ScriptCmd_CharBlinkRedMain(ScriptThread *thread)
{
    Character_BlinkMain(Script_NextValue(thread), COLOR_STEP_GREY);
}

/* 0x02044FA8 Command 204 char_blink_red_sub */
void ScriptCmd_CharBlinkRedSub(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_BlinkSub(slot, COLOR_STEP_GREY);
}

/* 0x02044FDC Command 205 char_blink_off_main */
void ScriptCmd_CharBlinkOffMain(ScriptThread *thread)
{
    Character_StopBlinkMain(Script_NextValue(thread));
}

/* 0x02044FEC Command 206 char_blink_off_sub */
void ScriptCmd_CharBlinkOffSub(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_StopBlinkSub(slot);
}

/* 0x02045018 Command 207 char_blink_main: blinks in steps of the given colour */
void ScriptCmd_CharBlinkMain(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    u16 color = Script_NextValue(thread);
    Character_BlinkMain(slot, color);
}

/* 0x02045044 Command 208 char_blink_sub */
void ScriptCmd_CharBlinkSub(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    s16 color = Script_NextValue(thread);
    if (Flag_Test(FLAG_MAP_RESTORED) != 0) {
        return;
    }
    Character_BlinkSub(slot, color);
}

/* ---- commands: menus and battles. menu_... asks the script that runs with every map to open one; that script then uses the command that
 * really does it ---- */

/* 0x02045088 Command 210 farm_pc: runs the PC of the farms in place of the map */
void ScriptCmd_FarmPc(ScriptThread *thread)
{
    WaitTask *task = Task_Create(ScriptTask_FarmPc, 0x107);
    task->state = 0;
    task->wait = 0;
    Script_Yield(thread);
}

/* 0x020450BC Fades out, saves and ends the map, runs the PC of the farms, brings the map back */
void ScriptTask_FarmPc(void)
{
    WaitTask *task = Task_GetCurrent();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case 0:
        Screen_FadeOutMain(0, 0, FADE_STEP);
        Screen_FadeOutSub(0, 0, FADE_STEP);
        task->wait = 32;
        task->state++;
        return;
    case 1:
        Map_Save();
        Character_SaveAll();
        task->state++;
        return;
    case 2:
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_RemoveAllMain();
        Character_RemoveAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        task->state++;
        return;
    case 3:
        FarmPc_Start();
        task->state++;
        return;
    case 4:
        if (FarmPc_IsOver() == 1) {
            task->state = STATE_ENDS;
        }
        return;
    case STATE_ENDS:
        Script_LoadOverlays();
        task->state++;
        return;
    case STATE_ENDS + 1:
        Screen_SetMode(2);
        Map_Restore();
        Screen_FadeInSub(0, 0, FADE_STEP);
        task->wait = 32;
        task->state++;
        return;
    case STATE_ENDS + 2:
        Map_StartColorsSub();
        Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MAP_BACK);
        Task_End(task);
        return;
    }
}

/* 0x02045248 Command 211 menu_farm_pc */
void ScriptCmd_MenuFarmPc(ScriptThread *thread)
{
    Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
    Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_FARM_PC);
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02045288 Command 280 menu_link_battle */
void ScriptCmd_MenuLinkBattle(ScriptThread *thread)
{
    Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
    Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_LINK_BATTLE);
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x020452C8 Command 281 link_battle: a wireless battle against another player */
void ScriptCmd_LinkBattle(ScriptThread *thread)
{
    MenuTask *task = Task_Create(LinkBattleScene_Task, 0x118);
    Script_SetVar(SCRIPT_VAR_BATTLE_UNUSED, 0);
    Script_SetVar(SCRIPT_VAR_BATTLE_OUTCOME, BATTLE_WON);
    task->state = 0;
    task->wait = 0;
}

/* 0x02045310 Fades out, saves and ends the map, runs the scene of overlay 12, brings the map back */
void ScriptTask_TradeScreen(void)
{
    MenuTask *task = Task_GetCurrent();

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case 0:
        Script_Stop();
        Screen_FadeOutMain(0, 0, FADE_STEP);
        Screen_FadeOutSub(0, 0, FADE_STEP);
        task->wait = 32;
        task->state++;
        break;
    case 1:
        Map_Save();
        Character_SaveAll();
        task->state++;
        break;
    case 2:
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        task->state = STATE_RUNS;
        break;
    case STATE_RUNS:
        Overlay_Load(OVERLAY_OV12);
        TradeScreen_Start();
        task->state++;
        break;
    case STATE_RUNS + 1:
        if (TradeScreen_IsClosed() != 0) {
            task->state = STATE_ENDS;
        }
        break;
    case STATE_ENDS:
        Script_LoadOverlays();
        task->state++;
        break;
    case STATE_ENDS + 1:
        Map_Restore();
        Screen_FadeInMain(0, 0, FADE_STEP);
        Screen_FadeInSub(0, 0, FADE_STEP);
        task->wait = 32;
        task->state++;
        break;
    case STATE_ENDS + 2:
        Script_Resume();
        Map_StartColorsSub();
        Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MAP_BACK);
        Task_End(task);
        break;
    }
}

/* 0x020454CC Command 273 trade_screen: Trade Digimon and Wireless Training, the screen of overlay 12; no script uses it */
void ScriptCmd_TradeScreen(ScriptThread *thread)
{
    MenuTask *task = Task_Create(ScriptTask_TradeScreen, 0x103);
    task->state = 0;
    task->wait = 0;
}

/* 0x020454F4 Command 231 nop_231: does nothing */
void ScriptCmd_Nop231(ScriptThread *thread)
{
}

/* 0x020454F8 Command 186 menu_battle */
void ScriptCmd_MenuBattle(ScriptThread *thread)
{
    Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
    Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_BATTLE);
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02045538 Command 212 battle: closes the logo screen first, then the battle starts; its result goes to SCRIPT_VAR_BATTLE_OUTCOME */
void ScriptCmd_Battle(ScriptThread *thread)
{
    ScriptTask *scripts;
    MenuTask *task;

    ScriptCmd_LogoScreenClose(thread);
    scripts = Script_GetTask();
    if (scripts->logoScreen != LOGO_SCREEN_NONE) {
        return;
    }
    task = Task_Create(BattleScene_Task, 0x118);
    Script_SetVar(SCRIPT_VAR_BATTLE_UNUSED, 0);
    Script_SetVar(SCRIPT_VAR_BATTLE_OUTCOME, BATTLE_WON);
    task->state = 0;
    task->wait = 0;
    Flag_Set(FLAG_AFTER_BATTLE);
}

/* 0x020455A0 Command 272 menu_4: the script has no menu for this number */
void ScriptCmd_Menu4(ScriptThread *thread)
{
    Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
    Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_NONE_4);
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x020455E0 Command 213 goto_unless_battle_won: goes on when the battle was won */
void ScriptCmd_GotoUnlessBattleWon(ScriptThread *thread)
{
    if (Script_GetVar(SCRIPT_VAR_BATTLE_OUTCOME) == BATTLE_WON) {
        thread->pc += 1;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02045614 Command 214 goto_unless_battle_lost: goes on when the battle was lost */
void ScriptCmd_GotoUnlessBattleLost(ScriptThread *thread)
{
    if (Script_GetVar(SCRIPT_VAR_BATTLE_OUTCOME) == BATTLE_LOST) {
        thread->pc += 1;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02045648 Command 215 battle_flags: BATTLE_FLAG_ for the next battle */
void ScriptCmd_BattleFlags(ScriptThread *thread)
{
    s16 flags = Script_NextValue(thread);
    BattleSetup_SetFlags(flags);
    if (flags & BATTLE_FLAG_NO_FADE_IN) {
        Flag_Set(FLAG_STAY_DARK);
    }
}

/* 0x02045674 Command 216 battle_background */
void ScriptCmd_BattleBackground(ScriptThread *thread)
{
    BattleSetup_SetBackground(Script_NextValue(thread));
}

/* 0x02045688 Command 217 battle_music */
void ScriptCmd_BattleMusic(ScriptThread *thread)
{
    BattleSetup_SetMusic(Script_NextValue(thread));
}

/* 0x02045698 Command 218 battle_enemies: five species, -1 = none */
void ScriptCmd_BattleEnemies(ScriptThread *thread)
{
    s16 enemy1 = Script_NextValue(thread);
    s16 enemy2 = Script_NextValue(thread);
    s16 enemy3 = Script_NextValue(thread);
    s16 enemy4 = Script_NextValue(thread);
    s16 enemy5 = Script_NextValue(thread);
    BattleSetup_SetEnemies(enemy1, enemy2, enemy3, enemy4, enemy5);
}

/* 0x020456F8 Command 344 battle_lock_commands: commands that the battle does not offer, in addition to those that are locked already */
void ScriptCmd_BattleLockCommands(ScriptThread *thread)
{
    u8 commands = Script_NextValue(thread);
    BattleSetup_SetLockedCommands(commands | BattleSetup_GetLockedCommands());
}

/* 0x02045718 Command 219 party_heal */
void ScriptCmd_PartyHeal(ScriptThread *thread)
{
    Party_HealAll();
}

/* 0x02045724 Command 343 party_hp_percent: active party and reserve keep so many percent of their health, at least 1 */
void ScriptCmd_PartyHpPercent(ScriptThread *thread)
{
    s16 percent = Script_NextValue(thread);
    s16 i;
    DigimonData *digimon;

    for (i = 0; i < 3; i++) {
        digimon = Digimon_Find(Party_GetActive(i));
        if (digimon != 0) {
            digimon->hp = digimon->hp * percent / 100;
            if (digimon->hp < 1) {
                digimon->hp = 1;
            }
        }
        digimon = Digimon_Find(Party_GetReserve(i));
        if (digimon != 0) {
            digimon->hp = digimon->hp * percent / 100;
            if (digimon->hp < 1) {
                digimon->hp = 1;
            }
        }
    }
}

/* 0x020457C4 Command 220 music_keep: remembers the music for music_back */
void ScriptCmd_MusicKeep(ScriptThread *thread)
{
    sKeptMusic = Sound_GetMusic();
}

/* 0x020457DC Command 221 music_back */
void ScriptCmd_MusicBack(ScriptThread *thread)
{
    Sound_PlayMusic(sKeptMusic);
    Script_Wait(thread->index, 8);
    Script_Yield(thread);
}

/* 0x02045810 Command 224 reg_char_place_main: where a character stands on the map, into two registers */
void ScriptCmd_RegCharPlaceMain(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    s16 regX = Script_NextValue(thread);
    s16 regY = Script_NextValue(thread);
    MapChar *character = Character_GetMain(slot);
    thread->regs[regX] = character->x.h.hi;
    thread->regs[regY] = character->y.h.hi;
}

/* 0x0204585C Command 225 reg_char_place_sub */
void ScriptCmd_RegCharPlaceSub(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    s16 regX = Script_NextValue(thread);
    s16 regY = Script_NextValue(thread);
    MapChar *character = Character_GetSub(slot);
    thread->regs[regX] = character->x.h.hi;
    thread->regs[regY] = character->y.h.hi;
}

/* 0x020458A8 Command 337 reg_char_screen_main: where it stands on the screen */
void ScriptCmd_RegCharScreenMain(ScriptThread *thread)
{
    Split32 scrollX;
    Split32 scrollY;
    s16 slot = Script_NextValue(thread);
    s16 regX = Script_NextValue(thread);
    s16 regY = Script_NextValue(thread);
    MapChar *character;

    Map_GetScrollMain(&scrollX, &scrollY, 0, 0);
    character = Character_GetMain(slot);
    thread->regs[regX] = character->x.h.hi - scrollX.h.hi;
    thread->regs[regY] = character->y.h.hi - scrollY.h.hi;
}

/* 0x02045920 Command 338 reg_char_screen_sub */
void ScriptCmd_RegCharScreenSub(ScriptThread *thread)
{
    Split32 scrollX;
    Split32 scrollY;
    s16 slot = Script_NextValue(thread);
    s16 regX = Script_NextValue(thread);
    s16 regY = Script_NextValue(thread);
    MapChar *character;

    Map_GetScrollSub(&scrollX, &scrollY, 0, 0);
    character = Character_GetSub(slot);
    thread->regs[regX] = character->x.h.hi - scrollX.h.hi;
    thread->regs[regY] = character->y.h.hi - scrollY.h.hi;
}

/* 0x02045998 Command 236 party_say_sub: a Digimon of the player speaks in the open box, with its name and face */
void ScriptCmd_PartySaySub(ScriptThread *thread)
{
    SpeechTask *speech = Task_Create(ScriptTask_SaySub, 0x107);
    MessageBox *box = Task_GetById(gMessageBoxSubTaskId);
    s16 message = Script_NextValue(thread);
    s16 who = Script_NextValue(thread);
    DigimonData *digimon = Digimon_GetByIndex(who);

    speech->name = who + SPEAKER_OWN_DIGIMON;
    speech->face = Species_GetFace(digimon->species);
    speech->state = 0;
    speech->wait = 0;
    speech->flags = 0;
    speech->message = message;
    speech->window = box->window;
    speech->character = box->character;
    speech->side = box->side;
    speech->thread = thread->index;
    Script_Sleep(thread->index);
    Script_SetVar(SCRIPT_VAR_PARTY_SPOKE, 1);
    Script_Yield(thread);
}

/* 0x02045A5C Command 185 main_menu: runs the main menu in place of the map; the scripts stop */
void ScriptCmd_MainMenu(ScriptThread *thread)
{
    MenuTask *task = Task_Create(ScriptTask_MainMenu, 0x107);
    task->state = 0;
    task->wait = 0;
    Script_Stop();
    Script_Yield(thread);
}

/* 0x02045A94 Fades out, saves and ends the map, runs the main menu, brings the map back */
void ScriptTask_MainMenu(void)
{
    MenuTask *task = Task_GetCurrent();

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case 0:
        Screen_FadeOutMain(0, 0, FADE_STEP);
        Screen_FadeOutSub(0, 0, FADE_STEP);
        task->state++;
        break;
    case 1:
        if (Palette_IsAnyFading() != 0) {
            return;
        }
        Map_Save();
        Character_SaveAll();
        task->state++;
        break;
    case 2:
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        task->state++;
        break;
    case 3:
        MainMenu_Start();
        task->state = STATE_RUNS;
        break;
    case STATE_RUNS:
        if (MainMenu_IsOpen() == 0) {
            task->state = STATE_ENDS;
        }
        break;
    case STATE_ENDS:
        Script_LoadOverlays();
        task->state++;
        break;
    case STATE_ENDS + 1:
        Map_Restore();
        Screen_FadeInMain(0, 0, FADE_STEP);
        Screen_FadeInSub(0, 0, FADE_STEP);
        task->state++;
        break;
    case STATE_ENDS + 2:
        if (Palette_IsAnyFading() != 0) {
            return;
        }
        Script_Resume();
        Map_StartColorsSub();
        Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MAP_BACK);
        Task_End(task);
        break;
    }
}

/* 0x02045C34 Command 187 menu_shop: the argument says which shop */
void ScriptCmd_MenuShop(ScriptThread *thread)
{
    ShopScene_SetShop(Script_NextValue(thread));
    Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
    Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_SHOP);
    Script_Yield(thread);
}

/* 0x02045C74 Command 265 shop: runs the shop that menu_shop has chosen */
void ScriptCmd_Shop(ScriptThread *thread)
{
    MenuTask *task = Task_Create(ShopScene_Task, 0x119);
    task->state = 0;
    task->wait = 0;
}

/* 0x02045C9C Command 345 menu_digilab: the script that runs with every map then uses the next command */
void ScriptCmd_MenuDigiLab(ScriptThread *thread)
{
    Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
    Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_DIGILAB);
    Script_Yield(thread);
}

/* 0x02045CD0 Command 346 digilab: the DigiLab PC. The scene task is started without saying which scene; the first one is SCENE_DIGILAB */
void ScriptCmd_DigiLab(ScriptThread *thread)
{
    MenuTask *task = Task_Create(Scene_Task, 0x118);
    task->state = 0;
    task->wait = 0;
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* ---- commands: who has control, jumps, notices ---- */

/* 0x02045D14 Command 189 control_off: an event starts and the player can do nothing until control_on. When a Digimon of the farm has the
 * message box, it waits until that is gone */
void ScriptCmd_ControlOff(ScriptThread *thread)
{
    Areas_OffSub();
    if (Script_GetVar(SCRIPT_VAR_MODE) == SCRIPT_MODE_MENU) {
        Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_WALK);
    }
    Flag_Set(FLAG_PLAYER_STOPPED);
    Flag_Set(FLAG_FOLLOWERS_STOPPED);
    Flag_Set(FLAG_NO_MENU);
    Character_ActionOffSub(SLOT_FOLLOWER_1);
    Character_ActionOffSub(SLOT_FOLLOWER_2);
    Character_ActionOffSub(SLOT_FOLLOWER_3);
    Flag_Set(FLAG_EVENT_NEEDS_BOX);
    if (Flag_Test(FLAG_BOX_OF_DIGIMON) != 0) {
        thread->pc -= 1;
        Script_Yield(thread);
        return;
    }
    Character_SolidOffSub(SLOT_PLAYER);
    Character_ActionOffSub(SLOT_FOLLOWER_1);
    Character_ActionOffSub(SLOT_FOLLOWER_2);
    Character_ActionOffSub(SLOT_FOLLOWER_3);
    TextFile_BeginNothing();
    TextInsert_ClearAll();
}

/* 0x02045DE0 Command 190 control_on_main: the event is over */
void ScriptCmd_ControlOnMain(ScriptThread *thread)
{
    Areas_OnMain();
    Flag_Clear(FLAG_PLAYER_STOPPED);
    Flag_Clear(FLAG_FOLLOWERS_STOPPED);
    Flag_Clear(FLAG_NO_MENU);
    Character_SolidOnMain(SLOT_PLAYER);
    Character_ActionOnMain(SLOT_FOLLOWER_1);
    Character_ActionOnMain(SLOT_FOLLOWER_2);
    Character_ActionOnMain(SLOT_FOLLOWER_3);
    TextFile_EndNothing();
}

/* 0x02045E34 Command 191 control_on_sub */
void ScriptCmd_ControlOnSub(ScriptThread *thread)
{
    Areas_OnSub();
    Flag_Clear(FLAG_PLAYER_STOPPED);
    Flag_Clear(FLAG_FOLLOWERS_STOPPED);
    Flag_Clear(FLAG_NO_MENU);
    Character_SolidOnSub(SLOT_PLAYER);
    Character_ActionOnSub(SLOT_FOLLOWER_1);
    Character_ActionOnSub(SLOT_FOLLOWER_2);
    Character_ActionOnSub(SLOT_FOLLOWER_3);
    TextFile_EndNothing();
}

/* 0x02045E88 Command 381 control_on_now_sub: the same without TextFile_EndNothing */
void ScriptCmd_ControlOnNowSub(ScriptThread *thread)
{
    Areas_OnSub();
    Flag_Clear(FLAG_PLAYER_STOPPED);
    Flag_Clear(FLAG_FOLLOWERS_STOPPED);
    Flag_Clear(FLAG_NO_MENU);
    Character_SolidOnSub(SLOT_PLAYER);
    Character_ActionOnSub(SLOT_FOLLOWER_1);
    Character_ActionOnSub(SLOT_FOLLOWER_2);
    Character_ActionOnSub(SLOT_FOLLOWER_3);
}

/* 0x02045ED8 Command 240 goto_unless_tamer_rank: goes on when the player has at least this rank (TAMER_) */
void ScriptCmd_GotoUnlessTamerRank(ScriptThread *thread)
{
    s16 rank = Script_GetValue(thread, (s16)thread->pc[1]);
    if (gSaveData.tamerRank >= rank) {
        thread->pc += 2;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02045F18 Command 238 goto_script_if_flag: goes on at another place of the file when the flag is as bit 15 says */
void ScriptCmd_GotoScriptIfFlag(ScriptThread *thread)
{
    u16 test = thread->pc[2];
    if (Flag_Test((s16)(test & FLAG_TEST_NUMBER)) == (test << 1) >> 16) {
        thread->pc = SCRIPT_AT(thread->pc[0] + (thread->pc[1] << 16));
    } else {
        thread->pc += 3;
    }
}

/* 0x02045F80 Command 274 goto_script_if_equal: goes on at another place of the file when two values are equal */
void ScriptCmd_GotoScriptIfEqual(ScriptThread *thread)
{
    s32 script = Script_NextWord(thread);
    s16 a = Script_NextValue(thread);
    s16 b = Script_NextValue(thread);
    if (a == b) {
        Script_GoTo(thread, script);
    }
}

/* 0x02045FBC Command 266 notice_open: opens a notice window of a kind at x, y (-1 = its own place); overlay 15 lets the thread go on */
void ScriptCmd_NoticeOpen(ScriptThread *thread)
{
    s16 x;
    s16 y;
    s16 kind;

    Flag_Set(FLAG_EVENT_NEEDS_BOX);
    if (Flag_Test(FLAG_BOX_OF_DIGIMON) != 0) {
        thread->pc -= 1;
    } else {
        x = Script_NextValue(thread);
        y = Script_NextValue(thread);
        kind = (u16)Script_NextValue(thread);
        Overlay_Load(OVERLAY_OV15);
        Notice_Open(thread->index, kind, x, y);
    }
    Script_Yield(thread);
}

/* 0x02046054 Command 267 notice_close. Its value is only stored: nothing reads it */
void ScriptCmd_NoticeClose(ScriptThread *thread)
{
    u16 value = Script_NextValue(thread);
    Overlay_Load(OVERLAY_OV15);
    Notice_Close(thread->index, value);
    Script_Yield(thread);
}

/* 0x0204608C Command 268 notice_text: writes a text into the notice window; value is the line on which the cursor
 * starts, for a text with a choice */
void ScriptCmd_NoticeText(ScriptThread *thread)
{
    s16 number = Script_NextValue(thread);
    s16 value = Script_NextValue(thread);
    u16 flags = Script_NextValue(thread);
    Overlay_Load(OVERLAY_OV15);
    Notice_SetText(thread->index, number, value, flags);
    Script_Yield(thread);
}

/* ---- commands: rank, money ---- */

/* 0x020460E4 Command 242 tamer_points_add */
void ScriptCmd_TamerPointsAdd(ScriptThread *thread)
{
    u16 points = Script_NextValue(thread);
    TamerPoints_Add(points);
}

/* 0x020460FC Command 243 tamer_rank_up */
void ScriptCmd_TamerRankUp(ScriptThread *thread)
{
    TamerRank_Raise();
}

/* 0x02046108 Command 244 money_add */
void ScriptCmd_MoneyAdd(ScriptThread *thread)
{
    Money_Add(Script_NextWord(thread));
}

/* 0x02046118 Command 356 goto_unless_money: goes on when the player has as much */
void ScriptCmd_GotoUnlessMoney(ScriptThread *thread)
{
    s32 money = Script_PeekWord(thread, 1);
    if (money <= Money_Get()) {
        thread->pc += 3;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02046150 Command 245 reg_digimon_where: where a Digimon of the player is now (DIGIMON_ON_FARM ...), into a register */
void ScriptCmd_RegDigimonWhere(ScriptThread *thread)
{
    s16 reg = Script_NextValue(thread);
    DigimonData *digimon = Digimon_GetByIndex(Script_NextValue(thread));
    thread->regs[reg] = Digimon_GetPlace(digimon->id);
}

/* ---- commands: transparent layers, characters and sprites ---- */

/* 0x02046180 Command 347 blend_main: shows layers of the background with a level of 0 to 100 percent that changes by a step every frame,
 * until it is outside these limits */
void ScriptCmd_BlendMain(ScriptThread *thread)
{
    BlendTask *task = Task_Create(ScriptTask_Blend, 0x127);
    task->screen = BLEND_MAIN;
    task->layers = Script_NextValue(thread);
    task->level = Script_NextValue(thread);
    task->step = Script_NextValue(thread);
    task->setLevel = (void (*)(s16, s16))Blend_SetLevelMain;
    Blend_SetLevelMain(task->layers, task->level);
    sBlendTasks |= task->screen;
}

/* 0x02046200 Command 348 blend_sub */
void ScriptCmd_BlendSub(ScriptThread *thread)
{
    BlendTask *task = Task_Create(ScriptTask_Blend, 0x127);
    task->screen = BLEND_SUB;
    task->layers = Script_NextValue(thread);
    task->level = Script_NextValue(thread);
    task->step = Script_NextValue(thread);
    task->setLevel = (void (*)(s16, s16))Blend_SetLevelSub;
    Blend_SetLevelSub(task->layers, task->level);
    sBlendTasks |= task->screen;
}

/* 0x02046280 Changes the level by one step in every frame */
void ScriptTask_Blend(void)
{
    BlendTask *task = Task_GetCurrent();
    task->level += task->step;
    task->setLevel(task->layers, task->level);
    if (task->level < 0 || task->level > 100) {
        sBlendTasks &= ~task->screen;
        Task_End(task);
    }
}

/* 0x020462E8 Command 349 wait_blend_main */
void ScriptCmd_WaitBlendMain(ScriptThread *thread)
{
    if (sBlendTasks & BLEND_MAIN) {
        thread->pc -= 1;
        Script_Yield(thread);
    }
}

/* 0x02046314 Command 350 wait_blend_sub */
void ScriptCmd_WaitBlendSub(ScriptThread *thread)
{
    if (sBlendTasks & BLEND_SUB) {
        thread->pc -= 1;
        Script_Yield(thread);
    }
}

/* 0x02046340 Command 351 char_draw_mode_main: 0 = normal, 1 = half transparent */
void ScriptCmd_CharDrawModeMain(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    s16 mode = Script_NextValue(thread);
    Character_SetDrawModeMain(slot, mode);
}

/* 0x02046368 Command 352 char_draw_mode_sub */
void ScriptCmd_CharDrawModeSub(ScriptThread *thread)
{
    s16 slot = Script_NextValue(thread);
    s16 mode = Script_NextValue(thread);
    Character_SetDrawModeSub(slot, mode);
}

/* 0x02046390 Command 353 sprite_blend: 1 = the sprite becomes half transparent, else normal. ROM bug: the second half works on the
 * sprite of the sub screen but hands over the one of the main screen */
void ScriptCmd_SpriteBlend(ScriptThread *thread)
{
    s16 on = Script_NextValue(thread);
    if (thread->spriteMain != NO_SPRITE) {
        if (on == 1) {
            Sprite_SetTranslucentMain(thread->spriteMain);
        } else {
            Sprite_ClearTranslucentMain(thread->spriteMain);
        }
    }
    if (thread->spriteSub != NO_SPRITE) {
        if (on == 1) {
            Sprite_SetTranslucentSub(thread->spriteMain);
        } else {
            Sprite_ClearTranslucentSub(thread->spriteMain);
        }
    }
}

/* 0x020463F4 Command 367 sprite_follow: from now on the sprite moves with a character, or with the map (FOLLOW_MAP), or with neither
 * (FOLLOW_NOTHING) */
void ScriptCmd_SpriteFollow(ScriptThread *thread)
{
    Split32 scrollX;
    Split32 scrollY;
    s16 target;
    MapSprite *sprite;
    MapChar *character;

    target = Script_NextValue(thread);
    if (thread->spriteMain != NO_SPRITE) {
        Map_GetScrollMain(&scrollX, &scrollY, 0, 0);
        sprite = Sprite_GetMain(thread->spriteMain);
        character = Character_GetMain(target);
    } else {
        if (thread->spriteSub == NO_SPRITE) {
            return;
        }
        Map_GetScrollSub(&scrollX, &scrollY, 0, 0);
        sprite = Sprite_GetSub(thread->spriteSub);
        character = Character_GetSub(target);
    }
    thread->flags &= ~(THREAD_ON_MAP | THREAD_FOLLOWS);
    if (target == FOLLOW_NOTHING) {
        return;
    }
    if (target == FOLLOW_MAP) {
        thread->dx = scrollX.h.hi + sprite->x.h.hi;
        thread->dy = scrollY.h.hi + sprite->y.h.hi;
        thread->flags |= THREAD_ON_MAP;
        return;
    }
    if (character == 0) {
        return;
    }
    thread->target = target;
    thread->dx = scrollX.h.hi + sprite->x.h.hi - character->x.h.hi;
    thread->dy = scrollY.h.hi + sprite->y.h.hi - character->y.h.hi;
    thread->flags |= THREAD_FOLLOWS;
}

/* ---- commands: quests, the logo screen ---- */

/* 0x02046530 Command 368 goto_destination: goes on with the script of the map to which a place on the map of destinations leads. The quest
 * that runs can lead to another map */
void ScriptCmd_GotoDestination(ScriptThread *thread)
{
    s16 destination = Script_NextValue(thread);
    s16 questNumber = Quest_GetRunning();
    s16 map;
    s16 area;
    struct Quest *quest;
    s32 script;

    Destination_GetMaps(destination, &map, &area, 0, 0);
    if (questNumber != NO_QUEST) {
        quest = Quest_Get(questNumber);
        if (destination == quest->destination) {
            map = quest->map;
            area = quest->area;
        }
    }
    script = Script_GetMapScript(map);
    Map_SaveScript(script);
    Script_GoTo(thread, script);
    Script_SetVar(SCRIPT_VAR_ARRIVAL, area);
}

/* 0x020465CC Command 369 quest_begin */
void ScriptCmd_QuestBegin(ScriptThread *thread)
{
    s16 number = Script_NextValue(thread);
    struct Quest *quest = Quest_Get(number);
    Quest_Begin(number, quest->client - 0xffff);    /* no id of a Digimon: a client of the story, see quests.c */
}

/* 0x020465F8 Command 377 quest_finish: the quest that runs is done */
void ScriptCmd_QuestFinish(ScriptThread *thread)
{
    Quest_Finish();
}

/* 0x02046604 Command 378 logo_screen_open: shows the logo of the game on the main screen while an event runs, and waits until it is
 * there */
void ScriptCmd_LogoScreenOpen(ScriptThread *thread)
{
    ScriptTask *task = Script_GetTask();
    switch (task->logoScreen) {
    case LOGO_SCREEN_NONE:
        LogoScreen_Open();
        thread->pc -= 1;
        task->logoScreen++;
        Script_Yield(thread);
        break;
    case LOGO_SCREEN_OPENING:
        if (LogoScreen_IsOpen() == 1) {
            task->logoScreen = LOGO_SCREEN_OPEN;
        } else {
            thread->pc -= 1;
        }
        Script_Yield(thread);
        break;
    case LOGO_SCREEN_OPEN:
        break;
    }
}

/* 0x02046680 Command 379 logo_screen_close. Also the first step of battle and map_load_main, which then run again until the picture is
 * gone */
void ScriptCmd_LogoScreenClose(ScriptThread *thread)
{
    ScriptTask *task = Script_GetTask();
    if (task->logoScreen == LOGO_SCREEN_NONE) {
        return;
    }
    switch (task->logoScreen) {
    case LOGO_SCREEN_OPEN:
        LogoScreen_Close();
        thread->pc -= 1;
        task->logoScreen++;
        Script_Yield(thread);
        break;
    case LOGO_SCREEN_CLOSING:
        if (LogoScreen_IsClosed() == 1) {
            task->logoScreen = LOGO_SCREEN_NONE;
        } else {
            thread->pc -= 1;
        }
        Script_Yield(thread);
        break;
    }
}

/* 0x02046708 Command 354 slide_begin: covers or uncovers a screen with 48 pieces that slide in a pattern; flags: SLIDE_MAIN, else the sub
 * screen */
void ScriptCmd_SlideBegin(ScriptThread *thread)
{
    ScriptTask *task = Script_GetTask();
    s16 pattern = Script_NextValue(thread);
    s16 flags = Script_NextValue(thread);
    s32 id = SlidePieces_Start(pattern, 15, flags);
    if (flags & SLIDE_MAIN) {
        task->slideTaskMain = id;
    } else {
        task->slideTaskSub = id;
    }
    Script_Wait(thread->index, 1);
    Script_Yield(thread);
}

/* 0x0204676C Command 355 slide_end: takes the pieces of both screens away */
void ScriptCmd_SlideEnd(ScriptThread *thread)
{
    ScriptTask *task = Script_GetTask();
    if (task->slideTaskMain != 0) {
        SlidePieces_Delete(task->slideTaskMain);
        task->slideTaskMain = 0;
    }
    if (task->slideTaskSub != 0) {
        SlidePieces_Delete(task->slideTaskSub);
        task->slideTaskSub = 0;
    }
}

/* 0x020467AC Command 359 wait_slide: waits until the pieces of both screens stand still */
void ScriptCmd_WaitSlide(ScriptThread *thread)
{
    ScriptTask *task = Script_GetTask();
    if (SlidePieces_IsOver(task->slideTaskMain) == 0 || SlidePieces_IsOver(task->slideTaskSub) == 0) {
        thread->pc -= 1;
        Script_Yield(thread);
    }
}

/* 0x020467F4 Command 357 layers_main: which layers are seen: bit 0 to 3 = backgrounds, bit 4 = sprites */
void ScriptCmd_LayersMain(ScriptThread *thread)
{
    Video_SetLayersMain(Script_NextValue(thread));
}

/* 0x02046808 Command 358 layers_sub */
void ScriptCmd_LayersSub(ScriptThread *thread)
{
    Video_SetLayersSub(Script_NextValue(thread));
}

/* 0x0204681C Command 246 ask_notice: a system text in the notice window, with a question (kind 0) or alone; the answer goes to
 * SCRIPT_VAR_NOTICE_ANSWER */
void ScriptCmd_AskNotice(ScriptThread *thread)
{
    NoticeTask *task = Task_Create(ScriptTask_AskNotice, 0x107);
    task->state = 0;
    task->textId = Script_NextValue(thread);
    task->choice = Script_NextValue(thread);
    task->kind = Script_NextValue(thread);
    task->thread = thread->index;
    Flag_Set(FLAG_EVENT_NEEDS_BOX);
    if (Flag_Test(FLAG_BOX_OF_DIGIMON) != 0) {
        thread->pc -= 4;
    } else {
        Script_Sleep(thread->index);
    }
    Script_Yield(thread);
}

/* 0x020468B8 Opens the notice window and waits for the answer: 0 = yes, 1 = no or cancelled */
void ScriptTask_AskNotice(void)
{
    NoticeTask *task = Task_GetCurrent();
    u16 flags;

    switch (task->state) {
    case 0:
        if (task->kind == 0) {
            flags = 0;
        } else {
            flags = DIALOG_NO_QUESTION;
        }
        Dialog_OpenSystemText(task->textId, task->choice, -1, 12, 4, flags);
        task->state = STATE_RUNS;
        break;
    case STATE_RUNS:
        switch (Dialog_GetAnswer()) {
        case ANSWER_WAITING:
            break;
        case ANSWER_YES:
            Script_SetVar(SCRIPT_VAR_NOTICE_ANSWER, 0);
            task->state = STATE_ENDS;
            break;
        case ANSWER_NO:
        case ANSWER_CANCELLED:
            Script_SetVar(SCRIPT_VAR_NOTICE_ANSWER, 1);
            task->state = STATE_ENDS;
            break;
        }
        break;
    case STATE_ENDS:
        Script_Wake(task->thread);
        Task_End(task);
        break;
    }
}

/* 0x020469E0 Command 247 ask_notice_close */
void ScriptCmd_AskNoticeClose(ScriptThread *thread)
{
    Dialog_Close();
}

/* 0x020469EC Command 370 choose_place: a menu of up to four open places; the answer goes to SCRIPT_VAR_NOTICE_ANSWER, 9999 = cancelled */
void ScriptCmd_ChoosePlace(ScriptThread *thread)
{
    PlaceMenu_Open(thread->index);
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02046A14 Command 371 place_notice: shows the name of the place when it is another one than the last time */
void ScriptCmd_PlaceNotice(ScriptThread *thread)
{
    ScriptTask *task = Script_GetTask();
    u8 name = gMapPlaceNames[gSaveData.map.map - FIRST_MAP_WITH_PLACE];

    if (task->lastPlaceName != name) {
        task->lastPlaceName = name;
        PlaceNotice_Open(thread->index, gSaveData.map.map);
        Script_Yield(thread);
    }
}

/* 0x02046A64 Command 382 learned_moves_show: the party learns the moves that it has got; when there is no room, the screen of overlay 13
 * lets the player choose */
void ScriptCmd_LearnedMovesShow(ScriptThread *thread)
{
    if (NewMoves_HasAny() != 0) {
        Overlay_Load(OVERLAY_OV13);
        NewMovesShow_Start(thread->index);
        Script_Sleep(thread->index);
        Script_Yield(thread);
    } else {
        NewMoves_Clear();
    }
}

/* 0x02046AAC Command 383 item_show: shows the item that found no room in the bag */
void ScriptCmd_ItemShow(ScriptThread *thread)
{
    ScriptTask *task;

    if (Flag_Test(FLAG_NEW_ITEM) == 0) {
        return;
    }
    task = Script_GetTask();
    Overlay_Load(OVERLAY_OV13);
    NewItemShow_Start(thread->index, task->newItem);
    Flag_Clear(FLAG_NEW_ITEM);
    task->newItem = NO_ITEM;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02046B14 Command 384 reset_keys_on: from now on L, R, START and SELECT start the game again */
void ScriptCmd_ResetKeysOn(ScriptThread *thread)
{
    Game_UnlockResetKeys();
}

/* 0x02046B20 Command 376 goto_unless_quest: goes on when this quest runs */
void ScriptCmd_GotoUnlessQuest(ScriptThread *thread)
{
    s16 number = Script_GetValue(thread, (s16)thread->pc[1]);
    if (number == Quest_GetRunning()) {
        thread->pc += 2;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02046B5C Command 372 goto_unless_quest_step1: goes on when the quest that runs has been accepted and no more, and no Digimon has just
 * spoken; then step 1 counts as reached */
void ScriptCmd_GotoUnlessQuestStep1(ScriptThread *thread)
{
    struct Quest *quest = Quest_Get(Quest_GetRunning());
    if (quest != 0 && Flag_Test(quest->flagAccepted) != 0 && Flag_Test(quest->flagStep1) == 0
        && Script_GetVar(SCRIPT_VAR_PARTY_SPOKE) == 0) {
        Flag_Set(quest->flagStep1);
        thread->pc += 1;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02046BD4 Command 373 goto_unless_quest_step2: goes on when step 1 is reached and step 2 is not */
void ScriptCmd_GotoUnlessQuestStep2(ScriptThread *thread)
{
    struct Quest *quest = Quest_Get(Quest_GetRunning());
    if (quest != 0 && Flag_Test(quest->flagStep1) != 0 && Flag_Test(quest->flagStep2) == 0
        && Script_GetVar(SCRIPT_VAR_PARTY_SPOKE) == 0) {
        thread->pc += 1;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02046C44 Command 374 goto_unless_quest_step3: goes on when step 2 is reached and the quest is not done; then step 3 counts as
 * reached */
void ScriptCmd_GotoUnlessQuestStep3(ScriptThread *thread)
{
    struct Quest *quest = Quest_Get(Quest_GetRunning());
    if (quest != 0 && Flag_Test(quest->flagStep2) != 0 && Flag_Test(quest->flagDone) == 0
        && Script_GetVar(SCRIPT_VAR_PARTY_SPOKE) == 0) {
        Flag_Set(quest->flagStep3);
        thread->pc += 1;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02046CBC Command 375 nop_375: only steps over its argument */
void ScriptCmd_Nop375(ScriptThread *thread)
{
    Script_NextValue(thread);
}

/* 0x02046CC8 Command 248 area_forget_main: the area where the player has arrived works at once and not only after a step out of it */
void ScriptCmd_AreaForgetMain(ScriptThread *thread)
{
    Areas_ForgetMain();
}

/* 0x02046CD4 Command 249 area_forget_sub */
void ScriptCmd_AreaForgetSub(ScriptThread *thread)
{
    Areas_ForgetSub();
}

/* 0x02046CE0 Command 250 farm_training: a round of training on the farms, with the digivolutions that come of it. The answer of the
 * question before it (SCRIPT_VAR_ANSWER) goes with it */
void ScriptCmd_FarmTraining(ScriptThread *thread)
{
    SceneTask *task = Task_Create(ScriptTask_FarmTraining, 0x107);
    task->state = 0;
    task->wait = 0;
    task->kind = Script_GetVar(SCRIPT_VAR_ANSWER);
    Script_Yield(thread);
}

/* 0x02046D28 Fades out, saves and ends the map, runs the training, brings the map back */
void ScriptTask_FarmTraining(void)
{
    SceneTask *task = Task_GetCurrent();

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case 0:
        Screen_FadeOutMain(0, 0, FADE_STEP);
        Screen_FadeOutSub(0, 0, FADE_STEP);
        task->wait = 32;
        task->state++;
        break;
    case 1:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1 || Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        Map_Save();
        Character_SaveAll();
        task->state++;
        break;
    case 2:
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        task->state++;
        break;
    case 3:
        Script_Stop();
        FarmTraining_Start(task->kind == 0);    /* kind 0: FARM_TRAINING_WITH_REPORT, else FARM_TRAINING_SILENT */
        task->state = STATE_TRAINING_RUNS;
        break;
    case STATE_TRAINING_RUNS:
        if (FarmTraining_IsOver() != 0) {
            task->state = STATE_ENDS;
        }
        break;
    case STATE_ENDS:
        Script_LoadOverlays();
        task->state++;
        break;
    case STATE_ENDS + 1:
        Map_Restore();
        Screen_FadeInMain(0, 0, FADE_STEP);
        Screen_FadeInSub(0, 0, FADE_STEP);
        task->wait = 32;
        task->state++;
        break;
    case STATE_ENDS + 2:
        Script_Resume();
        Map_StartColorsSub();
        Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MAP_BACK);
        Task_End(task);
        break;
    }
}

/* 0x02046EF4 Command 380 nop_380: does nothing */
void ScriptCmd_Nop380(ScriptThread *thread)
{
}

/* 0x02046EF8 Command 157 say_main: writes a message into the open box, with the name and face of who speaks (SPEAKER_), and waits until
 * the player has read it */
void ScriptCmd_SayMain(ScriptThread *thread)
{
    MessageBox *box = Task_GetById(gMessageBoxMainTaskId);
    s16 message = Script_NextValue(thread);
    s16 name = Script_NextValue(thread);
    SpeechTask *speech = Task_Create(ScriptTask_SayMain, 0x107);

    speech->state = 0;
    speech->wait = 0;
    speech->flags = 0;
    speech->message = message;
    speech->name = name;
    speech->face = Species_GetFace(name);
    speech->window = box->window;
    speech->character = box->character;
    speech->side = box->side;
    speech->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02046FA0 Command 158 say_sub */
void ScriptCmd_SaySub(ScriptThread *thread)
{
    MessageBox *box = Task_GetById(gMessageBoxSubTaskId);
    s16 message = Script_NextValue(thread);
    s16 name = Script_NextValue(thread);
    SpeechTask *speech = Task_Create(ScriptTask_SaySub, 0x107);

    speech->state = 0;
    speech->wait = 0;
    speech->flags = 0;
    speech->message = message;
    speech->name = name;
    speech->face = Species_GetFace(name);
    speech->window = box->window;
    speech->character = box->character;
    speech->side = box->side;
    speech->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* ---- commands: a window of the size of the screen. It stands below the lower edge until it is shown ---- */

/* 0x02047048 Command 255 window_show_main: WINDOW_HOW_; waits until the window is there */
void ScriptCmd_WindowShowMain(ScriptThread *thread)
{
    WindowTask *task;
    s16 how = Script_NextValue(thread);

    if (sWindowMain == NO_HANDLE) {
        return;
    }
    task = Task_Create(ScriptTask_ShowWindowMain, 0x107);
    if (how == WINDOW_HOW_AT_ONCE) {
        task->state = WINDOW_STATE_AT_ONCE;
    }
    if (how == WINDOW_HOW_SLIDE) {
        task->state = WINDOW_STATE_SLIDE;
    }
    if (how == WINDOW_HOW_BLEND) {
        task->state = WINDOW_STATE_BLEND;
    }
    if (how == WINDOW_HOW_AT_ONCE_2) {
        task->state = WINDOW_STATE_AT_ONCE_2;
    }
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Palette_UnlockMain();
    Palette_MarkChangedMain();
    Script_Yield(thread);
}

/* 0x020470D8 Command 256 window_show_sub */
void ScriptCmd_WindowShowSub(ScriptThread *thread)
{
    WindowTask *task;
    s16 how = Script_NextValue(thread);

    if (sWindowSub == NO_HANDLE) {
        return;
    }
    task = Task_Create(ScriptTask_ShowWindowSub, 0x107);
    if (how == WINDOW_HOW_AT_ONCE) {
        task->state = WINDOW_STATE_AT_ONCE;
    }
    if (how == WINDOW_HOW_SLIDE) {
        task->state = WINDOW_STATE_SLIDE;
    }
    if (how == WINDOW_HOW_BLEND) {
        task->state = WINDOW_STATE_BLEND;
    }
    if (how == WINDOW_HOW_AT_ONCE_2) {
        task->state = WINDOW_STATE_AT_ONCE_2;
    }
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Palette_UnlockSub();
    Palette_MarkChangedSub();
    Script_Yield(thread);
}

/* 0x02047168 Task of window_show_main */
void ScriptTask_ShowWindowMain(void)
{
    Script_ShowWindow(Task_GetCurrent(), &sWindowMain);
}

/* 0x02047180 Task of window_show_sub */
void ScriptTask_ShowWindowSub(void)
{
    Script_ShowWindow(Task_GetCurrent(), &sWindowSub);
}

/* 0x02047198 One frame of the window that comes; then the thread goes on */
void Script_ShowWindow(WindowTask *task, s8 *windowId)
{
    MessageWindow *window = Window_Get(*windowId);

    switch (task->state) {
    case WINDOW_STATE_AT_ONCE:
        Window_MoveTo(*windowId, 0, 0);
        task->state = STATE_ENDS;
        break;
    case WINDOW_STATE_SLIDE:
        Window_MoveTo(*windowId, 0, -SCREEN_TILES_Y);
        task->state++;
        break;
    case WINDOW_STATE_SLIDE + 1:
        Window_SlideTo(*windowId, 0, 0, 0, 4);
        task->state++;
        break;
    case WINDOW_STATE_SLIDE + 2:
        if (Window_IsMoving(*windowId) == 0) {
            task->state = STATE_ENDS;
        }
        break;
    case WINDOW_STATE_BLEND:
        Window_MoveTo(*windowId, 0, 0);
        if (window->flags & WINDOW_SUB) {
            G2x_SetBlendAlpha_(REG_DB_BLDCNT_ADDR, GX_BLEND_PLANEMASK_BG0, GX_BLEND_ALL & ~GX_BLEND_PLANEMASK_BG0, 10, 20);
        } else {
            G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, GX_BLEND_PLANEMASK_BG0, GX_BLEND_ALL & ~GX_BLEND_PLANEMASK_BG0, 10, 20);
        }
        task->state = STATE_ENDS;
        break;
    case WINDOW_STATE_AT_ONCE_2:
        Window_MoveTo(*windowId, 0, 0);
        task->state = STATE_ENDS;
        break;
    case STATE_ENDS:
        Script_Wake(task->thread);
        Task_End(task);
        break;
    }
}

/* 0x02047374 Command 257 window_hide_main: WINDOW_HOW_; the window and its graphic are given back */
void ScriptCmd_WindowHideMain(ScriptThread *thread)
{
    WindowTask *task;
    s16 how = Script_NextValue(thread);

    if (sWindowMain == NO_HANDLE) {
        return;
    }
    task = Task_Create(ScriptTask_HideWindowMain, 0x107);
    if (how == WINDOW_HOW_AT_ONCE) {
        task->state = WINDOW_STATE_AT_ONCE;
    }
    if (how == WINDOW_HOW_SLIDE) {
        task->state = WINDOW_STATE_SLIDE;
    }
    if (how == WINDOW_HOW_BLEND) {
        task->state = WINDOW_STATE_BLEND;
    }
    if (how == WINDOW_HOW_AT_ONCE_2) {
        task->state = WINDOW_STATE_AT_ONCE_2;
    }
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x020473FC Command 258 window_hide_sub */
void ScriptCmd_WindowHideSub(ScriptThread *thread)
{
    WindowTask *task;
    s16 how = Script_NextValue(thread);

    if (sWindowSub == NO_HANDLE) {
        return;
    }
    task = Task_Create(ScriptTask_HideWindowSub, 0x107);
    if (how == WINDOW_HOW_AT_ONCE) {
        task->state = WINDOW_STATE_AT_ONCE;
    }
    if (how == WINDOW_HOW_SLIDE) {
        task->state = WINDOW_STATE_SLIDE;
    }
    if (how == WINDOW_HOW_BLEND) {
        task->state = WINDOW_STATE_BLEND;
    }
    if (how == WINDOW_HOW_AT_ONCE_2) {
        task->state = WINDOW_STATE_AT_ONCE_2;
    }
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02047484 Task of window_hide_main */
void ScriptTask_HideWindowMain(void)
{
    Script_HideWindow(Task_GetCurrent(), &sWindowMain, &sWindowGraphicMain);
}

/* 0x020474A4 Task of window_hide_sub */
void ScriptTask_HideWindowSub(void)
{
    Script_HideWindow(Task_GetCurrent(), &sWindowSub, &sWindowGraphicSub);
}

/* 0x020474C4 One frame of the window that goes; then the thread goes on */
void Script_HideWindow(WindowTask *task, s8 *windowId, s8 *graphic)
{
    Window_Get(*windowId);
    switch (task->state) {
    case WINDOW_STATE_AT_ONCE:
        Window_MoveTo(*windowId, 0, SCREEN_TILES_Y);
        task->state = STATE_ENDS;
        break;
    case WINDOW_STATE_SLIDE:
        Window_MoveTo(*windowId, 0, 0);
        task->state++;
        break;
    case WINDOW_STATE_SLIDE + 1:
        Window_SlideTo(*windowId, 0, SCREEN_TILES_Y, 0, 4);
        task->state++;
        break;
    case WINDOW_STATE_SLIDE + 2:
        if (Window_IsMoving(*windowId) == 0) {
            task->state = STATE_ENDS;
        }
        break;
    case WINDOW_STATE_BLEND:
        Window_MoveTo(*windowId, 0, SCREEN_TILES_Y);
        task->state = STATE_ENDS;
        break;
    case WINDOW_STATE_AT_ONCE_2:
        Window_MoveTo(*windowId, 0, SCREEN_TILES_Y);
        task->state = STATE_ENDS;
        break;
    case STATE_ENDS:
        Graphic_Release(*graphic);
        Window_Close(*windowId);
        *graphic = NO_HANDLE;
        *windowId = NO_HANDLE;
        task->state++;
        break;
    case STATE_ENDS + 1:
        Script_Wake(task->thread);
        Task_End(task);
        break;
    }
}

/* 0x02047694 Command 259 window_load_main: opens a window of 32 x 24 tiles with a graphic, still outside the screen */
void ScriptCmd_WindowLoadMain(ScriptThread *thread)
{
    WindowDesc desc;
    s16 graphic = Script_NextValue(thread);

    Window_SetLayersMain(1, 0);
    if (sWindowGraphicMain != NO_HANDLE) {
        Graphic_Release(sWindowGraphicMain);
    }
    if (sWindowMain != NO_HANDLE) {
        Window_Close(sWindowMain);
    }
    sWindowGraphicMain = WindowGraphic_LoadMain(graphic, NEW_TILES, 9);
    desc.flags = WINDOW_NO_TEXT;
    desc.x = 0;
    desc.y = SCREEN_TILES_Y;
    desc.graphic = sWindowGraphicMain;
    desc.graphicX = 32;
    desc.graphicY = 0;
    desc.width = SCREEN_TILES_X;
    desc.height = SCREEN_TILES_Y;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    sWindowMain = Window_Open(&desc);
}

/* 0x02047768 Command 260 window_load_sub */
void ScriptCmd_WindowLoadSub(ScriptThread *thread)
{
    WindowDesc desc;
    s16 graphic = Script_NextValue(thread);

    Window_SetLayersSub(1, 0);
    if (sWindowGraphicSub != NO_HANDLE) {
        Graphic_Release(sWindowGraphicSub);
    }
    if (sWindowSub != NO_HANDLE) {
        Window_Close(sWindowSub);
    }
    sWindowGraphicSub = WindowGraphic_LoadSub(graphic, NEW_TILES, 9);
    desc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    desc.x = 0;
    desc.y = SCREEN_TILES_Y;
    desc.graphic = sWindowGraphicSub;
    desc.graphicX = 32;
    desc.graphicY = 0;
    desc.width = SCREEN_TILES_X;
    desc.height = SCREEN_TILES_Y;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    sWindowSub = Window_Open(&desc);
}

/* 0x0204783C Command 261 colors_cycle_main: some colours go round from now on; the arguments are those of PaletteCycle_StartMain */
void ScriptCmd_ColorsCycleMain(ScriptThread *thread)
{
    s16 first = Script_NextValue(thread);
    s16 count = Script_NextValue(thread);
    s16 interval = Script_NextValue(thread);
    s16 places = Script_NextValue(thread);
    s16 turns = Script_NextValue(thread);

    if (sColorCycleMain != NO_HANDLE) {
        PaletteEffect_EndMain(sColorCycleMain);
    }
    sColorCycleMain = PaletteCycle_StartMain(first, count, interval, places, turns);
}

/* 0x020478C4 Command 262 colors_cycle_sub */
void ScriptCmd_ColorsCycleSub(ScriptThread *thread)
{
    s16 first = Script_NextValue(thread);
    s16 count = Script_NextValue(thread);
    s16 interval = Script_NextValue(thread);
    s16 places = Script_NextValue(thread);
    s16 turns = Script_NextValue(thread);

    if (sColorCycleSub != NO_HANDLE) {
        PaletteEffect_EndSub(sColorCycleSub);
    }
    sColorCycleSub = PaletteCycle_StartSub(first, count, interval, places, turns);
}

/* 0x0204794C Command 263 colors_cycle_end_main */
void ScriptCmd_ColorsCycleEndMain(ScriptThread *thread)
{
    if (sColorCycleMain != NO_HANDLE) {
        PaletteEffect_EndMain(sColorCycleMain);
    }
    sColorCycleMain = NO_HANDLE;
}

/* 0x0204797C Command 264 colors_cycle_end_sub */
void ScriptCmd_ColorsCycleEndSub(ScriptThread *thread)
{
    if (sColorCycleSub != NO_HANDLE) {
        PaletteEffect_EndSub(sColorCycleSub);
    }
    sColorCycleSub = NO_HANDLE;
}

/* 0x020479AC Goes on at another place of the script file, with no way back */
void Script_GoTo(ScriptThread *thread, s32 script)
{
    thread->pc = SCRIPT_AT(script);
}

/* ---- commands: menus in place of the map, name entry ---- */

/* 0x020479C4 Command 279 scene: runs one of the menus of sSceneStarts in place of the map */
void ScriptCmd_Scene(ScriptThread *thread)
{
    s16 kind = Script_NextValue(thread);
    SceneTask *task = Task_Create(ScriptTask_Scene, 0x107);
    task->state = 0;
    task->wait = 0;
    task->kind = kind;
    Script_Yield(thread);
}

/* The menus for ScriptTask_Scene: start and "is it over" */
extern void (*sSceneStarts[6])(void);
extern s32 (*sSceneIsOver[6])(void);

/* 0x02047A04 Fades out, saves and ends the map, runs the menu, brings the map back; with FLAG_SCENE_STAYS_DARK the screens stay dark */
void ScriptTask_Scene(void)
{
    SceneTask *task = Task_GetCurrent();

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case 0:
        Screen_FadeOutMain(0, 0, FADE_STEP);
        Screen_FadeOutSub(0, 0, FADE_STEP);
        task->wait = 32;
        task->state++;
        break;
    case 1:
        Map_Save();
        Character_SaveAll();
        task->state++;
        break;
    case 2:
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_RemoveAllMain();
        Character_RemoveAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        task->state++;
        break;
    case 3:
        sSceneStarts[task->kind]();
        task->state = STATE_RUNS;
        break;
    case STATE_RUNS:
        if (sSceneIsOver[task->kind]() == 0) {
            return;
        }
        Palette_LockMain();
        Palette_LockSub();
        task->state = STATE_ENDS;
        break;
    case STATE_ENDS:
        Script_LoadOverlays();
        task->state++;
        break;
    case STATE_ENDS + 1:
        Screen_SetMode(1);
        Screen_SetMode(2);
        Map_Restore();
        if (Flag_Test(FLAG_SCENE_STAYS_DARK) == 0) {
            Screen_FadeInMain(0, 0, FADE_STEP);
            Screen_FadeInSub(0, 0, FADE_STEP);
        } else {
            Palette_ClearMain();
            Palette_ClearSub();
        }
        task->wait = 32;
        task->state++;
        break;
    case STATE_ENDS + 2:
        Map_StartColorsSub();
        Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MAP_BACK);
        Task_End(task);
        break;
    }
}

/* 0x02047BFC Command 283 nop_283: does nothing */
void ScriptCmd_Nop283(ScriptThread *thread)
{
}

/* 0x02047C00 Command 284 goto_unless_reset: goes on when the game was started again by reset_game and not switched on */
void ScriptCmd_GotoUnlessReset(ScriptThread *thread)
{
    if (Game_GetResetParameter() != 0) {
        thread->pc += 1;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02047C2C Command 288 enter_player_name: sets up the name entry and asks for its menu */
void ScriptCmd_EnterPlayerName(ScriptThread *thread)
{
    NameEntry_SetUp(NAME_ENTRY_PLAYER, NAME_ENTRY_FROM_SCRIPT, 5, gSaveData.name);
    NameEntry_UseSubScreen();
    NameEntry_SetPalettes(8, 0);
    Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
    Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_NAME_ENTRY);
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02047C94 Command 289 enter_farm_name: for the farm SCRIPT_VAR_FARM */
void ScriptCmd_EnterFarmName(ScriptThread *thread)
{
    ScriptTask *task = Script_GetTask();

    Farm_GetName(Farm_Get(Script_GetVar(SCRIPT_VAR_FARM)));     /* the result is not used: the entry begins empty */
    memset(task->text, 0xffff, 32);
    NameEntry_SetUp(NAME_ENTRY_FARM, NAME_ENTRY_FROM_SCRIPT, 8, task->text);
    NameEntry_UseSubScreen();
    NameEntry_SetPalettes(8, 0);
    Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
    Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_NAME_ENTRY);
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02047D28 Command 290 enter_secret_code */
void ScriptCmd_EnterSecretCode(ScriptThread *thread)
{
    NameEntry_SetUp(NAME_ENTRY_SECRET_CODE, NAME_ENTRY_FROM_SCRIPT, 8, 0);
    NameEntry_UseSubScreen();
    NameEntry_SetPalettes(8, 0);
    Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
    Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_NAME_ENTRY);
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02047D8C Command 295 enter_digimon_name: for the Digimon that digimon_new gave */
void ScriptCmd_EnterDigimonName(ScriptThread *thread)
{
    DigimonData *digimon = Digimon_Find(NameEntry_GetDigimonId());
    NameEntry_SetUp(NAME_ENTRY_DIGIMON, NAME_ENTRY_FROM_SCRIPT, 8, digimon->name);
    NameEntry_UseSubScreen();
    NameEntry_SetPalettes(8, 0);
    Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
    Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_NAME_ENTRY);
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02047DF8 Command 291 name_entry: runs the name entry as the last enter_... has set it up */
void ScriptCmd_NameEntry(ScriptThread *thread)
{
    MenuTask *task = Task_Create(NameEntry_OuterTask, 0x118);
    task->state = 0;
    task->wait = 0;
}

/* ---- commands: pictures in the backgrounds ---- */

/* 0x02047E1C Command 299 image_load_main: loads a picture into a background, unseen until image_show */
void ScriptCmd_ImageLoadMain(ScriptThread *thread)
{
    BgLoad load;
    BgGraphics graphics;
    s16 image = Script_NextValue(thread);
    s16 bg = Script_NextValue(thread);
    s16 palette = Script_NextValue(thread);

    Palette_LockMain();
    Background_LoadForFrame(image, &graphics);
    load.firstTile = NEW_TILES;
    load.bg = bg;
    load.palette = palette;
    load.paletteCount = Palette_GetSize(graphics.paletteFile, graphics.palette) / 16;
    load.x = 0;
    load.y = 0;
    load.w = 32;
    load.h = 32;
    load.srcX = 0;
    load.srcY = 0;
    load.colors = graphics.palette;
    load.chars = graphics.chars;
    load.screen = graphics.screen;
    Background_LoadPictureMain(&load);
    thread->imageTiles[bg] = load.firstTile;
    thread->imagePalettes[bg] = palette;
    thread->imagePaletteCounts[bg] = load.paletteCount;
}

/* 0x02047EE0 Command 300 image_load_sub */
void ScriptCmd_ImageLoadSub(ScriptThread *thread)
{
    BgLoad load;
    BgGraphics graphics;
    s16 image = Script_NextValue(thread);
    s16 bg = Script_NextValue(thread);
    s16 palette = Script_NextValue(thread);

    Palette_LockSub();
    Background_LoadForFrame(image, &graphics);
    load.firstTile = NEW_TILES;
    load.bg = bg;
    load.palette = palette;
    load.paletteCount = Palette_GetSize(graphics.paletteFile, graphics.palette) / 16;
    load.x = 0;
    load.y = 0;
    load.w = 32;
    load.h = 32;
    load.srcX = 0;
    load.srcY = 0;
    load.colors = graphics.palette;
    load.chars = graphics.chars;
    load.screen = graphics.screen;
    Background_LoadPictureSub(&load);
    thread->imageTiles[bg] = load.firstTile;
    thread->imagePalettes[bg] = palette;
    thread->imagePaletteCounts[bg] = load.paletteCount;
}

/* 0x02047FA4 Command 301 image_show_main: IMAGE_HOW_; waits until the picture is there */
void ScriptCmd_ImageShowMain(ScriptThread *thread)
{
    s16 how = Script_NextValue(thread);
    s16 bg = Script_NextValue(thread);
    ImageTask *task = Task_Create(ScriptTask_ShowImageMain, 0x127);

    if (how == IMAGE_HOW_BLACK) {
        task->state = IMAGE_STATE_BLACK;
    }
    if (how == IMAGE_HOW_WHITE) {
        task->state = IMAGE_STATE_WHITE;
    }
    if (how == IMAGE_HOW_WHITE_FAST) {
        task->state = IMAGE_STATE_WHITE_FAST;
    }
    if (how == IMAGE_HOW_WHITE_FASTEST) {
        task->state = IMAGE_STATE_WHITE_FASTEST;
    }
    if (how == IMAGE_HOW_AT_ONCE) {
        task->state = IMAGE_STATE_AT_ONCE;
    }
    task->bg = bg;
    task->tiles = thread->imageTiles[bg];
    task->palette = thread->imagePalettes[bg];
    task->paletteCount = thread->imagePaletteCounts[bg];
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02048058 Command 302 image_show_sub */
void ScriptCmd_ImageShowSub(ScriptThread *thread)
{
    s16 how = Script_NextValue(thread);
    s16 bg = Script_NextValue(thread);
    ImageTask *task = Task_Create(ScriptTask_ShowImageSub, 0x127);

    if (how == IMAGE_HOW_BLACK) {
        task->state = IMAGE_STATE_BLACK;
    }
    if (how == IMAGE_HOW_WHITE) {
        task->state = IMAGE_STATE_WHITE;
    }
    if (how == IMAGE_HOW_WHITE_FAST) {
        task->state = IMAGE_STATE_WHITE_FAST;
    }
    if (how == IMAGE_HOW_WHITE_FASTEST) {
        task->state = IMAGE_STATE_WHITE_FASTEST;
    }
    if (how == IMAGE_HOW_AT_ONCE) {
        task->state = IMAGE_STATE_AT_ONCE;
    }
    task->bg = bg;
    task->tiles = thread->imageTiles[bg];
    task->palette = thread->imagePalettes[bg];
    task->paletteCount = thread->imagePaletteCounts[bg];
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x0204810C Fades the palettes of the picture in; then the thread goes on */
void ScriptTask_ShowImageMain(void)
{
    ImageTask *task = Task_GetCurrent();

    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case IMAGE_STATE_BLACK:
        task->fade = Palette_FadeInMain(task->palette * 16, task->paletteCount * 16, 0, 1, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE:
        task->fade = Palette_FadeInMain(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 1, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE_FAST:
        task->fade = Palette_FadeInMain(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 0, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE_FASTEST:
        task->fade = Palette_FadeInMain(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 0, 8);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WAIT:
        Palette_UnlockMain();
        task->state++;
        /* fall through */
    case IMAGE_STATE_WAIT + 1:
        if (Palette_IsFadingMain(task->fade) != 1) {
            task->state = STATE_ENDS;
        }
        break;
    case IMAGE_STATE_AT_ONCE:
        Palette_UnlockMain();
        task->state = STATE_ENDS;
        break;
    case STATE_ENDS:
        Script_Wake(task->thread);
        Task_End(task);
        break;
    }
}

/* 0x02048300 The same for the sub screen */
void ScriptTask_ShowImageSub(void)
{
    ImageTask *task = Task_GetCurrent();

    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case IMAGE_STATE_BLACK:
        task->fade = Palette_FadeInSub(task->palette * 16, task->paletteCount * 16, 0, 1, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE:
        task->fade = Palette_FadeInSub(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 1, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE_FAST:
        task->fade = Palette_FadeInSub(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 0, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE_FASTEST:
        task->fade = Palette_FadeInSub(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 0, 8);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WAIT:
        Palette_UnlockSub();
        task->state++;
        /* fall through */
    case IMAGE_STATE_WAIT + 1:
        if (Palette_IsFadingSub(task->fade) != 1) {
            task->state = STATE_ENDS;
        }
        break;
    case IMAGE_STATE_AT_ONCE:
        Palette_UnlockSub();
        task->state = STATE_ENDS;
        break;
    case STATE_ENDS:
        Script_Wake(task->thread);
        Task_End(task);
        break;
    }
}

/* 0x020484F4 Command 303 image_hide_main: IMAGE_HOW_; waits until the picture is gone and gives its tiles back */
void ScriptCmd_ImageHideMain(ScriptThread *thread)
{
    s16 how = Script_NextValue(thread);
    s16 bg = Script_NextValue(thread);
    ImageTask *task = Task_Create(ScriptTask_HideImageMain, 0x127);

    if (how == IMAGE_HOW_BLACK) {
        task->state = IMAGE_STATE_BLACK;
    }
    if (how == IMAGE_HOW_WHITE) {
        task->state = IMAGE_STATE_WHITE;
    }
    if (how == IMAGE_HOW_WHITE_FAST) {
        task->state = IMAGE_STATE_WHITE_FAST;
    }
    if (how == IMAGE_HOW_WHITE_FASTEST) {
        task->state = IMAGE_STATE_WHITE_FASTEST;
    }
    if (how == IMAGE_HOW_AT_ONCE) {
        task->state = IMAGE_STATE_AT_ONCE;
    }
    task->bg = bg;
    task->tiles = thread->imageTiles[bg];
    task->palette = thread->imagePalettes[bg];
    task->paletteCount = thread->imagePaletteCounts[bg];
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x020485A8 Command 304 image_hide_sub */
void ScriptCmd_ImageHideSub(ScriptThread *thread)
{
    s16 how = Script_NextValue(thread);
    s16 bg = Script_NextValue(thread);
    ImageTask *task = Task_Create(ScriptTask_HideImageSub, 0x127);

    if (how == IMAGE_HOW_BLACK) {
        task->state = IMAGE_STATE_BLACK;
    }
    if (how == IMAGE_HOW_WHITE) {
        task->state = IMAGE_STATE_WHITE;
    }
    if (how == IMAGE_HOW_WHITE_FAST) {
        task->state = IMAGE_STATE_WHITE_FAST;
    }
    if (how == IMAGE_HOW_WHITE_FASTEST) {
        task->state = IMAGE_STATE_WHITE_FASTEST;
    }
    if (how == IMAGE_HOW_AT_ONCE) {
        task->state = IMAGE_STATE_AT_ONCE;
    }
    task->bg = bg;
    task->tiles = thread->imageTiles[bg];
    task->palette = thread->imagePalettes[bg];
    task->paletteCount = thread->imagePaletteCounts[bg];
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x0204865C Fades the palettes of the picture out and frees its tiles; then the thread goes on */
void ScriptTask_HideImageMain(void)
{
    ImageTask *task = Task_GetCurrent();

    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case IMAGE_STATE_BLACK:
        task->fade = Palette_FadeOutMain(task->palette * 16, task->paletteCount * 16, 0, 1, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE:
        task->fade = Palette_FadeOutMain(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 1, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE_FAST:
        task->fade = Palette_FadeOutMain(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 0, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE_FASTEST:
        task->fade = Palette_FadeOutMain(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 0, 8);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WAIT:
        if (Palette_IsFadingMain(task->fade) != 1) {
            task->state = STATE_ENDS;
        }
        break;
    case IMAGE_STATE_AT_ONCE:
        task->state = STATE_ENDS;
        break;
    case STATE_ENDS:
        Video_FreeTilesMain(task->bg, task->tiles);
        Script_Wake(task->thread);
        Task_End(task);
        break;
    }
}

/* 0x0204882C The same for the sub screen */
void ScriptTask_HideImageSub(void)
{
    ImageTask *task = Task_GetCurrent();

    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case IMAGE_STATE_BLACK:
        task->fade = Palette_FadeOutSub(task->palette * 16, task->paletteCount * 16, 0, 1, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE:
        task->fade = Palette_FadeOutSub(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 1, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE_FAST:
        task->fade = Palette_FadeOutSub(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 0, 1);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WHITE_FASTEST:
        task->fade = Palette_FadeOutSub(task->palette * 16, task->paletteCount * 16, COLOR_WHITE, 0, 8);
        task->state = IMAGE_STATE_WAIT;
        break;
    case IMAGE_STATE_WAIT:
        if (Palette_IsFadingSub(task->fade) != 1) {
            task->state = STATE_ENDS;
        }
        break;
    case IMAGE_STATE_AT_ONCE:
        task->state = STATE_ENDS;
        break;
    case STATE_ENDS:
        Video_FreeTilesSub(task->bg, task->tiles);
        Script_Wake(task->thread);
        Task_End(task);
        break;
    }
}

/* 0x020489FC Command 305 bg_place_main: scrolls a background to x, y */
void ScriptCmd_BgPlaceMain(ScriptThread *thread)
{
    s16 bg = Script_NextValue(thread);
    s16 x = Script_NextValue(thread);
    s16 y = Script_NextValue(thread);
    Background_SetScrollMain(bg, x, y);
}

/* 0x02048A34 Command 306 bg_place_sub */
void ScriptCmd_BgPlaceSub(ScriptThread *thread)
{
    s16 bg = Script_NextValue(thread);
    s16 x = Script_NextValue(thread);
    s16 y = Script_NextValue(thread);
    Background_SetScrollSub(bg, x, y);
}

/* 0x02048A6C Command 307 bg_place_by_main */
void ScriptCmd_BgPlaceByMain(ScriptThread *thread)
{
    s16 x;
    s16 y;
    s16 bg = Script_NextValue(thread);
    s16 dx = Script_NextValue(thread);
    s16 dy = Script_NextValue(thread);
    Background_GetScrollMain(bg, &x, &y);
    Background_SetScrollMain(bg, x + dx, y + dy);
}

/* 0x02048AD8 Command 308 bg_place_by_sub */
void ScriptCmd_BgPlaceBySub(ScriptThread *thread)
{
    s16 x;
    s16 y;
    s16 bg = Script_NextValue(thread);
    s16 dx = Script_NextValue(thread);
    s16 dy = Script_NextValue(thread);
    Background_GetScrollSub(bg, &x, &y);
    Background_SetScrollSub(bg, x + dx, y + dy);
}

/* 0x02048B44 Command 309 colors_from_main: some colours fade from one colour to their own. With a register for the number of the effect the
 * thread waits until it is over, with NO_REG it does not */
void ScriptCmd_ColorsFromMain(ScriptThread *thread)
{
    s16 first = Script_NextValue(thread);
    s16 count = Script_NextValue(thread);
    s16 color = Script_NextValue(thread);
    s16 interval = Script_NextValue(thread);
    s16 step = Script_NextValue(thread);
    s16 reg = Script_NextValue(thread);
    s16 effect = Palette_FadeInMain(first, count, color, interval, step);
    if (reg != NO_REG) {
        thread->regs[reg] = effect;
        Script_Wait(thread->index, interval * 32 / step + 1);
    }
    Script_Yield(thread);
}

/* 0x02048BF8 Command 310 colors_from_sub. The other three let the frame end in every case, this one only with a register */
void ScriptCmd_ColorsFromSub(ScriptThread *thread)
{
    s16 first = Script_NextValue(thread);
    s16 count = Script_NextValue(thread);
    s16 color = Script_NextValue(thread);
    s16 interval = Script_NextValue(thread);
    s16 step = Script_NextValue(thread);
    s16 reg = Script_NextValue(thread);
    s16 effect = Palette_FadeInSub(first, count, color, interval, step);
    if (reg != NO_REG) {
        thread->regs[reg] = effect;
        Script_Wait(thread->index, interval * 32 / step + 1);
        Script_Yield(thread);
    }
}

/* 0x02048CAC Command 311 colors_part_to_main: some colours fade to one colour */
void ScriptCmd_ColorsPartToMain(ScriptThread *thread)
{
    s16 first = Script_NextValue(thread);
    s16 count = Script_NextValue(thread);
    s16 color = Script_NextValue(thread);
    s16 interval = Script_NextValue(thread);
    s16 step = Script_NextValue(thread);
    s16 reg = Script_NextValue(thread);
    s16 effect = Palette_FadeOutMain(first, count, color, interval, step);
    if (reg != NO_REG) {
        thread->regs[reg] = effect;
        Script_Wait(thread->index, interval * 32 / step + 1);
    }
    Script_Yield(thread);
}

/* 0x02048D60 Command 312 colors_part_to_sub */
void ScriptCmd_ColorsPartToSub(ScriptThread *thread)
{
    s16 first = Script_NextValue(thread);
    s16 count = Script_NextValue(thread);
    s16 color = Script_NextValue(thread);
    s16 interval = Script_NextValue(thread);
    s16 step = Script_NextValue(thread);
    s16 reg = Script_NextValue(thread);
    s16 effect = Palette_FadeOutSub(first, count, color, interval, step);
    if (reg != NO_REG) {
        thread->regs[reg] = effect;
        Script_Wait(thread->index, interval * 32 / step + 1);
    }
    Script_Yield(thread);
}

/* ---- commands: more tests, other threads, scenes ---- */

/* 0x02048E14 Command 314 goto_unless_keys_or_touch: goes on when one of the keys is pressed or the pen taps the sprite of the thread on the
 * sub screen */
void ScriptCmd_GotoUnlessKeysOrTouch(ScriptThread *thread)
{
    u16 keys = Keys_Pressed();
    if ((keys & Script_GetValue(thread, (s16)thread->pc[1])) != 0
        || (thread->spriteSub != NO_SPRITE && Sprite_IsTapped(thread->spriteSub) == 1)) {
        thread->pc += 2;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02048E80 Command 315 species_count_add: adds to the scan data of a species, in percent, and puts it into the gallery */
void ScriptCmd_SpeciesCountAdd(ScriptThread *thread)
{
    s16 species = Script_NextValue(thread);
    s16 add = Script_NextValue(thread);
    ScanData_Add(species, add);
    Species_Register(species);
}

/* 0x02048EB0 Command 323 digimon_friendship_add: adds to the friendship of the Digimon that digimon_new gave last,
 * or that another screen has remembered with NameEntry_SetDigimonId */
void ScriptCmd_DigimonFriendshipAdd(ScriptThread *thread)
{
    s16 add = Script_NextValue(thread);
    Digimon_AddFriendship(NameEntry_GetDigimonId(), add);
}

/* 0x02048ECC Command 316 goto_unless_stage_count: goes on when the player has at least so many Digimon of a stage (STAGE_) */
void ScriptCmd_GotoUnlessStageCount(ScriptThread *thread)
{
    s16 stage = Script_GetValue(thread, (s16)thread->pc[1]);
    s16 wanted = Script_GetValue(thread, (s16)thread->pc[2]);
    s16 count = Digimon_CountStage(stage);
    if (wanted <= count) {
        thread->pc += 3;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02048F24 Command 317 goto_unless_party_species: goes on when a Digimon of this species is in the party */
void ScriptCmd_GotoUnlessPartySpecies(ScriptThread *thread)
{
    s16 species = Script_GetValue(thread, (s16)thread->pc[1]);
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++) {
        s32 id = Party_GetId(i);
        if (id != 0) {
            DigimonData *digimon = Digimon_Find(id);
            if (digimon->species == species) {
                thread->pc += 2;
                return;
            }
        }
    }
    thread->pc += thread->pc[0];
}

/* 0x02048F90 Command 318 goto_unless_touch: goes on when the pen taps into a rectangle */
void ScriptCmd_GotoUnlessTouch(ScriptThread *thread)
{
    s16 left = Script_GetValue(thread, (s16)thread->pc[1]);
    s16 top = Script_GetValue(thread, (s16)thread->pc[2]);
    s16 width = Script_GetValue(thread, (s16)thread->pc[3]);
    s16 height = Script_GetValue(thread, (s16)thread->pc[4]);
    s16 x = Touch_GetX();
    s16 y = Touch_GetY();
    if (Touch_IsTapped() == 1 && x >= left && x < left + width && y >= top && y < top + height) {
        thread->pc += 5;
    } else {
        thread->pc += thread->pc[0];
    }
}

/* 0x02049054 Command 319 sleep: waits until another thread or a task wakes this one */
void ScriptCmd_Sleep(ScriptThread *thread)
{
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* 0x02049074 Command 320 parent_go: wakes the parent */
void ScriptCmd_ParentGo(ScriptThread *thread)
{
    if (thread->parent != NO_THREAD) {
        Script_Wake(thread->parent);
    }
}

/* 0x0204908C Command 321 stage: runs one of the wireless screens of sStageStarts, from FIRST_STAGE on; the scripts stop */
void ScriptCmd_Stage(ScriptThread *thread)
{
    s16 kind = Script_NextValue(thread);
    StageTask *task = Task_Create(ScriptTask_Stage, 0x107);
    task->state = 0;
    task->wait = 0;
    task->kind = kind - FIRST_STAGE;
    task->thread = thread->index;
    Script_Sleep(thread->index);
    Script_Yield(thread);
}

/* The screens for ScriptTask_Stage: start and "is it over"; without the second one the task waits for ever */
extern void (*sStageStarts[5])(void);
extern u8 (*sStageIsOver[5])(void);

/* 0x020490E4 Runs the screen, then the scripts go on */
void ScriptTask_Stage(void)
{
    StageTask *task = Task_GetCurrent();

    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case 0:
        Overlay_Load(OVERLAY_OV12);
        Script_Stop();
        sStageStarts[task->kind]();
        if (sStageIsOver[task->kind] == 0) {
            task->state = STATE_NEVER_ENDS;
        } else {
            task->state = STATE_RUNS;
        }
        break;
    case STATE_RUNS:
        if (sStageIsOver[task->kind]() != 0) {
            task->state = STATE_ENDS;
        }
        break;
    case STATE_NEVER_ENDS:
        break;
    case STATE_ENDS:
        Script_LoadOverlays();
        task->wait = 32;
        task->state++;
        break;
    case STATE_ENDS + 1:
        Script_Resume();
        Script_Wake(task->thread);
        Task_End(task);
        break;
    }
}

/* 0x020491F4 Command 322 reset_game: starts the game again; goto_unless_reset can ask for the parameter */
void ScriptCmd_ResetGame(ScriptThread *thread)
{
    Game_Reset(Script_NextWord(thread));
    Script_Yield(thread);
}

/* 0x02049210 Command 331 map_load_main: loads the map with this number for the main screen, after the logo screen is gone */
void ScriptCmd_MapLoadMain(ScriptThread *thread)
{
    ScriptTask *task;
    PlaceData *place;
    u16 map;

    ScriptCmd_LogoScreenClose(thread);
    task = Script_GetTask();
    if (task->logoScreen != LOGO_SCREEN_NONE) {
        return;
    }
    map = Script_NextValue(thread);
    place = Place_GetData(map);
    Map_StartMain();
    Character_StartMain();
    MapSprite_StartMain();
    Map_LoadMain(map, 0, 0);
    gMapScrollMain.backColor = gMapBackColors[place->backColor - 1];
    Palette_LoadMain(COLORS_BG | PALETTE_KEEP_FIRST_COLOR, 1, &gMapScrollMain.backColor);
    Palette_LockMain();
}

/* 0x020492A4 Command 332 map_load_sub: loads the map in which the player will walk, unless it comes out of the save data; sets the
 * random enemies, background and music of its battles and forgets all scripts of areas and characters. With FLAG_NO_GATE_DISK the
 * inventory refuses the gate disk; an item that closes the main menu sets FLAG_CLOSE_MAIN_MENU */
void ScriptCmd_MapLoadSub(ScriptThread *thread)
{
    s32 i;
    u16 map = Script_NextValue(thread);
    PlaceData *place = Place_GetData(map);

    if (Flag_Test(FLAG_MAP_RESTORED) == 0) {
        Map_StartSub();
        Character_StartSub();
        MapSprite_StartSub();
        Map_LoadSub(map, 0, 0);
    }
    gMapScrollSub.backColor = gMapBackColors[place->backColor - 1];
    Palette_LoadSub(COLORS_BG | PALETTE_KEEP_FIRST_COLOR, 1, &gMapScrollSub.backColor);
    Palette_LockSub();
    if (place->encounterTable != NO_ENCOUNTER_TABLE) {
        Map_SetEncounterTableSub(place->encounterTable);
        Map_SetBattleBackground(place->battleBackground);
        Map_SetBattleMusic(place->battleMusic);
    }
    Flag_Clear(FLAG_NO_ENCOUNTERS);
    Flag_Clear(FLAG_CLOSE_MAIN_MENU);
    if (map < FIRST_MAP_WITH_GATE_DISK) {
        Flag_Set(FLAG_NO_GATE_DISK);
    } else {
        Flag_Clear(FLAG_NO_GATE_DISK);
    }
    Flag_Set(FLAG_PLAYER_STOPPED);
    Script_SetVar(SCRIPT_VAR_TOUCHED, -1);
    for (i = 0; i < MAX_AREAS; i++) {
        sAreaScripts[i] = 0;
    }
    for (i = 0; i < MAX_CHARACTERS; i++) {
        sCharacterScripts[i] = 0;
    }
}

/* 0x020493E4 Command 333 call_switch: calls the script that stands beside the value, or the default; up to MAX_CASES values */
void ScriptCmd_CallSwitch(ScriptThread *thread)
{
    s16 values[MAX_CASES];
    s32 scripts[MAX_CASES];
    s16 value;
    s32 script;
    s32 i;
    s16 count;

    count = Script_NextValue(thread);
    value = Script_NextValue(thread);
    script = Script_NextWord(thread);
    for (i = 0; i < count; i++) {
        values[i] = Script_NextValue(thread);
        scripts[i] = Script_NextWord(thread);
    }
    for (i = 0; i < count; i++) {
        if (value == values[i]) {
            script = scripts[i];
            break;
        }
    }
    Script_Call(thread, script);
}

/* 0x02049494 Command 334 goto_switch: the same, but goes on there without a way back */
void ScriptCmd_GotoSwitch(ScriptThread *thread)
{
    s16 values[MAX_CASES];
    s32 scripts[MAX_CASES];
    s16 value;
    s32 script;
    s32 i;
    s16 count;

    count = Script_NextValue(thread);
    value = Script_NextValue(thread);
    script = Script_NextWord(thread);
    for (i = 0; i < count; i++) {
        values[i] = Script_NextValue(thread);
        scripts[i] = Script_NextWord(thread);
    }
    for (i = 0; i < count; i++) {
        if (value == values[i]) {
            script = scripts[i];
            break;
        }
    }
    thread->pc = SCRIPT_AT(script);
}

/* 0x0204954C Command 339 choose_destination: shows the map of destinations in place of the map, with the destination of the quest that
 * runs. The answer goes to SCRIPT_VAR_DESTINATION */
void ScriptCmd_ChooseDestination(ScriptThread *thread)
{
    ScriptTask *scripts = Script_GetTask();
    SceneTask *task;
    struct Quest *quest;

    scripts->lastPlaceName = -1;
    task = Task_Create(ScriptTask_ChooseDestination, 0x107);
    task->state = 0;
    task->wait = 0;
    quest = Quest_GetRunningRecord();
    if (quest == 0 || quest->destination == NO_DESTINATION || Flag_Test(quest->flagStep1) == 0) {
        task->kind = NO_DESTINATION;
    } else {
        task->kind = quest->destination;
    }
    Script_SetVar(SCRIPT_VAR_DESTINATION, NO_DESTINATION);
    Script_Yield(thread);
}

/* 0x020495D8 Fades out, ends the map and lets the player choose. The map does not come back: the script goes on with another one */
void ScriptTask_ChooseDestination(void)
{
    SceneTask *task = Task_GetCurrent();
    s32 choice;

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case 0:
        Screen_FadeOutMain(0, 0, FADE_STEP);
        Screen_FadeOutSub(0, 0, FADE_STEP);
        task->wait = 32;
        task->state++;
        break;
    case 1:
        task->state++;
        break;
    case 2:
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        task->state++;
        break;
    case 3:
        Script_Stop();
        DestMap_Start(task->kind);
        task->state = STATE_RUNS;
        break;
    case STATE_RUNS:
        choice = DestMap_GetChoice();
        if (choice == ANSWER_WAITING) {
            return;
        }
        Script_SetVar(SCRIPT_VAR_DESTINATION, choice);
        task->state = STATE_ENDS;
        break;
    case STATE_ENDS:
        Script_LoadOverlays();
        task->state++;
        break;
    case STATE_ENDS + 1:
        reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;    /* the picture of the main engine on the upper screen */
        Screen_ClearMain();
        Screen_ClearSub();
        task->state++;
        break;
    case STATE_ENDS + 2:
        Script_Resume();
        Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MAP_BACK);
        Task_End(task);
        break;
    }
}

/* ---- reading the arguments of a command ---- */

/* 0x02049774 Goes on at another place of the script file and remembers this one for the command return, THREAD_CALLS deep */
void Script_Call(ScriptThread *thread, s32 script)
{
    s32 i;

    for (i = THREAD_CALLS - 1; i > 0; i--) {
        thread->stack[i] = thread->stack[i - 1];
    }
    thread->stack[0] = thread->pc;
    thread->pc = SCRIPT_AT(script);
}

/* 0x020497B0 What a halfword of a script stands for: VALUE_FIRST_REG to VALUE_LAST_REG = register of the thread, from there to
 * VALUE_LAST_VAR = variable of all scripts, else the number itself. ROM bug: the last one is behind the end of the 64 variables */
s16 Script_GetValue(ScriptThread *thread, s16 value)
{
    if (value <= (s16)VALUE_LAST_REG) {
        value = thread->regs[value - (s16)VALUE_FIRST_REG];
    } else if (value <= (s16)VALUE_LAST_VAR) {
        value = gScriptVars[value + SCRIPT_VAR_OFFSET];
    }
    return value;
}

/* 0x02049800 The same with the next halfword of the thread, which is stepped over */
s16 Script_NextValue(ScriptThread *thread)
{
    s16 value = thread->pc[0];
    if (value <= (s16)VALUE_LAST_REG) {
        value = thread->regs[value - (s16)VALUE_FIRST_REG];
    } else if (value <= (s16)VALUE_LAST_VAR) {
        value = gScriptVars[value + SCRIPT_VAR_OFFSET];
    }
    thread->pc += 1;
    return value;
}

/* 0x02049864 The word that begins i halfwords further on; it always stands for itself */
s32 Script_PeekWord(ScriptThread *thread, s32 i)
{
    return *(thread->pc + i) + (*(thread->pc + i + 1) << 16);
}

/* 0x02049880 The next word of the thread, which is stepped over: a place in the script file or a large number */
s32 Script_NextWord(ScriptThread *thread)
{
    s32 word = thread->pc[0] + (thread->pc[1] << 16);
    thread->pc += 2;
    return word;
}

/* ---- own data with values ---- */

/* The scenes of special_scene: 0 = nothing, 1 = title menu, 2 = all Digimon degenerate, 3 = choices of a new game */

/* 0x02118108 Do the scripts stop meanwhile? */
const s8 sSpecialSceneStops[4] = { 0, 0, 0, 1 };
/* 0x0211810C The overlay that has to be loaded first */
const s32 sSpecialSceneOverlays[4] = { OVERLAY_NONE, OVERLAY_OV17, OVERLAY_NONE, OVERLAY_OV17 };

/* 0x0211DA7C */
void (*sSpecialScenes[4])(void *thread) = {
    Script_DoNothing,
    TitleMenu_StartByScript,
    Digimon_DegenerateAll,
    PackChoice_StartByScript,
};

/* 0x0211DA8C The screens of the command stage, for the wireless connection: settings of Nintendo WFC, a friend is taken off the list, the
 * own friend code is shown, a screen of overlay 12, a friend code is entered */
void (*sStageStarts[5])(void) = {
    WifiSettings_Open,
    FriendMenu_StartRemove,
    FriendMenu_StartShowCode,
    FriendCodeTrade_Start,
    FriendMenu_StartAdd,
};

/* 0x0211DAA0 Are they over? The settings have no such function */
u8 (*sStageIsOver[5])(void) = {
    0,
    FriendMenu_IsRemoveDone,
    FriendMenu_IsShowCodeDone,
    FriendCodeTrade_IsOver,
    FriendMenu_IsAddDone,
};

/* 0x0211DAB4 The menus of the command scene, 3 to 5 */
void (*sSceneStarts[6])(void) = {
    0,
    0,
    0,
    CreditsScene_Start,
    QuestMenu_StartByScript,
    AccessCounter_StartByScript,
};

/* 0x0211DACC Are they over? */
s32 (*sSceneIsOver[6])(void) = {
    0,
    0,
    0,
    CreditsScene_IsOver,
    QuestMenu_IsOverForScript,
    AccessCounter_IsOverForScript,
};

/* 0x0211DAE4 The commands of the scripts by their number, ten in two rows; 32, 188 and 235 have none */
ScriptCommand sScriptCommands[385] = {
    /* 0 */
    ScriptCmd_GotoBack, ScriptCmd_GotoNextFrame, ScriptCmd_Call, ScriptCmd_Return, ScriptCmd_GotoScript,
    ScriptCmd_Wait, ScriptCmd_GotoUnlessFlag, ScriptCmd_Goto, ScriptCmd_SetRandom, ScriptCmd_FlagOn,
    /* 10 */
    ScriptCmd_FlagOff, ScriptCmd_ThreadBitOn, ScriptCmd_ThreadBitOff, ScriptCmd_GotoUnlessThreadBit, ScriptCmd_Music,
    ScriptCmd_Sound, ScriptCmd_RegInc, ScriptCmd_RegDec, ScriptCmd_RegAdd, ScriptCmd_RegNeg,
    /* 20 */
    ScriptCmd_RegSub, ScriptCmd_RegSet, ScriptCmd_GotoUnlessReg, ScriptCmd_GotoUnlessKeys, ScriptCmd_End,
    ScriptCmd_SpecialScene, ScriptCmd_AreaSetMain, ScriptCmd_AreaSetSub, ScriptCmd_CharNewMain, ScriptCmd_CharNewSub,
    /* 30 */
    ScriptCmd_CharSetMain, ScriptCmd_CharSetSub, 0, ScriptCmd_CallTouched, ScriptCmd_PlayerSetMain,
    ScriptCmd_PlayerSetSub, ScriptCmd_PartySetMain, ScriptCmd_PartySetSub, ScriptCmd_VarSet, ScriptCmd_WaitVar,
    /* 40 */
    ScriptCmd_VarAdd, ScriptCmd_VarSub, ScriptCmd_GotoUnlessVar, ScriptCmd_GotoUnlessVarAnd, ScriptCmd_GotoUnlessVarOr,
    ScriptCmd_GotoIfVar, ScriptCmd_MapEndMain, ScriptCmd_MapEndSub, ScriptCmd_GotoMap, ScriptCmd_AreasOffMain,
    /* 50 */
    ScriptCmd_AreasOffSub, ScriptCmd_CharWanderMain, ScriptCmd_CharWanderSub, ScriptCmd_CharWanderStopMain, ScriptCmd_CharWanderStopSub,
    ScriptCmd_CharWanderGoMain, ScriptCmd_CharWanderGoSub, ScriptCmd_CharWanderEndMain, ScriptCmd_CharWanderEndSub, ScriptCmd_CharWalkMain,
    /* 60 */
    ScriptCmd_CharWalkSub, ScriptCmd_WaitWalkMain, ScriptCmd_WaitWalkSub, ScriptCmd_CameraToCharMain, ScriptCmd_CameraToCharSub,
    ScriptCmd_CameraFreeMain, ScriptCmd_CameraFreeSub, ScriptCmd_PathBeginMain, ScriptCmd_PathBeginSub, ScriptCmd_WaitPathMain,
    /* 70 */
    ScriptCmd_WaitPathSub, ScriptCmd_PathEndMain, ScriptCmd_PathEndSub, ScriptCmd_PathWalkMain, ScriptCmd_PathWalkSub,
    ScriptCmd_PathWalkByMain, ScriptCmd_PathWalkBySub, ScriptCmd_PathWaitWalkMain, ScriptCmd_PathWaitWalkSub, ScriptCmd_PathWaitMain,
    /* 80 */
    ScriptCmd_PathWaitSub, ScriptCmd_PathSidesMain, ScriptCmd_PathSidesSub, ScriptCmd_PathTurnOnMain, ScriptCmd_PathTurnOnSub,
    ScriptCmd_PathTurnOffMain, ScriptCmd_PathTurnOffSub, ScriptCmd_PathDirMain, ScriptCmd_PathDirSub, ScriptCmd_PathAnimOnMain,
    /* 90 */
    ScriptCmd_PathAnimOnSub, ScriptCmd_PathAnimOffMain, ScriptCmd_PathAnimOffSub, ScriptCmd_PathFrameMain, ScriptCmd_PathFrameSub,
    ScriptCmd_CharTurnOnMain, ScriptCmd_CharTurnOnSub, ScriptCmd_CharTurnOffMain, ScriptCmd_CharTurnOffSub, ScriptCmd_CharDirMain,
    /* 100 */
    ScriptCmd_CharDirSub, ScriptCmd_CharAnimOnMain, ScriptCmd_CharAnimOnSub, ScriptCmd_CharAnimOffMain, ScriptCmd_CharAnimOffSub,
    ScriptCmd_CharFrameMain, ScriptCmd_CharFrameSub, ScriptCmd_CharActionOnMain, ScriptCmd_CharActionOnSub, ScriptCmd_CharActionOffMain,
    /* 110 */
    ScriptCmd_CharActionOffSub, ScriptCmd_CharShowMain, ScriptCmd_CharShowSub, ScriptCmd_CharHideMain, ScriptCmd_CharHideSub,
    ScriptCmd_CharSolidOnMain, ScriptCmd_CharSolidOnSub, ScriptCmd_CharSolidOffMain, ScriptCmd_CharSolidOffSub, ScriptCmd_CharWalkByMain,
    /* 120 */
    ScriptCmd_CharWalkBySub, ScriptCmd_CharWalkToCharMain, ScriptCmd_CharWalkToCharSub, ScriptCmd_CharRemoveMain, ScriptCmd_CharRemoveSub,
    ScriptCmd_BackColorMain, ScriptCmd_BackColorSub, ScriptCmd_CharMapPriorityMain, ScriptCmd_CharMapPrioritySub, ScriptCmd_CharOrderMain,
    /* 130 */
    ScriptCmd_CharOrderSub, ScriptCmd_RegRandom, ScriptCmd_PictureBox, ScriptCmd_CharIconMain, ScriptCmd_PictureBoxSide,
    ScriptCmd_Start, ScriptCmd_StartAddress, ScriptCmd_StartChild, ScriptCmd_StartChildAt, ScriptCmd_WaitChild,
    /* 140 */
    ScriptCmd_WaitThread, ScriptCmd_FadeInMain, ScriptCmd_FadeInSub, ScriptCmd_FadeOutMain, ScriptCmd_FadeOutSub,
    ScriptCmd_WaitFadeMain, ScriptCmd_WaitFadeSub, ScriptCmd_CharWalkToAreaMain, ScriptCmd_CharWalkToAreaSub, ScriptCmd_EncountersMain,
    /* 150 */
    ScriptCmd_EncountersSub, ScriptCmd_PathStopMain, ScriptCmd_PathStopSub, ScriptCmd_BoxOpenMain, ScriptCmd_BoxOpenSub,
    ScriptCmd_BoxCloseMain, ScriptCmd_BoxCloseSub, ScriptCmd_SayMain, ScriptCmd_SaySub, ScriptCmd_WaitKeys,
    /* 160 */
    ScriptCmd_ChildWait, ScriptCmd_ChildGo, ScriptCmd_ColorEffectsStopMain, ScriptCmd_ColorEffectsStopSub, ScriptCmd_ColorEffectsGoMain,
    ScriptCmd_ColorEffectsGoSub, ScriptCmd_GotoUnlessFlags, ScriptCmd_GotoUnlessAnyFlag, ScriptCmd_SpriteMain, ScriptCmd_SpriteSub,
    /* 170 */
    ScriptCmd_SpriteMove, ScriptCmd_SpriteMoveBy, ScriptCmd_SpriteRemove, ScriptCmd_SpritePath, ScriptCmd_SpriteAnim,
    ScriptCmd_WaitSpriteGone, ScriptCmd_SpriteForget, ScriptCmd_GotoIfReg, ScriptCmd_AskTwo, ScriptCmd_DigimonNew,
    /* 180 */
    ScriptCmd_ItemAdd, ScriptCmd_GotoUnlessItemFits, ScriptCmd_GotoUnlessItem, ScriptCmd_CharWalkNearCharMain, ScriptCmd_CharWalkNearCharSub,
    ScriptCmd_MainMenu, ScriptCmd_MenuBattle, ScriptCmd_MenuShop, 0, ScriptCmd_ControlOff,
    /* 190 */
    ScriptCmd_ControlOnMain, ScriptCmd_ControlOnSub, ScriptCmd_CharIconSub, ScriptCmd_CameraMoveMain, ScriptCmd_CameraMoveSub,
    ScriptCmd_CameraMoveByMain, ScriptCmd_CameraMoveBySub, ScriptCmd_WaitCameraMain, ScriptCmd_WaitCameraSub, ScriptCmd_FarmViewOpen,
    /* 200 */
    ScriptCmd_FarmViewClose, ScriptCmd_Nop201, ScriptCmd_Nop202, ScriptCmd_CharBlinkRedMain, ScriptCmd_CharBlinkRedSub,
    ScriptCmd_CharBlinkOffMain, ScriptCmd_CharBlinkOffSub, ScriptCmd_CharBlinkMain, ScriptCmd_CharBlinkSub, ScriptCmd_EndChild,
    /* 210 */
    ScriptCmd_FarmPc, ScriptCmd_MenuFarmPc, ScriptCmd_Battle, ScriptCmd_GotoUnlessBattleWon, ScriptCmd_GotoUnlessBattleLost,
    ScriptCmd_BattleFlags, ScriptCmd_BattleBackground, ScriptCmd_BattleMusic, ScriptCmd_BattleEnemies, ScriptCmd_PartyHeal,
    /* 220 */
    ScriptCmd_MusicKeep, ScriptCmd_MusicBack, ScriptCmd_DigimonSayMain, ScriptCmd_DigimonSaySub, ScriptCmd_RegCharPlaceMain,
    ScriptCmd_RegCharPlaceSub, ScriptCmd_DigimonBoxOpenMain, ScriptCmd_DigimonBoxOpenSub, ScriptCmd_MapColorsGoMain, ScriptCmd_MapColorsGoSub,
    /* 230 */
    ScriptCmd_WaitFlag, ScriptCmd_Nop231, ScriptCmd_MapRestart, ScriptCmd_MapBegin, ScriptCmd_LoadGame,
    0, ScriptCmd_PartySaySub, ScriptCmd_BoxOpenNowSub, ScriptCmd_GotoScriptIfFlag, ScriptCmd_AskDigimon,
    /* 240 */
    ScriptCmd_GotoUnlessTamerRank, ScriptCmd_ItemRemove, ScriptCmd_TamerPointsAdd, ScriptCmd_TamerRankUp, ScriptCmd_MoneyAdd,
    ScriptCmd_RegDigimonWhere, ScriptCmd_AskNotice, ScriptCmd_AskNoticeClose, ScriptCmd_AreaForgetMain, ScriptCmd_AreaForgetSub,
    /* 250 */
    ScriptCmd_FarmTraining, ScriptCmd_CharShadowOnMain, ScriptCmd_CharShadowOnSub, ScriptCmd_CharShadowOffMain, ScriptCmd_CharShadowOffSub,
    ScriptCmd_WindowShowMain, ScriptCmd_WindowShowSub, ScriptCmd_WindowHideMain, ScriptCmd_WindowHideSub, ScriptCmd_WindowLoadMain,
    /* 260 */
    ScriptCmd_WindowLoadSub, ScriptCmd_ColorsCycleMain, ScriptCmd_ColorsCycleSub, ScriptCmd_ColorsCycleEndMain, ScriptCmd_ColorsCycleEndSub,
    ScriptCmd_Shop, ScriptCmd_NoticeOpen, ScriptCmd_NoticeClose, ScriptCmd_NoticeText, ScriptCmd_MapTaskEndMain,
    /* 270 */
    ScriptCmd_MapTaskEndSub, ScriptCmd_ScreensClear, ScriptCmd_Menu4, ScriptCmd_TradeScreen, ScriptCmd_GotoScriptIfEqual,
    ScriptCmd_PictureBrighterMain, ScriptCmd_PictureBrighterSub, ScriptCmd_PictureDarkerMain, ScriptCmd_PictureDarkerSub, ScriptCmd_Scene,
    /* 280 */
    ScriptCmd_MenuLinkBattle, ScriptCmd_LinkBattle, ScriptCmd_Nop282, ScriptCmd_Nop283, ScriptCmd_GotoUnlessReset,
    ScriptCmd_ThreadGoto, ScriptCmd_PartyToPlayerMain, ScriptCmd_PartyToPlayerSub, ScriptCmd_EnterPlayerName, ScriptCmd_EnterFarmName,
    /* 290 */
    ScriptCmd_EnterSecretCode, ScriptCmd_NameEntry, ScriptCmd_ColorsToMain, ScriptCmd_ColorsToSub, ScriptCmd_FarmNew,
    ScriptCmd_EnterDigimonName, ScriptCmd_CharPriorityMain, ScriptCmd_CharPrioritySub, ScriptCmd_RandomToReg, ScriptCmd_ImageLoadMain,
    /* 300 */
    ScriptCmd_ImageLoadSub, ScriptCmd_ImageShowMain, ScriptCmd_ImageShowSub, ScriptCmd_ImageHideMain, ScriptCmd_ImageHideSub,
    ScriptCmd_BgPlaceMain, ScriptCmd_BgPlaceSub, ScriptCmd_BgPlaceByMain, ScriptCmd_BgPlaceBySub, ScriptCmd_ColorsFromMain,
    /* 310 */
    ScriptCmd_ColorsFromSub, ScriptCmd_ColorsPartToMain, ScriptCmd_ColorsPartToSub, ScriptCmd_GotoIfFlag, ScriptCmd_GotoUnlessKeysOrTouch,
    ScriptCmd_SpeciesCountAdd, ScriptCmd_GotoUnlessStageCount, ScriptCmd_GotoUnlessPartySpecies, ScriptCmd_GotoUnlessTouch, ScriptCmd_Sleep,
    /* 320 */
    ScriptCmd_ParentGo, ScriptCmd_Stage, ScriptCmd_ResetGame, ScriptCmd_DigimonFriendshipAdd, ScriptCmd_RegCount,
    ScriptCmd_FadeInSpeedMain, ScriptCmd_FadeInSpeedSub, ScriptCmd_FadeOutSpeedMain, ScriptCmd_FadeOutSpeedSub, ScriptCmd_InputClear,
    /* 330 */
    ScriptCmd_SaveAtArea, ScriptCmd_MapLoadMain, ScriptCmd_MapLoadSub, ScriptCmd_CallSwitch, ScriptCmd_GotoSwitch,
    ScriptCmd_CharTalkMain, ScriptCmd_CharTalkSub, ScriptCmd_RegCharScreenMain, ScriptCmd_RegCharScreenSub, ScriptCmd_ChooseDestination,
    /* 340 */
    ScriptCmd_WaitSpriteAnim, ScriptCmd_SpriteOrder, ScriptCmd_Ask, ScriptCmd_PartyHpPercent, ScriptCmd_BattleLockCommands,
    ScriptCmd_MenuDigiLab, ScriptCmd_DigiLab, ScriptCmd_BlendMain, ScriptCmd_BlendSub, ScriptCmd_WaitBlendMain,
    /* 350 */
    ScriptCmd_WaitBlendSub, ScriptCmd_CharDrawModeMain, ScriptCmd_CharDrawModeSub, ScriptCmd_SpriteBlend, ScriptCmd_SlideBegin,
    ScriptCmd_SlideEnd, ScriptCmd_GotoUnlessMoney, ScriptCmd_LayersMain, ScriptCmd_LayersSub, ScriptCmd_WaitSlide,
    /* 360 */
    ScriptCmd_ChildRegSet, ScriptCmd_RegFromChild, ScriptCmd_ChildRegAdd, ScriptCmd_ChildRegSub, ScriptCmd_ParentRegSet,
    ScriptCmd_ParentRegFrom, ScriptCmd_WaitReg, ScriptCmd_SpriteFollow, ScriptCmd_GotoDestination, ScriptCmd_QuestBegin,
    /* 370 */
    ScriptCmd_ChoosePlace, ScriptCmd_PlaceNotice, ScriptCmd_GotoUnlessQuestStep1, ScriptCmd_GotoUnlessQuestStep2, ScriptCmd_GotoUnlessQuestStep3,
    ScriptCmd_Nop375, ScriptCmd_GotoUnlessQuest, ScriptCmd_QuestFinish, ScriptCmd_LogoScreenOpen, ScriptCmd_LogoScreenClose,
    /* 380 */
    ScriptCmd_Nop380, ScriptCmd_ControlOnNowSub, ScriptCmd_LearnedMovesShow, ScriptCmd_ItemShow, ScriptCmd_ResetKeysOn,
};
