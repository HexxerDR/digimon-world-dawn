/* "There is no room for something new": three screens on which the player decides what to keep. The new things stand in a list
 * on the left, what is there already in a list on the right, and two entries can change places. All of overlay 13, 50
 * functions, 0x022A4CA0-0x022AA52C.
 *
 *   MoveScreen_   0x022A4CA0-0x022A662C   new moves ("skills") for a Digimon that knows four
 *   EquipScreen_  0x022A6D18-0x022A8544   new equipment for a player who owns 99 pieces
 *   GoodsScreen_  0x022A85D0-0x022A94B4   new farm goods for a player who owns 50
 *   NewEntryScreen_                       the help text, used by all three
 *   NewItemShow_, NewMovesShow_           0x022A9E74-0x022AA4A8, tasks that the script starts
 * The tasks of the three screens are in scene_switch.c (MoveScreen_Start, EquipScreen_Start for equipment, GoodsScreen_Start): each
 * calls _Init once, _Run every frame until done is set, then _End.
 *
 *   .rodata 0x022AA52C-0x022AB1E0   the unit in GoodsScreen_DrawInfo, the "???" of MoveScreen_DrawInfo, the level text of
 *                                   EquipScreen_DrawInfo, the ranks in GoodsScreen_DrawInfo, the text table
 *   .data   0x022AB1E0-0x022AB9C0, .bss 0x022AB9C0-0x022AC300
 * Built with -ipa file: only then are the tables sorted by size over the whole file, as in the ROM. */

#include "types.h"
#include "nitro_hwreg.h"
#include "shared/battle.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- types ---- */

/* record of a Digimon, 0x164 bytes: the parts of DigimonData read here */
typedef struct DigimonPart {
    s32 id; /* 0x00: 0 = none */
    s32 species; /* 0x04 */
    u16 name[9]; /* 0x08 */
    u8 pad1a[0x3a];
    u16 moves[7]; /* 0x54: only the first OWN_MOVES are changed here; NO_MOVE = free */
} DigimonPart;

/* Work area of the three screens (scene_switch.c makes the tasks; its ScreenTask has the step at 0x64). "Left list" = the new things,
 * "right list" = what the Digimon or the player has already. */
typedef struct NewEntryTask {
    u8 pad0[0x1c];
    u8 mainBackground[0x18]; /* 0x1c: files of the background */
    u8 subBackground[0x18]; /* 0x34 */
    s32 subCycle; /* 0x4c: running colours of the background */
    u8 pad50[4];
    s32 mainCycle; /* 0x54 */
    u8 pad58[4];
    DigimonPart *digimon; /* 0x5c: moves only: the Digimon that learns them */
    u16 phase; /* 0x60: MOVES_..., EQUIP_... or GOODS_... */
    u16 state; /* 0x62: MOVE_INPUT_..., EQUIP_INPUT_... or GOODS_INPUT_... */
    u8 pad64[2];
    u16 newMoves[7]; /* 0x66: moves only: the left list; four are used */
    u16 ownMoves[7]; /* 0x74: moves only: the filled places of DigimonPart.moves; only written */
    u16 ownMoveCount; /* 0x82 */
    u16 newEquipment[5]; /* 0x84: equipment only */
    u16 done; /* 0x8e: not 0 = the screen is over, arm9 ends it */
    u8 leftRow; /* 0x90: row of the cursor in the left list; leftCount = on the button for leaving */
    u8 rightRow; /* 0x91: row of the cursor in the right list */
    u8 windows[6]; /* 0x92: by WINDOW_NEW_INFO ... */
    s8 graphics[6]; /* 0x98: their graphics */
    s8 mainFont; /* 0x9e */
    s8 subFont; /* 0x9f */
    u8 pada0[2];
    u16 openWindows; /* 0xa2: bit n = window n is open */
    u8 leftCount; /* 0xa4: filled rows of the left list */
    u8 rightCount; /* 0xa5: entries of the right list */
    u8 topRow; /* 0xa6: first entry that the right list shows */
    u8 topRowMax; /* 0xa7: its largest value */
    u8 pada8[2];
    u16 walkState; /* 0xaa: moves only: WALK_... */
} NewEntryTask;

/* like WindowDesc, but graphic is signed here */
typedef struct EntryWindowDesc {
    u16 flags;
    s32 x; /* 0x04 */
    s32 y;
    s8 graphic; /* 0x0c */
    s32 graphicX; /* 0x10 */
    s32 graphicY;
    s32 width;
    s32 height;
    u16 textFill; /* 0x20 */
    u16 frameFill;
    u16 textTiles;
    u16 frameTiles;
    u16 objTiles;
    s32 callback; /* 0x2c */
} EntryWindowDesc;

/* The save data, only its goods and equipment, and the equipment without a length: with the length that SaveData has,
 * EquipScreen_SortEquip gets two instructions in another order. So this file leaves out save_block.h */
typedef struct SaveDataPart {
    u8 pad0[0x3c14];
    SaveItem farmGoods[SAVE_GOODS_COUNT]; /* 0x3c14 */
    u8 pad3ffc[0x90];
    ItemSlot equipment[]; /* 0x408c: BAG_EQUIPS of them */
} SaveDataPart;
extern SaveDataPart gSaveData;

/* record of a move (Move_GetRecord), the parts read here */
typedef struct MoveInfo {
    u8 pad0[2];
    s16 mpCost; /* 0x02 */
    u8 element; /* 0x04: ELEMENT_... */
    u8 pad5;
    u8 effectType; /* 0x06: MOVE_EFFECT_... */
    u8 pad7;
    s16 value; /* 0x08 */
    u8 padA[6];
    u32 otherBits : 24; /* 0x10 */
    u32 place5 : 1; /* bits 24 to 28: which of the five places in a row the move reaches */
    u32 place4 : 1;
    u32 place3 : 1;
    u32 place2 : 1;
    u32 place1 : 1;
    u32 bits29 : 2;
    u32 isFixed : 1; /* the range can not be moved */
} MoveInfo;

/* record of equipment (Equip_GetRecord), the parts read here */
typedef struct EquipInfo {
    u8 pad0[2];
    u8 level; /* 0x02: level that a Digimon needs */
    u8 family; /* 0x03: FAMILY_... that can wear it, from FAMILY_UNKNOWN on every one */
} EquipInfo;

/* character on a map (Character_GetSub), the parts used here */
typedef struct ScreenCharacter {
    u8 pad0[2];
    u16 x; /* 0x02 */
    u8 pad4[0x80];
    u16 priority; /* 0x84 */
} ScreenCharacter;

/* what goods do: the parts of FarmEffect read here */
typedef struct GoodsEffectPart {
    u16 kind; /* EFFECT_...: low byte = what changes */
    u8 pad2[8];
    s16 max; /* 0x0a: no rise above this one, below 0 = the largest value there is */
} GoodsEffectPart;

/* two letters, or one and the end mark */
typedef struct TwoLetters {
    u16 letters[2];
} TwoLetters;

/* the Digimon that walks over the sub screen while the player chooses moves */
typedef struct MoveScreenWalker {
    u16 character;
    s32 x;
    s32 timer; /* frames in the present state */
} MoveScreenWalker;

/* work area of NewItemShow_Task */
typedef struct NewItemShowTask {
    u8 pad0[0x10];
    void (*onEnd)(void); /* 0x10 */
    u8 pad14[8];
    s32 state; /* 0x1c: SHOW_... */
    s32 wait; /* 0x20: frames before it goes on; it is only ever set to 0 */
    u16 unused24; /* the flags of NewMovesShowTask, not used here */
    u8 scriptThread; /* 0x26: sleeps until the screen is over, NO_THREAD = none */
    u8 pad27[5];
    u16 item; /* 0x2c: farm goods below FIRST_ITEM_ID, else equipment */
} NewItemShowTask;

/* work area of NewMovesShow_Task */
typedef struct NewMovesShowTask {
    u8 pad0[0x10];
    void (*onEnd)(void); /* 0x10 */
    u8 pad14[8];
    s32 state; /* 0x1c: SHOW_... */
    s32 wait; /* 0x20: frames before it goes on; it is only ever set to 0 */
    u16 flags; /* 0x24: SHOW_MAP_CLOSED */
    u8 scriptThread; /* 0x26: sleeps until the task is over, NO_THREAD = none */
    u8 pad27;
    s32 digimonIndex; /* 0x28: the Digimon it is at */
    u16 noRoom[7]; /* 0x2c: its new moves without room, NO_MOVE = none */
    u16 pad3a;
    s32 noRoomCount; /* 0x3c */
} NewMovesShowTask;

/* ---- constants ---- */

/* bits of NewEntryTask.openWindows and places in NewEntryTask.windows */
enum {
    WINDOW_NEW_INFO = 0,                /* sub screen, left: about the new thing */
    WINDOW_OWN_INFO = 1,                /* sub screen, right */
    WINDOW_NEW_LIST = 2,                /* main screen, left */
    WINDOW_OWN_LIST = 3,                /* main screen, right */
    WINDOW_HELP = 4,                    /* main screen: what to do now */
    WINDOW_NAME = 5                     /* sub screen: name of the Digimon, moves only */
};
/* NewEntryScreen_OpenHelp: which text */
enum {
    HELP_MOVES_NEW = 0,                 /* "Select the skill you want to learn" */
    HELP_MOVES_OWN = 1,                 /* "Which skill do you want to swap it with?" */
    HELP_EQUIP_NEW = 2,                 /* "Select the equipment you want to receive" */
    HELP_EQUIP_OWN = 3,                 /* "Which equipment do you want to swap it with?" */
    HELP_GOODS_NEW = 4,                 /* "Select the farm goods you would like to have" */
    HELP_GOODS_OWN = 5                  /* "Which farm goods do you want to swap with?" */
};
/* gNewEntryScreenTexts. Of its 79 texts only these are used here */
enum {
    TEXT_ASK_SWAP_MOVES = 0x0b,         /* "Can't learn any new skills / Do you want to swap with an equipped skill?" */
    TEXT_ASK_LEARN = 0x0c,              /* "Do you want to learn a new skill?" */
    TEXT_ASK_ABANDON = 0x0d,            /* "Do you want to abandon all these skills?" */
    TEXT_ASK_DISCARD_EQUIP = 0x10,      /* "Proceed with discarding this equipment?" */
    TEXT_HELP_EQUIP_NEW = 0x11,
    TEXT_HELP_EQUIP_OWN = 0x12,
    TEXT_HELP_MOVES_NEW = 0x13,
    TEXT_HELP_MOVES_OWN = 0x14,
    TEXT_DISCARD = 0x17,
    TEXT_DONT_DISCARD = 0x18,
    TEXT_SWAP = 0x19,
    TEXT_DONT_SWAP = 0x1a,
    TEXT_DONT_LEARN = 0x1b,
    TEXT_LEARN = 0x1c,
    TEXT_ASK_DISCARD_GOODS = 0x22,      /* "Do you want to throw away these farm goods?" */
    TEXT_HELP_GOODS_NEW = 0x23,
    TEXT_HELP_GOODS_OWN = 0x24,
    TEXT_GOODS_RANK = 0x25,
    TEXT_DATA_SIZE = 0x26,
    TEXT_EFFECT = 0x27,
    TEXT_MAX_POINTS = 0x28
};
/* NewEntryTask.phase of the moves. 3 is not used */
enum {
    MOVES_START = 0,
    MOVES_FADING_IN = 1,
    MOVES_OVER = 2,
    MOVES_ASK_SWAP = 4,
    MOVES_WAIT_SWAP = 5,
    MOVES_ASK_LEARN = 6,
    MOVES_WAIT_LEARN = 7,
    MOVES_OPEN_LISTS = 8,
    MOVES_CHOOSE = 9,
    MOVES_ASK_ABANDON = 10,
    MOVES_WAIT_ABANDON = 11,
    MOVES_FADE_OUT = 12,
    MOVES_FADING_OUT = 13
};
/* NewEntryTask.phase of the equipment. 4 and 5 do nothing */
enum {
    EQUIP_START = 0,
    EQUIP_FADING_IN = 1,
    EQUIP_OVER = 2,
    EQUIP_CHOOSE = 3,
    EQUIP_FADE_OUT = 6,
    EQUIP_FADING_OUT = 7
};
/* NewEntryTask.phase of the farm goods. 1 does nothing */
enum {
    GOODS_START = 0,
    GOODS_FADE_IN = 2,
    GOODS_FADING_IN = 3,
    GOODS_CHOOSE = 4,
    GOODS_FADE_OUT = 5,
    GOODS_FADING_OUT = 6
};
/* NewEntryTask.state of the moves */
enum {
    MOVE_INPUT_NEW = 0,
    MOVE_INPUT_OWN = 1,
    MOVE_INPUT_SWAP = 2
};
/* NewEntryTask.state of the equipment */
enum {
    EQUIP_INPUT_NEW = 0,
    EQUIP_INPUT_OWNED = 1,
    EQUIP_INPUT_SWAP = 2,
    EQUIP_INPUT_ASK = 3,
    EQUIP_INPUT_WAIT = 4
};
/* NewEntryTask.state of the farm goods */
enum {
    GOODS_INPUT_START = 0,
    GOODS_INPUT_NEW = 1,
    GOODS_INPUT_LIFT_PEN = 2,           /* waits until the pen is up, else the same touch would count in the right list */
    GOODS_INPUT_OWNED = 3,
    GOODS_INPUT_SWAP = 4,
    GOODS_INPUT_ASK = 5,
    GOODS_INPUT_WAIT = 6
};
/* places in gMoveScreenSprites. The first 26 stand on the sub screen, for the left and the right move by turns */
enum {
    MOVE_SPRITE_ELEMENTS_NEW = 0x08,    /* 8 icons, by ELEMENT_ */
    MOVE_SPRITE_ELEMENTS_OWN = 0x10,
    MOVE_SPRITE_RANGE_NEW = 0x18,       /* the five places that a move reaches; MoveScreen_ColorRange */
    MOVE_SPRITE_RANGE_OWN = 0x19,
    MOVE_SPRITE_OK = 0x1a,
    MOVE_SPRITE_LEAVE = 0x1b,           /* animation 1 = chosen */
    MOVE_SPRITE_ROWS = 0x1c,            /* 4 icons left, 4 right: element of the move in the row */
    MOVE_SPRITE_CURSOR_NEW = 0x24,      /* two sprites: the left and the right end of the frame */
    MOVE_SPRITE_CURSOR_OWN = 0x26,
    MOVE_SPRITE_RIGHT_SIDE = 0x28,      /* image 608 at the right edge, seen with the right list */
    MOVE_SPRITE_BACK = 0x29,
    MOVE_SPRITES = 0x2a
};
/* touch areas behind the rows: gMoveScreenNewAreas, gMoveScreenOwnAreas */
enum {
    MOVE_AREA_OK = 4,
    MOVE_AREA_LEAVE = 5,                /* left list */
    MOVE_AREA_BACK = 5                  /* right list */
};
/* the same for equipment and farm goods. The areas of the owned goods have no button "back", only B does it */
enum {
    NEW_AREA_OK = 5,
    NEW_AREA_LEAVE = 6,
    OWNED_AREA_OK = 6,
    OWNED_AREA_BACK = 7,                /* equipment; for the goods only what the key B gives */
    EQUIP_AREA_SCROLL_BAR = 8,
    GOODS_AREA_SCROLL_BAR = 7
};
/* the first places in gEquipScreenSprites and gGoodsScreenSprites */
enum {
    LIST_SPRITE_CURSOR_NEW = 0,         /* two sprites: the left and the right end of the frame */
    LIST_SPRITE_CURSOR_OWNED = 2,
    LIST_SPRITE_OK = 4,
    LIST_SPRITE_LEAVE = 5               /* animation 1 = chosen */
};
/* the others in gEquipScreenSprites */
enum {
    EQUIP_SPRITE_BACK = 6,
    EQUIP_SPRITE_FAMILIES_NEW = 7,      /* 8 icons */
    EQUIP_SPRITE_FAMILIES_OWNED = 0x0f,
    EQUIP_SPRITE_KIND_NEW = 0x17,       /* animation: EquipScreen_GetKindIcon */
    EQUIP_SPRITE_KIND_OWNED = 0x18,
    EQUIP_SPRITE_ROWS_NEW = 0x19,
    EQUIP_SPRITE_ROWS_OWNED = 0x1e,
    EQUIP_SPRITE_SLIDER = 0x24,
    EQUIP_SPRITE_SCROLL_BAR = 0x25,
    EQUIP_SPRITES = 0x26
};
/* the others in gGoodsScreenSprites */
enum {
    GOODS_SPRITE_SLIDER = 6,
    GOODS_SPRITE_ROWS_NEW = 7,          /* animation 1 = they stand on a farm */
    GOODS_SPRITE_ROWS_OWNED = 0x0c,
    GOODS_SPRITE_SCROLL_BAR = 0x12,
    GOODS_SPRITES = 0x13
};
/* NewEntryTask.walkState */
enum {
    WALK_START = 0,
    WALK_IN = 1,                        /* to the middle */
    WALK_POSE_1 = 2,
    WALK_POSE_2 = 3,
    WALK_POSE_3 = 4,
    WALK_POSE_4 = 5,
    WALK_STAND = 6,
    WALK_OUT = 7,
    WALK_REMOVE = 100
};
/* state of the two tasks at the end of the file */
enum {
    SHOW_START = 0,
    SHOW_GIVE_ALL = 500,                /* NewMovesShow_Task: every new move has room */
    SHOW_WAIT_SCENE = 500,              /* NewItemShow_Task */
    SHOW_NEXT_DIGIMON = 600,
    SHOW_FADE_OUT = 601,
    SHOW_SAVE_MAP = 602,
    SHOW_CLOSE_MAP = 603,
    SHOW_OPEN_SCREEN = 700,
    SHOW_WAIT_SCREEN = 701,
    SHOW_END = 10000,
    SHOW_RESTORE_MAP = 10001,
    SHOW_FADING_IN = 10002,
    SHOW_MAP_CLOSED = 1                 /* bit of NewMovesShowTask.flags */
};

/* the two colours of each place in the picture of the range, 15 bits (MoveScreen_ColorRange) */
enum {
    COLOR_FREE_A = 0x031f,              /* orange */
    COLOR_FREE_B = 0x115f,
    COLOR_FIXED_A = 0x7f46,             /* blue */
    COLOR_FIXED_B = 0x7d00,
    COLOR_GREY_A = 0x1ce7,
    COLOR_GREY_B = 0x4e73
};

#define OWN_MOVES 4                    /* places of DigimonPart.moves that are filled and swapped here */
#define NEW_ENTRIES 5                   /* rows of the left list for equipment and farm goods */
#define OWNED_ROWS 6                    /* rows that the right list shows of them */
#define NEW_EQUIP_ID (-2)               /* ItemSlot.id of a piece that is not in the bag yet */
#define MOVE_ELEMENTS 8                 /* elements that have an icon */
#define INPUT_NONE 0xff                 /* what the player did: nothing */
#define INPUT_MOVED 0xfe                /* the pen is on a row or on the scroll bar */
#define TEXT_EFFECT_NAMES 0x123         /* system texts: the words for the effects of goods, by EFFECT_... without the group */
#define TEXT_RESIST_ALL 0x142           /* the word taken for EFFECT_RESIST_ALL */

/* ---- the functions of this file ---- */

void MoveScreen_StartWalker(NewEntryTask *task);
void MoveScreen_StopWalker(NewEntryTask *task);
void MoveScreen_UpdateWalker(NewEntryTask *task);
void MoveScreen_OpenName(NewEntryTask *task);
void MoveScreen_OpenInfo(NewEntryTask *task, u16 id, s32 right);
void MoveScreen_OpenList(NewEntryTask *task, s32 right);
void NewEntryScreen_OpenHelp(NewEntryTask *task, s32 help);
void MoveScreen_CloseName(NewEntryTask *task);
void MoveScreen_CloseInfo(NewEntryTask *task, s32 right);
void MoveScreen_CloseList(NewEntryTask *task, s32 right);
void NewEntryScreen_CloseHelp(NewEntryTask *task);
void MoveScreen_DrawInfo(NewEntryTask *task, u16 id, s32 right);
void MoveScreen_DrawList(NewEntryTask *task, s32 right);
void MoveScreen_ColorRange(s32 isFixed, u8 *places, s16 palette);
s32 MoveScreen_HandleInput(NewEntryTask *task);
void EquipScreen_OpenInfo(NewEntryTask *task, s32 kind, s32 right);
void EquipScreen_OpenList(NewEntryTask *task, s32 right);
void EquipScreen_CloseInfo(NewEntryTask *task, s32 right);
void EquipScreen_CloseList(NewEntryTask *task, s32 right);
void EquipScreen_DrawInfo(NewEntryTask *task, s32 kind, s32 right);
void EquipScreen_DrawList(NewEntryTask *task, s32 right);
u16 EquipScreen_GetKindIcon(u32 kind);
void EquipScreen_FillLists(NewEntryTask *task);
s32 EquipScreen_HandleInput(NewEntryTask *task);
void EquipScreen_SortEquip(void);
void GoodsScreen_OpenInfo(NewEntryTask *task, s32 kind, s32 right);
void GoodsScreen_OpenList(NewEntryTask *task, s32 right);
void GoodsScreen_DrawInfo(NewEntryTask *task, s32 kind, s32 right);
void GoodsScreen_DrawList(NewEntryTask *task, s32 right);
void GoodsScreen_CloseInfo(NewEntryTask *task, s32 right);
void GoodsScreen_CloseList(NewEntryTask *task, s32 right);
long GoodsScreen_HandleInput(NewEntryTask *task);
void NewItemShow_OnEnd(void);
void NewItemShow_Task(void);
void NewMovesShow_OnEnd(void);
void NewMovesShow_Task(void);
s32 NewMovesShow_IsRoomShort(void);
s32 NewMovesShow_CountMoves(s32 id);
s32 NewMovesShow_GiveMove(s32 slot, s32 move);

/* ---- tables and variables ---- */

/* .rodata 0x022AA55C the texts of the overlay, by TEXT_...: first the distance of each text from the start of the table (four
 * bytes each), then the texts, two bytes a letter with the low byte first. 0, 0 is a space, 0xff, 0xff the end of a text and
 * 0xfd, 0xff a new line. It is a table of bytes because the compiler puts only those behind the other constants, and
 * aligned(4) because the functions that use it come out right only so. */
const u8 gNewEntryScreenTexts[0xc64] __attribute__((aligned(4))) = {
    0x3c, 1, 0, 0, 0x54, 1, 0, 0, 0x94, 1, 0, 0, 0xd4, 1, 0, 0, 0x16, 2, 0, 0, 0x62, 2, 0, 0,
    0xac, 2, 0, 0, 0xf2, 2, 0, 0, 0x3c, 3, 0, 0, 0x88, 3, 0, 0, 0xc0, 3, 0, 0, 0xde, 3, 0, 0,
    0x6e, 4, 0, 0, 0xb2, 4, 0, 0, 0x04, 5, 0, 0, 0x80, 5, 0, 0, 0xd6, 5, 0, 0, 0x28, 6, 0, 0,
    0x7a, 6, 0, 0, 0xd4, 6, 0, 0, 0x1a, 7, 0, 0, 0x6c, 7, 0, 0, 0x78, 7, 0, 0, 0x8e, 7, 0, 0,
    0x9e, 7, 0, 0, 0xba, 7, 0, 0, 0xc4, 7, 0, 0, 0xda, 7, 0, 0, 0xf2, 7, 0, 0, 0xfe, 7, 0, 0,
    0x06, 8, 0, 0, 0x0c, 8, 0, 0, 0x4e, 8, 0, 0, 0x56, 8, 0, 0, 0x5c, 8, 0, 0, 0xb4, 8, 0, 0,
    0x0e, 9, 0, 0, 0x64, 9, 0, 0, 0x7a, 9, 0, 0, 0x8e, 9, 0, 0, 0x9c, 9, 0, 0, 0xb2, 9, 0, 0,
    0xcc, 9, 0, 0, 0xd2, 9, 0, 0, 0xd8, 9, 0, 0, 0xe6, 9, 0, 0, 0xf2, 9, 0, 0, 0xfe, 9, 0, 0,
    0x08, 10, 0, 0, 0x20, 10, 0, 0, 0x30, 10, 0, 0, 0x3a, 10, 0, 0, 0x4e, 10, 0, 0, 0x5c, 10, 0, 0,
    0x6c, 10, 0, 0, 0x7a, 10, 0, 0, 0x8c, 10, 0, 0, 0x98, 10, 0, 0, 0xa6, 10, 0, 0, 0xbc, 10, 0, 0,
    0xd2, 10, 0, 0, 0xe8, 10, 0, 0, 0xfe, 10, 0, 0, 0x14, 11, 0, 0, 0x2a, 11, 0, 0, 0x40, 11, 0, 0,
    0x56, 11, 0, 0, 0x6c, 11, 0, 0, 0x82, 11, 0, 0, 0x98, 11, 0, 0, 0xaa, 11, 0, 0, 0xbc, 11, 0, 0,
    0xd4, 11, 0, 0, 0xe8, 11, 0, 0, 0xfc, 11, 0, 0, 0x10, 12, 0, 0, 0x22, 12, 0, 0, 0x36, 12, 0, 0,
    0x4c, 12, 0, 0,

    /* 0x00 "Select Menu" */
    0x32, 0, 0x3e, 0, 0x45, 0, 0x3e, 0, 0x3c, 0, 0x4d, 0, 0, 0, 0x2c, 0, 0x3e, 0, 0x47, 0, 0x4e, 0, 0xff, 0xff,
    /* 0x01 "Convert Digimon using scan data" */
    0x22, 0, 0x48, 0, 0x47, 0, 0x4f, 0, 0x3e, 0, 0x4b, 0, 0x4d, 0, 0, 0,
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x46, 0, 0x48, 0, 0x47, 0, 0, 0,
    0x4e, 0, 0x4c, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0, 0,
    0x4c, 0, 0x3c, 0, 0x3a, 0, 0x47, 0, 0, 0, 0x3d, 0, 0x3a, 0, 0x4d, 0, 0x3a, 0, 0xff, 0xff,
    /* 0x02 "Digivolve or degenerate Digimon" */
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x4f, 0, 0x48, 0, 0x45, 0, 0x4f, 0, 0x3e, 0, 0, 0, 0x48, 0, 0x4b, 0, 0, 0,
    0x3d, 0, 0x3e, 0, 0x40, 0, 0x3e, 0, 0x47, 0, 0x3e, 0, 0x4b, 0, 0x3a, 0, 0x4d, 0, 0x3e, 0, 0, 0,
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x46, 0, 0x48, 0, 0x47, 0, 0xff, 0xff,
    /* 0x03 "DNA Digivolve or Armor Digivolve" */
    0x23, 0, 0x2d, 0, 0x20, 0, 0, 0,
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x4f, 0, 0x48, 0, 0x45, 0, 0x4f, 0, 0x3e, 0, 0, 0, 0x48, 0, 0x4b, 0, 0, 0,
    0x20, 0, 0x4b, 0, 0x46, 0, 0x48, 0, 0x4b, 0, 0, 0,
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x4f, 0, 0x48, 0, 0x45, 0, 0x4f, 0, 0x3e, 0, 0xff, 0xff,
    /* 0x04 "Select Digimon you want to digivolve " */
    0x32, 0, 0x3e, 0, 0x45, 0, 0x3e, 0, 0x3c, 0, 0x4d, 0, 0, 0,
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x46, 0, 0x48, 0, 0x47, 0, 0, 0, 0x52, 0, 0x48, 0, 0x4e, 0, 0, 0,
    0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0, 0x4d, 0, 0x48, 0, 0, 0,
    0x3d, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x4f, 0, 0x48, 0, 0x45, 0, 0x4f, 0, 0x3e, 0, 0, 0, 0xff, 0xff,
    /* 0x05 "Select Digimon to DNA digivolve with" */
    0x32, 0, 0x3e, 0, 0x45, 0, 0x3e, 0, 0x3c, 0, 0x4d, 0, 0, 0,
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x46, 0, 0x48, 0, 0x47, 0, 0, 0, 0x4d, 0, 0x48, 0, 0, 0,
    0x23, 0, 0x2d, 0, 0x20, 0, 0, 0,
    0x3d, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x4f, 0, 0x48, 0, 0x45, 0, 0x4f, 0, 0x3e, 0, 0, 0,
    0x50, 0, 0x42, 0, 0x4d, 0, 0x41, 0, 0xff, 0xff,
    /* 0x06 "Digimon after being DNA digivolved" */
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x46, 0, 0x48, 0, 0x47, 0, 0, 0,
    0x3a, 0, 0x3f, 0, 0x4d, 0, 0x3e, 0, 0x4b, 0, 0, 0, 0x3b, 0, 0x3e, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0, 0,
    0x23, 0, 0x2d, 0, 0x20, 0, 0, 0,
    0x3d, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x4f, 0, 0x48, 0, 0x45, 0, 0x4f, 0, 0x3e, 0, 0x3d, 0, 0xff, 0xff,
    /* 0x07 "Digimon after being armor digivolved" */
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x46, 0, 0x48, 0, 0x47, 0, 0, 0,
    0x3a, 0, 0x3f, 0, 0x4d, 0, 0x3e, 0, 0x4b, 0, 0, 0, 0x3b, 0, 0x3e, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0, 0,
    0x3a, 0, 0x4b, 0, 0x46, 0, 0x48, 0, 0x4b, 0, 0, 0,
    0x3d, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x4f, 0, 0x48, 0, 0x45, 0, 0x4f, 0, 0x3e, 0, 0x3d, 0, 0xff, 0xff,
    /* 0x08 "Digimon after being armor degenerated" */
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x46, 0, 0x48, 0, 0x47, 0, 0, 0,
    0x3a, 0, 0x3f, 0, 0x4d, 0, 0x3e, 0, 0x4b, 0, 0, 0, 0x3b, 0, 0x3e, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0, 0,
    0x3a, 0, 0x4b, 0, 0x46, 0, 0x48, 0, 0x4b, 0, 0, 0,
    0x3d, 0, 0x3e, 0, 0x40, 0, 0x3e, 0, 0x47, 0, 0x3e, 0, 0x4b, 0, 0x3a, 0, 0x4d, 0, 0x3e, 0, 0x3d, 0, 0xff, 0xff,
    /* 0x09 "DNA Digivolve ... & ... into ...?", with the codes 0xfff0, 0xfff1 and 0xfff2 for the names */
    0x23, 0, 0x2d, 0, 0x20, 0, 0, 0,
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x4f, 0, 0x48, 0, 0x45, 0, 0x4f, 0, 0x3e, 0, 0, 0,
    0xf0, 0xff, 0, 0, 0x5b, 0, 0, 0, 0xf1, 0xff, 0, 0,
    0x42, 0, 0x47, 0, 0x4d, 0, 0x48, 0, 0, 0, 0xf2, 0xff, 0x14, 0, 0xff, 0xff,
    /* 0x0a "Select DigiEgg" */
    0x32, 0, 0x3e, 0, 0x45, 0, 0x3e, 0, 0x3c, 0, 0x4d, 0, 0, 0,
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x24, 0, 0x40, 0, 0x40, 0, 0xff, 0xff,
    /* 0x0b "Can't learn any new skills / Do you want to swap with an equipped skill?" */
    0x22, 0, 0x3a, 0, 0x47, 0, 0x0e, 0, 0x4d, 0, 0, 0, 0x45, 0, 0x3e, 0, 0x3a, 0, 0x4b, 0, 0x47, 0, 0, 0,
    0x3a, 0, 0x47, 0, 0x52, 0, 0, 0, 0x47, 0, 0x3e, 0, 0x50, 0, 0, 0,
    0x4c, 0, 0x44, 0, 0x42, 0, 0x45, 0, 0x45, 0, 0x4c, 0, 0, 0, 0xfd, 0xff,
    0x23, 0, 0x48, 0, 0, 0, 0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0,
    0x4d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x50, 0, 0x3a, 0, 0x49, 0, 0, 0, 0x50, 0, 0x42, 0, 0x4d, 0, 0x41, 0, 0, 0,
    0x3a, 0, 0x47, 0, 0, 0, 0x3e, 0, 0x4a, 0, 0x4e, 0, 0x42, 0, 0x49, 0, 0x49, 0, 0x3e, 0, 0x3d, 0, 0, 0,
    0x4c, 0, 0x44, 0, 0x42, 0, 0x45, 0, 0x45, 0, 0x14, 0, 0xff, 0xff,
    /* 0x0c "Do you want to learn a new skill?" */
    0x23, 0, 0x48, 0, 0, 0, 0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0,
    0x4d, 0, 0x48, 0, 0, 0, 0x45, 0, 0x3e, 0, 0x3a, 0, 0x4b, 0, 0x47, 0, 0, 0, 0x3a, 0, 0, 0,
    0x47, 0, 0x3e, 0, 0x50, 0, 0, 0, 0x4c, 0, 0x44, 0, 0x42, 0, 0x45, 0, 0x45, 0, 0x14, 0, 0xff, 0xff,
    /* 0x0d "Do you want to abandon all these skills?" */
    0x23, 0, 0x48, 0, 0, 0, 0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0,
    0x4d, 0, 0x48, 0, 0, 0, 0x3a, 0, 0x3b, 0, 0x3a, 0, 0x47, 0, 0x3d, 0, 0x48, 0, 0x47, 0, 0, 0,
    0x3a, 0, 0x45, 0, 0x45, 0, 0, 0, 0x4d, 0, 0x41, 0, 0x3e, 0, 0x4c, 0, 0x3e, 0, 0, 0,
    0x4c, 0, 0x44, 0, 0x42, 0, 0x45, 0, 0x45, 0, 0x4c, 0, 0x14, 0, 0xff, 0xff,
    /* 0x0e "You can't hold all the equipment / Would you like to sort them?" */
    0x38, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x3c, 0, 0x3a, 0, 0x47, 0, 0x0e, 0, 0x4d, 0, 0, 0,
    0x41, 0, 0x48, 0, 0x45, 0, 0x3d, 0, 0, 0, 0x3a, 0, 0x45, 0, 0x45, 0, 0, 0, 0x4d, 0, 0x41, 0, 0x3e, 0, 0, 0,
    0x3e, 0, 0x4a, 0, 0x4e, 0, 0x42, 0, 0x49, 0, 0x46, 0, 0x3e, 0, 0x47, 0, 0x4d, 0, 0xfd, 0xff,
    0x36, 0, 0x48, 0, 0x4e, 0, 0x45, 0, 0x3d, 0, 0, 0, 0x52, 0, 0x48, 0, 0x4e, 0, 0, 0,
    0x45, 0, 0x42, 0, 0x44, 0, 0x3e, 0, 0, 0, 0x4d, 0, 0x48, 0, 0, 0,
    0x4c, 0, 0x48, 0, 0x4b, 0, 0x4d, 0, 0, 0, 0x4d, 0, 0x41, 0, 0x3e, 0, 0x46, 0, 0x14, 0, 0xff, 0xff,
    /* 0x0f "Do you want to discard all this equipment?" */
    0x23, 0, 0x48, 0, 0, 0, 0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0,
    0x4d, 0, 0x48, 0, 0, 0, 0x3d, 0, 0x42, 0, 0x4c, 0, 0x3c, 0, 0x3a, 0, 0x4b, 0, 0x3d, 0, 0, 0,
    0x3a, 0, 0x45, 0, 0x45, 0, 0, 0, 0x4d, 0, 0x41, 0, 0x42, 0, 0x4c, 0, 0, 0,
    0x3e, 0, 0x4a, 0, 0x4e, 0, 0x42, 0, 0x49, 0, 0x46, 0, 0x3e, 0, 0x47, 0, 0x4d, 0, 0x14, 0, 0xff, 0xff,
    /* 0x10 "Proceed with discarding this equipment? " */
    0x2f, 0, 0x4b, 0, 0x48, 0, 0x3c, 0, 0x3e, 0, 0x3e, 0, 0x3d, 0, 0, 0, 0x50, 0, 0x42, 0, 0x4d, 0, 0x41, 0, 0, 0,
    0x3d, 0, 0x42, 0, 0x4c, 0, 0x3c, 0, 0x3a, 0, 0x4b, 0, 0x3d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0, 0,
    0x4d, 0, 0x41, 0, 0x42, 0, 0x4c, 0, 0, 0,
    0x3e, 0, 0x4a, 0, 0x4e, 0, 0x42, 0, 0x49, 0, 0x46, 0, 0x3e, 0, 0x47, 0, 0x4d, 0, 0x14, 0, 0, 0, 0xff, 0xff,
    /* 0x11 "Select the equipment you want to receive" */
    0x32, 0, 0x3e, 0, 0x45, 0, 0x3e, 0, 0x3c, 0, 0x4d, 0, 0, 0, 0x4d, 0, 0x41, 0, 0x3e, 0, 0, 0,
    0x3e, 0, 0x4a, 0, 0x4e, 0, 0x42, 0, 0x49, 0, 0x46, 0, 0x3e, 0, 0x47, 0, 0x4d, 0, 0, 0,
    0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0, 0x4d, 0, 0x48, 0, 0, 0,
    0x4b, 0, 0x3e, 0, 0x3c, 0, 0x3e, 0, 0x42, 0, 0x4f, 0, 0x3e, 0, 0xff, 0xff,
    /* 0x12 "Which equipment do you want to swap it with?" */
    0x36, 0, 0x41, 0, 0x42, 0, 0x3c, 0, 0x41, 0, 0, 0,
    0x3e, 0, 0x4a, 0, 0x4e, 0, 0x42, 0, 0x49, 0, 0x46, 0, 0x3e, 0, 0x47, 0, 0x4d, 0, 0, 0, 0x3d, 0, 0x48, 0, 0, 0,
    0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0, 0x4d, 0, 0x48, 0, 0, 0,
    0x4c, 0, 0x50, 0, 0x3a, 0, 0x49, 0, 0, 0, 0x42, 0, 0x4d, 0, 0, 0,
    0x50, 0, 0x42, 0, 0x4d, 0, 0x41, 0, 0x14, 0, 0xff, 0xff,
    /* 0x13 "Select the skill you want to learn" */
    0x32, 0, 0x3e, 0, 0x45, 0, 0x3e, 0, 0x3c, 0, 0x4d, 0, 0, 0, 0x4d, 0, 0x41, 0, 0x3e, 0, 0, 0,
    0x4c, 0, 0x44, 0, 0x42, 0, 0x45, 0, 0x45, 0, 0, 0,
    0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0, 0x4d, 0, 0x48, 0, 0, 0,
    0x45, 0, 0x3e, 0, 0x3a, 0, 0x4b, 0, 0x47, 0, 0xff, 0xff,
    /* 0x14 "Which skill do you want to swap it with?" */
    0x36, 0, 0x41, 0, 0x42, 0, 0x3c, 0, 0x41, 0, 0, 0,
    0x4c, 0, 0x44, 0, 0x42, 0, 0x45, 0, 0x45, 0, 0, 0, 0x3d, 0, 0x48, 0, 0, 0,
    0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0, 0x4d, 0, 0x48, 0, 0, 0,
    0x4c, 0, 0x50, 0, 0x3a, 0, 0x49, 0, 0, 0, 0x42, 0, 0x4d, 0, 0, 0,
    0x50, 0, 0x42, 0, 0x4d, 0, 0x41, 0, 0x14, 0, 0xff, 0xff,
    /* 0x15 "Sort " */
    0x32, 0, 0x48, 0, 0x4b, 0, 0x4d, 0, 0, 0, 0xff, 0xff,
    /* 0x16 "Don't sort" */
    0x23, 0, 0x48, 0, 0x47, 0, 0x0e, 0, 0x4d, 0, 0, 0, 0x4c, 0, 0x48, 0, 0x4b, 0, 0x4d, 0, 0xff, 0xff,
    /* 0x17 "Discard" */
    0x23, 0, 0x42, 0, 0x4c, 0, 0x3c, 0, 0x3a, 0, 0x4b, 0, 0x3d, 0, 0xff, 0xff,
    /* 0x18 "Don't discard" */
    0x23, 0, 0x48, 0, 0x47, 0, 0x0e, 0, 0x4d, 0, 0, 0,
    0x3d, 0, 0x42, 0, 0x4c, 0, 0x3c, 0, 0x3a, 0, 0x4b, 0, 0x3d, 0, 0xff, 0xff,
    /* 0x19 "Swap" */
    0x32, 0, 0x50, 0, 0x3a, 0, 0x49, 0, 0xff, 0xff,
    /* 0x1a "Don't swap" */
    0x23, 0, 0x48, 0, 0x47, 0, 0x0e, 0, 0x4d, 0, 0, 0, 0x4c, 0, 0x50, 0, 0x3a, 0, 0x49, 0, 0xff, 0xff,
    /* 0x1b "Don't learn" */
    0x23, 0, 0x48, 0, 0x47, 0, 0x0e, 0, 0x4d, 0, 0, 0, 0x45, 0, 0x3e, 0, 0x3a, 0, 0x4b, 0, 0x47, 0, 0xff, 0xff,
    /* 0x1c "Learn" */
    0x2b, 0, 0x3e, 0, 0x3a, 0, 0x4b, 0, 0x47, 0, 0xff, 0xff,
    /* 0x1d "Yes" */
    0x38, 0, 0x3e, 0, 0x4c, 0, 0xff, 0xff,
    /* 0x1e "No" */
    0x2d, 0, 0x48, 0, 0xff, 0xff,
    /* 0x1f "Do you want to close / DigiLab PC?" */
    0x23, 0, 0x48, 0, 0, 0, 0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0,
    0x4d, 0, 0x48, 0, 0, 0, 0x3c, 0, 0x45, 0, 0x48, 0, 0x4c, 0, 0x3e, 0, 0xfd, 0xff,
    0x23, 0, 0x42, 0, 0x40, 0, 0x42, 0, 0x2b, 0, 0x3a, 0, 0x3b, 0, 0, 0, 0x2f, 0, 0x22, 0, 0x14, 0, 0xff, 0xff,
    /* 0x20 "Yes" */
    0x38, 0, 0x3e, 0, 0x4c, 0, 0xff, 0xff,
    /* 0x21 "No" */
    0x2d, 0, 0x48, 0, 0xff, 0xff,
    /* 0x22 "Do you want to throw away / these farm goods?" */
    0x23, 0, 0x48, 0, 0, 0, 0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0,
    0x4d, 0, 0x48, 0, 0, 0, 0x4d, 0, 0x41, 0, 0x4b, 0, 0x48, 0, 0x50, 0, 0, 0,
    0x3a, 0, 0x50, 0, 0x3a, 0, 0x52, 0, 0xfd, 0xff,
    0x4d, 0, 0x41, 0, 0x3e, 0, 0x4c, 0, 0x3e, 0, 0, 0, 0x3f, 0, 0x3a, 0, 0x4b, 0, 0x46, 0, 0, 0,
    0x40, 0, 0x48, 0, 0x48, 0, 0x3d, 0, 0x4c, 0, 0x14, 0, 0xff, 0xff,
    /* 0x23 "Select the farm goods you would like to have" */
    0x32, 0, 0x3e, 0, 0x45, 0, 0x3e, 0, 0x3c, 0, 0x4d, 0, 0, 0, 0x4d, 0, 0x41, 0, 0x3e, 0, 0, 0,
    0x3f, 0, 0x3a, 0, 0x4b, 0, 0x46, 0, 0, 0, 0x40, 0, 0x48, 0, 0x48, 0, 0x3d, 0, 0x4c, 0, 0, 0,
    0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x48, 0, 0x4e, 0, 0x45, 0, 0x3d, 0, 0, 0,
    0x45, 0, 0x42, 0, 0x44, 0, 0x3e, 0, 0, 0, 0x4d, 0, 0x48, 0, 0, 0, 0x41, 0, 0x3a, 0, 0x4f, 0, 0x3e, 0, 0xff, 0xff,
    /* 0x24 "Which farm goods do you want to swap with?" */
    0x36, 0, 0x41, 0, 0x42, 0, 0x3c, 0, 0x41, 0, 0, 0, 0x3f, 0, 0x3a, 0, 0x4b, 0, 0x46, 0, 0, 0,
    0x40, 0, 0x48, 0, 0x48, 0, 0x3d, 0, 0x4c, 0, 0, 0, 0x3d, 0, 0x48, 0, 0, 0,
    0x52, 0, 0x48, 0, 0x4e, 0, 0, 0, 0x50, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0, 0, 0x4d, 0, 0x48, 0, 0, 0,
    0x4c, 0, 0x50, 0, 0x3a, 0, 0x49, 0, 0, 0, 0x50, 0, 0x42, 0, 0x4d, 0, 0x41, 0, 0x14, 0, 0xff, 0xff,
    /* 0x25 "Goods Rank" */
    0x26, 0, 0x48, 0, 0x48, 0, 0x3d, 0, 0x4c, 0, 0, 0, 0x31, 0, 0x3a, 0, 0x47, 0, 0x44, 0, 0xff, 0xff,
    /* 0x26 "Data Size" */
    0x23, 0, 0x3a, 0, 0x4d, 0, 0x3a, 0, 0, 0, 0x32, 0, 0x42, 0, 0x53, 0, 0x3e, 0, 0xff, 0xff,
    /* 0x27 "Effect" */
    0x24, 0, 0x3f, 0, 0x3f, 0, 0x3e, 0, 0x3c, 0, 0x4d, 0, 0xff, 0xff,
    /* 0x28 "MAX Points" */
    0x2c, 0, 0x20, 0, 0x37, 0, 0, 0, 0x2f, 0, 0x48, 0, 0x42, 0, 0x47, 0, 0x4d, 0, 0x4c, 0, 0xff, 0xff,
    /* 0x29 "Training Pen" */
    0x33, 0, 0x4b, 0, 0x3a, 0, 0x42, 0, 0x47, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0, 0, 0x2f, 0, 0x3e, 0, 0x47, 0, 0xff, 0xff,
    /* 0x2a "HP" */
    0x27, 0, 0x2f, 0, 0xff, 0xff,
    /* 0x2b "MP" */
    0x2c, 0, 0x2f, 0, 0xff, 0xff,
    /* 0x2c "Dragon" */
    0x23, 0, 0x4b, 0, 0x3a, 0, 0x40, 0, 0x48, 0, 0x47, 0, 0xff, 0xff,
    /* 0x2d "Beast" */
    0x21, 0, 0x3e, 0, 0x3a, 0, 0x4c, 0, 0x4d, 0, 0xff, 0xff,
    /* 0x2e "Aquan" */
    0x20, 0, 0x4a, 0, 0x4e, 0, 0x3a, 0, 0x47, 0, 0xff, 0xff,
    /* 0x2f "Bird" */
    0x21, 0, 0x42, 0, 0x4b, 0, 0x3d, 0, 0xff, 0xff,
    /* 0x30 "InsectPlant" */
    0x28, 0, 0x47, 0, 0x4c, 0, 0x3e, 0, 0x3c, 0, 0x4d, 0, 0x2f, 0, 0x45, 0, 0x3a, 0, 0x47, 0, 0x4d, 0, 0xff, 0xff,
    /* 0x31 "Machine" */
    0x2c, 0, 0x3a, 0, 0x3c, 0, 0x41, 0, 0x42, 0, 0x47, 0, 0x3e, 0, 0xff, 0xff,
    /* 0x32 "Dark" */
    0x23, 0, 0x3a, 0, 0x4b, 0, 0x44, 0, 0xff, 0xff,
    /* 0x33 "Total EXP" */
    0x33, 0, 0x48, 0, 0x4d, 0, 0x3a, 0, 0x45, 0, 0, 0, 0x24, 0, 0x37, 0, 0x2f, 0, 0xff, 0xff,
    /* 0x34 "Attack" */
    0x20, 0, 0x4d, 0, 0x4d, 0, 0x3a, 0, 0x3c, 0, 0x44, 0, 0xff, 0xff,
    /* 0x35 "Defense" */
    0x23, 0, 0x3e, 0, 0x3f, 0, 0x3e, 0, 0x47, 0, 0x4c, 0, 0x3e, 0, 0xff, 0xff,
    /* 0x36 "Spirit" */
    0x32, 0, 0x49, 0, 0x42, 0, 0x4b, 0, 0x42, 0, 0x4d, 0, 0xff, 0xff,
    /* 0x37 "Aptitude" */
    0x20, 0, 0x49, 0, 0x4d, 0, 0x42, 0, 0x4d, 0, 0x4e, 0, 0x3d, 0, 0x3e, 0, 0xff, 0xff,
    /* 0x38 "Speed" */
    0x32, 0, 0x49, 0, 0x3e, 0, 0x3e, 0, 0x3d, 0, 0xff, 0xff,
    /* 0x39 "Stress" */
    0x32, 0, 0x4d, 0, 0x4b, 0, 0x3e, 0, 0x4c, 0, 0x4c, 0, 0xff, 0xff,
    /* 0x3a "Friendship" */
    0x25, 0, 0x4b, 0, 0x42, 0, 0x3e, 0, 0x47, 0, 0x3d, 0, 0x4c, 0, 0x41, 0, 0x42, 0, 0x49, 0, 0xff, 0xff,
    /* 0x3b to 0x44 "No setting" */
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    /* 0x45 "RES Fire" */
    0x31, 0, 0x24, 0, 0x32, 0, 0, 0, 0x25, 0, 0x42, 0, 0x4b, 0, 0x3e, 0, 0xff, 0xff,
    /* 0x46 "RES Wind" */
    0x31, 0, 0x24, 0, 0x32, 0, 0, 0, 0x36, 0, 0x42, 0, 0x47, 0, 0x3d, 0, 0xff, 0xff,
    /* 0x47 "RES Thunder" */
    0x31, 0, 0x24, 0, 0x32, 0, 0, 0, 0x33, 0, 0x41, 0, 0x4e, 0, 0x47, 0, 0x3d, 0, 0x3e, 0, 0x4b, 0, 0xff, 0xff,
    /* 0x48 "RES Water" */
    0x31, 0, 0x24, 0, 0x32, 0, 0, 0, 0x36, 0, 0x3a, 0, 0x4d, 0, 0x3e, 0, 0x4b, 0, 0xff, 0xff,
    /* 0x49 "RES Steel" */
    0x31, 0, 0x24, 0, 0x32, 0, 0, 0, 0x32, 0, 0x4d, 0, 0x3e, 0, 0x3e, 0, 0x45, 0, 0xff, 0xff,
    /* 0x4a "RES Light" */
    0x31, 0, 0x24, 0, 0x32, 0, 0, 0, 0x2b, 0, 0x42, 0, 0x40, 0, 0x41, 0, 0x4d, 0, 0xff, 0xff,
    /* 0x4b "RES Dark" */
    0x31, 0, 0x24, 0, 0x32, 0, 0, 0, 0x23, 0, 0x3a, 0, 0x4b, 0, 0x44, 0, 0xff, 0xff,
    /* 0x4c "RES Earth" */
    0x31, 0, 0x24, 0, 0x32, 0, 0, 0, 0x24, 0, 0x3a, 0, 0x4b, 0, 0x4d, 0, 0x41, 0, 0xff, 0xff,
    /* 0x4d and 0x4e "No setting" */
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0x2d, 0, 0x48, 0, 0, 0, 0x4c, 0, 0x3e, 0, 0x4d, 0, 0x4d, 0, 0x42, 0, 0x47, 0, 0x40, 0, 0xff, 0xff,
    0, 0 /* fills up to four bytes */
};

/* .data 0x022AB1E0-0x022AB9C0. Equal sizes: this order of definition gives the ROM's order. */

/* 0x022AB1F0 image of the icon for each element */
u16 gMoveScreenElementImages[8] = {166, 167, 161, 168, 163, 165, 164, 162};
/* 0x022AB1E0 sprite of each row: 0-3 left, 4-7 right */
u16 gMoveScreenRowSprites[8] = {28, 29, 30, 31, 32, 33, 34, 35};
/* 0x022AB200 x and y of the sprite of each row, in the same order */
s16 gMoveScreenRowPlaces[16] = {
    24, 64, 24, 80, 24, 96, 24, 112,
    144, 64, 144, 80, 144, 96, 144, 112
};
/* 0x022AB220 touch areas of the main screen: first the rows of the list, then the buttons (MOVE_AREA_..., NEW_AREA_...,
 * OWNED_AREA_...) */
TouchArea gMoveScreenNewAreas[6] = {
    {16, 48, 112, 64}, {16, 64, 112, 80}, {16, 80, 112, 96}, {16, 96, 112, 112},
    {8, 160, 48, 192}, {112, 160, 240, 192}
};
/* 0x022AB250 */
TouchArea gMoveScreenOwnAreas[6] = {
    {128, 48, 232, 64}, {128, 64, 232, 80}, {128, 80, 232, 96}, {128, 96, 232, 112},
    {8, 160, 48, 192}, {48, 160, 88, 192}
};
/* 0x022AB2B8 */
TouchArea gGoodsScreenNewAreas[7] = {
    {16, 48, 112, 64}, {16, 64, 112, 80}, {16, 80, 112, 96}, {16, 96, 112, 112}, {16, 112, 112, 128},
    {8, 160, 48, 192}, {112, 160, 240, 192}
};
/* 0x022AB280 */
TouchArea gEquipScreenNewAreas[7] = {
    {16, 48, 112, 64}, {16, 64, 112, 80}, {16, 80, 112, 96}, {16, 96, 112, 112}, {16, 112, 112, 128},
    {8, 160, 48, 192}, {112, 160, 240, 192}
};
/* 0x022AB2F0 */
TouchArea gGoodsScreenOwnedAreas[8] = {
    {132, 48, 236, 64}, {132, 64, 236, 80}, {132, 80, 236, 96}, {132, 96, 236, 112}, {132, 112, 236, 128},
    {132, 128, 236, 144}, {8, 160, 48, 192}, {240, 30, 256, 160}
};
/* 0x022AB330 */
TouchArea gEquipScreenOwnedAreas[9] = {
    {132, 48, 236, 64}, {132, 64, 236, 80}, {132, 80, 236, 96}, {132, 96, 236, 112}, {132, 112, 236, 128},
    {132, 128, 236, 144}, {8, 160, 48, 192}, {40, 160, 88, 192}, {240, 30, 256, 160}
};
/* 0x022AB378 by LIST_SPRITE_... and GOODS_SPRITE_... */
MenuSprite gGoodsScreenSprites[GOODS_SPRITES] = {
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {367, 8, 192, 2, 0, 0, 1, 0},
    {607, 176, 160, 3, 0, 0, 1, 0},
    {348, 0, 0, 5, 0, 0, 1, 0},
    {249, 16, 48, 4, 0, 0, 1, 0},
    {249, 16, 64, 4, 0, 0, 1, 0},
    {249, 16, 80, 4, 0, 0, 1, 0},
    {249, 16, 96, 4, 0, 0, 1, 0},
    {249, 16, 112, 4, 0, 0, 1, 0},
    {249, 136, 48, 4, 0, 0, 1, 0},
    {249, 136, 64, 4, 0, 0, 1, 0},
    {249, 136, 80, 4, 0, 0, 1, 0},
    {249, 136, 96, 4, 0, 0, 1, 0},
    {249, 136, 112, 4, 0, 0, 1, 0},
    {249, 136, 128, 4, 0, 0, 1, 0},
    {608, 240, 32, 6, 0, 0, 1, 0},
};
/* 0x022AB4A8 by LIST_SPRITE_... and EQUIP_SPRITE_... */
MenuSprite gEquipScreenSprites[EQUIP_SPRITES] = {
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {367, 8, 192, 2, 0, 0, 1, 0},
    {607, 176, 160, 3, 0, 0, 1, 0},
    {366, 48, 192, 2, 0, 0, 1, 0},
    {166, 16, 160, 0, 0, 0, 0, 1},
    {167, 16, 160, 0, 0, 0, 0, 1},
    {161, 16, 160, 0, 0, 0, 0, 1},
    {168, 16, 160, 0, 0, 0, 0, 1},
    {163, 16, 160, 0, 0, 0, 0, 1},
    {165, 16, 160, 0, 0, 0, 0, 1},
    {164, 16, 160, 0, 0, 0, 0, 1},
    {162, 16, 160, 0, 0, 0, 0, 1},
    {166, 136, 160, 0, 0, 0, 0, 1},
    {167, 136, 160, 0, 0, 0, 0, 1},
    {161, 136, 160, 0, 0, 0, 0, 1},
    {168, 136, 160, 0, 0, 0, 0, 1},
    {163, 136, 160, 0, 0, 0, 0, 1},
    {165, 136, 160, 0, 0, 0, 0, 1},
    {164, 136, 160, 0, 0, 0, 0, 1},
    {162, 136, 160, 0, 0, 0, 0, 1},
    {512, 16, 40, 1, 0, 0, 0, 1},
    {512, 136, 40, 1, 0, 0, 0, 1},
    {512, 16, 48, 4, 0, 0, 1, 0},
    {512, 16, 64, 4, 0, 0, 1, 0},
    {512, 16, 80, 4, 0, 0, 1, 0},
    {512, 16, 96, 4, 0, 0, 1, 0},
    {512, 16, 112, 4, 0, 0, 1, 0},
    {512, 136, 48, 4, 0, 0, 1, 0},
    {512, 136, 64, 4, 0, 0, 1, 0},
    {512, 136, 80, 4, 0, 0, 1, 0},
    {512, 136, 96, 4, 0, 0, 1, 0},
    {512, 136, 112, 4, 0, 0, 1, 0},
    {512, 136, 128, 4, 0, 0, 1, 0},
    {348, 0, 0, 5, 0, 0, 1, 0},
    {608, 240, 32, 6, 0, 0, 1, 0},
};
/* 0x022AB708 by MOVE_SPRITE_... The first eight are captions in the two windows about a move, even = left, odd = right */
MenuSprite gMoveScreenSprites[MOVE_SPRITES] = {
    {395, 16, 80, 1, 0, 0, 0, 1},
    {395, 136, 80, 1, 0, 0, 0, 1},
    {396, 80, 80, 1, 0, 0, 0, 1},
    {396, 200, 80, 1, 0, 0, 0, 1},
    {397, 16, 96, 1, 0, 0, 0, 1},
    {397, 136, 96, 1, 0, 0, 0, 1},
    {145, 80, 96, 1, 0, 0, 0, 1},
    {145, 200, 96, 1, 0, 0, 0, 1},
    {166, 112, 96, 2, 0, 0, 0, 1},
    {167, 112, 96, 2, 0, 0, 0, 1},
    {161, 112, 96, 2, 0, 0, 0, 1},
    {168, 112, 96, 2, 0, 0, 0, 1},
    {163, 112, 96, 2, 0, 0, 0, 1},
    {165, 112, 96, 2, 0, 0, 0, 1},
    {164, 112, 96, 2, 0, 0, 0, 1},
    {162, 112, 96, 2, 0, 0, 0, 1},
    {166, 232, 96, 3, 0, 0, 0, 1},
    {167, 232, 96, 3, 0, 0, 0, 1},
    {161, 232, 96, 3, 0, 0, 0, 1},
    {168, 232, 96, 3, 0, 0, 0, 1},
    {163, 232, 96, 3, 0, 0, 0, 1},
    {165, 232, 96, 3, 0, 0, 0, 1},
    {164, 232, 96, 3, 0, 0, 0, 1},
    {162, 232, 96, 3, 0, 0, 0, 1},
    {498, 48, 64, 4, 0, 0, 0, 1},
    {498, 168, 64, 5, 0, 0, 0, 1},
    {367, 8, 192, 2, 0, 0, 1, 0},
    {607, 176, 160, 3, 0, 0, 1, 0},
    {166, 24, 64, 4, 0, 0, 1, 0},
    {166, 24, 80, 4, 0, 0, 1, 0},
    {166, 24, 96, 4, 0, 0, 1, 0},
    {166, 24, 112, 4, 0, 0, 1, 0},
    {166, 144, 64, 4, 0, 0, 1, 0},
    {166, 144, 80, 4, 0, 0, 1, 0},
    {166, 144, 96, 4, 0, 0, 1, 0},
    {166, 144, 112, 4, 0, 0, 1, 0},
    {351, 16, 56, 5, 0, 0, 1, 0},
    {351, 16, 56, 5, 0, 0, 1, 0},
    {351, 16, 56, 5, 0, 0, 1, 0},
    {351, 16, 56, 5, 0, 0, 1, 0},
    {608, 240, 32, 6, 0, 0, 1, 0},
    {366, 48, 192, 2, 0, 0, 1, 0},
};

/* .bss 0x022AB9C0-0x022AC2F8 */

/* 0x022AB9C0 there is only one at a time */
MoveScreenWalker gMoveScreenWalker;
/* 0x022AB9CC the left and the right lists of the equipment and the farm goods. The screens change these copies; the save
 * block gets and loses its entries only when the player has said yes. */
ItemSlot gEquipScreenNew[NEW_ENTRIES];
/* 0x022ABA08 */
SaveItem gGoodsScreenNew[NEW_ENTRIES];
/* 0x022ABA6C */
SaveItem gGoodsScreenOwned[SAVE_GOODS_COUNT];
/* 0x022ABE54 */
ItemSlot gEquipScreenOwned[BAG_EQUIPS];

/* ---- functions ---- */

/* No room for new moves ("skills"): a Digimon that knows four moves already shall learn others. First the question whether to
 * swap one ("Don't swap" asks again: "Don't learn" leaves, "Learn" goes back to the first question). Then the player takes a
 * new move on the left and one of the Digimon's own on the right; the two change places at once and there is no undo but to
 * swap them back. This can be repeated. At the end, after a question, everything that stands on the left is lost. */

/* 0x022A4CA0 digimon: the one that learns the moves of gSceneNewEntries, of which four are taken */
void MoveScreen_Init(NewEntryTask *task, DigimonPart *digimon)
{
    s32 i;
    u8 row;
    u8 n;

    task->digimon = digimon;
    task->phase = MOVES_START;
    task->ownMoveCount = 0;
    task->done = 0;
    task->openWindows = 0;

    for (row = 0; row < OWN_MOVES; row++) {
        task->newMoves[row] = gSceneNewEntries[row];
    }

    for (n = task->rightCount = 0; n < OWN_MOVES; n++) {
        if (task->digimon->moves[n] != NO_MOVE) {
            task->rightCount++;
        }
    }

    for (n = task->leftCount = 0; n < OWN_MOVES; n++) {
        if (task->newMoves[n] != NO_MOVE) {
            task->leftCount++;
        }
    }

    for (row = 0; row < OWN_MOVES * 2; row++) {
        gMoveScreenRowSprites[row] = row + MOVE_SPRITE_ROWS;
    }

    Screen_SetMode(13);
    reg_GX_POWCNT = reg_GX_POWCNT & ~POWCNT_MAIN_ON_TOP; /* sub screen on top */
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);

    for (i = 0; i < 4; i++) {
        Background_SetScrollMain(i, 0, 0);
        Background_SetScrollSub(i, 0, 0);
    }

    Background_LoadMain(task->mainBackground, 89, 3, 13);
    Background_LoadSub(task->subBackground, 89, 3, 13);
    task->subCycle = PaletteCycle_StartSub(210, 14, 6, 1, PALETTE_ENDLESS);
    task->mainCycle = PaletteCycle_StartMain(210, 14, 6, 1, PALETTE_ENDLESS);
    task->subFont = Font_LoadSub(FONT_00, -1, 14);
    task->mainFont = Font_LoadMain(FONT_00, -1, 14);
    Window_SetLayersSub(0, 1);
    Window_SetLayersMain(1, 2);

    for (row = 0; row < OWN_MOVES; row++) {
        if (task->newMoves[row] != NO_MOVE) {
            MoveInfo *move = Move_GetRecord(task->newMoves[row]);

            gMoveScreenSprites[(u16)(row + MOVE_SPRITE_ROWS)].image = gMoveScreenElementImages[move->element];
        }
        if (task->digimon->moves[row] != NO_MOVE) {
            MoveInfo *move = Move_GetRecord(task->digimon->moves[row]);

            gMoveScreenSprites[(u16)(row + MOVE_SPRITE_ROWS + OWN_MOVES)].image =
                gMoveScreenElementImages[move->element];
        }
    }

    MenuSprites_Create(gMoveScreenSprites, MOVE_SPRITES);
}

/* 0x022A4F5C frees everything and ends the task */
void MoveScreen_End(NewEntryTask *task)
{
    MenuSprites_Delete();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Font_ReleaseSlotMain(task->mainFont);
    Font_ReleaseSlotSub(task->subFont);
    PaletteCycle_StopMain(task->mainCycle);
    PaletteCycle_StopSub(task->subCycle);
    Background_Free(task->subBackground);
    Background_Free(task->mainBackground);
    Task_End(Task_GetCurrent());
}

/* 0x022A4FAC every frame, until done is set. If more than four of the seven places for moves are filled, the screen ends at once and
 * the new moves are lost without a question. */
void MoveScreen_Run(NewEntryTask *task)
{
    u32 i;
    s32 n;
    s32 answer;
    u16 *question;
    u16 *answer0;
    u16 *answer1;

    switch (task->phase) {
    case MOVES_START:
        n = 0;
        task->ownMoveCount = 0;
        for (i = 0; i < MOVES_PER_DIGIMON; i++) {
            if (task->digimon->moves[i] != NO_MOVE) {
                task->ownMoveCount++;
                task->ownMoves[n] = task->digimon->moves[i];
                n++;
            }
        }
        if (task->ownMoveCount > OWN_MOVES) {
            task->done++;
            task->phase = MOVES_OVER;
            break;
        }
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        MoveScreen_OpenName(task);
        MoveScreen_StartWalker(task);
        task->phase = MOVES_FADING_IN;
        break;

    case MOVES_FADING_IN:
        if (Palette_IsAnyFading() == 0) {
            task->phase = MOVES_ASK_SWAP;
        }
        break;

    case MOVES_ASK_SWAP:
        question = Text_Get(gNewEntryScreenTexts, TEXT_ASK_SWAP_MOVES);
        answer0 = Text_Get(gNewEntryScreenTexts, TEXT_SWAP);
        answer1 = Text_Get(gNewEntryScreenTexts, TEXT_DONT_SWAP);
        ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND, question, answer0, answer1, 11, 12, 15);
        task->phase = MOVES_WAIT_SWAP;
        break;

    case MOVES_WAIT_SWAP:
        answer = ChoiceBox_GetAnswer();
        if (answer == ANSWER_WAITING) {
            break;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->phase = MOVES_OPEN_LISTS;
        } else {
            task->phase = MOVES_ASK_LEARN;
        }
        break;

    case MOVES_ASK_LEARN: /* here the first answer is "Don't learn" */
        question = Text_Get(gNewEntryScreenTexts, TEXT_ASK_LEARN);
        answer0 = Text_Get(gNewEntryScreenTexts, TEXT_DONT_LEARN);
        answer1 = Text_Get(gNewEntryScreenTexts, TEXT_LEARN);
        ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND, question, answer0, answer1, 11, 12, 15);
        task->phase = MOVES_WAIT_LEARN;
        break;

    case MOVES_WAIT_LEARN:
        answer = ChoiceBox_GetAnswer();
        if (answer == ANSWER_WAITING) {
            break;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->phase = MOVES_FADE_OUT;
        } else {
            task->phase = MOVES_ASK_SWAP;
        }
        break;

    case MOVES_OPEN_LISTS:
        MenuSprites_Show(MOVE_SPRITE_OK, 1);
        MenuSprites_Show(MOVE_SPRITE_LEAVE, 1);
        MenuSprites_SetAnim(MOVE_SPRITE_LEAVE, 0);
        MoveScreen_OpenInfo(task, task->newMoves[0], 0);
        MoveScreen_OpenList(task, 0);
        MenuSprites_Show(MOVE_SPRITE_CURSOR_NEW, 1);
        MenuSprites_Show(MOVE_SPRITE_CURSOR_NEW + 1, 1);
        MenuSprites_SetAnim(MOVE_SPRITE_CURSOR_NEW, 0);
        MenuSprites_SetAnim(MOVE_SPRITE_CURSOR_NEW + 1, 2);
        task->leftRow = 0;
        task->rightRow = 0;
        task->state = MOVE_INPUT_NEW;
        task->phase = MOVES_CHOOSE;
        NewEntryScreen_OpenHelp(task, HELP_MOVES_NEW);
        /* fall through */
    case MOVES_CHOOSE:
        if (MoveScreen_HandleInput(task) == 0) {
            break;
        }
        task->phase = MOVES_ASK_ABANDON;
        NewEntryScreen_CloseHelp(task);
        break;

    case MOVES_ASK_ABANDON:
        question = Text_Get(gNewEntryScreenTexts, TEXT_ASK_ABANDON);
        answer0 = Text_Get(gNewEntryScreenTexts, TEXT_DISCARD);
        answer1 = Text_Get(gNewEntryScreenTexts, TEXT_DONT_DISCARD);
        ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND, question, answer0, answer1, 11, 12, 15);
        task->phase = MOVES_WAIT_ABANDON;
        break;

    case MOVES_WAIT_ABANDON:
        answer = ChoiceBox_GetAnswer();
        if (answer == ANSWER_WAITING) {
            break;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->phase = MOVES_FADE_OUT;
        } else {
            task->phase = MOVES_OPEN_LISTS;
        }
        break;

    case MOVES_FADE_OUT:
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        task->phase = MOVES_FADING_OUT;
        break;

    case MOVES_FADING_OUT:
        if (Palette_IsAnyFading() != 0) {
            break;
        }
        MoveScreen_CloseList(task, 0);
        MoveScreen_CloseInfo(task, 0);
        MoveScreen_CloseName(task);
        MenuSprites_Show(MOVE_SPRITE_OK, 0);
        MenuSprites_Show(MOVE_SPRITE_LEAVE, 0);
        MenuSprites_Show(MOVE_SPRITE_CURSOR_NEW, 0);
        MenuSprites_Show(MOVE_SPRITE_CURSOR_NEW + 1, 0);
        MenuSprites_Show(MOVE_SPRITE_CURSOR_OWN, 0);
        MenuSprites_Show(MOVE_SPRITE_CURSOR_OWN + 1, 0);
        task->done++;
        task->phase = MOVES_OVER;
        MoveScreen_StopWalker(task);
        break;
    }

    MenuSprites_Update();
    MoveScreen_UpdateWalker(task);
}

/* 0x022A5414 */
void MoveScreen_StartWalker(NewEntryTask *task)
{
    task->walkState = WALK_START;
}

/* 0x022A5420 the next MoveScreen_UpdateWalker removes the Digimon */
void MoveScreen_StopWalker(NewEntryTask *task)
{
    task->walkState = WALK_REMOVE;
}

/* 0x022A542C the Digimon walks over the sub screen from left to right, 2 pixels a frame. In the middle it turns round, stands
 * for 80 frames and walks on; then it comes from the left again. */
void MoveScreen_UpdateWalker(NewEntryTask *task)
{
    ScreenCharacter *character;
    u16 kind;

    switch (task->walkState) {
    case WALK_START:
        Character_StartSub();
        kind = (u16)Species_GetCharacter(task->digimon->species);
        gMoveScreenWalker.character = Character_CreateSub(kind, -32, 180, 0);
        character = Character_GetSub(gMoveScreenWalker.character);
        character->priority = 0;
        Character_SetFlagsSub(gMoveScreenWalker.character, CHARACTER_ON_SCREEN);
        Character_TurnOffSub(gMoveScreenWalker.character);
        Character_SetPose(character, POSE_WALK + POSE_RIGHT);
        gMoveScreenWalker.x = -32;
        task->walkState++;
        break;
    case WALK_IN:
        if (gMoveScreenWalker.x <= 128) {
            gMoveScreenWalker.x += 2;
            character = Character_GetSub(gMoveScreenWalker.character);
            character->x = gMoveScreenWalker.x;
        } else {
            Character_SetPose(Character_GetSub(gMoveScreenWalker.character), POSE_WALK + POSE_DOWN);
            task->walkState++;
            gMoveScreenWalker.timer = 0;
        }
        break;
    case WALK_POSE_1:
        gMoveScreenWalker.timer++;
        if (gMoveScreenWalker.timer > 6) {
            Character_SetPose(Character_GetSub(gMoveScreenWalker.character), POSE_WALK + POSE_LEFT);
            task->walkState++;
            gMoveScreenWalker.timer = 0;
        }
        break;
    case WALK_POSE_2:
        gMoveScreenWalker.timer++;
        if (gMoveScreenWalker.timer > 6) {
            Character_SetPose(Character_GetSub(gMoveScreenWalker.character), POSE_WALK + POSE_UP);
            task->walkState++;
            gMoveScreenWalker.timer = 0;
        }
        break;
    case WALK_POSE_3:
        gMoveScreenWalker.timer++;
        if (gMoveScreenWalker.timer > 6) {
            Character_SetPose(Character_GetSub(gMoveScreenWalker.character), POSE_WALK + POSE_UP);
            task->walkState++;
            gMoveScreenWalker.timer = 0;
        }
        break;
    case WALK_POSE_4:
        gMoveScreenWalker.timer++;
        if (gMoveScreenWalker.timer > 6) {
            Character_SetPose(Character_GetSub(gMoveScreenWalker.character), POSE_CHEER);
            task->walkState++;
            gMoveScreenWalker.timer = 0;
        }
        break;
    case WALK_STAND:
        gMoveScreenWalker.timer++;
        if (gMoveScreenWalker.timer > 80) {
            Character_SetPose(Character_GetSub(gMoveScreenWalker.character), POSE_WALK + POSE_RIGHT);
            task->walkState++;
        }
        break;
    case WALK_OUT:
        if (gMoveScreenWalker.x <= 272) {
            gMoveScreenWalker.x += 2;
            character = Character_GetSub(gMoveScreenWalker.character);
            character->x = gMoveScreenWalker.x;
        } else {
            gMoveScreenWalker.x = -32;
            task->walkState = WALK_IN;
        }
        break;
    case WALK_REMOVE:
        Character_RemoveSub(gMoveScreenWalker.character);
        Character_StopSub();
        task->walkState++;
        break;
    }
}

/* 0x022A570C the window with the Digimon's name, on the sub screen */
void MoveScreen_OpenName(NewEntryTask *task)
{
    EntryWindowDesc desc;

    if (!(task->openWindows & (1 << WINDOW_NAME))) {
        task->openWindows |= 1 << WINDOW_NAME;
        task->graphics[WINDOW_NAME] = WindowGraphic_LoadSub(151, -1, 6);
        desc.flags = WINDOW_SUB;
        desc.x = 1;
        desc.y = 1;
        desc.graphic = task->graphics[WINDOW_NAME];
        desc.graphicX = 14;
        desc.graphicY = 45;
        desc.width = 18;
        desc.height = 2;
        desc.textFill = desc.frameFill = 0;
        desc.textTiles = 20;
        desc.frameTiles = 0;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->windows[WINDOW_NAME] = Window_Open(&desc);
        Window_FillText(task->windows[WINDOW_NAME], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        Window_DrawText(task->windows[WINDOW_NAME], 1, 0, 9, 2, task->digimon->name, 0, FONT_00, DRAW_WHITE);
    }
}

/* 0x022A5808 opens the window about a move, if it is not open yet. In this file right = 0 is the left side (the new things),
 * 1 the right side (what is there already) */
void MoveScreen_OpenInfo(NewEntryTask *task, u16 id, s32 right)
{
    EntryWindowDesc desc;
    s8 *graphics;
    s32 slot;
    s32 palette;
    u16 open = task->openWindows;

    if (right == 0) {
        if (open & (1 << WINDOW_NEW_INFO)) {
            return;
        }
        open |= 1 << WINDOW_NEW_INFO;
        slot = WINDOW_NEW_INFO;
        palette = 0;
        task->openWindows = open;
    } else {
        if (open & (1 << WINDOW_OWN_INFO)) {
            return;
        }
        open |= 1 << WINDOW_OWN_INFO;
        task->openWindows = open;
        slot = WINDOW_OWN_INFO;
        palette = 0;
    }
    graphics = task->graphics;
    graphics[slot] = WindowGraphic_LoadSub(102, -1, (s8)palette);
    desc.flags = WINDOW_SUB;
    desc.x = (s16)(right * 15 + 1);
    desc.y = 4;
    desc.graphic = graphics[slot];
    desc.graphicX = 0;
    desc.graphicY = 0;
    desc.width = 15;
    desc.height = 16;
    desc.textFill = desc.frameFill = 0;
    desc.textTiles = 240;
    desc.frameTiles = 0;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->windows[slot] = Window_Open(&desc);
    MoveScreen_DrawInfo(task, id, right);
}

/* 0x022A590C opens and fills a list of moves, if it is not open yet */
void MoveScreen_OpenList(NewEntryTask *task, s32 right)
{
    EntryWindowDesc desc;
    s8 *graphics;
    s32 slot;
    s32 palette;
    u16 open = task->openWindows;

    if (right == 0) {
        if (open & (1 << WINDOW_NEW_LIST)) {
            return;
        }
        open |= 1 << WINDOW_NEW_LIST;
        task->openWindows = open;
        slot = WINDOW_NEW_LIST;
        palette = 0;
    } else {
        if (open & (1 << WINDOW_OWN_LIST)) {
            return;
        }
        open |= 1 << WINDOW_OWN_LIST;
        task->openWindows = open;
        slot = WINDOW_OWN_LIST;
        palette = 0;
    }
    graphics = task->graphics;
    graphics[slot] = WindowGraphic_LoadMain(104, -1, (s8)palette);
    desc.flags = 0;
    desc.x = (s16)(right * 15 + 1);
    desc.y = 5;
    desc.graphic = graphics[slot];
    desc.graphicX = (s16)(right * 15 + 1);
    desc.graphicY = 5;
    desc.width = 14;
    desc.height = 10;
    desc.frameFill = 0;
    desc.textFill = 0;
    if (right == 0) {
        desc.textTiles = NO_TILES;
        desc.frameTiles = 280;
    } else {
        desc.textTiles = 240;
        desc.frameTiles = 0;
    }
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->windows[slot] = Window_Open(&desc);
    MoveScreen_DrawList(task, right);
}

/* 0x022A5A24 writes what the player shall do now into the window at the top of the main screen and opens it if need be. All
 * three screens use it. help: HELP_... Mistake of the game: text is never set for a number outside 0 to 5, then
 * Window_DrawText gets whatever was in the register. */
void NewEntryScreen_OpenHelp(NewEntryTask *task, s32 help)
{
    EntryWindowDesc desc;
    s32 slot = WINDOW_HELP;
    s32 tile;
    u16 *text;
    s32 palette;

    if (!(task->openWindows & (1 << WINDOW_HELP))) {
        task->openWindows |= 1 << WINDOW_HELP;
        palette = 0;
        task->graphics[slot] = WindowGraphic_LoadMain(104, -1, (s8)palette);
        desc.flags = 0;
        desc.x = 0;
        desc.y = 0;
        desc.graphic = task->graphics[slot];
        desc.graphicX = 0;
        desc.graphicY = 0;
        desc.width = 32;
        desc.height = 4;
        desc.frameFill = 0;
        desc.textFill = 0;
        desc.textTiles = 128;
        desc.frameTiles = 0;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->windows[slot] = Window_Open(&desc);
    }
    tile = 0;
    if (help == HELP_MOVES_NEW) {
        text = Text_Get(gNewEntryScreenTexts, TEXT_HELP_MOVES_NEW);
    }
    if (help == HELP_MOVES_OWN) {
        text = Text_Get(gNewEntryScreenTexts, TEXT_HELP_MOVES_OWN);
    }
    if (help == HELP_EQUIP_NEW) {
        text = Text_Get(gNewEntryScreenTexts, TEXT_HELP_EQUIP_NEW);
    }
    if (help == HELP_EQUIP_OWN) {
        text = Text_Get(gNewEntryScreenTexts, TEXT_HELP_EQUIP_OWN);
    }
    if (help == HELP_GOODS_NEW) {
        text = Text_Get(gNewEntryScreenTexts, TEXT_HELP_GOODS_NEW);
    }
    if (help == HELP_GOODS_OWN) {
        text = Text_Get(gNewEntryScreenTexts, TEXT_HELP_GOODS_OWN);
    }
    Window_FillText(task->windows[slot], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_DrawText(task->windows[slot], 2, 1, 32, 2, text, (u16)(tile * 2), FONT_00, DRAW_WHITE);
}

/* 0x022A5BC0 closes the window with the Digimon's name */
void MoveScreen_CloseName(NewEntryTask *task)
{
    u16 *open = &task->openWindows;

    if (*open & (1 << WINDOW_NAME)) {
        *open &= ~(1 << WINDOW_NAME);
        Window_FillText(task->windows[WINDOW_NAME], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        Graphic_Release(task->graphics[WINDOW_NAME]);
        Window_Close(task->windows[WINDOW_NAME]);
    }
}

/* 0x022A5C1C closes the window about a move and hides its sprites */
void MoveScreen_CloseInfo(NewEntryTask *task, s32 right)
{
    u16 *open = &task->openWindows;
    u32 i;
    s32 slot;

    if (right == 0) {
        if (!(*open & (1 << WINDOW_NEW_INFO))) {
            return;
        }
        slot = WINDOW_NEW_INFO;
        *open &= ~(1 << WINDOW_NEW_INFO);
        Window_FillText(task->windows[WINDOW_NEW_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        MenuSprites_Show(0, 0);
        MenuSprites_Show(2, 0);
        MenuSprites_Show(4, 0);
        MenuSprites_Show(6, 0);
        for (i = 0; i < MOVE_ELEMENTS; i++) {
            MenuSprites_Show((u16)(i + MOVE_SPRITE_ELEMENTS_NEW), 0);
        }
        MenuSprites_Show(MOVE_SPRITE_RANGE_NEW, 0);
    } else {
        if (!(*open & (1 << WINDOW_OWN_INFO))) {
            return;
        }
        slot = WINDOW_OWN_INFO;
        *open &= ~(1 << WINDOW_OWN_INFO);
        Window_FillText(task->windows[WINDOW_OWN_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        MenuSprites_Show(1, 0);
        MenuSprites_Show(3, 0);
        MenuSprites_Show(5, 0);
        MenuSprites_Show(7, 0);
        for (i = 0; i < MOVE_ELEMENTS; i++) {
            MenuSprites_Show((u16)(i + MOVE_SPRITE_ELEMENTS_OWN), 0);
        }
        MenuSprites_Show(MOVE_SPRITE_RANGE_OWN, 0);
    }
    Graphic_Release(task->graphics[slot]);
    Window_Close(task->windows[slot]);
}

/* 0x022A5D94 closes a list of moves */
void MoveScreen_CloseList(NewEntryTask *task, s32 right)
{
    u16 *open = &task->openWindows;
    u32 i;
    s32 slot;

    if (right == 0) {
        if (!(*open & (1 << WINDOW_NEW_LIST))) {
            return;
        }
        slot = WINDOW_NEW_LIST;
        *open &= ~(1 << WINDOW_NEW_LIST);
        Window_FillText(task->windows[WINDOW_NEW_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        for (i = 0; i < OWN_MOVES; i++) {
            MenuSprites_Show(gMoveScreenRowSprites[i], 0);
        }
    } else {
        if (!(*open & (1 << WINDOW_OWN_LIST))) {
            return;
        }
        slot = WINDOW_OWN_LIST;
        *open &= ~(1 << WINDOW_OWN_LIST);
        Window_FillText(task->windows[WINDOW_OWN_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        for (i = 0; i < OWN_MOVES; i++) {
            MenuSprites_Show(gMoveScreenRowSprites[i + OWN_MOVES], 0);
        }
        MenuSprites_Show(MOVE_SPRITE_RIGHT_SIDE, 0);
    }
    Graphic_Release(task->graphics[slot]);
    Window_Close(task->windows[slot]);
}

/* 0x022A5EA4 closes the window of NewEntryScreen_OpenHelp */
void NewEntryScreen_CloseHelp(NewEntryTask *task)
{
    u16 *open = &task->openWindows;

    if (*open & (1 << WINDOW_HELP)) {
        *open &= ~(1 << WINDOW_HELP);
        Window_FillText(task->windows[WINDOW_HELP], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        Graphic_Release(task->graphics[WINDOW_HELP]);
        Window_Close(task->windows[WINDOW_HELP]);
    }
}

/* 0x022A5F00 writes about a move into the open window: name, element, MP cost, the places it reaches, power and description.
 * A power is shown only for the effects MOVE_EFFECT_POWER, _DRAIN_HP and _DRAIN_MP, else three lines. id: the move */
void MoveScreen_DrawInfo(NewEntryTask *task, u16 id, s32 right)
{
    MoveInfo *move;
    u8 places[8];
    u16 number[16];
    u32 i;
    s32 slot;
    u16 *text;
    u8 isFixed;

    move = Move_GetRecord(id);
    places[0] = move->place1;
    places[1] = move->place2;
    places[2] = move->place3;
    places[3] = move->place4;
    places[4] = move->place5;
    isFixed = move->isFixed;

    if (right == 0) {
        if ((task->openWindows & (1 << WINDOW_NEW_INFO)) == 0) {
            return;
        }
        slot = WINDOW_NEW_INFO;
        MenuSprites_Show(0, 1);
        MenuSprites_Show(2, 1);
        MenuSprites_Show(4, 1);
        MenuSprites_Show(6, 1);
        for (i = 0; i < MOVE_ELEMENTS; i++) {
            MenuSprites_Show((u16)(i + MOVE_SPRITE_ELEMENTS_NEW), 0);
        }
        MenuSprites_Show((u16)(move->element + MOVE_SPRITE_ELEMENTS_NEW), 1);
        MenuSprites_Show(MOVE_SPRITE_RANGE_NEW, 1);
        MoveScreen_ColorRange(isFixed, places, 4);
    } else {
        if ((task->openWindows & (1 << WINDOW_OWN_INFO)) == 0) {
            return;
        }
        slot = WINDOW_OWN_INFO;
        MenuSprites_Show(1, 1);
        MenuSprites_Show(3, 1);
        MenuSprites_Show(5, 1);
        MenuSprites_Show(7, 1);
        for (i = 0; i < MOVE_ELEMENTS; i++) {
            MenuSprites_Show((u16)(i + MOVE_SPRITE_ELEMENTS_OWN), 0);
        }
        MenuSprites_Show((u16)(move->element + MOVE_SPRITE_ELEMENTS_OWN), 1);
        MenuSprites_Show(MOVE_SPRITE_RANGE_OWN, 1);
        MoveScreen_ColorRange(isFixed, places, 5);
    }

    Window_FillText(task->windows[slot], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    text = Move_GetName((s16)id);
    Window_DrawText(task->windows[slot], 1, 1, 9, 2, text, 0, FONT_00, DRAW_WHITE);
    Text_FromNumber(move->mpCost, 3, number, 0);
    Window_DrawText(task->windows[slot], 11, 4, 3, 2, number, 20, FONT_00, DRAW_WHITE);
    text = Move_GetDescription((s16)id);
    Window_DrawText(task->windows[slot], 1, 8, 13, 6, text, 26, FONT_00, DRAW_WHITE);

    if ((u8)(move->effectType + 0xff) <= 2) { /* MOVE_EFFECT_POWER to MOVE_EFFECT_DRAIN_MP */
        Text_FromNumber(move->value, 3, number, 0);
        Window_DrawText(task->windows[slot], 6, 6, 3, 2, number, 104, FONT_00, DRAW_WHITE);
    } else {
        u16 none[4] = {LETTER_MINUS, LETTER_MINUS, LETTER_MINUS, LETTER_END};

        Window_DrawText(task->windows[slot], 6, 6, 3, 2, none, 104, FONT_00, DRAW_WHITE);
    }
}

/* 0x022A6284 writes the names of the moves into an open list and shows the element icon of each row */
void MoveScreen_DrawList(NewEntryTask *task, s32 right)
{
    u16 i;
    u16 id;
    s32 tile;

    if (right == 0) {
        Window_FillText(task->windows[WINDOW_NEW_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        for (i = 0; i < OWN_MOVES; i++) {
            id = task->newMoves[i];
            if (id != NO_MOVE) {
                u16 *name = Move_GetName(id);

                Window_DrawFrameTextColored(task->windows[WINDOW_NEW_LIST], 3, (s16)(i * 2 + 1), 9, 2, name,
                                            (u16)(((i * 2 + 1) * 14 + 3) * 2), 0, 12, FONT_00, DRAW_NORMAL);
                MenuSprites_Show(gMoveScreenRowSprites[i], 1);
            } else {
                MenuSprites_Show(gMoveScreenRowSprites[i], 0);
            }
        }
        return;
    }
    Window_FillText(task->windows[WINDOW_OWN_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    for (i = 0, tile = 0; i < OWN_MOVES; i++) {
        id = task->digimon->moves[i];
        if (id != NO_MOVE) {
            u16 *name = Move_GetName(id);

            Window_DrawText(task->windows[WINDOW_OWN_LIST], 3, (s16)(i * 2 + 1), 9, 2, name, (u16)tile, FONT_00,
                            DRAW_WHITE);
            tile += 20;
            MenuSprites_Show(gMoveScreenRowSprites[i + OWN_MOVES], 1);
        } else {
            MenuSprites_Show(gMoveScreenRowSprites[i + OWN_MOVES], 0);
        }
    }
    MenuSprites_Show(MOVE_SPRITE_RIGHT_SIDE, 1);
    MenuSprites_SetAnim(MOVE_SPRITE_RIGHT_SIDE, 0);
}

/* 0x022A6468 the picture with the five places of a row: colours the ones that a move reaches, the others become grey.
 * isFixed: other colours if the player can not move the range. palette: sprite palette of the picture */
void MoveScreen_ColorRange(s32 isFixed, u8 *places, s16 palette)
{
    u16 base = (u16)(palette * 16 + COLORS_OBJ);
    u16 i;

    if (isFixed == 0) {
        for (i = 0; i < 5; i++) {
            if (places[i] != 0) {
                Palette_MoveToColor(COLOR_FREE_A, 1, 32, Palette_GetShownSub((s16)(base + 6 + i * 2)));
                Palette_MoveToColor(COLOR_FREE_B, 1, 32, Palette_GetShownSub((s16)(base + 7 + i * 2)));
            } else {
                Palette_MoveToColor(COLOR_GREY_A, 1, 32, Palette_GetShownSub((s16)(base + 6 + i * 2)));
                Palette_MoveToColor(COLOR_GREY_B, 1, 32, Palette_GetShownSub((s16)(base + 7 + i * 2)));
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (places[i] != 0) {
                Palette_MoveToColor(COLOR_FIXED_A, 1, 32, Palette_GetShownSub((s16)(base + 6 + i * 2)));
                Palette_MoveToColor(COLOR_FIXED_B, 1, 32, Palette_GetShownSub((s16)(base + 7 + i * 2)));
            } else {
                Palette_MoveToColor(COLOR_GREY_A, 1, 32, Palette_GetShownSub((s16)(base + 6 + i * 2)));
                Palette_MoveToColor(COLOR_GREY_B, 1, 32, Palette_GetShownSub((s16)(base + 7 + i * 2)));
            }
        }
    }
    Palette_MarkChangedSub();
}

/* 0x022A662C keys and pen while the player chooses, every frame. In the left list the cursor can also stand below the last
 * move, on the button for leaving. A or a tap on a row takes the move, "OK" too; B leaves. In the right list the same takes
 * the move to swap with, B or "back" goes to the left list again. Answers 1 when the player wants to leave the screen. */
s32 MoveScreen_HandleInput(NewEntryTask *task)
{
    if (task->state == MOVE_INPUT_NEW) {
        s32 touch;
        u32 held;
        u8 input; /* first a row, then MOVE_AREA_..., INPUT_... */

        MenuSprites_Show(MOVE_SPRITE_BACK, 0);
        touch = TouchArea_Check(gMoveScreenNewAreas, 6);
        input = INPUT_NONE;
        if ((touch >> 8) != TOUCH_NONE) {
            input = touch >> 8;
            if (input <= (u8)(task->leftCount - 1)) {
                task->leftRow = input;
                input = MOVE_AREA_OK;
            }
            if (input == MOVE_AREA_LEAVE) {
                task->leftRow = task->leftCount;
            }
        } else if ((held = touch & 0xff) != TOUCH_NONE) {
            input = held;
            if (input < task->leftCount) {
                if (task->leftRow != input) {
                    Sound_PlayEffect(SOUND_CURSOR);
                }
                task->leftRow = input;
                input = INPUT_MOVED;
            } else if (input == MOVE_AREA_LEAVE) {
                if (task->leftRow != task->leftCount) {
                    Sound_PlayEffect(SOUND_CURSOR);
                }
                task->leftRow = task->leftCount;
                input = INPUT_MOVED;
            } else if (input == MOVE_AREA_OK) {
                input = INPUT_NONE;
            }
        } else if (Keys_Pressed() & KEY_A) {
            input = MOVE_AREA_OK;
        } else if (Keys_Pressed() & KEY_B) {
            input = MOVE_AREA_LEAVE;
        }

        if (input == MOVE_AREA_OK) {
            if (task->leftRow < task->leftCount) {
                MenuSprites_SetAnim(MOVE_SPRITE_CURSOR_NEW, 1);
                MenuSprites_SetAnim(MOVE_SPRITE_CURSOR_NEW + 1, 3);
                MenuSprites_Show(MOVE_SPRITE_CURSOR_OWN, 1);
                MenuSprites_Show(MOVE_SPRITE_CURSOR_OWN + 1, 1);
                MenuSprites_SetAnim(MOVE_SPRITE_CURSOR_OWN, 0);
                MenuSprites_SetAnim(MOVE_SPRITE_CURSOR_OWN + 1, 2);
                NewEntryScreen_OpenHelp(task, HELP_MOVES_OWN);
                MoveScreen_OpenList(task, 1);
                MoveScreen_OpenInfo(task, task->digimon->moves[task->rightRow], 1);
                task->state = MOVE_INPUT_OWN;
                MenuSprites_Show(MOVE_SPRITE_LEAVE, 0);
                MenuSprites_Show(MOVE_SPRITE_BACK, 1);
                Sound_PlayEffect(SOUND_CONFIRM);
            } else if (task->leftRow == task->leftCount) {
                Sound_PlayEffect(SOUND_CONFIRM);
                return 1;
            }
        } else if (input == MOVE_AREA_LEAVE) {
            Sound_PlayEffect(SOUND_CANCEL);
            return 1;
        } else if (Keys_Repeated() & KEY_UP) {
            if (task->leftRow == 0) {
                task->leftRow = task->leftCount + 1;
            }
            task->leftRow--;
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_DOWN) {
            task->leftRow++;
            if (task->leftRow == task->leftCount + 1) {
                task->leftRow = 0;
            }
            Sound_PlayEffect(SOUND_CURSOR);
        }

        if ((Keys_Repeated() & KEY_UP) || (Keys_Repeated() & KEY_DOWN) || input == INPUT_MOVED) {
            if (task->leftRow != task->leftCount) {
                MoveScreen_OpenInfo(task, task->newMoves[task->leftRow], 0);
                MenuSprites_Show(MOVE_SPRITE_CURSOR_NEW, 1);
                MenuSprites_Show(MOVE_SPRITE_CURSOR_NEW + 1, 1);
                MenuSprites_SetAnim(MOVE_SPRITE_LEAVE, 0);
            } else {
                MoveScreen_CloseInfo(task, 0);
                MenuSprites_Show(MOVE_SPRITE_CURSOR_NEW, 0);
                MenuSprites_Show(MOVE_SPRITE_CURSOR_NEW + 1, 0);
                MenuSprites_SetAnim(MOVE_SPRITE_LEAVE, 1);
            }
            if (task->leftRow < task->leftCount) {
                MoveScreen_DrawInfo(task, task->newMoves[task->leftRow], 0);
            }
        }
        MenuSprites_SetPos(MOVE_SPRITE_CURSOR_NEW, 16, task->leftRow * 16 + 48);
        MenuSprites_SetPos(MOVE_SPRITE_CURSOR_NEW + 1, 112, task->leftRow * 16 + 48);
    } else if (task->state == MOVE_INPUT_OWN) {
        s32 touch;
        u32 held;
        u8 input;
        u8 row;

        touch = TouchArea_Check(gMoveScreenOwnAreas, 6);
        input = INPUT_NONE;
        if ((touch >> 8) != TOUCH_NONE) {
            input = touch >> 8;
            if (input < task->rightCount) {
                task->rightRow = input;
                input = MOVE_AREA_OK;
            }
        } else if ((held = touch & 0xff) != TOUCH_NONE) {
            row = held;
            if (row < task->rightCount) {
                if (task->rightRow != row) {
                    Sound_PlayEffect(SOUND_CURSOR);
                }
                task->rightRow = row;
                input = INPUT_MOVED;
            }
        } else if (Keys_Pressed() & KEY_A) {
            input = MOVE_AREA_OK;
        } else if (Keys_Pressed() & KEY_B) {
            input = MOVE_AREA_BACK;
        }

        if (input == MOVE_AREA_OK) {
            NewEntryScreen_OpenHelp(task, HELP_MOVES_NEW);
            task->state = MOVE_INPUT_SWAP;
            Sound_PlayEffect(SOUND_CONFIRM);
        } else if (input == MOVE_AREA_BACK) { /* oddity: the help text stays that of the right list */
            MenuSprites_Show(MOVE_SPRITE_CURSOR_OWN, 0);
            MenuSprites_Show(MOVE_SPRITE_CURSOR_OWN + 1, 0);
            MenuSprites_SetAnim(MOVE_SPRITE_CURSOR_NEW, 0);
            MenuSprites_SetAnim(MOVE_SPRITE_CURSOR_NEW + 1, 2);
            MenuSprites_Show(MOVE_SPRITE_LEAVE, 1);
            task->state = MOVE_INPUT_NEW;
            task->rightRow = 0;
            MoveScreen_CloseInfo(task, 1);
            MoveScreen_CloseList(task, 1);
            MoveScreen_DrawInfo(task, task->newMoves[task->leftRow], 0);
            Sound_PlayEffect(SOUND_CANCEL);
            return 0;
        } else if (Keys_Repeated() & KEY_UP) {
            Sound_PlayEffect(SOUND_CURSOR);
            if (task->rightRow == 0) {
                task->rightRow = task->rightCount;
            }
            task->rightRow--;
        } else if (Keys_Repeated() & KEY_DOWN) {
            Sound_PlayEffect(SOUND_CURSOR);
            task->rightRow++;
            if (task->rightRow == task->rightCount) {
                task->rightRow = 0;
            }
        }

        if ((Keys_Repeated() & KEY_UP) || (Keys_Repeated() & KEY_DOWN) || input == INPUT_MOVED) {
            MoveScreen_DrawInfo(task, task->digimon->moves[task->rightRow], 1);
        }
        MenuSprites_SetPos(MOVE_SPRITE_CURSOR_OWN, 136, task->rightRow * 16 + 48);
        MenuSprites_SetPos(MOVE_SPRITE_CURSOR_OWN + 1, 232, task->rightRow * 16 + 48);
    } else if (task->state == MOVE_INPUT_SWAP) {
        u16 other;
        u16 i;

        other = task->digimon->moves[task->rightRow];
        task->digimon->moves[task->rightRow] = task->newMoves[task->leftRow];
        task->newMoves[task->leftRow] = other;

        /* the icons go with their moves */
        other = gMoveScreenRowSprites[task->leftRow];
        gMoveScreenRowSprites[task->leftRow] = gMoveScreenRowSprites[task->rightRow + OWN_MOVES];
        gMoveScreenRowSprites[task->rightRow + OWN_MOVES] = other;

        for (i = 0; i < OWN_MOVES * 2; i++) {
            MenuSprites_SetPos(gMoveScreenRowSprites[i], gMoveScreenRowPlaces[i * 2], gMoveScreenRowPlaces[i * 2 + 1]);
        }

        MoveScreen_DrawList(task, 0);
        MoveScreen_DrawList(task, 1);
        MenuSprites_Show(MOVE_SPRITE_CURSOR_NEW, 1);
        MenuSprites_Show(MOVE_SPRITE_CURSOR_NEW + 1, 1);
        MenuSprites_Show(MOVE_SPRITE_CURSOR_OWN, 0);
        MenuSprites_Show(MOVE_SPRITE_CURSOR_OWN + 1, 0);
        MenuSprites_SetAnim(MOVE_SPRITE_CURSOR_NEW, 0);
        MenuSprites_SetAnim(MOVE_SPRITE_CURSOR_NEW + 1, 2);
        task->state = MOVE_INPUT_NEW;
        MenuSprites_Show(MOVE_SPRITE_LEAVE, 1);
        MoveScreen_DrawInfo(task, task->newMoves[task->leftRow], 0);
        MoveScreen_CloseInfo(task, 1);
        MoveScreen_CloseList(task, 1);
    }
    return 0;
}

/* No room for new equipment: the player can own 99 pieces. Up to five new ones stand on the left, what the player has on the
 * right, six rows at a time; two pieces can change places as often as the player likes. At the end what stands on the left is
 * thrown away. */

/* 0x022A6D18 also sorts the equipment in the save block */
void EquipScreen_Init(NewEntryTask *task)
{
    s32 i;

    task->phase = EQUIP_START;
    task->done = 0;
    task->openWindows = 0;
    Screen_SetMode(13);
    reg_GX_POWCNT = reg_GX_POWCNT & ~POWCNT_MAIN_ON_TOP; /* sub screen on top */
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);
    for (i = 0; i < 4; i++) {
        Background_SetScrollMain(i, 0, 0);
        Background_SetScrollSub(i, 0, 0);
    }
    Background_LoadMain(task->mainBackground, 89, 3, 13);
    Background_LoadSub(task->subBackground, 89, 3, 13);
    task->subCycle = PaletteCycle_StartSub(210, 14, 6, 1, PALETTE_ENDLESS);
    task->mainCycle = PaletteCycle_StartMain(210, 14, 6, 1, PALETTE_ENDLESS);
    task->subFont = Font_LoadSub(FONT_00, -1, 14);
    task->mainFont = Font_LoadMain(FONT_00, -1, 14);
    Window_SetLayersSub(0, 1);
    Window_SetLayersMain(0, 1);
    MenuSprites_Create(gEquipScreenSprites, EQUIP_SPRITES);
    task->topRow = 0;
    EquipScreen_SortEquip();
}

/* 0x022A6E78 frees everything and ends the task */
void EquipScreen_End(NewEntryTask *task)
{
    MenuSprites_Delete();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Font_ReleaseSlotMain(task->mainFont);
    Font_ReleaseSlotSub(task->subFont);
    PaletteCycle_StopMain(task->mainCycle);
    PaletteCycle_StopSub(task->subCycle);
    Background_Free(task->subBackground);
    Background_Free(task->mainBackground);
    Task_End(Task_GetCurrent());
}

/* 0x022A6EC8 every frame, until done is set */
void EquipScreen_Run(NewEntryTask *task)
{
    u16 *phase = &task->phase;
    u8 i;

    switch (*phase) {
    case EQUIP_START:
        /* gSceneNewEntries is declared with four entries; Scene_SetNewEntries fills seven */
        for (i = 0; i < NEW_ENTRIES; i++) {
            task->newEquipment[i] = gSceneNewEntries[i];
        }
        EquipScreen_FillLists(task);
        MenuSprites_Show(EQUIP_SPRITE_BACK, 0);
        MenuSprites_Show(LIST_SPRITE_OK, 1);
        MenuSprites_Show(LIST_SPRITE_LEAVE, 1);
        EquipScreen_OpenInfo(task, gEquipScreenNew[0].kind, 0);
        EquipScreen_OpenList(task, 0);
        NewEntryScreen_OpenHelp(task, HELP_EQUIP_NEW);
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        *phase = EQUIP_FADING_IN;
        break;
    case EQUIP_FADING_IN:
        if (Palette_IsAnyFading() == 0) {
            *phase = EQUIP_CHOOSE;
            task->topRow = 0;
            task->state = EQUIP_INPUT_NEW;
            MenuSprites_Show(LIST_SPRITE_CURSOR_NEW, 1);
            MenuSprites_Show(LIST_SPRITE_CURSOR_NEW + 1, 1);
            MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW, 0);
            MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW + 1, 2);
        }
        break;
    case EQUIP_OVER:
        break;
    case EQUIP_CHOOSE:
        if (EquipScreen_HandleInput(task) != 0) {
            *phase = EQUIP_FADE_OUT;
        }
        break;
    case 4: /* never set */
        break;
    case 5: /* never set */
        break;
    case EQUIP_FADE_OUT:
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        *phase = EQUIP_FADING_OUT;
        break;
    case EQUIP_FADING_OUT:
        if (Palette_IsAnyFading() == 0) {
            EquipScreen_CloseInfo(task, 0);
            EquipScreen_CloseList(task, 0);
            task->done++;
            *phase = EQUIP_OVER;
        }
        break;
    }
    MenuSprites_Update();
}

/* 0x022A7084 opens the window about a piece of equipment, if it is not open yet */
void EquipScreen_OpenInfo(NewEntryTask *task, s32 kind, s32 right)
{
    EntryWindowDesc desc;
    s8 *graphics;
    s32 slot;
    s32 palette;
    u16 open = task->openWindows;

    if (right == 0) {
        if (open & (1 << WINDOW_NEW_INFO)) {
            return;
        }
        open |= 1 << WINDOW_NEW_INFO;
        slot = WINDOW_NEW_INFO;
        palette = 0;
        task->openWindows = open;
    } else {
        if (open & (1 << WINDOW_OWN_INFO)) {
            return;
        }
        open |= 1 << WINDOW_OWN_INFO;
        task->openWindows = open;
        slot = WINDOW_OWN_INFO;
        palette = 0;
    }
    graphics = task->graphics;
    graphics[slot] = WindowGraphic_LoadSub(102, -1, (s8)palette);
    desc.flags = WINDOW_SUB;
    desc.x = (s16)(right * 15 + 1);
    desc.y = 4;
    desc.graphic = graphics[slot];
    desc.graphicX = 16;
    desc.graphicY = 0;
    desc.width = 15;
    desc.height = 17;
    desc.textFill = desc.frameFill = 0;
    desc.textTiles = 266;
    desc.frameTiles = 0;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->windows[slot] = Window_Open(&desc);
    EquipScreen_DrawInfo(task, kind, right);
}

/* 0x022A718C opens and fills a list of equipment, if it is not open yet */
void EquipScreen_OpenList(NewEntryTask *task, s32 right)
{
    EntryWindowDesc desc;
    s8 *graphics;
    s32 slot;
    s32 palette;
    u16 open = task->openWindows;

    if (right == 0) {
        if (open & (1 << WINDOW_NEW_LIST)) {
            return;
        }
        open |= 1 << WINDOW_NEW_LIST;
        task->openWindows = open;
        slot = WINDOW_NEW_LIST;
        palette = 0;
    } else {
        if (open & (1 << WINDOW_OWN_LIST)) {
            return;
        }
        open |= 1 << WINDOW_OWN_LIST;
        task->openWindows = open;
        slot = WINDOW_OWN_LIST;
        palette = 0;
    }
    graphics = task->graphics;
    graphics[slot] = WindowGraphic_LoadMain(104, -1, (s8)palette);
    desc.flags = 0;
    desc.x = (s16)(right * 15 + 1);
    desc.y = 5;
    desc.graphic = graphics[slot];
    desc.graphicX = (s16)(right * 15 + 1);
    desc.graphicY = 18;
    desc.width = right * 2 + 14;
    desc.height = right * 2 + 12;
    desc.textFill = desc.frameFill = 0;
    if (right == 0) {
        desc.textTiles = NO_TILES;
        desc.frameTiles = 336;
    } else {
        desc.textTiles = 266;
        desc.frameTiles = 0;
    }
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->windows[slot] = Window_Open(&desc);
    EquipScreen_DrawList(task, right);
}

/* 0x022A72AC closes the window about a piece of equipment and hides its sprites */
void EquipScreen_CloseInfo(NewEntryTask *task, s32 right)
{
    u16 *open = &task->openWindows;
    u32 i;
    s32 slot;

    if (right == 0) {
        if (!(*open & (1 << WINDOW_NEW_INFO))) {
            return;
        }
        slot = WINDOW_NEW_INFO;
        *open &= ~(1 << WINDOW_NEW_INFO);
        Window_FillText(task->windows[WINDOW_NEW_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        for (i = 0; i < FAMILY_UNKNOWN; i++) {
            MenuSprites_Show((u16)(i + EQUIP_SPRITE_FAMILIES_NEW), 0);
        }
        MenuSprites_Show(EQUIP_SPRITE_KIND_NEW, 0);
    } else {
        if (!(*open & (1 << WINDOW_OWN_INFO))) {
            return;
        }
        slot = WINDOW_OWN_INFO;
        *open &= ~(1 << WINDOW_OWN_INFO);
        Window_FillText(task->windows[WINDOW_OWN_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        for (i = 0; i < FAMILY_UNKNOWN; i++) {
            MenuSprites_Show((u16)(i + EQUIP_SPRITE_FAMILIES_OWNED), 0);
        }
        MenuSprites_Show(EQUIP_SPRITE_KIND_OWNED, 0);
    }
    Graphic_Release(task->graphics[slot]);
    Window_Close(task->windows[slot]);
}

/* 0x022A73C4 closes a list of equipment */
void EquipScreen_CloseList(NewEntryTask *task, s32 right)
{
    u16 *open = &task->openWindows;
    u32 i;
    s32 slot;

    if (right == 0) {
        if (!(*open & (1 << WINDOW_NEW_LIST))) {
            return;
        }
        slot = WINDOW_NEW_LIST;
        *open &= ~(1 << WINDOW_NEW_LIST);
        Window_FillText(task->windows[WINDOW_NEW_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        for (i = 0; i < NEW_ENTRIES; i++) {
            MenuSprites_Show((u16)(i + EQUIP_SPRITE_ROWS_NEW), 0);
        }
    } else {
        if (!(*open & (1 << WINDOW_OWN_LIST))) {
            return;
        }
        slot = WINDOW_OWN_LIST;
        *open &= ~(1 << WINDOW_OWN_LIST);
        Window_FillText(task->windows[WINDOW_OWN_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        for (i = 0; i < OWNED_ROWS; i++) {
            MenuSprites_Show((u16)(i + EQUIP_SPRITE_ROWS_OWNED), 0);
        }
        MenuSprites_Show(EQUIP_SPRITE_SLIDER, 0);
        MenuSprites_Show(EQUIP_SPRITE_SCROLL_BAR, 0);
    }
    Graphic_Release(task->graphics[slot]);
    Window_Close(task->windows[slot]);
}

/* 0x022A74DC writes about a piece of equipment into the open window: name, description, the family that can wear it and the
 * level it needs ("/LV12~"). kind: which piece */
void EquipScreen_DrawInfo(NewEntryTask *task, s32 kind, s32 right)
{
    TwoLetters number[2];
    u16 levelText[7] = {LETTER_SLASH, LETTER_L, LETTER_V, 0, 0, LETTER_TILDE, LETTER_END}; /* "/LV", number, "~" */
    EquipInfo *record;
    s32 slot;
    u8 level;
    u32 i;
    u8 family;
    u8 icon;
    u16 open;
    s16 textId;
    u8 *windows;
    u16 *text;

    record = Equip_GetRecord(kind);
    level = record->level;
    family = record->family;
    icon = (u8)EquipScreen_GetKindIcon(kind);
    open = task->openWindows;

    if (right == 0) {
        if ((open & (1 << WINDOW_NEW_INFO)) == 0) {
            return;
        }
        slot = WINDOW_NEW_INFO;
        for (i = 0; i < FAMILY_UNKNOWN; i++) {
            MenuSprites_Show((u16)(i + EQUIP_SPRITE_FAMILIES_NEW), 0);
        }
        if (family < FAMILY_UNKNOWN) {
            MenuSprites_Show((u16)(family + EQUIP_SPRITE_FAMILIES_NEW), 1);
        }
        MenuSprites_Show(EQUIP_SPRITE_KIND_NEW, 1);
        MenuSprites_SetAnim(EQUIP_SPRITE_KIND_NEW, icon);
    } else {
        if ((open & (1 << WINDOW_OWN_INFO)) == 0) {
            return;
        }
        slot = WINDOW_OWN_INFO;
        for (i = 0; i < FAMILY_UNKNOWN; i++) {
            MenuSprites_Show((u16)(i + EQUIP_SPRITE_FAMILIES_OWNED), 0);
        }
        if (family < FAMILY_UNKNOWN) {
            MenuSprites_Show((u16)(family + EQUIP_SPRITE_FAMILIES_OWNED), 1);
        }
        MenuSprites_Show(EQUIP_SPRITE_KIND_OWNED, 1);
        MenuSprites_SetAnim(EQUIP_SPRITE_KIND_OWNED, icon);
    }

    windows = task->windows;
    Window_FillText(windows[slot], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    textId = (s16)kind;
    text = Item_GetName(textId);
    Window_DrawText(windows[slot], 3, 1, 10, 2, text, 0, FONT_00, DRAW_WHITE);
    text = Item_GetDescription(textId);
    Window_DrawText(windows[slot], 1, 3, 13, 8, text, 20, FONT_00, DRAW_WHITE);
    text = Family_GetName(family);
    Window_DrawText(windows[slot], 2, 14, 10, 2, text, 124, FONT_00, DRAW_WHITE);
    Text_FromNumber(level, 2, number[0].letters, 0);
    __memcpy(&levelText[3], number, sizeof(TwoLetters));
    Window_DrawText(windows[slot], 8, 14, 7, 2, levelText, 144, FONT_00, DRAW_WHITE);
}

/* 0x022A7778 writes the names into an open list. The icon of a row tells weapon, armor and accessory apart, or that a Digimon
 * wears the piece. With the right list also the scroll bar */
void EquipScreen_DrawList(NewEntryTask *task, s32 right)
{
    u16 i;
    s32 tile;
    ItemSlot *entry;
    s32 line;
    u16 icon;
    s32 step;

    if (right == 0) {
        Window_FillText(task->windows[WINDOW_NEW_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        for (i = 0; i < NEW_ENTRIES; i++) {
            line = 2 * i + 1;
            tile = line * 14 + 3;
            entry = &gEquipScreenNew[i];
            if (entry->kind != NO_ITEM) {
                if (entry->owner != 0) {
                    icon = EQUIP_ICON_WORN;
                } else {
                    icon = EquipScreen_GetKindIcon(entry->kind);
                }
                Window_DrawFrameTextColored(task->windows[WINDOW_NEW_LIST], 3, (s16)line, 9, 2,
                                            Item_GetName((s16)entry->kind), (u16)(tile * 2), 0, 12, FONT_00, DRAW_NORMAL);
                MenuSprites_Show((u16)(i + EQUIP_SPRITE_ROWS_NEW), 1);
                MenuSprites_SetAnim((u16)(i + EQUIP_SPRITE_ROWS_NEW), icon);
            } else {
                MenuSprites_Show((u16)(i + EQUIP_SPRITE_ROWS_NEW), 0);
            }
        }
        return;
    }

    Window_FillText(task->windows[WINDOW_OWN_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    tile = 0;
    for (i = 0; i < OWNED_ROWS; i++) {
        entry = &gEquipScreenOwned[i + task->topRow];
        if (entry->kind != NO_ITEM) {
            if (entry->owner != 0) {
                icon = EQUIP_ICON_WORN;
            } else {
                icon = EquipScreen_GetKindIcon(entry->kind);
            }
            entry = &gEquipScreenOwned[i + task->topRow];
            Window_DrawText(task->windows[WINDOW_OWN_LIST], 3, (s16)(2 * i + 1), 9, 2, Item_GetName((s16)entry->kind),
                            (u16)(tile * 2), FONT_00, DRAW_WHITE);
            tile += 10;
            MenuSprites_Show((u16)(i + EQUIP_SPRITE_ROWS_OWNED), 1);
            MenuSprites_SetAnim((u16)(i + EQUIP_SPRITE_ROWS_OWNED), icon);
        } else {
            MenuSprites_Show((u16)(i + EQUIP_SPRITE_ROWS_OWNED), 0);
        }
    }

    if (task->topRowMax != 0) {
        MenuSprites_Show(EQUIP_SPRITE_SLIDER, 1);
        step = 100 / task->topRowMax;
        MenuSprites_SetPos(EQUIP_SPRITE_SLIDER, 240, (s16)((u16)(step * task->topRow) + 40));
    }
    MenuSprites_Show(EQUIP_SPRITE_SCROLL_BAR, 1);
    MenuSprites_SetAnim(EQUIP_SPRITE_SCROLL_BAR, 1);
}

/* 0x022A7A2C icon for a piece of equipment: weapon, armor or accessory. Answers EQUIP_ICON_..., _NONE for everything else */
u16 EquipScreen_GetKindIcon(u32 kind)
{
    u16 icon = EQUIP_ICON_NONE;

    if (kind >= FIRST_EQUIP_ID && kind < FIRST_KEY_ITEM_ID) {
        icon = EQUIP_ICON_WEAPON;
    }
    if (kind >= FIRST_ARMOR_ID && kind < FIRST_KEY_ITEM_ID) {
        icon = EQUIP_ICON_ARMOR;
    }
    if (kind >= FIRST_ACCESSORY_ID && kind < FIRST_KEY_ITEM_ID) {
        icon = EQUIP_ICON_ACCESSORY;
    }
    return icon;
}

/* 0x022A7A7C fills both lists: left the new pieces, right a copy of all 99 places of the bag */
void EquipScreen_FillLists(NewEntryTask *task)
{
    u8 n = 0;
    u8 i;
    u8 k;
    u8 icon;

    for (i = 0; i < NEW_ENTRIES; i++) {
        gEquipScreenNew[i].kind = NO_ITEM;
        gEquipScreenNew[i].id = 0;
        gEquipScreenNew[i].owner = 0;
        if (task->newEquipment[i] != NO_ITEM) {
            icon = EquipScreen_GetKindIcon(task->newEquipment[i]);
            /* oddity: always true, icon has only 8 bits; so something else than equipment would get in too */
            if (icon != EQUIP_ICON_NONE) {
                gEquipScreenNew[n].kind = task->newEquipment[i];
                gEquipScreenNew[n].id = NEW_EQUIP_ID;
                gEquipScreenNew[n].owner = 0;
                n++;
            }
        }
    }
    task->leftCount = n;
    for (k = 0; k < BAG_EQUIPS; k++) {
        gEquipScreenOwned[k] = gSaveData.equipment[k];
    }
    task->rightCount = BAG_EQUIPS - Bag_CountFreeEquipSlots();
    task->topRowMax = task->rightCount - OWNED_ROWS;
}

/* 0x022A7B78 keys and pen while the player chooses equipment, every frame. As with the moves: a piece on the left, then the
 * one on the right that shall change places with it. LEFT and RIGHT go six rows; at the ends of a list UP and DOWN go round
 * only with a new press, not while the key is held. Below the last row of the left list stands the button for leaving, B does
 * the same; then comes the question whether to throw away what stands on the left. Yes: these pieces leave the bag, new ones
 * on the right go into it. Answers 1 when it is done. */
s32 EquipScreen_HandleInput(NewEntryTask *task)
{
    u8 input; /* first a row, then NEW_AREA_..., OWNED_AREA_..., INPUT_... */
    u32 repeated;
    u32 pressed;
    u8 oldLeft;
    u8 oldRight;
    u8 oldTop;
    s32 answer; /* of TouchArea_Check, too */
    s32 rows;
    u32 y;
    u16 distance;
    s32 i;
    u16 *question;
    u16 *answer0;
    u16 *answer1;
    ItemSlot newOne;
    ItemSlot ownedOne;

    repeated = Keys_Repeated();
    pressed = Keys_Pressed();
    oldLeft = task->leftRow;
    oldRight = task->rightRow;
    oldTop = task->topRow;

    switch (task->state) {
    case EQUIP_INPUT_NEW:
        MenuSprites_Show(EQUIP_SPRITE_BACK, 0);
        MenuSprites_Show(LIST_SPRITE_LEAVE, 1);
        answer = TouchArea_Check(gEquipScreenNewAreas, 7);
        input = INPUT_NONE;
        if ((answer >> 8) != TOUCH_NONE) {
            input = answer >> 8;
            if (input < task->leftCount) {
                task->leftRow = input;
                input = NEW_AREA_OK;
                MenuSprites_SetAnim(LIST_SPRITE_LEAVE, 1);
            }
        } else if ((answer & 0xff) != TOUCH_NONE) {
            input = answer & 0xff;
            if (input < task->leftCount) {
                task->leftRow = input;
                input = INPUT_MOVED;
            }
            if (input == NEW_AREA_OK) {
                input = INPUT_NONE;
            }
            if (input == NEW_AREA_LEAVE) {
                input = INPUT_NONE;
            }
        } else if (Keys_Pressed() & KEY_A) {
            input = NEW_AREA_OK;
        } else if (Keys_Pressed() & KEY_B) {
            input = NEW_AREA_LEAVE;
        }

        if (input == NEW_AREA_OK) {
            if (task->leftRow < task->leftCount) {
                MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW, 1);
                MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW + 1, 3);
                MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED, 1);
                MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED + 1, 1);
                MenuSprites_SetAnim(LIST_SPRITE_CURSOR_OWNED, 0);
                MenuSprites_SetAnim(LIST_SPRITE_CURSOR_OWNED + 1, 2);
                NewEntryScreen_OpenHelp(task, HELP_EQUIP_OWN);
                EquipScreen_OpenInfo(task, gEquipScreenOwned[task->rightRow + task->topRow].kind, 1);
                EquipScreen_OpenList(task, 1);
                MenuSprites_Show(LIST_SPRITE_LEAVE, 0);
                MenuSprites_Show(EQUIP_SPRITE_BACK, 1);
                Sound_PlayEffect(SOUND_CONFIRM);
                task->state = EQUIP_INPUT_OWNED;
            } else if (task->leftRow == task->leftCount) {
                task->state = EQUIP_INPUT_ASK;
                return 0;
            }
        } else if (input == NEW_AREA_LEAVE) {
            task->state = EQUIP_INPUT_ASK;
            return 0;
        } else if (repeated & KEY_UP) {
            if (--task->leftRow == 0xff) {
                if (pressed & KEY_UP) {
                    task->leftRow = task->leftCount;
                } else {
                    task->leftRow = 0;
                }
            }
        } else if (repeated & KEY_DOWN) {
            task->leftRow++;
            if (task->leftRow > task->leftCount) {
                if (pressed & KEY_DOWN) {
                    task->leftRow = 0;
                } else {
                    task->leftRow = task->leftCount;
                }
            }
        }

        if (task->leftRow != oldLeft || task->rightRow != oldRight || task->topRow != oldTop) {
            Sound_PlayEffect(SOUND_CURSOR);
            if (task->leftRow < task->leftCount) {
                /* the kind is one of the other list; the next line writes the right one over it */
                EquipScreen_OpenInfo(task, gEquipScreenOwned[task->rightRow + task->topRow].kind, 0);
                EquipScreen_DrawInfo(task, gEquipScreenNew[task->leftRow].kind, 0);
            } else {
                EquipScreen_CloseInfo(task, 0);
            }
        }
        if (task->leftRow < task->leftCount) {
            MenuSprites_Show(LIST_SPRITE_CURSOR_NEW, 1);
            MenuSprites_Show(LIST_SPRITE_CURSOR_NEW + 1, 1);
            MenuSprites_SetAnim(LIST_SPRITE_LEAVE, 0);
            MenuSprites_SetPos(LIST_SPRITE_CURSOR_NEW, 16, task->leftRow * 16 + 48);
            MenuSprites_SetPos(LIST_SPRITE_CURSOR_NEW + 1, 112, task->leftRow * 16 + 48);
        } else {
            MenuSprites_Show(LIST_SPRITE_CURSOR_NEW, 0);
            MenuSprites_Show(LIST_SPRITE_CURSOR_NEW + 1, 0);
            MenuSprites_SetAnim(LIST_SPRITE_LEAVE, 1);
        }
        break;

    case EQUIP_INPUT_OWNED:
        answer = TouchArea_Check(gEquipScreenOwnedAreas, 9);
        input = INPUT_NONE;
        rows = task->rightCount > OWNED_ROWS ? OWNED_ROWS : task->rightCount;
        if ((answer >> 8) != TOUCH_NONE) {
            input = answer >> 8;
            if (input < rows) {
                task->rightRow = input;
                input = OWNED_AREA_OK;
            }
        } else if ((answer & 0xff) != TOUCH_NONE) {
            input = answer & 0xff;
            if (input < rows) {
                if (task->rightRow != input) {
                    Sound_PlayEffect(SOUND_CURSOR);
                }
                task->rightRow = input;
                input = INPUT_MOVED;
            }
            if (input == EQUIP_AREA_SCROLL_BAR && task->topRowMax != 0) {
                y = Touch_GetY();
                if (y >= 48 && y <= 148) {
                    distance = y - 48;
                    task->topRow = distance / (100 / (task->topRowMax + 1));
                    if (task->topRow > task->topRowMax) {
                        task->topRow = task->topRowMax;
                    }
                }
                input = INPUT_MOVED;
            }
            if (input == OWNED_AREA_OK) {
                input = 0;
            }
            if (input == OWNED_AREA_BACK) {
                input = 0;
            }
        } else if (Keys_Pressed() & KEY_A) {
            input = OWNED_AREA_OK;
        } else if (Keys_Pressed() & KEY_B) {
            input = OWNED_AREA_BACK;
        }

        if (input == OWNED_AREA_OK) {
            task->state = EQUIP_INPUT_SWAP;
            Sound_PlayEffect(SOUND_CONFIRM);
        } else if (input == OWNED_AREA_BACK) {
            MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED, 0);
            MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED + 1, 0);
            MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW, 0);
            MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW + 1, 2);
            task->state = EQUIP_INPUT_NEW;
            EquipScreen_CloseInfo(task, 1);
            EquipScreen_CloseList(task, 1);
            EquipScreen_DrawInfo(task, gEquipScreenNew[task->leftRow].kind, 0);
            NewEntryScreen_OpenHelp(task, HELP_EQUIP_NEW);
            Sound_PlayEffect(SOUND_CANCEL);
            return 0;
        } else if ((repeated & KEY_UP) && input == INPUT_NONE) {
            Sound_PlayEffect(SOUND_CURSOR);
            if (task->rightRow == 0) {
                if (task->topRow == 0) {
                    if (pressed & KEY_UP) {
                        task->rightRow = OWNED_ROWS - 1;
                        task->topRow = task->topRowMax;
                    }
                } else {
                    task->topRow--;
                    task->rightRow = 0;
                }
            } else {
                task->rightRow--;
            }
        } else if ((repeated & KEY_DOWN) && input == INPUT_NONE) {
            Sound_PlayEffect(SOUND_CURSOR);
            if (task->rightRow >= OWNED_ROWS - 1) {
                if (task->topRow >= task->topRowMax) {
                    if (pressed & KEY_DOWN) {
                        task->rightRow = 0;
                        task->topRow = 0;
                    }
                } else {
                    task->rightRow = OWNED_ROWS - 1;
                    task->topRow++;
                }
            } else {
                task->rightRow++;
            }
        } else if ((repeated & KEY_LEFT) && input == INPUT_NONE) {
            if (task->topRow != 0 || task->rightRow != 0) {
                Sound_PlayEffect(SOUND_CURSOR);
            }
            if (task->topRow > OWNED_ROWS) {
                task->topRow -= OWNED_ROWS;
            } else {
                task->topRow = 0;
                task->rightRow = 0;
            }
        } else if ((repeated & KEY_RIGHT) && input == INPUT_NONE) {
            if (task->topRow != task->topRowMax || task->rightRow != OWNED_ROWS - 1) {
                Sound_PlayEffect(SOUND_CURSOR);
            }
            if (task->topRow <= task->topRowMax - OWNED_ROWS) {
                task->topRow += OWNED_ROWS;
            } else {
                task->topRow = task->topRowMax;
                task->rightRow = OWNED_ROWS - 1;
            }
        }

        if ((repeated & KEY_UP) || (repeated & KEY_DOWN) || (repeated & KEY_LEFT) || (repeated & KEY_RIGHT) ||
            input == INPUT_MOVED) {
            EquipScreen_DrawInfo(task, gEquipScreenOwned[task->rightRow + task->topRow].kind, 1);
            EquipScreen_DrawList(task, 1);
        }
        MenuSprites_SetPos(LIST_SPRITE_CURSOR_OWNED, 136, task->rightRow * 16 + 48);
        MenuSprites_SetPos(LIST_SPRITE_CURSOR_OWNED + 1, 232, task->rightRow * 16 + 48);
        break;

    case EQUIP_INPUT_SWAP: /* a piece that a Digimon wears (it has an icon of its own) is not refused */
        newOne = gEquipScreenNew[oldLeft];
        ownedOne = gEquipScreenOwned[task->rightRow + task->topRow];
        gEquipScreenNew[task->leftRow] = ownedOne;
        gEquipScreenOwned[task->rightRow + task->topRow] = newOne;
        EquipScreen_CloseInfo(task, 1);
        EquipScreen_CloseList(task, 1);
        EquipScreen_DrawList(task, 0);
        EquipScreen_DrawInfo(task, gEquipScreenNew[task->leftRow].kind, 0);
        NewEntryScreen_OpenHelp(task, HELP_EQUIP_NEW);
        MenuSprites_Show(LIST_SPRITE_CURSOR_NEW, 1);
        MenuSprites_Show(LIST_SPRITE_CURSOR_NEW + 1, 1);
        MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED, 0);
        MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED + 1, 0);
        MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW, 0);
        MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW + 1, 2);
        task->state = EQUIP_INPUT_NEW;
        break;

    case EQUIP_INPUT_ASK:
        NewEntryScreen_CloseHelp(task);
        MenuSprites_SetAnim(LIST_SPRITE_LEAVE, 1);
        MenuSprites_Show(LIST_SPRITE_CURSOR_NEW, 0);
        MenuSprites_Show(LIST_SPRITE_CURSOR_NEW + 1, 0);
        question = Text_Get(gNewEntryScreenTexts, TEXT_ASK_DISCARD_EQUIP);
        answer0 = Text_Get(gNewEntryScreenTexts, TEXT_DISCARD);
        answer1 = Text_Get(gNewEntryScreenTexts, TEXT_DONT_DISCARD);
        ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND, question, answer0, answer1, 11, 12, 15);
        task->state = EQUIP_INPUT_WAIT;
        break;

    case EQUIP_INPUT_WAIT:
        answer = ChoiceBox_GetAnswer();
        if (answer == ANSWER_WAITING) {
            break;
        }
        Dialog_Close();
        switch (answer) {
        case ANSWER_YES:
            for (i = 0; i < NEW_ENTRIES; i++) {
                Bag_RemoveEquip(gEquipScreenNew[i].id);
            }
            for (i = 0; i < BAG_EQUIPS; i++) {
                if (gEquipScreenOwned[i].id == NEW_EQUIP_ID) {
                    Bag_AddEquip(gEquipScreenOwned[i].kind);
                }
            }
            return 1;
        case ANSWER_NO:
            task->state = EQUIP_INPUT_NEW;
            NewEntryScreen_OpenHelp(task, HELP_EQUIP_NEW);
            break;
        }
        break;
    }
    return 0;
}

/* 0x022A8544 sorts the equipment in the save block by its kind; free places (NO_ITEM) come last */
void EquipScreen_SortEquip(void)
{
    u32 i;
    u32 j;

    for (i = 0; i < BAG_EQUIPS - 1; i++) {
        for (j = BAG_EQUIPS - 1; j > i; j--) {
        if (gSaveData.equipment[j - 1].kind > gSaveData.equipment[j].kind) {
            ItemSlot slot = gSaveData.equipment[j];

            gSaveData.equipment[j] = gSaveData.equipment[j - 1];
            gSaveData.equipment[j - 1] = slot;
            }
        }
    }
}

/* No room for new farm goods: the player can own 50 of them. This screen works as the one for equipment. */

/* 0x022A85D0 the new goods come from gSceneNewEntries and get a number of their own here already */
void GoodsScreen_Init(NewEntryTask *task)
{
    s32 i;
    u8 j;
    u8 count;

    task->phase = GOODS_START;
    task->state = GOODS_INPUT_START;
    task->done = 0;
    task->openWindows = 0;
    Screen_SetMode(13);
    reg_GX_POWCNT = reg_GX_POWCNT & ~POWCNT_MAIN_ON_TOP; /* sub screen on top */
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);
    for (i = 0; i < 4; i++) {
        Background_SetScrollMain(i, 0, 0);
        Background_SetScrollSub(i, 0, 0);
    }
    Background_LoadMain(task->mainBackground, 89, 3, 13);
    Background_LoadSub(task->subBackground, 89, 3, 13);
    task->subCycle = PaletteCycle_StartSub(210, 14, 6, 1, PALETTE_ENDLESS);
    task->mainCycle = PaletteCycle_StartMain(210, 14, 6, 1, PALETTE_ENDLESS);
    task->subFont = Font_LoadSub(FONT_00, -1, 14);
    task->mainFont = Font_LoadMain(FONT_00, -1, 14);
    Window_SetLayersSub(0, 1);
    Window_SetLayersMain(0, 1);
    MenuSprites_Create(gGoodsScreenSprites, GOODS_SPRITES);

    task->topRow = 0;
    /* gSceneNewEntries is declared with four entries; Scene_SetNewEntries fills seven */
    for (j = 0; j < NEW_ENTRIES; j++) {
        if (gSceneNewEntries[j] != NO_ITEM) {
            gGoodsScreenNew[j].id = SaveData_NextId();
        } else {
            gGoodsScreenNew[j].id = 0;
        }
        gGoodsScreenNew[j].kind = gSceneNewEntries[j];
    }
    __memcpy(gGoodsScreenOwned, gSaveData.farmGoods, sizeof(gGoodsScreenOwned));

    count = 0;
    for (j = 0; j < NEW_ENTRIES; j++) {
        if (gGoodsScreenNew[j].id != 0) {
            count++;
        }
    }
    task->leftCount = count;

    count = 0;
    for (j = 0; j < SAVE_GOODS_COUNT; j++) {
        if (gGoodsScreenOwned[j].id != 0) {
            count++;
        }
    }
    task->rightCount = count;
    task->topRowMax = task->rightCount > OWNED_ROWS ? task->rightCount - OWNED_ROWS : 0;
}

/* 0x022A8848 frees everything and ends the task */
void GoodsScreen_End(NewEntryTask *task)
{
    MenuSprites_Delete();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Font_ReleaseSlotMain(task->mainFont);
    Font_ReleaseSlotSub(task->subFont);
    PaletteCycle_StopMain(task->mainCycle);
    PaletteCycle_StopSub(task->subCycle);
    Background_Free(task->subBackground);
    Background_Free(task->mainBackground);
    Task_End(Task_GetCurrent());
}

/* 0x022A8898 every frame, until done is set */
void GoodsScreen_Run(NewEntryTask *task)
{
    switch (task->phase) {
    case GOODS_START:
        MenuSprites_Show(LIST_SPRITE_OK, 1);
        MenuSprites_Show(LIST_SPRITE_LEAVE, 1);
        MenuSprites_Show(LIST_SPRITE_CURSOR_NEW, 1);
        MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW, 0);
        MenuSprites_Show(LIST_SPRITE_CURSOR_NEW + 1, 1);
        MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW + 1, 2);
        GoodsScreen_OpenInfo(task, gGoodsScreenNew[task->leftRow].kind, 0);
        GoodsScreen_OpenList(task, 0);
        task->phase = GOODS_FADE_IN;
        break;
    case 1: /* never set */
        break;
    case GOODS_FADE_IN:
        task->phase = GOODS_FADING_IN;
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        break;
    case GOODS_FADING_IN:
        if (Palette_IsAnyFading() == 0) {
            task->phase = GOODS_CHOOSE;
        }
        break;
    case GOODS_CHOOSE:
        if (GoodsScreen_HandleInput(task) != 0) {
            task->phase = GOODS_FADE_OUT;
            NewEntryScreen_CloseHelp(task);
        }
        break;
    case GOODS_FADE_OUT:
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        task->phase = GOODS_FADING_OUT;
        break;
    case GOODS_FADING_OUT:
        if (Palette_IsAnyFading() == 0) {
            GoodsScreen_CloseInfo(task, 0);
            GoodsScreen_CloseList(task, 0);
            task->done++;
            task->phase = GOODS_FADE_IN; /* not seen: arm9 does not call this function again once done is set */
        }
        break;
    }
    MenuSprites_Update();
}

/* 0x022A8A1C opens the window about farm goods, if it is not open yet */
void GoodsScreen_OpenInfo(NewEntryTask *task, s32 kind, s32 right)
{
    EntryWindowDesc desc;
    s8 *graphics;
    s32 slot;
    s32 palette;
    u16 open = task->openWindows;

    if (right == 0) {
        if (open & (1 << WINDOW_NEW_INFO)) {
            return;
        }
        open |= 1 << WINDOW_NEW_INFO;
        slot = WINDOW_NEW_INFO;
        palette = 0;
        task->openWindows = open;
    } else {
        if (open & (1 << WINDOW_OWN_INFO)) {
            return;
        }
        open |= 1 << WINDOW_OWN_INFO;
        task->openWindows = open;
        slot = WINDOW_OWN_INFO;
        palette = 0;
    }
    graphics = task->graphics;
    graphics[slot] = WindowGraphic_LoadSub(102, -1, (s8)palette);
    desc.flags = WINDOW_SUB;
    desc.x = (s16)(right * 15 + 1);
    desc.y = 4;
    desc.graphic = graphics[slot];
    desc.graphicX = 32;
    desc.graphicY = 0;
    desc.width = 15;
    desc.height = 17;
    desc.textFill = desc.frameFill = 0;
    desc.textTiles = 266;
    desc.frameTiles = 0;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->windows[slot] = Window_Open(&desc);
    GoodsScreen_DrawInfo(task, kind, right);
}

/* 0x022A8B24 opens and fills a list of farm goods, if it is not open yet */
void GoodsScreen_OpenList(NewEntryTask *task, s32 right)
{
    EntryWindowDesc desc;
    s8 *graphics;
    s32 slot;
    s32 palette;
    u16 open = task->openWindows;

    if (right == 0) {
        if (open & (1 << WINDOW_NEW_LIST)) {
            return;
        }
        open |= 1 << WINDOW_NEW_LIST;
        task->openWindows = open;
        slot = WINDOW_NEW_LIST;
        palette = 0;
    } else {
        if (open & (1 << WINDOW_OWN_LIST)) {
            return;
        }
        open |= 1 << WINDOW_OWN_LIST;
        task->openWindows = open;
        slot = WINDOW_OWN_LIST;
        palette = 0;
    }
    graphics = task->graphics;
    graphics[slot] = WindowGraphic_LoadMain(104, -1, (s8)palette);
    desc.flags = 0;
    desc.x = (s16)(right * 15 + 1);
    desc.y = 5;
    desc.graphic = graphics[slot];
    desc.graphicX = (s16)(right * 15 + 1);
    desc.graphicY = 18;
    desc.width = right * 2 + 14;
    desc.height = right * 2 + 12;
    desc.textFill = desc.frameFill = 0;
    if (right == 0) {
        desc.textTiles = NO_TILES;
        desc.frameTiles = 336;
    } else {
        desc.textTiles = 266;
        desc.frameTiles = 0;
    }
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->windows[slot] = Window_Open(&desc);
    GoodsScreen_DrawList(task, right);
}

/* 0x022A8C44 writes about farm goods into the open window: name, rank, data size, what they change and up to which value they
 * raise it ("----" = no limit). kind: which goods, NO_ITEM = the window becomes empty */
void GoodsScreen_DrawInfo(NewEntryTask *task, s32 kind, s32 right)
{
    u16 number[8];
    u16 ranks[5][2] = {
        {LETTER_A + 18, LETTER_END}, /* S */
        {LETTER_A, LETTER_END},      /* A */
        {LETTER_A + 1, LETTER_END},  /* B */
        {LETTER_A + 2, LETTER_END},  /* C */
        {LETTER_A + 3, LETTER_END}   /* D */
    };
    TwoLetters unit[] = {{LETTER_A + 6, LETTER_END}}; /* "G" */
    s32 slot;
    s32 tile;
    GoodsEffectPart *effect;
    u16 word;
    u16 textId;

    if (right == 0) {
        if (!(task->openWindows & (1 << WINDOW_NEW_INFO))) {
            return;
        }
        slot = WINDOW_NEW_INFO;
    } else {
        if (!(task->openWindows & (1 << WINDOW_OWN_INFO))) {
            return;
        }
        slot = WINDOW_OWN_INFO;
    }
    Window_FillText(task->windows[slot], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    if (kind == NO_ITEM) {
        Window_Redraw(task->windows[slot]);
        return;
    }

    tile = 0;
    Window_DrawText(task->windows[slot], 3, 1, 10, 2, Goods_GetName((s16)kind), (u16)(tile * 2), FONT_00, DRAW_WHITE);
    tile += 10;
    Window_DrawText(task->windows[slot], 2, 5, 7, 2, Text_Get(gNewEntryScreenTexts, TEXT_GOODS_RANK), (u16)(tile * 2),
                    FONT_00, DRAW_WHITE);
    tile += 7;
    Window_DrawText(task->windows[slot], 2, 7, 7, 2, Text_Get(gNewEntryScreenTexts, TEXT_DATA_SIZE), (u16)(tile * 2),
                    FONT_00, DRAW_WHITE);
    tile += 7;
    Window_DrawText(task->windows[slot], 2, 9, 4, 2, Text_Get(gNewEntryScreenTexts, TEXT_EFFECT), (u16)(tile * 2),
                    FONT_00, DRAW_WHITE);
    tile += 4;
    Window_DrawText(task->windows[slot], 2, 11, 8, 2, Text_Get(gNewEntryScreenTexts, TEXT_MAX_POINTS), (u16)(tile * 2),
                    FONT_00, DRAW_WHITE);
    tile += 8;
    Window_DrawText(task->windows[slot], 12, 5, 2, 2, ranks[Goods_GetRank((s16)kind)], (u16)(tile * 2), FONT_00,
                    DRAW_WHITE);
    tile += 2;
    Text_FromNumber(Goods_GetSpace((s16)kind), 2, number, 0);
    __memcpy(&number[2], unit, sizeof(unit));
    Window_DrawText(task->windows[slot], 10, 7, 5, 2, number, (u16)(tile * 2), FONT_00, DRAW_WHITE);
    tile += 5;

    effect = Goods_GetEffect(kind);
    word = effect->kind & 0xff;
    if (word != 0) {
        /* for EFFECT_RESIST_ALL another word than the one in the row of names */
        if (word + TEXT_EFFECT_NAMES == TEXT_EFFECT_NAMES + (EFFECT_RESIST_ALL & 0xff)) {
            textId = TEXT_RESIST_ALL;
        } else {
            textId = word + TEXT_EFFECT_NAMES;
        }
        Window_DrawText(task->windows[slot], 6, 9, 7, 2, Text_GetSystemText(textId), (u16)(tile * 2), FONT_00,
                        DRAW_WHITE | DRAW_RIGHT);
        tile += 7;
    }
    if (effect->max < 0) {
        number[0] = LETTER_MINUS;
        number[1] = LETTER_MINUS;
        number[2] = LETTER_MINUS;
        number[3] = LETTER_MINUS;
        number[4] = LETTER_END;
    } else {
        Text_FromNumber(effect->max, 4, number, 0);
    }
    Window_DrawText(task->windows[slot], 9, 11, 4, 2, number, (u16)(tile * 2), FONT_00, DRAW_WHITE | DRAW_RIGHT);
}

/* 0x022A905C writes the names into an open list. The icon of a row tells whether the goods stand on a farm. With the right
 * list also the scroll bar */
void GoodsScreen_DrawList(NewEntryTask *task, s32 right)
{
    s32 slot;
    u32 i;
    s32 line;
    s32 tile;

    if (right == 0) {
        if (!(task->openWindows & (1 << WINDOW_NEW_LIST))) {
            return;
        }
        slot = WINDOW_NEW_LIST;
    } else {
        if (!(task->openWindows & (1 << WINDOW_OWN_LIST))) {
            return;
        }
        slot = WINDOW_OWN_LIST;
    }
    Window_FillText(task->windows[slot], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    tile = 0;
    if (right == 0) {
        for (i = 0; i < NEW_ENTRIES; i++) {
            line = i * 2 + 1;
            tile = line * 14 + 3;
            if (gGoodsScreenNew[i].id != 0) {
                Window_DrawFrameTextColored(task->windows[slot], 3, (s16)line, 9, 2,
                                            Goods_GetName((s16)gGoodsScreenNew[i].kind), (u16)(tile * 2), 0, 12, FONT_00,
                                            DRAW_NORMAL);
                MenuSprites_Show(i + GOODS_SPRITE_ROWS_NEW, 1);
                if (Farm_FindByGoods(gGoodsScreenNew[i].id) != 0) {
                    MenuSprites_SetAnim(i + GOODS_SPRITE_ROWS_NEW, 1);
                } else {
                    MenuSprites_SetAnim(i + GOODS_SPRITE_ROWS_NEW, 0);
                }
            } else {
                MenuSprites_Show(i + GOODS_SPRITE_ROWS_NEW, 0);
            }
        }
    } else {
        for (i = 0; i < OWNED_ROWS; i++) {
            if (gGoodsScreenOwned[i + task->topRow].id != 0) {
                Window_DrawText(task->windows[slot], 3, i * 2 + 1, 10, 2,
                                Goods_GetName((s16)gGoodsScreenOwned[i + task->topRow].kind), (u16)(tile * 2), FONT_00,
                                DRAW_WHITE);
                tile += 10;
                MenuSprites_Show(i + GOODS_SPRITE_ROWS_OWNED, 1);
                if (Farm_FindByGoods(gGoodsScreenOwned[i + task->topRow].id) != 0) {
                    MenuSprites_SetAnim(i + GOODS_SPRITE_ROWS_OWNED, 1);
                } else {
                    MenuSprites_SetAnim(i + GOODS_SPRITE_ROWS_OWNED, 0);
                }
            } else {
                MenuSprites_Show(i + GOODS_SPRITE_ROWS_OWNED, 0);
            }
        }
        if (task->topRowMax != 0) {
            MenuSprites_Show(GOODS_SPRITE_SLIDER, 1);
            MenuSprites_SetPos(GOODS_SPRITE_SLIDER, 240, 100 / (u16)(task->topRowMax + 1) * task->topRow + 44);
        }
        MenuSprites_Show(GOODS_SPRITE_SCROLL_BAR, 1);
        MenuSprites_SetAnim(GOODS_SPRITE_SCROLL_BAR, 2);
    }
}

/* 0x022A9334 closes the window about farm goods */
void GoodsScreen_CloseInfo(NewEntryTask *task, s32 right)
{
    u16 *open = &task->openWindows;
    s32 slot;
    u8 *windows;

    if (right == 0) {
        if (!(*open & (1 << WINDOW_NEW_INFO))) {
            return;
        }
        *open &= ~(1 << WINDOW_NEW_INFO);
        slot = WINDOW_NEW_INFO;
    } else {
        if (!(*open & (1 << WINDOW_OWN_INFO))) {
            return;
        }
        *open &= ~(1 << WINDOW_OWN_INFO);
        slot = WINDOW_OWN_INFO;
    }
    windows = task->windows;
    Window_FillText(windows[slot], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(task->graphics[slot]);
    Window_Close(windows[slot]);
}

/* 0x022A93C0 closes a list of farm goods */
void GoodsScreen_CloseList(NewEntryTask *task, s32 right)
{
    u16 *open = &task->openWindows;
    u32 i;
    s32 slot;
    u8 *windows;

    if (right == 0) {
        if (!(*open & (1 << WINDOW_NEW_LIST))) {
            return;
        }
        *open &= ~(1 << WINDOW_NEW_LIST);
        slot = WINDOW_NEW_LIST;
        for (i = 0; i < NEW_ENTRIES; i++) {
            MenuSprites_Show((u16)(i + GOODS_SPRITE_ROWS_NEW), 0);
        }
    } else {
        if (!(*open & (1 << WINDOW_OWN_LIST))) {
            return;
        }
        *open &= ~(1 << WINDOW_OWN_LIST);
        slot = WINDOW_OWN_LIST;
        for (i = 0; i < OWNED_ROWS; i++) {
            MenuSprites_Show((u16)(i + GOODS_SPRITE_ROWS_OWNED), 0);
        }
        MenuSprites_Show(GOODS_SPRITE_SLIDER, 0);
        MenuSprites_Show(GOODS_SPRITE_SCROLL_BAR, 0);
    }
    windows = task->windows;
    Window_FillText(windows[slot], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(task->graphics[slot]);
    Window_Close(windows[slot]);
}

/* 0x022A94B4 keys and pen while the player chooses farm goods, every frame. As with the equipment: goods on the left, then
 * those on the right that shall change places with them; below the last row of the left list, or with B, the player leaves.
 * Then comes the question whether to throw away what stands on the left. Yes: these goods are removed from the save block,
 * new ones on the right are added to it. Answers 1 when it is done. */
long GoodsScreen_HandleInput(NewEntryTask *task)
{
    long input; /* first a row, then NEW_AREA_..., OWNED_AREA_..., INPUT_... */
    u8 oldLeft;
    u8 oldRight;
    u8 oldTop;
    unsigned long pressed;
    unsigned long repeated;
    long answer; /* of TouchArea_Check, too */
    unsigned long held;
    unsigned long rows;
    unsigned long y;
    u16 distance;
    int i;
    u16 *question;
    u16 *answer0;
    u16 *answer1;
    SaveItem newOne;
    SaveItem ownedOne;

    pressed = Keys_Pressed();
    repeated = Keys_Repeated();
    oldLeft = task->leftRow;
    oldRight = task->rightRow;
    oldTop = task->topRow;

    switch (task->state) {
    case GOODS_INPUT_START:
        NewEntryScreen_OpenHelp(task, HELP_GOODS_NEW);
        MenuSprites_Show(LIST_SPRITE_LEAVE, 1);
        MenuSprites_SetAnim(LIST_SPRITE_LEAVE, 0);
        task->state = GOODS_INPUT_NEW;
        break;

    case GOODS_INPUT_NEW:
        answer = TouchArea_Check(gGoodsScreenNewAreas, 7);
        input = INPUT_NONE;
        if ((answer & 0xff00) != 0xff00) {
            input = (answer >> 8) & 0xff;
            switch (input) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                if ((unsigned long)input <= (u8)(task->leftCount - 1)) {
                    task->leftRow = input;
                    input = NEW_AREA_OK;
                } else {
                    input = INPUT_NONE;
                }
                break;
            case NEW_AREA_OK:
            case NEW_AREA_LEAVE:
                break;
            }
        } else {
            held = answer & 0xff;
            if (held != TOUCH_NONE) {
                if (held < task->leftCount) {
                    input = INPUT_MOVED;
                    if (task->leftRow != held) {
                        task->leftRow = held;
                    }
                }
            } else if (Keys_Pressed() & KEY_A) {
                if (task->leftRow < task->leftCount) {
                    input = NEW_AREA_OK;
                } else {
                    input = NEW_AREA_LEAVE;
                }
            } else if (Keys_Pressed() & KEY_B) {
                input = NEW_AREA_LEAVE;
            }
        }
        if (input == NEW_AREA_OK) {
            MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW, 1);
            MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW + 1, 3);
            MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED, 1);
            MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED + 1, 1);
            MenuSprites_SetAnim(LIST_SPRITE_CURSOR_OWNED, 0);
            MenuSprites_SetAnim(LIST_SPRITE_CURSOR_OWNED + 1, 2);
            MenuSprites_Show(LIST_SPRITE_LEAVE, 0);
            task->state = GOODS_INPUT_LIFT_PEN;
            NewEntryScreen_OpenHelp(task, HELP_GOODS_OWN);
            GoodsScreen_OpenInfo(task, gGoodsScreenOwned[task->rightRow + task->topRow].kind, 1);
            GoodsScreen_OpenList(task, 1);
            Sound_PlayEffect(SOUND_CONFIRM);
        } else if (input == NEW_AREA_LEAVE) {
            task->state = GOODS_INPUT_ASK;
        } else if (repeated & KEY_UP) {
            if (--task->leftRow == 0xff) {
                if (pressed & KEY_UP) {
                    task->leftRow = task->leftCount;
                } else {
                    task->leftRow = 0;
                }
            }
        } else if (repeated & KEY_DOWN) {
            task->leftRow++;
            if (task->leftRow > task->leftCount) {
                if (pressed & KEY_DOWN) {
                    task->leftRow = 0;
                } else {
                    task->leftRow = task->leftCount;
                }
            }
        }
        if (task->leftRow != oldLeft || task->rightRow != oldRight || task->topRow != oldTop) {
            Sound_PlayEffect(SOUND_CURSOR);
            GoodsScreen_DrawInfo(task, gGoodsScreenNew[task->leftRow].kind, 0);
        }
        if (task->leftRow < task->leftCount) {
            MenuSprites_SetAnim(LIST_SPRITE_LEAVE, 0);
            MenuSprites_Show(LIST_SPRITE_CURSOR_NEW, 1);
            MenuSprites_Show(LIST_SPRITE_CURSOR_NEW + 1, 1);
            MenuSprites_SetPos(LIST_SPRITE_CURSOR_NEW, 16, task->leftRow * 16 + 48);
            MenuSprites_SetPos(LIST_SPRITE_CURSOR_NEW + 1, 112, task->leftRow * 16 + 48);
        } else {
            MenuSprites_SetAnim(LIST_SPRITE_LEAVE, 1);
            MenuSprites_Show(LIST_SPRITE_CURSOR_NEW, 0);
            MenuSprites_Show(LIST_SPRITE_CURSOR_NEW + 1, 0);
        }
        break;

    case GOODS_INPUT_LIFT_PEN: /* the right list has just opened: until the pen touches none of its areas */
        if (TouchArea_Check(gGoodsScreenOwnedAreas, 8) == 0xffff) {
            task->state = GOODS_INPUT_OWNED;
        }
        break;

    case GOODS_INPUT_OWNED:
        answer = TouchArea_Check(gGoodsScreenOwnedAreas, 8);
        rows = task->rightCount;
        if (rows > OWNED_ROWS) {
            rows = OWNED_ROWS;
        }
        input = INPUT_NONE;
        if ((answer & 0xff00) != 0xff00) {
            input = (answer >> 8) & 0xff;
            switch (input) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                task->rightRow = input;
                input = OWNED_AREA_OK;
                break;
            case OWNED_AREA_OK:
                input = OWNED_AREA_OK;
                break;
            case GOODS_AREA_SCROLL_BAR:
                input = INPUT_NONE;
                break;
            }
        } else {
            held = answer & 0xff;
            if (held != TOUCH_NONE) {
                input = held;
                if ((long)held < (long)rows) {
                    if (task->rightRow != held) {
                        task->rightRow = held;
                        Sound_PlayEffect(SOUND_CURSOR);
                    }
                } else if (held == GOODS_AREA_SCROLL_BAR) {
                    y = Touch_GetY();
                    if (y >= 48 && y <= 148) {
                        distance = y - 48;
                        task->topRow = distance / (100 / (task->topRowMax + 1));
                        if (task->topRow > task->topRowMax) {
                            task->topRow = task->topRowMax;
                        }
                    }
                    input = INPUT_MOVED;
                } else {
                    input = INPUT_MOVED;
                }
            } else if (Keys_Pressed() & KEY_A) {
                input = OWNED_AREA_OK;
            } else if (Keys_Pressed() & KEY_B) {
                input = OWNED_AREA_BACK;
            }
        }
        if (input == OWNED_AREA_OK) {
            task->state = GOODS_INPUT_SWAP;
            Sound_PlayEffect(SOUND_CONFIRM);
        } else if (input == OWNED_AREA_BACK) {
            MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED, 0);
            MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED + 1, 0);
            MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW, 0);
            MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW + 1, 2);
            task->state = GOODS_INPUT_START;
            GoodsScreen_CloseInfo(task, 1);
            GoodsScreen_CloseList(task, 1);
            GoodsScreen_DrawInfo(task, gGoodsScreenNew[task->leftRow].kind, 0);
            NewEntryScreen_OpenHelp(task, HELP_GOODS_NEW);
            Sound_PlayEffect(SOUND_CANCEL);
            return 0;
        } else if ((repeated & KEY_LEFT) && input == INPUT_NONE) {
            if (task->topRow > OWNED_ROWS) {
                task->topRow -= OWNED_ROWS;
            } else {
                task->topRow = 0;
                task->rightRow = 0;
            }
        } else if (repeated & KEY_RIGHT) {
            if (task->topRow <= task->topRowMax - OWNED_ROWS) {
                task->topRow += OWNED_ROWS;
            } else {
                task->topRow = task->topRowMax;
                task->rightRow = OWNED_ROWS - 1;
            }
        } else if (repeated & KEY_UP) {
            if (task->rightRow == 0) {
                if (task->topRow == 0) {
                    if (pressed & KEY_UP) {
                        task->rightRow = OWNED_ROWS - 1;
                        task->topRow = task->topRowMax;
                    }
                } else {
                    task->topRow--;
                    task->rightRow = 0;
                }
            } else {
                task->rightRow--;
            }
        } else if (repeated & KEY_DOWN) {
            if (task->rightRow >= OWNED_ROWS - 1) {
                if (task->topRow >= task->topRowMax) {
                    if (pressed & KEY_DOWN) {
                        task->rightRow = 0;
                        task->topRow = 0;
                    }
                } else {
                    task->rightRow = OWNED_ROWS - 1;
                    task->topRow++;
                }
            } else {
                task->rightRow++;
            }
        }
        if (task->leftRow != oldLeft || task->rightRow != oldRight || task->topRow != oldTop) {
            Sound_PlayEffect(SOUND_CURSOR);
            GoodsScreen_DrawInfo(task, gGoodsScreenOwned[task->rightRow + task->topRow].kind, 1);
            GoodsScreen_DrawList(task, 1);
        }
        MenuSprites_SetPos(LIST_SPRITE_CURSOR_OWNED, 136, task->rightRow * 16 + 48);
        MenuSprites_SetPos(LIST_SPRITE_CURSOR_OWNED + 1, 232, task->rightRow * 16 + 48);
        break;

    case GOODS_INPUT_SWAP: /* goods that stand on a farm (they have an icon of their own) are not refused */
        newOne = gGoodsScreenNew[oldLeft];
        ownedOne = gGoodsScreenOwned[task->rightRow + task->topRow];
        gGoodsScreenNew[task->leftRow] = ownedOne;
        gGoodsScreenOwned[task->rightRow + task->topRow] = newOne;
        GoodsScreen_CloseInfo(task, 1);
        GoodsScreen_CloseList(task, 1);
        GoodsScreen_DrawList(task, 0);
        GoodsScreen_DrawInfo(task, gGoodsScreenNew[task->leftRow].kind, 0);
        MenuSprites_Show(LIST_SPRITE_CURSOR_NEW, 1);
        MenuSprites_Show(LIST_SPRITE_CURSOR_NEW + 1, 1);
        MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED, 0);
        MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED + 1, 0);
        MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW, 0);
        MenuSprites_SetAnim(LIST_SPRITE_CURSOR_NEW + 1, 2);
        task->state = GOODS_INPUT_START;
        break;

    case GOODS_INPUT_ASK:
        MenuSprites_SetAnim(LIST_SPRITE_LEAVE, 0);
        MenuSprites_Show(LIST_SPRITE_CURSOR_NEW, 0);
        MenuSprites_Show(LIST_SPRITE_CURSOR_NEW + 1, 0);
        MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED, 0);
        MenuSprites_Show(LIST_SPRITE_CURSOR_OWNED + 1, 0);
        question = Text_Get(gNewEntryScreenTexts, TEXT_ASK_DISCARD_GOODS);
        answer0 = Text_Get(gNewEntryScreenTexts, TEXT_DISCARD);
        answer1 = Text_Get(gNewEntryScreenTexts, TEXT_DONT_DISCARD);
        ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND, question, answer0, answer1, 11, 12, 15);
        task->state = GOODS_INPUT_WAIT;
        break;

    case GOODS_INPUT_WAIT:
        answer = ChoiceBox_GetAnswer();
        if (answer == ANSWER_WAITING) {
            break;
        }
        switch (answer) {
        case ANSWER_YES:
            Dialog_Close();
            for (i = 0; i < NEW_ENTRIES; i++) {
                if (gGoodsScreenNew[i].id != 0) {
                    Goods_Remove(gGoodsScreenNew[i].id);
                }
            }
            for (i = 0; i < SAVE_GOODS_COUNT; i++) {
                if (Goods_Find(gSaveData.farmGoods, gGoodsScreenOwned[i].id) == 0) {
                    Goods_Add(gGoodsScreenOwned[i].kind);
                }
            }
            return 1;
        case ANSWER_NO:
            Dialog_Close();
            task->state = GOODS_INPUT_START;
            break;
        }
        break;
    }
    return 0;
}

/* The tasks that the script starts. */

/* 0x022A9E74 (script command item_show) opens the screen for a piece of equipment or farm goods the player has no room for.
 * thread: the script thread that sleeps until the screen is closed, or NO_THREAD */
void NewItemShow_Start(u8 thread, u16 item)
{
    NewItemShowTask *task = Task_Create(NewItemShow_Task, 0x127);

    task->onEnd = NewItemShow_OnEnd;
    task->state = SHOW_START;
    task->wait = 0;
    task->item = item;
    task->scriptThread = thread;
    if (thread == NO_THREAD) {
        return;
    }
    Script_Sleep(thread);
}

/* 0x022A9EC8 end of NewItemShow_Task: loads the overlays of the map again and wakes the script thread */
void NewItemShow_OnEnd(void)
{
    NewItemShowTask *task = Task_GetCurrent();

    Overlay_Load(OVERLAY_MAP);
    Overlay_Load(OVERLAY_OV06);
    Map_StartColorsSub();
    Script_Wake(task->scriptThread);
}

/* 0x022A9EF4 runs the scene with the screen for the item: the numbers below FIRST_ITEM_ID are farm goods */
void NewItemShow_Task(void)
{
    NewItemShowTask *task = Task_GetCurrent();
    s32 state;
    s32 delay;
    u16 entries[8];

    delay = task->wait;
    if (delay > 0) {
        task->wait = delay - 1;
        return;
    }
    state = task->state;
    switch (state) {
    case SHOW_START:
        memset(entries, NO_ITEM, 7 * sizeof(u16));
        entries[0] = task->item;
        Scene_SetNewEntries(entries, 0);
        if (task->item <= FIRST_ITEM_ID - 1) {
            Scene_Start(SCENE_NEW_GOODS);
        } else {
            Scene_Start(SCENE_NEW_EQUIP);
        }
        task->state = SHOW_WAIT_SCENE;
        break;
    case SHOW_WAIT_SCENE:
        if (Scene_IsOver() != 0) {
            task->state = SHOW_END;
        }
        break;
    case SHOW_END:
        Task_End(task);
        break;
    }
}

/* 0x022A9FC4 (script command learned_moves_show) gives the Digimon the moves they have learned; see NewMovesShow_Task.
 * thread: as with NewItemShow_Start */
void NewMovesShow_Start(u8 thread)
{
    NewMovesShowTask *task = Task_Create(NewMovesShow_Task, 0x127);

    task->onEnd = NewMovesShow_OnEnd;
    task->state = SHOW_START;
    task->wait = 0;
    task->scriptThread = thread;
    if (thread == NO_THREAD) {
        return;
    }
    Script_Sleep(thread);
}

/* 0x022AA010 end of NewMovesShow_Task: the list of new moves is cleared, the overlays of the map are loaded again, the
 * script goes on */
void NewMovesShow_OnEnd(void)
{
    NewMovesShowTask *task = Task_GetCurrent();

    Overlay_Load(OVERLAY_MAP);
    Overlay_Load(OVERLAY_OV06);
    NewMoves_Clear();
    Map_StartColorsSub();
    Script_Wake(task->scriptThread);
}

/* 0x022AA040 every Digimon gets the moves it has learned. If they all fit (four moves each), nothing is shown. Otherwise the
 * Digimon take turns: each gets what fits, and for the rest the player chooses on the moves screen. The map is closed before
 * the first screen and comes back after the last one */
void NewMovesShow_Task(void)
{
    NewMovesShowTask *task;
    s32 i;
    s32 j;
    s32 k;

    task = Task_GetCurrent();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case SHOW_START:
        task->flags = 0;
        if (NewMoves_HasAny() == 0) {
            task->state = SHOW_END;
            return;
        }
        if (NewMovesShow_IsRoomShort() == 0) {
            task->state = SHOW_GIVE_ALL;
            return;
        }
        task->digimonIndex = 0;
        task->state = SHOW_NEXT_DIGIMON;
        break;
    case SHOW_GIVE_ALL:
        for (k = 0; k < MAX_DIGIMON; k++) {
            if (NewMoves_Count(k) != 0) {
                for (i = 0; i < 4; i++) {
                    NewMovesShow_GiveMove(k, NewMoves_Get(k, i));
                }
            }
        }
        task->state = SHOW_END;
        break;
    case SHOW_NEXT_DIGIMON:
        for (i = 0; i < MOVES_PER_DIGIMON; i++) {
            task->noRoom[i] = NO_MOVE;
        }
        task->noRoomCount = 0;
        for (; task->digimonIndex < MAX_DIGIMON; task->digimonIndex++) {
            if (((DigimonPart *)Digimon_GetByIndex(task->digimonIndex))->id != 0) {
                for (j = 0; j < 4; j++) {
                    s32 move = NewMoves_Get(task->digimonIndex, j);

                    if (NewMovesShow_GiveMove(task->digimonIndex, move) == -1) {
                        task->noRoom[task->noRoomCount++] = move;
                    }
                }
                if (task->noRoomCount != 0) {
                    task->state++;
                    break;
                }
            }
        }
        if (task->noRoomCount == 0) {
            task->state = SHOW_END;
        }
        break;
    case SHOW_FADE_OUT:
        if (task->flags & SHOW_MAP_CLOSED) {
            task->state = SHOW_CLOSE_MAP;
            return;
        }
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        task->state++;
        break;
    case SHOW_SAVE_MAP:
        if (Palette_IsAnyFading() != 0) {
            return;
        }
        Map_Save();
        Character_SaveAll();
        task->state++;
        break;
    case SHOW_CLOSE_MAP:
        Screen_ClearMain();
        Screen_ClearSub();
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_RemoveAllMain();
        Character_RemoveAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        task->flags |= SHOW_MAP_CLOSED;
        task->state = SHOW_OPEN_SCREEN;
        break;
    case SHOW_OPEN_SCREEN:
        Overlay_Load(OVERLAY_OV08);
        gSceneState = 0;
        Scene_SetNewEntries(task->noRoom, Digimon_GetByIndex(task->digimonIndex));
        MoveScreen_Start();
        task->state++;
        break;
    case SHOW_WAIT_SCREEN:
        if (gSceneState != SCENE_SCREEN_DONE) {
            return;
        }
        task->digimonIndex++;
        task->state = SHOW_NEXT_DIGIMON;
        break;
    case SHOW_END:
        if (!(task->flags & SHOW_MAP_CLOSED)) {
            Task_End(task);
            break;
        }
        Palette_LockMain();
        Palette_LockSub();
        Screen_ClearMain();
        Screen_ClearSub();
        task->state++;
        break;
    case SHOW_RESTORE_MAP:
        Screen_SetMode(1);
        Screen_SetMode(2);
        Map_Restore();
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        task->state++;
        break;
    case SHOW_FADING_IN:
        if (Palette_IsAnyFading() == 0) {
            Task_End(task);
        }
        break;
    }
}

/* 0x022AA410 answers 1 if a Digimon would have more than four moves with its new ones */
s32 NewMovesShow_IsRoomShort(void)
{
    s32 slot;

    for (slot = 0; slot < MAX_DIGIMON; slot++) {
        s32 id = ((DigimonPart *)Digimon_GetByIndex(slot))->id;

        if (id != 0) {
            s32 newMoves = NewMoves_Count(slot);
            s32 ownMoves = NewMovesShow_CountMoves(id);

            if (newMoves + ownMoves > OWN_MOVES) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x022AA464 how many moves the Digimon has, 0 to 4. id: Digimon.id */
s32 NewMovesShow_CountMoves(s32 id)
{
    s32 count = 0;
    s32 i;
    DigimonPart *digimon = Digimon_Find(id);

    if (digimon != NULL) {
        for (i = 0; i < OWN_MOVES; i++) {
            if (digimon->moves[i] != NO_MOVE) {
                count++;
            }
        }
    }
    return count;
}

/* 0x022AA4A8 gives a Digimon a move, in the first free of its four places; a move it knows already changes nothing. Answers
 * the number of that place, counted from 1; -1 = no room; 0 = there is no move or no Digimon */
s32 NewMovesShow_GiveMove(s32 slot, s32 move)
{
    s32 i;
    s32 place;
    DigimonPart *digimon;

    if (move == NO_MOVE) {
        return 0;
    }
    place = 0;
    digimon = Digimon_GetByIndex(slot);
    if (digimon == NULL) {
        return place;
    }
    if (digimon->id != 0) {
        for (i = 0; i < OWN_MOVES; i++) {
            place++;
            if (move == digimon->moves[i]) {
                break;
            }
            if (digimon->moves[i] == NO_MOVE) {
                digimon->moves[i] = move;
                break;
            }
        }
        if (i == OWN_MOVES) {
            return -1;
        }
    }
    return place;
}
