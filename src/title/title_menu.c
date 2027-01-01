/* Overlay 17, one source file: 0x022A4CA0-0x022A7C24, 26 functions. The title menu (new game, continue, Nintendo WFC) with its list on the
 * sub screen, and the choice of the first three Digimon, a "pack": the names on the sub screen (PackChoice_), their pictures on the main
 * screen (PackDigimon_). The scripts start both.
 * .rodata 0x022A7C24-0x022A7CEC, .data 0x022A7D00-0x022A7E00, .bss 0x022A7E00-0x022A7E20. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/title.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* Texts of MSG.PAK (Text_GetByNumber) */
enum {
    TEXT_PACK_NAMES = 0x2339,
    TEXT_CHOOSE_PACK = 0x233b,
    TEXT_PACK_INFOS = 0x233c,           /* plus the pack: what is said about it */
    TEXT_PACK_TITLES = 0x2340,          /* plus the pack: over its Digimon */
    TEXT_TAKE_PACK = 0x2344,            /* the question and its two answers */
    TEXT_TAKE_PACK_YES = 0x2345,
    TEXT_TAKE_PACK_NO = 0x2346,
    TEXT_QUIT = 0x2347,                 /* back to the title? */
    TEXT_QUIT_YES = 0x2348,
    TEXT_QUIT_NO = 0x2349,
    TEXT_TITLE_ROWS = 0x2355,           /* New Game, Continue, Nintendo WFC, Back */
    TEXT_WIFI_ROWS = 0x2356,            /* WFC Setup, Confirm Friend Code, Friend Roster, Add Friend Code, Change Name, Back */
    TEXT_FRIEND_ROWS = 0x2357,          /* Trade Friend Code, Enter Friend Code, Back */
    TEXT_HEROES = 0x2358,               /* Boy, Girl */
    SYSTEM_TEXT_ROSTER_FULL = 0xc7      /* Dialog_GetSystemText */
};

/* sTitleTasks */
enum {
    TASK_PACK_CHOICE = 0,
    TASK_PACK_DIGIMON = 1,
    TASK_TITLE_LIST = 2,
    TASK_TITLE_MENU = 3
};

enum {
    PACKS = 4,
    PACK_MEMBERS = 3,
    HERO_BOY = 0,                       /* the rows of TEXT_HEROES, TitleListTask.heroes */
    HERO_GIRL = 1,
    HEROES = 2,
    COLOR_WHITE = 0x7fff,
    AWAY = 999                          /* x and y of a sprite that shall not be seen */
};

/* Sprites of the list window of PackChoice_: 2 to 5 stand in front of the names */
enum {
    PACK_SPRITE_MARK_RIGHT = 0,         /* around the name under the cursor */
    PACK_SPRITE_MARK_LEFT = 1,
    PACK_SPRITE_NAMES = 2,
    PACK_SPRITE_CONFIRM = 6,            /* buttons that do the same as A and B */
    PACK_SPRITE_BACK = 7
};

/* Sprites in the window of one Digimon (PackDigimon_) */
enum {
    DIGIMON_SPRITE_STAGE = 0,
    DIGIMON_SPRITE_FAMILY = 1,
    DIGIMON_SPRITE_LEVEL = 2
};

/* Sprites of the window of TitleList_ */
enum {
    LIST_SPRITE_ROW = 0,                /* on the row under the cursor */
    LIST_SPRITE_NEXT = 1,               /* below a message */
    LIST_SPRITE_DISK = 2,               /* with LIST_DISK */
    LIST_SPRITES = 3
};

/* Places on the sub screen, in pixels: the names of the packs stand below each other */
enum {
    PACK_ROW_X = 24,
    PACK_ROW_Y = 56,
    PACK_ROW_WIDTH = 88,
    PACK_ROW_HEIGHT = 16
};

/* Places in PackMember.values. PackChoiceTask.members counts through all three: plus 4 for each member */
enum {
    MEMBER_SPECIES = 0,
    MEMBER_LEVEL = 1,
    MEMBER_X = 2,                       /* place of the big picture, pixels */
    MEMBER_Y = 3
};

/* Bits of the Digimon of a pack: these are shown fully, the others translucent and behind */
enum {
    MEMBER_LEFT = 1,
    MEMBER_MIDDLE = 2,
    MEMBER_RIGHT = 4,
    MEMBERS_ALL = 7
};

/* PackChoiceTask.state */
enum {
    PACK_CHOICE_START = 0,
    PACK_CHOICE_WAIT = 1,               /* for the main screen */
    PACK_CHOICE_OPEN = 500,
    PACK_CHOICE_RUNS = 600,
    PACK_CHOICE_ASK = 700,              /* take this pack? */
    PACK_CHOICE_ASK_ANSWER = 701,
    PACK_CHOICE_QUIT = 800,
    PACK_CHOICE_QUIT_ANSWER = 801,
    PACK_CHOICE_NAME_MIDDLE = 900,      /* makes a Digimon and lets the player name it */
    PACK_CHOICE_NAME_LEFT = 901,
    PACK_CHOICE_NAME_RIGHT = 902,
    PACK_CHOICE_NAMES_DONE = 903,
    PACK_CHOICE_FADE_OUT = 10000,
    PACK_CHOICE_END = 10001
};

/* PackDigimonTask.state */
enum {
    PACK_DIGIMON_START = 0,
    PACK_DIGIMON_WINDOWS = 1,
    PACK_DIGIMON_NAMES = 2,
    PACK_DIGIMON_PICTURES = 3,
    PACK_DIGIMON_FADE_IN = 4,
    PACK_DIGIMON_IDLE = 500,            /* ready for PackDigimon_Request */
    PACK_DIGIMON_PAUSE = 501,           /* another pack: the old pictures are gone */
    PACK_DIGIMON_SHOW_MIDDLE = 502,
    PACK_DIGIMON_SHOW_SIDES = 503,
    PACK_DIGIMON_NOTHING = 10000        /* nothing sets it */
};

/* TitleMenuTask.state */
enum {
    TITLE_MENU_START = 0,
    TITLE_MENU_DARKEN = 1,
    TITLE_MENU_ROWS = 500,
    TITLE_MENU_ROWS_ANSWER = 501,
    TITLE_MENU_HERO = 600,
    TITLE_MENU_HERO_ANSWER = 601,
    TITLE_MENU_NAME = 602,
    TITLE_MENU_NAME_DONE = 603,
    TITLE_MENU_WIFI = 800,
    TITLE_MENU_WIFI_ANSWER = 801,
    TITLE_MENU_WIFI_NO_SAVE = 802,
    TITLE_MENU_RENAME = 810,
    TITLE_MENU_RENAME_DONE = 811,
    TITLE_MENU_RENAME_SAVED = 812,
    TITLE_MENU_FRIEND = 1000,
    TITLE_MENU_FRIEND_ANSWER = 1001,
    TITLE_MENU_MESSAGE = 1100,          /* message, then nextState */
    TITLE_MENU_MESSAGE_READ = 1101,
    TITLE_MENU_BRIGHTEN = 10000,
    TITLE_MENU_END = 10001
};

/* TitleListTask.state */
enum {
    TITLE_LIST_START = 0,
    TITLE_LIST_IDLE = 500,              /* ready for TitleList_ShowChoices and TitleList_ShowMessage */
    TITLE_LIST_SHOW = 501,
    TITLE_LIST_RUNS = 600,
    TITLE_LIST_END = 10000              /* nothing sets it */
};

/* TitleListTask.flags, third parameter of TitleList_ShowChoices */
enum {
    LIST_CHOICES = 1,
    LIST_MESSAGE = 2,
    LIST_DISK = 4,                      /* with the third sprite, a small disk, for the menu of Nintendo WFC */
    LIST_HEROES = 8                     /* the two heroes instead of rows */
};

typedef struct TitleListTask {
    u8 pad00[0x1c];
    s32 state;
    u16 delay;              /* 0x20: frames until the task goes on */
    u16 shown;              /* 0x22: LIST_MESSAGE is set here, nothing reads it */
    s16 graphic;            /* 0x24: frame graphic of the window */
    u8 pad26[6];
    s32 window;             /* 0x2c: nothing ever stores the number of the window here: it is 0, which is right for the first window */
    s32 unused30;           /* nothing touches it */
    s32 row;                /* 0x34: row or hero under the cursor */
    s32 rowCount;           /* 0x38 */
    s32 text;               /* 0x3c: number of the text with the rows to show next, -1 = none */
    s32 startRow;           /* 0x40 */
    u16 flags;              /* 0x44: LIST_ */
    u8 pad46[2];
    u16 *message;           /* 0x48: message to show next, 0 = none */
    s16 graphicPalette;     /* 0x4c */
    s16 fontPalette;
    s16 spritePalette;
    u8 pad52[2];
    s32 answer;             /* 0x54: row, hero, ANSWER_WAITING or ANSWER_CANCELLED */
    s32 cursor;             /* 0x58: 0 = none */
    u8 pad5c[4];
    s32 blinkEffect;        /* 0x60 */
    s32 heroes[HEROES];     /* 0x64: the two heroes as characters of the sub screen */
    s16 sound;              /* 0x6c: played when the rows come */
} TitleListTask;

/* What this file reads of a Window (windows.c), in tiles */
typedef struct ListWindow {
    u8 pad0[0xe];
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} ListWindow;

/* The same of a MapCharacter (characters.c) */
typedef struct MapCharacter {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
    u8 pad8[0x7c];
    u16 priority;
    u16 order;
} MapCharacter;

/* A WindowDesc as a block of words */
typedef struct WindowDescWords {
    s32 words[12];
} WindowDescWords;

/* The same as far as this file changes it */
typedef struct WindowDescStart {
    s16 flags;
    s16 pad2;
    s32 x;
    s32 y;
    u8 graphic;
    u8 rest[0x30 - 0x0d];
} WindowDescStart;

/* What this file sets of a ScriptThread */
typedef struct ScriptThreadHead {
    u8 pad0[2];
    u16 number;
} ScriptThreadHead;

typedef struct PackChoiceTask {
    u8 pad00[0x1c];
    s32 state;
    u16 delay;              /* 0x20: frames until the task goes on */
    u16 thread;             /* 0x22: number of the script thread; nothing reads it */
    u16 redraw;             /* 0x24: 1 = write the text of the pack once more; only cleared */
    u8 pad26[2];
    s32 bgTile;             /* 0x28 */
    s32 titleWindow;        /* 0x2c */
    s32 infoWindow;         /* 0x30 */
    s32 listWindow;         /* 0x34 */
    s16 graphic;            /* 0x38 */
    u8 pad3a[2];
    s32 pack;               /* 0x3c: under the cursor */
    s16 answer;             /* 0x40: pack, ANSWER_WAITING or ANSWER_CANCELLED */
    u8 pad42[2];
    s32 cursorX;            /* 0x44: place of the two sprites around the name */
    s32 cursorY;
    u8 pad4c[4];
    void *leftName;         /* 0x50: names that the player gave to the three Digimon, 0 = not yet */
    void *middleName;
    void *rightName;
    s32 cursor;             /* 0x5c */
    s32 choiceBox;          /* 0x60 */
    s16 *members;           /* 0x64: the chosen row of sPackDigimon */
} PackChoiceTask;

/* One Digimon of the tables sPackDigimonDusk and sPackDigimon (4 packs of 3): MEMBER_ */
typedef struct {
    s16 values[4];
} PackMember;

typedef struct PackDigimonTask {
    u8 pad00[0x1c];
    s32 state;
    u16 delay;              /* 0x20 */
    s16 graphic;            /* 0x22 */
    s32 bgTile;             /* 0x24 */
    s32 titleWindow;        /* 0x28 */
    s32 windows[PACK_MEMBERS];          /* 0x2c */
    s16 unused38;           /* only set to -1 */
    u8 pad3a[4];
    s16 wantedPack;         /* 0x3e: set by PackDigimon_Request, -1 = none */
    s16 pack;               /* 0x40 */
    s16 wantedMembers;      /* 0x42: MEMBER_LEFT, .. */
    s16 shownPack;          /* 0x44 */
    u16 shownMembers;
    s32 waited;             /* 0x48 */
} PackDigimonTask;

typedef struct {
    u8 pad0[0x1c];
    s16 state;
    s16 delay;
    u8 pad20[4];
    s8 graphic;             /* 0x24: this file never sets it, nor the window */
    u8 pad25[2];
    u8 window;              /* 0x27 */
    s8 titleRow;           /* 0x28: the rows on which the three menus start */
    s8 wifiRow;
    s8 friendRow;
    u8 pad2b[5];
    s32 answer;             /* 0x30: of TitleList_GetAnswer */
    u8 pad34[0xe];
    s16 nextState;          /* 0x42: after a message */
    s16 hasSave;            /* 0x44: there is a saved game */
    u8 pad46[2];
    u16 *message;           /* 0x48 */
    s16 brightness;         /* 0x4c: of the sub screen behind the menu */
} TitleMenuTask;

void PackChoice_Task(void);
void PackChoice_SetWindows(s32 close);
void PackChoice_UpdateCursor(s32 result, s32 choice);
void PackChoice_Close(void);
void PackDigimon_Open(void);
void PackDigimon_Task(void);
void PackDigimon_Close(void);
void PackDigimon_ShowPack(s32 pack, u16 members, void *leftName, void *middleName, void *rightName);
void PackDigimon_DrawDigimon(s32 window, s32 species, s32 level, void *name, s32 character);
void PackDigimon_ShowPictures(s16 pack, u16 members);
void PackDigimon_ShowPicture(s32 pack, s32 inFront, s32 member);
s32 PackDigimon_GetState(void);
void PackDigimon_Request(s16 pack, u16 members);
void TitleMenu_Task(void);
void TitleMenu_Close(void);
void TitleList_Open(s16 graphicPalette, s16 fontPalette, s16 spritePalette);
void TitleList_Task(void);
void TitleList_UpdateHeroes(u8 result, s32 hero, void *cursor);
void TitleList_UpdateRows(s32 result, s32 row);
s32 TitleList_DrawRows(s32 window, s32 graphic, u16 *text);
s32 TitleList_GetAnswer(void);
void TitleList_ShowChoices(s32 text, s32 startRow, u16 flags, u16 sound);
void TitleList_ShowMessage(u16 *message, s32 startRow, u16 sound);
void TitleList_Close(void);

extern u8 gMixedTexts[]; /* text table of digieggs.c, which needs a declaration of its own: so no shared header has it */

/* 0x022A7C24 part of the frame graphic that stands behind each row of the title list */
const Rect16 sTitleRowArea = { 0, 0, 32, 2 };
/* 0x022A7C2C the packs of the Dusk version, with Lunamon (157) in the middle; the Dawn ROM does not read them */
const PackMember sPackDigimonDusk[PACKS][PACK_MEMBERS] = {
    { { { 351, 35, 56, 154 } }, { { 157, 20, 128, 144 } }, { { 260, 35, 208, 140 } } },
    { { { 291, 35, 48, 140 } }, { { 157, 20, 128, 144 } }, { { 307, 35, 208, 140 } } },
    { { { 299, 35, 56, 144 } }, { { 157, 20, 128, 144 } }, { { 199, 35, 208, 144 } } },
    { { { 329, 35, 48, 140 } }, { { 157, 20, 128, 144 } }, { { 313, 35, 208, 140 } } },
};
/* 0x022A7C8C the Digimon of the four packs: species, level, x, y */
const PackMember sPackDigimon[PACKS][PACK_MEMBERS] = {
    { { { 350, 35, 48, 140 } }, { { 156, 20, 128, 144 } }, { { 302, 35, 208, 140 } } },
    { { { 197, 35, 48, 140 } }, { { 156, 20, 128, 144 } }, { { 305, 35, 208, 140 } } },
    { { { 172, 35, 60, 148 } }, { { 156, 20, 128, 144 } }, { { 333, 35, 196, 140 } } },
    { { { 226, 35, 56, 144 } }, { { 156, 20, 128, 144 } }, { { 331, 35, 208, 160 } } },
};

/* .data 0x022A7D00-0x022A7E00: five windows; this order of definition gives the order of the ROM. The words are those of WindowDesc:
 * flags, x, y, graphic, graphicX, graphicY, width, height, ... */
/* 0x022A7D60 names of the packs */
u32 sPackListWindow[12] = {
    WINDOW_SUB, 2, 6, 0,
    0, 8, 13, 10,
    0, 0xffff0048, 0xffff, 0,
};
/* 0x022A7D30 line at the top, for both screens */
u32 sPackTitleWindow[12] = {
    0, 0, 0, 0,
    0, 0, 32, 4,
    0, 0xffff0040, 0xffff, 0,
};
/* 0x022A7D00 name and level of one Digimon; the next ones stand 10 tiles further right */
u32 sPackDigimonWindow[12] = {
    0, 1, 18, 0,
    0, 24, 10, 6,
    0, 0xffff0012, 0xffff, 0,
};
/* 0x022A7D90 what is said about the pack */
u32 sPackInfoWindow[12] = {
    WINDOW_SUB, 16, 6, 0,
    16, 8, 14, 14,
    0, 0xffff0090, 0xffff, 0,
};
/* 0x022A7DC0 */
WindowDescWords sTitleListWindow = { {
    WINDOW_EMPTY_FRAME | WINDOW_SUB, 0, 0, 0,
    0, 0, 32, 24,
    0, 0xffff0120, 0xffff, 0,
} };
/* .bss 0x022A7E00: ids of the four tasks, by TASK_; 0 = none */
s32 sTitleTasks[4];

/* 0x022A4CA0 a special scene of the scripts (sSpecialScenes): the choice of the first three Digimon */
void PackChoice_StartByScript(void *scriptThread)
{
    ScriptThreadHead *thread = scriptThread;
    PackChoiceTask *task = Task_Create(PackChoice_Task, 299);

    task->state = PACK_CHOICE_START;
    task->delay = 0;
    task->thread = thread->number;
    sTitleTasks[TASK_PACK_CHOICE] = Task_GetId(task);
}

/* 0x022A4CE4 task: the player chooses a pack or goes back; the three Digimon are made, join the party and get their names, the middle one
 * first. SCRIPT_VAR_PACK gets the pack, -1 = back to the title */
void PackChoice_Task(void)
{
    PackChoiceTask *task;
    s32 choice;
    u16 *question;
    u16 *yes;
    u16 *no;
    DigimonData *digimon;
    u8 graphics[0x18];

    task = Task_GetCurrent();
    if (ChoiceBox_GetAnswer() == ANSWER_WAITING) {
        return;
    }
    if (task->delay != 0) {
        task->delay--;
        return;
    }
    switch (task->state) {
    case PACK_CHOICE_START:
        task->pack = 0;
        task->redraw = 0;
        task->leftName = 0;
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Screen_ClearMain();
        Screen_ClearSub();
        Palette_LockMain();
        Palette_LockSub();
        Screen_SetMode(15);
        Window_SetLayersSub(0, 1);
        TextFile_BeginNothing();
        Font_LoadSub(FONT_DG, -1, 15);
        Font_LoadSub(FONT_00, -1, 15);
        Font_LoadSub(FONT_B00, -1, 14);
        Background_LoadForFrame(0xfc, graphics);
        task->bgTile = Background_ShowSub(graphics, 3, NO_TILES, 0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
        PackDigimon_Open();
        task->state++;
        return;

    case PACK_CHOICE_WAIT:
        if (PackDigimon_GetState() != PACK_DIGIMON_IDLE) {
            return;
        }
        task->graphic = WindowGraphic_LoadSub(0x102, NEW_TILES, 5);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ_EXT, 0x300, 0, 0, 4);
        task->state = PACK_CHOICE_OPEN;
        return;

    case PACK_CHOICE_OPEN:
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) != 0) {
            return;
        }
        PackChoice_SetWindows(0);
        task->redraw = 0;
        task->answer = ANSWER_WAITING;
        task->cursorX = PACK_ROW_X;
        task->cursorY = task->pack * PACK_ROW_HEIGHT + PACK_ROW_Y;
        task->cursor = Cursor_Create(0, task->pack, PackChoice_UpdateCursor);
        Cursor_AddRect(PACK_ROW_X, PACK_ROW_Y, PACK_ROW_WIDTH, PACK_ROW_HEIGHT, 0, task->cursor);
        Cursor_AddRect(PACK_ROW_X, PACK_ROW_Y + PACK_ROW_HEIGHT, PACK_ROW_WIDTH, PACK_ROW_HEIGHT, 0, task->cursor);
        Cursor_AddRect(PACK_ROW_X, PACK_ROW_Y + 2 * PACK_ROW_HEIGHT, PACK_ROW_WIDTH, PACK_ROW_HEIGHT, 0, task->cursor);
        Cursor_AddRect(PACK_ROW_X, PACK_ROW_Y + 3 * PACK_ROW_HEIGHT, PACK_ROW_WIDTH, PACK_ROW_HEIGHT, 0, task->cursor);
        Cursor_AddSprite(Window_GetSprite(task->listWindow, PACK_SPRITE_CONFIRM), SPOT_PEN_ONLY, task->cursor);
        Cursor_AddSprite(Window_GetSprite(task->listWindow, PACK_SPRITE_BACK), SPOT_PEN_ONLY, task->cursor);
        task->state = PACK_CHOICE_RUNS;
        return;

    case PACK_CHOICE_RUNS:
        switch (task->answer) {
        case 0:
        case 1:
        case 2:
        case 3:
            Cursor_End(task->cursor);
            task->delay = 20;
            task->state = PACK_CHOICE_ASK;
            return;
        case ANSWER_CANCELLED:
            Cursor_End(task->cursor);
            PackChoice_SetWindows(1);
            task->state = PACK_CHOICE_QUIT;
            return;
        case ANSWER_WAITING:
        default:
            break;
        }
        break;

    case PACK_CHOICE_ASK:
        if (PackDigimon_GetState() != PACK_DIGIMON_IDLE) {
            return;
        }
        PackChoice_SetWindows(1);
        question = Text_GetByNumber(TEXT_TAKE_PACK);
        yes = Text_GetByNumber(TEXT_TAKE_PACK_YES);
        no = Text_GetByNumber(TEXT_TAKE_PACK_NO);
        task->choiceBox = ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND | CHOICE_SUB, question, yes, no, 7, 15, 4);
        task->state++;
        return;

    case PACK_CHOICE_ASK_ANSWER:
        choice = ChoiceBox_GetAnswer();
        if (choice != ANSWER_YES) {
            if (choice == ANSWER_NO) {
                task->state = PACK_CHOICE_OPEN;
            }
            return;
        }
        task->members = (s16 *)&sPackDigimon[0][task->answer * PACK_MEMBERS];
        task->state = PACK_CHOICE_NAME_MIDDLE;
        return;

    case PACK_CHOICE_QUIT:
        if (PackDigimon_GetState() != PACK_DIGIMON_IDLE) {
            return;
        }
        question = Text_GetByNumber(TEXT_QUIT);
        yes = Text_GetByNumber(TEXT_QUIT_YES);
        no = Text_GetByNumber(TEXT_QUIT_NO);
        task->choiceBox = ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND | CHOICE_SUB, question, yes, no, 7, 15, 4);
        task->state++;
        return;

    case PACK_CHOICE_QUIT_ANSWER:
        choice = ChoiceBox_GetAnswer();
        if (choice != ANSWER_YES) {
            if (choice == ANSWER_NO) {
                task->state = PACK_CHOICE_OPEN;
            }
            return;
        }
        task->answer = -1;              /* what the script gets */
        task->state = PACK_CHOICE_FADE_OUT;
        return;

    case PACK_CHOICE_NAME_MIDDLE:
        PackDigimon_ShowPack(task->answer, MEMBER_MIDDLE, task->leftName, task->middleName, task->rightName);
        digimon = Digimon_GetByIndex(Digimon_Create(task->members[4 + MEMBER_SPECIES]));
        Party_Add(digimon->id);
        Digimon_RaiseToLevel(digimon, task->members[4 + MEMBER_LEVEL]);
        NameEntry_SetUp(NAME_ENTRY_DIGIMON, NAME_ENTRY_FROM_MENU, 8, digimon->name);
        NameEntry_SetDigimonId(digimon->id);
        NameEntry_UseSubScreen();
        NameEntry_SetPalettes(5, 4);
        NameEntry_Start();
        task->middleName = digimon->name;
        task->state++;
        return;

    case PACK_CHOICE_NAME_LEFT:
        if (NameEntry_IsDone() != 1) {
            return;
        }
        PackDigimon_ShowPack(task->answer, MEMBER_LEFT, task->leftName, task->middleName, task->rightName);
        digimon = Digimon_GetByIndex(Digimon_Create(task->members[MEMBER_SPECIES]));
        Party_Add(digimon->id);
        Digimon_RaiseToLevel(digimon, task->members[MEMBER_LEVEL]);
        NameEntry_SetUp(NAME_ENTRY_DIGIMON, NAME_ENTRY_FROM_MENU, 8, digimon->name);
        NameEntry_SetDigimonId(digimon->id);
        NameEntry_UseSubScreen();
        NameEntry_SetPalettes(5, 4);
        NameEntry_Start();
        task->leftName = digimon->name;
        task->state++;
        return;

    case PACK_CHOICE_NAME_RIGHT:
        if (NameEntry_IsDone() != 1) {
            return;
        }
        PackDigimon_ShowPack(task->answer, MEMBER_RIGHT, task->leftName, task->middleName, task->rightName);
        digimon = Digimon_GetByIndex(Digimon_Create(task->members[8 + MEMBER_SPECIES]));
        Party_Add(digimon->id);
        Digimon_RaiseToLevel(digimon, task->members[8 + MEMBER_LEVEL]);
        NameEntry_SetUp(NAME_ENTRY_DIGIMON, NAME_ENTRY_FROM_MENU, 8, digimon->name);
        NameEntry_SetDigimonId(digimon->id);
        NameEntry_UseSubScreen();
        NameEntry_SetPalettes(5, 4);
        NameEntry_Start();
        task->rightName = digimon->name;
        task->state++;
        return;

    case PACK_CHOICE_NAMES_DONE:
        if (NameEntry_IsDone() != 1) {
            return;
        }
        PackDigimon_ShowPack(task->answer, MEMBERS_ALL, task->leftName, task->middleName, task->rightName);
        task->delay = 60;
        task->state = PACK_CHOICE_FADE_OUT;
        return;

    case PACK_CHOICE_FADE_OUT:
        if (PackDigimon_GetState() != PACK_DIGIMON_IDLE) {
            return;
        }
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 1, 1);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 1, 1);
        Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, 0, 1, 1);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 1, 1);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 1, 1);
        Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, 0, 1, 1);
        task->state++;
        return;

    case PACK_CHOICE_END:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1 || Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        Script_SetVar(SCRIPT_VAR_PACK, task->answer);
        PackDigimon_Close();
        PackChoice_Close();
        Script_Resume();
        return;

    default:
        return;
    }
}

/* 0x022A55D8 close = 0: opens and fills the three windows of the sub screen, 1: closes them */
void PackChoice_SetWindows(s32 close)
{
    PackChoiceTask *task;
    WindowDescStart desc;
    u16 *text;
    s32 i;

    task = Task_GetById(sTitleTasks[TASK_PACK_CHOICE]);

    switch (close) {
    case 0:
        desc = *(WindowDescStart *)sPackTitleWindow;
        desc.flags = WINDOW_SUB;
        desc.graphic = task->graphic;
        task->titleWindow = Window_Open(&desc);

        desc = *(WindowDescStart *)sPackInfoWindow;
        desc.graphic = task->graphic;
        task->infoWindow = Window_Open(&desc);

        desc = *(WindowDescStart *)sPackListWindow;
        desc.graphic = task->graphic;
        task->listWindow = Window_Open(&desc);

        text = Text_GetByNumber(TEXT_CHOOSE_PACK);
        Window_DrawText(task->titleWindow, 0, 1, 32, 2, text, 0, FONT_B00, DRAW_WHITE | DRAW_CENTERED);

        text = Text_GetByNumber(TEXT_PACK_NAMES);
        Window_DrawText(task->listWindow, 3, 1, 9, 8, text, 0, FONT_00, DRAW_WHITE);

        text = Text_GetByNumber((s16)(task->pack + TEXT_PACK_INFOS));
        Window_DrawText(task->infoWindow, 1, 1, 12, 12, text, 0, FONT_00, DRAW_WHITE);

        Window_AddSprite(IMAGE_CONFIRM, 56, 192, 1, 0, 0x40, 1, 0, task->listWindow, PACK_SPRITE_CONFIRM);
        Window_AddSprite(IMAGE_BACK, 16, 192, 1, 0, 0x40, 1, 0, task->listWindow, PACK_SPRITE_BACK);
        Window_AddSprite(IMAGE_MARK, AWAY, AWAY, 3, 0, 0x40, 1, 0, task->listWindow, PACK_SPRITE_MARK_LEFT);
        Window_AddSprite(IMAGE_MARK, AWAY, AWAY, 3, 0, 0x40, 1, 2, task->listWindow, PACK_SPRITE_MARK_RIGHT);

        for (i = 0; i < PACKS; i++) {
            Window_AddSprite(0x203, PACK_ROW_X, PACK_ROW_Y - 1 + i * PACK_ROW_HEIGHT, 2, 0, 0x40, 1, 0, task->listWindow,
                (s8)(i + PACK_SPRITE_NAMES));
        }
        break;
    case 1:
        Window_Close(task->infoWindow);
        Window_Close(task->listWindow);
        Window_Close(task->titleWindow);
        break;
    }
}

/* 0x022A5918 CursorFn of the names: takes the answer, and shows another pack on the main screen and in the info window. result: place that
 * the cursor was moved to or that was touched, -1 = none; choice: where it stands */
void PackChoice_UpdateCursor(s32 result, s32 choice)
{
    PackChoiceTask *task;
    s32 pack;
    s32 keys;
    u16 *text;

    task = Task_GetById(sTitleTasks[TASK_PACK_CHOICE]);
    if (task->state != PACK_CHOICE_RUNS || task->answer != ANSWER_WAITING) {
        return;
    }
    pack = (s16)task->pack;
    keys = Keys_Pressed();
    if ((keys & KEY_A) || Sprite_IsTapped(Window_GetSprite(task->listWindow, PACK_SPRITE_CONFIRM)) != 0
        || (Touch_IsTapped() != 0 && result >= 0 && result < PACKS)) {
        Sound_PlayEffect(SOUND_CONFIRM);
        pack = choice;
        task->answer = choice;
    } else if ((keys & KEY_B) || Sprite_IsTapped(Window_GetSprite(task->listWindow, PACK_SPRITE_BACK)) != 0) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->answer = ANSWER_CANCELLED;
    } else if (result >= 0 && result < PACKS) {
        pack = result;
    }
    if (pack != task->pack || task->redraw != 0) {
        task->pack = pack;
        text = Text_GetByNumber((s16)(task->pack + TEXT_PACK_INFOS));
        Window_DrawText(task->infoWindow, 1, 1, 12, 12, text, 0, FONT_00, DRAW_WHITE);
        PackDigimon_Request(task->pack, 0);
        task->redraw = 0;
    }
    if (task->answer != ANSWER_WAITING) {
        task->cursorY = task->pack * PACK_ROW_HEIGHT + PACK_ROW_Y;
    } else {
        /* half of the way in each frame */
        task->cursorY += (task->pack * PACK_ROW_HEIGHT + PACK_ROW_Y - task->cursorY) / 2;
    }
    Window_SetSpritePosition(task->listWindow, PACK_SPRITE_MARK_LEFT, task->cursorX, task->cursorY);
    Window_SetSpritePosition(task->listWindow, PACK_SPRITE_MARK_RIGHT, task->cursorX + PACK_ROW_WIDTH, task->cursorY);
}

/* 0x022A5AEC frees everything of the choice and loads the overlay of the maps again */
void PackChoice_Close(void)
{
    PackChoiceTask *task;

    if (sTitleTasks[TASK_PACK_CHOICE] == 0) {
        return;
    }
    task = Task_GetById(sTitleTasks[TASK_PACK_CHOICE]);
    Video_FreeTilesSub(3, (u16)task->bgTile);
    Window_Close(task->titleWindow);
    Window_Close(task->infoWindow);
    Window_Close(task->listWindow);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_B00);
    Graphic_Release(task->graphic);
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_End();
    Task_End(task);
    Overlay_Load(OVERLAY_MAP);
    TextFile_EndNothing();
    sTitleTasks[TASK_PACK_CHOICE] = 0;
}

/* 0x022A5B88 starts the task of the main screen */
void PackDigimon_Open(void)
{
    PackDigimonTask *task = Task_Create(PackDigimon_Task, 300);

    task->state = PACK_DIGIMON_START;
    task->delay = 0;
    task->wantedPack = -1;
    sTitleTasks[TASK_PACK_DIGIMON] = Task_GetId(task);
}

/* 0x022A5BC4 task: the three Digimon of a pack with big picture, small character, name and level; PackDigimon_Request asks for another */
void PackDigimon_Task(void)
{
    PackDigimonTask *task;
    u8 graphics[0x18];
    WindowDescStart desc;
    s32 i;
    s32 pack;
    s32 member;
    s32 slot;
    ListWindow *window;

    task = Task_GetCurrent();
    if (task->delay != 0) {
        task->delay--;
        return;
    }

    switch (task->state) {
    case PACK_DIGIMON_START:
        task->shownMembers = 0;
        task->wantedMembers = 0;
        task->shownPack = -1;
        task->unused38 = -1;
        TextFile_BeginNothing();
        Window_SetLayersMain(0, 1);
        Overlay_Load(OVERLAY_OV01);
        BattleSprite_Init();
        BattleSprite_Start(0x200, -1);
        Character_StartSizedMain(0x100);
        Font_LoadMain(FONT_DG, -1, 15);
        Font_LoadMain(FONT_B00, -1, 14);
        Font_LoadMain(FONT_S2, -1, 15);
        task->state++;
        return;

    case PACK_DIGIMON_WINDOWS:
        Background_LoadForFrame(0xfa, graphics);
        task->bgTile = Background_ShowMain(graphics, 3, NO_TILES, 0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
        task->graphic = WindowGraphic_LoadMain(0x102, NEW_TILES, 5);
        desc = *(WindowDescStart *)sPackTitleWindow;
        desc.flags = 0;
        desc.graphic = task->graphic;
        task->titleWindow = Window_Open(&desc);
        for (i = 0; i < PACK_MEMBERS; i++) {
            desc = *(WindowDescStart *)sPackDigimonWindow;
            desc.graphic = task->graphic;
            desc.x += i * 10;
            task->windows[i] = Window_Open(&desc);
            window = Window_Get(task->windows[i]);
            Window_AddSprite(IMAGE_FAMILY_ICON, window->x * 8 + 40, window->y * 8 + 24, 1, 0, 0x40, 1, 0,
                task->windows[i], DIGIMON_SPRITE_STAGE);
            Window_AddSprite(IMAGE_FAMILY_ICON, window->x * 8 + 40, window->y * 8 + 24, 1, 0, 0x40, 1, 0,
                task->windows[i], DIGIMON_SPRITE_FAMILY);
            Window_AddSprite(IMAGE_LEVEL, window->x * 8 + 40, window->y * 8 + 24, 1, 0, 0x40, 1, 0,
                task->windows[i], DIGIMON_SPRITE_LEVEL);
        }
        for (pack = 0; pack < PACKS; pack++) {
            for (member = 0; member < PACK_MEMBERS; member++) {
                Character_CreateAtMain(
                    Species_GetCharacter(sPackDigimon[0][pack * PACK_MEMBERS + member].values[MEMBER_SPECIES]), AWAY, AWAY,
                    (u16)(pack * PACK_MEMBERS + member), pack * PACK_MEMBERS + member);
                Character_SetMapPriorityMain(pack * PACK_MEMBERS + member, 0);
            }
        }
        task->state++;
        return;

    case PACK_DIGIMON_NAMES:
        PackDigimon_ShowPack(0, 0, 0, 0, 0);
        task->state++;
        return;

    case PACK_DIGIMON_PICTURES:
        PackDigimon_ShowPictures(0, 0);
        Blend_SetLevelMain(0, 50);
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ_EXT, 0x300, 0, 0, 4);
        task->state++;
        return;

    case PACK_DIGIMON_FADE_IN:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 0) {
            task->state = PACK_DIGIMON_IDLE;
        }
        return;

    case PACK_DIGIMON_IDLE:
        if (task->wantedPack == -1) {
            return;
        }
        task->pack = task->wantedPack;
        PackDigimon_ShowPack(task->pack, task->wantedMembers, 0, 0, 0);
        for (slot = 0; slot < PACK_MEMBERS; slot++) {
            BattleSprite_Delete(slot, BATTLE_SPRITE_MAIN);
        }
        task->waited = 0;
        task->state++;
        return;

    case PACK_DIGIMON_PAUSE:
        task->waited++;
        if (task->waited <= 3) {
            return;
        }
        task->state++;
        return;

    case PACK_DIGIMON_SHOW_MIDDLE:
        PackDigimon_ShowPicture(task->pack, task->wantedMembers & MEMBER_MIDDLE, 1);
        task->state++;
        return;

    case PACK_DIGIMON_SHOW_SIDES:
        PackDigimon_ShowPicture(task->pack, task->wantedMembers & MEMBER_LEFT, 0);
        PackDigimon_ShowPicture(task->pack, task->wantedMembers & MEMBER_RIGHT, 2);
        task->shownPack = task->pack;
        task->shownMembers = task->wantedMembers;
        task->wantedPack = -1;
        task->state = PACK_DIGIMON_IDLE;
        return;

    case PACK_DIGIMON_NOTHING:
        return;
    }
}

/* 0x022A616C */
void PackDigimon_Close(void)
{
    PackDigimonTask *task = Task_GetById(sTitleTasks[TASK_PACK_DIGIMON]);

    Window_Close(task->titleWindow);
    Window_Close(task->windows[0]);
    Window_Close(task->windows[1]);
    Window_Close(task->windows[2]);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_B00);
    Font_ReleaseMain(FONT_S2);
    Graphic_Release(task->graphic);
    Video_FreeTilesMain(3, (u16)task->bgTile);
    TextFile_EndNothing();
    Sprite_DeleteAllMain();
    Character_RemoveAllMain();
    Character_StopMain();
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_End();
    Blend_EndMain();
    Task_End(task);
    sTitleTasks[TASK_PACK_DIGIMON] = 0;
}

/* 0x022A6210 writes the title of a pack and the data of its Digimon, and brings the pictures of the given members (MEMBER_LEFT, ..) to the
 * front, the others back and translucent. Names: 0 = that of the species */
void PackDigimon_ShowPack(s32 pack, u16 members, void *leftName, void *middleName, void *rightName)
{
    s16 *values;
    PackDigimonTask *task;
    u16 *title;
    s32 i;
    u16 bit;
    s32 firstCharacter;
    MapCharacter *character;

    task = Task_GetById(sTitleTasks[TASK_PACK_DIGIMON]);
    values = (s16 *)sPackDigimon[pack];
    title = Text_GetByNumber((s16)(pack + TEXT_PACK_TITLES));
    Window_DrawText(task->titleWindow, 0, 1, 32, 2, title, 0, FONT_B00, DRAW_WHITE | DRAW_CENTERED);
    for (i = 0; i < PACKS * PACK_MEMBERS; i++) {
        character = Character_GetMain(i);
        character->x = AWAY;
        character->y = AWAY;
    }
    firstCharacter = pack * PACK_MEMBERS;
    PackDigimon_DrawDigimon(task->windows[0], values[MEMBER_SPECIES], values[MEMBER_LEVEL], leftName, firstCharacter);
    PackDigimon_DrawDigimon(task->windows[1], values[4 + MEMBER_SPECIES], values[4 + MEMBER_LEVEL], middleName, firstCharacter + 1);
    PackDigimon_DrawDigimon(task->windows[2], values[8 + MEMBER_SPECIES], values[8 + MEMBER_LEVEL], rightName, firstCharacter + 2);
    for (i = 0, bit = MEMBER_LEFT; i < PACK_MEMBERS; i++, bit <<= 1) {
        if (members & bit) {
            BattleSprite_SetPriority(i, 2, BATTLE_SPRITE_MAIN);
            BattleSprite_SetTranslucent(i, 0, BATTLE_SPRITE_MAIN);
        } else {
            BattleSprite_SetPriority(i, 3, BATTLE_SPRITE_MAIN);
            BattleSprite_SetTranslucent(i, 1, BATTLE_SPRITE_MAIN);
        }
    }
}

/* 0x022A6388 fills the window of one Digimon: name (0 = that of the species), level, its character, and the signs of its stage and, from
 * byte 3 of its Species record, of its family */
void PackDigimon_DrawDigimon(s32 window, s32 species, s32 level, void *name, s32 character)
{
    u16 levelText[16];
    u8 *record;
    ListWindow *place;
    MapCharacter *characterData;

    record = Species_GetRecord(species);
    if (name == 0) {
        name = Species_GetName((s16)species);
    }
    place = Window_Get(window);
    Window_DrawText(window, 1, 3, 8, 2, name, 0, FONT_DG, 0);
    Text_FromNumber(level, 2, levelText, 0);
    Window_DrawText(window, 8, 2, 2, 1, levelText, 0x10, FONT_S2, DRAW_FIXED_WIDTH);
    characterData = Character_GetMain(character);
    characterData->x = place->x * 8 + 16;
    characterData->y = place->y * 8 + 20;
    Window_SetSpriteAnim(window, DIGIMON_SPRITE_STAGE, Species_GetStage(species) + 18);
    Window_SetSpriteAnim(window, DIGIMON_SPRITE_FAMILY, record[3]);
}

/* 0x022A64A0 shows the three big pictures of a pack at once, unless they are there already */
void PackDigimon_ShowPictures(s16 pack, u16 members)
{
    u16 bit;
    s32 i;
    PackDigimonTask *task = Task_GetById(sTitleTasks[TASK_PACK_DIGIMON]);

    if (task->shownPack == pack && task->shownMembers == members) {
        return;
    }
    for (i = 0; i < PACK_MEMBERS; i++) {
        BattleSprite_Delete(i, BATTLE_SPRITE_MAIN);
    }
    for (i = 0, bit = MEMBER_LEFT; i < PACK_MEMBERS; i++, bit <<= 1) {
        PackDigimon_ShowPicture(pack, members & bit, i);
    }
}

/* 0x022A6520 shows the big picture of one Digimon, in front or, with inFront = 0, behind and translucent. member: 0 to 2 */
void PackDigimon_ShowPicture(s32 pack, s32 inFront, s32 member)
{
    const PackMember *members;
    s32 kind;

    Task_GetById(sTitleTasks[TASK_PACK_DIGIMON]);
    members = sPackDigimon[pack];
    kind = Species_GetBattleSprite(members[member].values[MEMBER_SPECIES]);
    BattleSprite_Create((u16)kind, members[member].values[MEMBER_X], members[member].values[MEMBER_Y], (u16)(member + 3),
        member, 0, 0, 0, BATTLE_SPRITE_MAIN);
    BattleSprite_ClearFlags(member, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
    if (inFront != 0) {
        BattleSprite_SetPriority(member, 2, BATTLE_SPRITE_MAIN);
        BattleSprite_SetTranslucent(member, 0, BATTLE_SPRITE_MAIN);
        return;
    }
    BattleSprite_SetPriority(member, 3, BATTLE_SPRITE_MAIN);
    BattleSprite_SetTranslucent(member, 1, BATTLE_SPRITE_MAIN);
}

/* 0x022A65FC PACK_DIGIMON_ */
s32 PackDigimon_GetState(void)
{
    PackDigimonTask *task = Task_GetById(sTitleTasks[TASK_PACK_DIGIMON]);

    return task->state;
}

/* 0x022A6618 asks the task for the pictures of another pack; members as for PackDigimon_ShowPack */
void PackDigimon_Request(s16 pack, u16 members)
{
    PackDigimonTask *task = Task_GetById(sTitleTasks[TASK_PACK_DIGIMON]);

    task->wantedPack = pack;
    task->wantedMembers = members;
    task->state = PACK_DIGIMON_IDLE;
}

/* 0x022A6648 another special scene of the scripts, the title menu. It does not read the script thread */
void TitleMenu_StartByScript(void *thread)
{
    TitleMenuTask *task = Task_Create(TitleMenu_Task, 0x108);

    sTitleTasks[TASK_TITLE_MENU] = Task_GetId(task);
    task->state = TITLE_MENU_START;
    task->delay = 0;
    Flag_Clear(FLAG_TITLE_MENU_CLOSED);
    Menu_SetOpen(MENU_TITLE);
}

/* 0x022A6694 task: the menus, the choice of boy or girl and the name of the player. SCRIPT_VAR_TITLE_CHOICE gets a TITLE_CHOICE_; the
 * script does the rest */
void TitleMenu_Task(void)
{
    TitleMenuTask *task = Task_GetCurrent();

    if (task->delay != 0) {
        task->delay--;
        return;
    }

    switch (task->state) {
    case TITLE_MENU_START:
        Font_LoadSub(FONT_00, -1, 15);
        Character_StartSub();
        Window_SetLayersSub(0, 1);
        task->hasSave = Script_GetVar(SCRIPT_VAR_MENU);
        task->titleRow = Flag_Test(FLAG_SAVE_EXISTS) != 0 ? 1 : 0;
        task->wifiRow = 0;
        task->friendRow = 0;
        task->brightness = 0;
        TitleList_Open(9, 14, 1);
        task->state++;
        return;
    case TITLE_MENU_DARKEN:
        task->brightness--;
        if (task->brightness <= -15) {
            task->delay = 20;
            task->state = TITLE_MENU_ROWS;
        }
        Palette_SetBrightnessSub(COLORS_BG, 0x90, task->brightness);
        Palette_MarkChangedSub();
        return;
    case TITLE_MENU_ROWS:
        TitleList_ShowChoices(TEXT_TITLE_ROWS, task->titleRow, LIST_CHOICES, 14);
        task->state++;
        return;
    case TITLE_MENU_ROWS_ANSWER:
        task->answer = TitleList_GetAnswer();
        task->titleRow = task->answer;
        switch (task->answer) {
        case ANSWER_WAITING:
            break;
        case 0: /* the rows of TEXT_TITLE_ROWS */
            Sound_PlayEffect(SOUND_CONFIRM);
            if (task->hasSave == 0) {
                task->state = TITLE_MENU_HERO;
                return;
            }
            task->message = Text_Get(gMixedTexts, MIXED_TEXT_NEW_SAVE_WARNING);
            task->nextState = TITLE_MENU_HERO;
            task->state = TITLE_MENU_MESSAGE;
            return;
        case 1:
            Sound_PlayEffect(SOUND_CONFIRM);
            if (task->hasSave != 0) {
                Script_SetVar(SCRIPT_VAR_TITLE_CHOICE, TITLE_CHOICE_CONTINUE);
                task->state = TITLE_MENU_BRIGHTEN;
                return;
            }
            task->nextState = TITLE_MENU_ROWS;
            task->message = Text_Get(gMixedTexts, MIXED_TEXT_NO_SAVE_DATA);
            task->state = TITLE_MENU_MESSAGE;
            return;
        case 2:
            Sound_PlayEffect(SOUND_CONFIRM);
            task->wifiRow = 0;
            task->state = TITLE_MENU_WIFI;
            return;
        case 3:
        case ANSWER_CANCELLED:
            Sound_PlayEffect(SOUND_CANCEL);
            Script_SetVar(SCRIPT_VAR_TITLE_CHOICE, TITLE_CHOICE_BACK);
            task->answer = ANSWER_CANCELLED;
            task->state = TITLE_MENU_BRIGHTEN;
            return;
        }
        break;
    case TITLE_MENU_HERO:
        TitleList_ShowChoices(TEXT_HEROES, 0, LIST_HEROES, 14);
        task->state++;
        return;
    case TITLE_MENU_HERO_ANSWER:
        task->answer = TitleList_GetAnswer();
        switch (task->answer) {
        case ANSWER_WAITING:
            return;
        case HERO_BOY:
        case HERO_GIRL:
            SaveData_Start();
            Player_SetHero(task->answer);
            task->delay = 30;
            task->state++;
            return;
        case ANSWER_CANCELLED:
            task->titleRow = 0;
            task->state = TITLE_MENU_ROWS;
            return;
        }
        return;
    case TITLE_MENU_NAME:
        TitleList_Close();
        NameEntry_SetUp(NAME_ENTRY_PLAYER, NAME_ENTRY_FROM_MENU, 5, (u16 *)gSaveData.name);
        NameEntry_UseSubScreen();
        NameEntry_SetPalettes(9, 0);
        NameEntry_Start();
        task->state++;
        return;
    case TITLE_MENU_NAME_DONE:
        if (NameEntry_IsDone() == 0) {
            return;
        }
        Script_SetVar(SCRIPT_VAR_TITLE_CHOICE, TITLE_CHOICE_NEW_GAME);
        task->delay = 0x10;
        task->state = TITLE_MENU_BRIGHTEN;
        return;
    case TITLE_MENU_WIFI:
        TitleList_ShowChoices(TEXT_WIFI_ROWS, task->wifiRow, LIST_CHOICES | LIST_DISK, 14);
        task->state++;
        return;
    case TITLE_MENU_WIFI_ANSWER:
        task->answer = TitleList_GetAnswer();
        task->wifiRow = task->answer;
        switch (task->answer) {
        case 0: /* the rows of TEXT_WIFI_ROWS */
            Script_SetVar(SCRIPT_VAR_TITLE_CHOICE, TITLE_CHOICE_WIFI_SETUP);
            task->state = TITLE_MENU_BRIGHTEN;
            break;
        case 1:
            if (task->hasSave != 0) {
                Sound_PlayEffect(SOUND_CONFIRM);
                Script_SetVar(SCRIPT_VAR_TITLE_CHOICE, TITLE_CHOICE_SHOW_FRIEND_CODE);
                task->state = TITLE_MENU_BRIGHTEN;
            } else {
                task->state++;
            }
            break;
        case 2:
            if (task->hasSave != 0) {
                Sound_PlayEffect(SOUND_CONFIRM);
                Script_SetVar(SCRIPT_VAR_TITLE_CHOICE, TITLE_CHOICE_FRIEND_ROSTER);
                task->state = TITLE_MENU_BRIGHTEN;
            } else {
                task->state++;
            }
            break;
        case 3:
            if (task->hasSave != 0) {
                if (Stub_GetFriendCount() < MAX_FRIENDS) {
                    task->state = TITLE_MENU_FRIEND;
                } else {
                    task->nextState = TITLE_MENU_WIFI;
                    task->message = Dialog_GetSystemText(SYSTEM_TEXT_ROSTER_FULL);
                    task->state = TITLE_MENU_MESSAGE;
                }
            } else {
                task->state++;
            }
            break;
        case 4:
            if (task->hasSave != 0) {
                TitleList_Close();
                task->state = TITLE_MENU_RENAME;
            } else {
                task->state++;
            }
            break;
        case 5:
        case ANSWER_CANCELLED:
            Sound_PlayEffect(SOUND_CANCEL);
            task->titleRow = 2;
            task->state = TITLE_MENU_ROWS;
            break;
        }
        task->delay = 2;
        return;
    case TITLE_MENU_WIFI_NO_SAVE:
        task->nextState = TITLE_MENU_WIFI;
        task->message = Text_Get(gMixedTexts, MIXED_TEXT_NO_SAVE_DATA);
        task->state = TITLE_MENU_MESSAGE;
        return;
    case TITLE_MENU_RENAME:
        NameEntry_SetUp(NAME_ENTRY_PLAYER, NAME_ENTRY_FROM_MENU, 5, (u16 *)gSaveData.name);
        NameEntry_UseSubScreen();
        NameEntry_SetPalettes(9, 0);
        NameEntry_Start();
        task->state++;
        return;
    case TITLE_MENU_RENAME_DONE:
        if (NameEntry_IsDone() == 0) {
            return;
        }
        Game_ForbidReset();
        Game_ForbidSleep();
        SaveDialog_Start(SAVE_DIALOG_SUB, 4, 10, -1);
        task->state++;
        return;
    case TITLE_MENU_RENAME_SAVED:
        if (SaveDialog_GetResult() != SAVE_DIALOG_SAVED) {
            return;
        }
        Game_AllowReset();
        Game_AllowSleep();
        TitleList_Open(9, 14, 1);
        task->state = TITLE_MENU_ROWS;
        return;
    case TITLE_MENU_FRIEND:
        TitleList_ShowChoices(TEXT_FRIEND_ROWS, task->friendRow, LIST_CHOICES, 14);
        task->state++;
        return;
    case TITLE_MENU_FRIEND_ANSWER:
        task->answer = TitleList_GetAnswer();
        switch (task->answer) {
        case ANSWER_WAITING:
            break;
        case 0: /* the rows of TEXT_FRIEND_ROWS */
            Sound_PlayEffect(SOUND_CONFIRM);
            Script_SetVar(SCRIPT_VAR_TITLE_CHOICE, TITLE_CHOICE_TRADE);
            task->state = TITLE_MENU_BRIGHTEN;
            return;
        case 1:
            Sound_PlayEffect(SOUND_CONFIRM);
            Script_SetVar(SCRIPT_VAR_TITLE_CHOICE, TITLE_CHOICE_ENTER_FRIEND_CODE);
            task->state = TITLE_MENU_BRIGHTEN;
            return;
        case 2:
        case ANSWER_CANCELLED:
            Sound_PlayEffect(SOUND_CANCEL);
            task->state = TITLE_MENU_WIFI;
            return;
        }
        break;
    case TITLE_MENU_MESSAGE:
        TitleList_ShowMessage(task->message, 2, SOUND_ERROR);
        task->state++;
        return;
    case TITLE_MENU_MESSAGE_READ:
        if (Touch_IsTapped() == 0 && (Keys_Pressed() & KEY_A) == 0) {
            return;
        }
        Sound_PlayEffect(SOUND_CONFIRM);
        task->delay = 30;
        task->state = task->nextState;
        return;
    case TITLE_MENU_BRIGHTEN:
        task->brightness++;
        if (task->brightness >= 0) {
            TitleList_Close();
            if (task->answer != ANSWER_CANCELLED) {
                Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 1, 1);
                Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 1, 1);
                Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, 0, 1, 1);
                Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 1, 1);
                Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 1, 1);
                Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, 0, 1, 1);
            }
            task->state++;
            return;
        }
        Palette_SetBrightnessSub(COLORS_BG, 0x90, task->brightness);
        Palette_MarkChangedSub();
        return;
    case TITLE_MENU_END:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1 || Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        if (task->answer != ANSWER_CANCELLED) {
            Screen_ClearMain();
            Screen_ClearSub();
        }
        TitleMenu_Close();
        return;
    }
}

/* 0x022A7098 closes a window and a graphic whose numbers this file never sets */
void TitleMenu_Close(void)
{
    TitleMenuTask *task;

    if (Menu_IsOpen(MENU_TITLE) == 0) {
        return;
    }
    task = Task_GetById(sTitleTasks[TASK_TITLE_MENU]);
    if (task->window != NO_WINDOW) {
        Window_Close(task->window);
    }
    Graphic_Release(task->graphic);
    Font_ReleaseSub(FONT_B00);
    Font_ReleaseSub(FONT_00);
    Character_StopSub();
    Task_End(task);
    Flag_Set(FLAG_TITLE_MENU_CLOSED);
    Menu_SetClosed(MENU_TITLE);
}

/* 0x022A710C starts the list on the sub screen. The palettes: of the frame, of the font, the first of three for the sprites */
void TitleList_Open(s16 graphicPalette, s16 fontPalette, s16 spritePalette)
{
    TitleListTask *task;

    if (sTitleTasks[TASK_TITLE_LIST] != 0) {
        return;
    }
    task = Task_Create(TitleList_Task, 300);
    task->state = TITLE_LIST_START;
    task->delay = 0;
    task->text = -1;
    task->graphicPalette = graphicPalette;
    task->fontPalette = fontPalette;
    task->spritePalette = spritePalette;
    sTitleTasks[TASK_TITLE_LIST] = Task_GetId(task);
}

/* 0x022A7170 task: shows rows, a message or the two heroes when it is asked to, and waits for the answer */
void TitleList_Task(void)
{
    TitleListTask *task;
    ListWindow *window;
    MapCharacter *hero;
    WindowDescStart desc;
    s32 rowCount;
    s32 i;

    task = Task_GetCurrent();
    if (ChoiceBox_GetAnswer() == ANSWER_WAITING) {
        return;
    }
    if (task->delay != 0) {
        task->delay--;
        return;
    }
    switch (task->state) {
    case TITLE_LIST_START:
        task->shown = 0;
        task->text = -1;
        task->cursor = 0;
        task->answer = ANSWER_WAITING;
        task->message = 0;
        TextFile_BeginNothing();
        Font_LoadSub(FONT_B00, -1, task->fontPalette);
        task->graphic = WindowGraphic_LoadSub(0x100, NEW_TILES, task->graphicPalette);
        desc = *(WindowDescStart *)&sTitleListWindow;
        desc.graphic = task->graphic;
        Window_Open(&desc);
        Window_AddSprite(0x26d, AWAY, AWAY, task->spritePalette, 0, 0x3f, 1, 0, task->window, LIST_SPRITE_ROW);
        Window_SetSpriteAnimLoops(task->window, LIST_SPRITE_ROW, 0, 0);
        Window_AddSprite(0x15a, AWAY, AWAY, task->spritePalette + 1, 0, 0x3f, 1, 0, task->window, LIST_SPRITE_NEXT);
        Window_AddSprite(0x212, AWAY, AWAY, task->spritePalette + 2, 0, 0x40, 0, 0, task->window, LIST_SPRITE_DISK);
        task->blinkEffect = PaletteBlink_StartSub(task->spritePalette * 16 + COLORS_OBJ, 16, COLOR_WHITE, 80, 1, 1,
            PALETTE_ENDLESS);
        task->heroes[HERO_BOY] = Character_CreateSub(2, AWAY, AWAY, 0);
        task->heroes[HERO_GIRL] = Character_CreateSub(3, AWAY, AWAY, 1);
        hero = Character_GetSub(task->heroes[HERO_BOY]);
        hero->priority = 1;
        hero->order = 0x40;
        hero = Character_GetSub(task->heroes[HERO_GIRL]);
        hero->priority = 1;
        hero->order = 0x40;
        Blend_SetAgainstRestSub(2, 50, 20);
        task->state = TITLE_LIST_IDLE;
        return;

    case TITLE_LIST_IDLE:
        if (task->text == -1 && task->message == 0) {
            return;
        }
        task->answer = ANSWER_WAITING;
        task->shown = 0;
        if (task->cursor != 0) {
            Cursor_End(task->cursor);
            task->cursor = 0;
        }
        for (i = 0; i < LIST_SPRITES; i++) {
            Window_SetSpritePosition(task->window, i, AWAY, AWAY);
        }
        hero = Character_GetSub(task->heroes[HERO_BOY]);
        hero->x = AWAY;
        hero->y = AWAY;
        hero = Character_GetSub(task->heroes[HERO_GIRL]);
        hero->x = AWAY;
        hero->y = AWAY;
        Window_FillText((u8)task->window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        Window_FillFrame((u8)task->window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        Window_Redraw(task->window);
        task->delay = 10;
        task->state++;
        return;

    case TITLE_LIST_SHOW:
        Sound_PlayEffect(task->sound);
        window = Window_Get(task->window);
        if (task->message != 0) {
            task->shown |= LIST_MESSAGE;
            rowCount = TitleList_DrawRows(task->window, task->graphic, task->message);
            Window_SetSpritePosition(task->window, LIST_SPRITE_NEXT, 120, 184);
        } else {
            rowCount = TitleList_DrawRows(task->window, task->graphic, Text_GetByNumber(task->text));
        }
        task->rowCount = rowCount;
        if (task->flags & LIST_DISK) {
            Window_SetSpritePosition(task->window, LIST_SPRITE_DISK, 16, 88);
        }
        if (task->flags & LIST_CHOICES) {
            task->row = task->startRow;
            if (task->row < 0 || task->row >= rowCount) {
                task->row = 0;
            }
            task->cursor = Cursor_Create(0, task->row, TitleList_UpdateRows);
            for (i = 0; i < rowCount; i++) {
                Cursor_AddRect(window->x * 8 + 32, (window->y + window->height - 1) * 8 - (rowCount - i) * 16, 192, 16, 0,
                    task->cursor);
            }
            task->state = TITLE_LIST_RUNS;
        } else if (task->flags & LIST_HEROES) {
            task->row = HERO_BOY;
            Palette_SetBrightnessSub(COLORS_OBJ_EXT, 16, 0);
            Palette_SetBrightnessSub(COLORS_OBJ_EXT + 16, 16, -15);
            Palette_MarkChangedSub();
            task->cursor = Cursor_Create(0, 0, TitleList_UpdateHeroes);
            Cursor_AddRect(60, 152, 40, 32, 0, task->cursor);
            Cursor_AddRect(140, 152, 40, 32, 0, task->cursor);
            hero = Character_GetSub(task->heroes[HERO_BOY]);
            hero->x = 72;
            hero->y = 180;
            hero = Character_GetSub(task->heroes[HERO_GIRL]);
            hero->x = 146;
            hero->y = 180;
            task->state = TITLE_LIST_RUNS;
        } else {
            task->state = TITLE_LIST_IDLE;
        }
        task->message = 0;
        task->text = -1;
        task->startRow = -1;
        task->flags = 0;
        return;

    case TITLE_LIST_RUNS:
        if (task->answer == ANSWER_WAITING) {
            return;
        }
        if (task->cursor != 0) {
            Cursor_End(task->cursor);
            task->cursor = 0;
        }
        task->state = TITLE_LIST_IDLE;
        return;

    case TITLE_LIST_END:
        TitleList_Close();
        return;

    default:
        return;
    }
}

/* 0x022A7798 CursorFn of the two heroes: takes the answer and darkens the one that the cursor is not on. The first parameter is not used.
 * (s16) at both Palette_SetBrightnessSub calls: the ROM extends the value here; the parameter itself is wide */
void TitleList_UpdateHeroes(u8 result, s32 hero, void *cursor)
{
    s32 choice;
    s32 i;
    TitleListTask *task;
    s32 keys;

    keys = Keys_Pressed();
    task = Task_GetById(sTitleTasks[TASK_TITLE_LIST]);
    if (task->answer != ANSWER_WAITING) {
        return;
    }
    choice = Cursor_GetChoice(cursor);
    if (keys & KEY_B) {
        task->answer = ANSWER_CANCELLED;
        Sound_PlayEffect(SOUND_CANCEL);
    } else if (choice > -1) {
        task->answer = choice;
        Sound_PlayEffect(SOUND_CONFIRM);
    }
    if (task->row == hero) {
        return;
    }
    for (i = 0; i < HEROES; i++) {
        Character_GetSub(task->heroes[i]);
        Palette_SetBrightnessSub((s16)(i * 16 + COLORS_OBJ_EXT), 16, -15);
    }
    Palette_SetBrightnessSub((s16)(hero * 16 + COLORS_OBJ_EXT), 16, 0);
    Palette_MarkChangedSub();
    task->row = hero;
}

/* 0x022A7884 CursorFn of the rows: takes the answer and moves the sprite. result, row: as in PackChoice_UpdateCursor. The minus in front of
 * the window's number at the end does no harm, because the number is 0 */
void TitleList_UpdateRows(s32 result, s32 row)
{
    TitleListTask *task;
    s32 keys;
    s32 newRow;
    ListWindow *window;

    task = Task_GetById(sTitleTasks[TASK_TITLE_LIST]);
    if (task == 0) {
        return;
    }
    if (task->state != TITLE_LIST_RUNS || task->answer != ANSWER_WAITING) {
        return;
    }
    window = Window_Get(task->window);
    newRow = task->row;
    keys = Keys_Pressed();
    if ((keys & KEY_A) || (Touch_IsTapped() != 0 && result >= 0)) {
        Sound_PlayEffect(SOUND_CONFIRM);
        task->answer = row;
    } else if (keys & KEY_B) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->answer = ANSWER_CANCELLED;
    } else if (result >= 0) {
        newRow = result;
    }
    task->row = newRow;
    Window_SetSpritePosition(-task->window, LIST_SPRITE_ROW, window->x * 8 + 32,
        (window->y + window->height - 1) * 8 - (task->rowCount - newRow) * 16);
}

/* 0x022A7970 writes a text at the bottom of the window, each of its lines on a strip of the graphic, and answers the number of lines */
s32 TitleList_DrawRows(s32 window, s32 graphic, u16 *text)
{
    Rect16 area;
    s32 lines;
    s32 i;
    ListWindow *place;

    area = sTitleRowArea;
    place = Window_Get(window);
    Window_FillText((u8)window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_FillFrame((u8)window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    if (text != 0) {
        lines = Text_CountLines(text);
        for (i = 0; i < lines; i++) {
            Window_DrawFrameGraphic(window, graphic, area, 0, place->y + place->height - (i + 1) * 2 - 1);
        }
        Window_DrawText(window, 0, place->y + place->height - lines * 2 - 1, 32, lines * 2, text, 0, FONT_B00,
            DRAW_WHITE | DRAW_CENTERED);
    } else {
        lines = 0;
    }
    Window_Redraw(window);
    return lines;
}

/* 0x022A7AE0 row or hero, ANSWER_CANCELLED, or ANSWER_WAITING as long as there is none */
s32 TitleList_GetAnswer(void)
{
    TitleListTask *task;
    s32 answer = ANSWER_WAITING;

    if (sTitleTasks[TASK_TITLE_LIST] != 0) {
        task = Task_GetById(sTitleTasks[TASK_TITLE_LIST]);
        if (task->state == TITLE_LIST_IDLE) {
            answer = task->answer;
        }
    }
    return answer;
}

/* 0x022A7B14 text: number of a text with one row in each line; flags: LIST_; sound: played when the rows come */
void TitleList_ShowChoices(s32 text, s32 startRow, u16 flags, u16 sound)
{
    TitleListTask *task;

    if (sTitleTasks[TASK_TITLE_LIST] == 0) {
        return;
    }
    task = Task_GetById(sTitleTasks[TASK_TITLE_LIST]);
    task->text = text;
    task->startRow = startRow;
    task->flags = flags;
    task->sound = sound;
    task->answer = ANSWER_WAITING;
}

/* 0x022A7B5C shows a text that nobody can answer; startRow has no effect with it */
void TitleList_ShowMessage(u16 *message, s32 startRow, u16 sound)
{
    TitleListTask *task;

    if (sTitleTasks[TASK_TITLE_LIST] == 0) {
        return;
    }
    task = Task_GetById(sTitleTasks[TASK_TITLE_LIST]);
    task->message = message;
    task->startRow = startRow;
    task->flags = LIST_MESSAGE;
    task->sound = sound;
    task->answer = ANSWER_WAITING;
}

/* 0x022A7BA4 */
void TitleList_Close(void)
{
    TitleListTask *task;

    if (sTitleTasks[TASK_TITLE_LIST] == 0) {
        return;
    }
    task = Task_GetById(sTitleTasks[TASK_TITLE_LIST]);
    if (task->cursor != 0) {
        Cursor_End(task->cursor);
    }
    PaletteEffect_EndSub(task->blinkEffect);
    Character_RemoveSub(task->heroes[HERO_BOY]);
    Character_RemoveSub(task->heroes[HERO_GIRL]);
    Window_Close(task->window);
    Font_ReleaseSub(FONT_B00);
    Graphic_Release(task->graphic);
    Blend_EndSub();
    TextFile_EndNothing();
    Task_End(task);
    sTitleTasks[TASK_TITLE_LIST] = 0;
}
