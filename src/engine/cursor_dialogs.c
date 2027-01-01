/* arm9 0x0202A56C-0x0202E748, 92 functions. Compiler flag: -ipa file.
 * Overlay switching (Overlay_), the touch/key cursor over spots (Cursor_), the two boxes that ask something (Dialog_ and
 * ChoiceBox_), screen blending and clearing (Screen_, Blend_), and helpers over the farm records.
 * Everything exists twice where it needs a screen: ..Main and ..Sub are the two graphics engines, not the upper and lower screen.
 * .rodata 0x02100A28-0x02100F08, .data 0x0211D970-0x0211DA08, .bss 0x02134A40-0x02134BE0 */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/battle.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

#define MAX_SPOTS 32
#define NO_SPOT 0xff
#define NO_CURSOR 0xffff        /* DialogTask.cursorId */

/* CursorTask.state */
enum {
    CURSOR_WAITING_RELEASE = 0, /* until no key and no pen is down */
    CURSOR_RUNNING = 500
};

/* SpritePart.attr0 and attr1, as the hardware wants them; the upper two bits are the shape and the size */
enum {
    ATTR0_Y = 0xff,             /* with sign */
    ATTR1_X = 0x1ff,            /* with sign */
    ATTR_SHAPE = 14             /* shift; in attr1 the size */
};

/* ---- types ---- */

/* a place the cursor can stand on */
typedef struct {
    u16 flags;          /* SPOT_...; 0 = free. Bit 4 is tested but nobody sets it here */
    u16 id;             /* of the sprite or map character */
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} CursorSpot;

typedef struct CursorTask CursorTask;
typedef void (*CursorFn)(s32 result, s16 cursor, CursorTask *task);
struct CursorTask {
    u8 pad0[0x14];
    s32 id;             /* 0x14 */
    u8 pad18[4];
    s16 state;          /* 0x1c: CURSOR_WAITING_RELEASE, CURSOR_RUNNING */
    s16 wait;           /* 0x1e: frames */
    u8 pad20[2];
    u16 flags;          /* 0x22: CURSOR_... */
    s16 count;          /* 0x24: number of places */
    s16 result;         /* 0x26: place under the pen or just reached by key, -1 = none */
    s16 cursor;         /* 0x28: place the cursor stands on */
    s16 repeat;         /* 0x2a: frames the pen stays on the same place */
    u8 spots[MAX_SPOTS];    /* 0x2c: index into sCursorSpots, 0xff = none */
    CursorFn onStep;    /* 0x4c: called in every step */
    u16 userData[8];    /* 0x50: free for the menu that made the cursor */
    s32 userWord;       /* 0x60: the same */
};

/* one part of a picture as the hardware takes it */
typedef struct {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} SpritePart;

typedef struct {
    u16 count;
    u16 pad2;
    SpritePart *parts;
} Cell;

typedef struct {
    u8 pad0[0x2c];
    Cell *cell;
} CellAnim;

/* the fields of a sprite (sprites.c) that this file reads */
typedef struct {
    u8 pad0[2];
    s16 x;              /* 0x02 */
    u8 pad4[2];
    s16 y;              /* 0x06 */
    u8 pad8[0x40];
    Cell **cells;       /* 0x48 */
    CellAnim *anim;     /* 0x4c */
} Sprite;

typedef struct {
    u8 pad0[4];
    s16 halfWidth;      /* 0x04 */
    s16 height;         /* 0x06 */
} CharacterShape;

/* the fields of a character on the map (characters.c) that this file reads */
typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
    u8 pad8[0x8c];
    CharacterShape *shape;  /* 0x94 */
} MapCharacter;

/* a place in 65536ths: only the pixels are read */
typedef struct {
    s16 fraction;
    s16 pixels;
} FixedPlace;

typedef struct {
    s32 dx;
    s32 dy;
    s32 distance;       /* square of it */
    s32 valid;
} NearSpot;

typedef struct {
    s16 count;
    s16 xy[64];         /* x0, y0, x1, y1, ... */
} SpotPoints;

/* result of 0x0204FBDC: the fields of a window that this file reads */
typedef struct {
    u8 pad0[4];
    u16 textFill;       /* 0x04 */
    u8 pad6[8];
    s16 x;              /* 0x0e */
    s16 y;              /* 0x10 */
    s16 w;              /* 0x12 */
    s16 h;              /* 0x14 */
} WindowRec;

/* DialogTask.state */
enum {
    DIALOG_OPENING = 0,
    DIALOG_SLIDING_IN = 1,
    DIALOG_ASKING = 200,        /* makes the cursor or the arrow */
    DIALOG_WAITING_ANSWER = 500,
    DIALOG_WAITING_KEY = 600,
    DIALOG_ANSWERED = 700,      /* stays until the caller closes it */
    DIALOG_LEAVING = 800,
    DIALOG_SLIDING_OUT = 801,
    DIALOG_CLOSING = 10000
};

/* the box with "yes" and "no" drawn on it. Its places are in tiles of 8 pixels inside the window */
typedef struct {
    u8 pad0[0x1c];
    s16 state;          /* 0x1c: DIALOG_OPENING ... */
    s16 wait;           /* 0x1e: frames */
    s32 unusedA;        /* 0x20: 0xffff */
    s32 unusedB;        /* 0x24: 0xffff */
    u16 flags;          /* 0x28: DIALOG_... */
    u8 pad2a[2];
    s16 choice;         /* 0x2c: answer the cursor stands on */
    s16 choices;        /* 0x2e: number of answers */
    s16 answer;         /* 0x30: -1 = none yet */
    u8 pad32[2];
    s32 cursorId;       /* 0x34: NO_CURSOR = none */
    u8 pad38[2];
    s16 graphic;        /* 0x3a: slot of the loaded window graphic */
    s8 paletteSlot;     /* 0x3c */
    s8 spritePriority;  /* 0x3d */
    s8 blinkId;         /* 0x3e: palette effect of the frame around the answer, -1 = none */
    u8 window;          /* 0x3f */
    u8 spot0;           /* 0x40: places of the cursor */
    u8 spot1;           /* 0x41 */
    u8 pad42[6];
    s8 x;               /* 0x48: of the window */
    s8 y;               /* 0x49 */
    u8 pad4a[2];
    u16 *text;          /* 0x4c */
    s8 answersX;        /* 0x50 */
    s8 answersY;
    s8 answersW;
    s8 answersH;
    s8 textX;           /* 0x54 */
    s8 textY;
    s8 textW;
    s8 textH;
    s8 arrowX;          /* 0x58: the sprite that asks for a key */
    s8 arrowY;
} DialogTask;

/* The frame around the answers in the graphic of the DialogTask, in tiles: one below the other for the first answer, the second and
 * the only one */
enum {
    DIALOG_FRAME_W = 26,
    DIALOG_FRAME_H = 5,
    DIALOG_FRAMES_Y = 11
};

enum {
    IMAGE_NEXT_ARROW = 0x15a,   /* the sprite that asks for a key */
    COLOR_WHITE = 0x7fff,
    COLOR_CHOSEN = 0x5bff,      /* the frame blinks in it when an answer was chosen */
    LAYERS_ALL = 0x3f,          /* Blend_SetMain: the backgrounds, the sprites and the back colour */
    NO_BLEND_LEVEL = 101,       /* ChoiceBoxTask.blendLevel: does not blend */
    CHOICE_TEXT_LENGTH = 0x100, /* letters of the copies of the texts */
    NO_BLINK = 0xff             /* ChoiceBoxTask.blinkId */
};

/* ChoiceBoxTask.step */
enum {
    CHOICE_OPENING = 0,
    CHOICE_BLENDING_IN = 1,
    CHOICE_MAKING_CURSOR = 2,
    CHOICE_WAITING = 500,
    CHOICE_LEAVING = 10000,
    CHOICE_BLENDING_OUT = 10001,
    CHOICE_CLOSING = 10002,
    CHOICE_ENDING = 10003
};

/* the task of the window with up to three texts */
typedef struct {
    u8 pad0[0x1c];
    s32 step;           /* 0x1c: CHOICE_OPENING ... */
    s32 wait;           /* 0x20: frames */
    u16 flags;          /* 0x24: CHOICE_... */
    u8 pad26[2];
    s32 cursorId;       /* 0x28 */
    u8 pad2c[4];
    u16 *question;      /* 0x30: the three texts are copies on the heap, 0 = none */
    u16 *answerText0;   /* 0x34 */
    u16 *answerText1;   /* 0x38 */
    u8 pad3c[2];
    u8 blinkId;         /* 0x3e: palette effect of the frame around the answer, 0xff = none */
    s8 graphic;         /* 0x3f: slot of the loaded window graphic */
    u8 pad40;
    u8 windows[3];      /* 0x41: question and the two answers, 0xff = none */
    s16 blendLevel;     /* 0x44: percent */
    s16 choice;         /* 0x46: answer the cursor stands on */
    s16 answer;         /* 0x48: -1 = none yet */
    s16 paletteSlot;    /* 0x4a: of the window graphic */
    s16 fontPalette;    /* 0x4c */
    u16 spritePriority; /* 0x4e */
} ChoiceBoxTask;

/* places of the choice lists, see gUnusedChoicePlaces */
typedef struct {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
    u8 placeX;          /* guess: only from the sister game, as the next one */
    u8 placeY;          /* guess */
    u8 rows;
    u8 window;          /* guess: window or text */
} ChoicePlace;

/* ---- functions ---- */

void VBlank_CallWith(void *fn, void *arg);     /* of display.c */

void Cursor_ClearSpots(void);
void Cursor_Task(void);
void Cursor_Update(CursorTask *task);
void Cursor_UpdateSpots(CursorTask *task);
void Cursor_MoveByKeys(CursorTask *task);
SpotPoints *Cursor_GetPoints(CursorTask *task);
Rect16 Sprite_GetBoxMain(s32 id);
Rect16 Sprite_GetBoxSub(s32 id);
Rect16 Sprite_GetBox(Sprite *sprite);
s32 Cursor_GetChoiceById(s32 id);
s32 Cursor_RemoveSpot(s32 place, s32 id);
s32 Sprite_Contains(Sprite *sprite, s32 px, s32 py);
void Dialog_Task(void);
void Dialog_OnCursor(s32 unused, s16 choice, CursorTask *cursor);
void Dialog_SetText(u16 *text, s32 choice, u32 flags);
void ChoiceBox_Task(void);
void ChoiceBox_DrawTexts(ChoiceBoxTask *task);
void ChoiceBox_OnCursor(s32 result, s32 choice, CursorTask *cursor);
void Screen_ClearPaletteMain(void);
void Screen_ClearPaletteSub(void);
void Blend_ApplyMain(s16 *values);
void Blend_ApplySub(s16 *values);
void Blend_ApplyEndMain(void);
void Blend_ApplyEndSub(void);

/* ---- data of this file ---- */

/* With -ipa file the compiler sorts the variables by size, and puts those that this file does not use itself behind the others.
 * Do not change the order of the definitions: that of variables of the same size is one of several that give the ROM's places.
 * Which one the original had cannot be decided. */

/* 0x02134A40 answer of the last ChoiceBox */
static s16 sChoiceBoxAnswer;
/* which overlay is loaded in each slot: numbers OVERLAY_..., OVERLAY_NONE = none */
/* 0x02134A48 */
static s32 sOverlaySlot2;
/* 0x02134A44 */
static s32 sOverlaySlot1;
/* 0x02134A4C */
static s32 sOverlaySlot3;
/* 0x02134A54 */
static s32 sOverlaySlot5;
/* 0x02134A50 */
static s32 sDialogTaskId;
/* 0x02134A58 the places of all cursors */
static CursorSpot sCursorSpots[MAX_SPOTS];
/* The two task numbers of ov06's windows, which digimon_talk.c writes and reads. This file does not use them, but their place
 * behind sCursorSpots and in front of the next file's variables shows that they were defined here. */
/* 0x02134BD8 */
s32 gDigimonInfoTaskIdSub;
/* 0x02134BDC */
s32 gDigimonInfoTaskIdMain;

/* sizes of the sprite shapes in pixels, [shape][size] */
/* 0x02100A28 */
const u16 gSpriteHeights[3][4] = { { 8, 16, 32, 64 }, { 8, 8, 16, 32 }, { 16, 32, 32, 64 } };
/* 0x02100A40 */
const u16 gSpriteWidths[3][4] = { { 8, 16, 32, 64 }, { 16, 32, 32, 64 }, { 8, 8, 16, 32 } };
/* 0x02100A58 one bit each */
const u16 gBitMasks[16] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};
/* Cosine and sine, 256 steps, 256 = 1. Other files use them, this one does not; but the sister game has them right behind the
 * three tables above too, so they are this file's. */
/* 0x02100B08 */
const s16 gCosineTable[256] = {
    256, 255, 255, 255, 254, 254, 253, 252, 251, 249, 248, 246, 244, 243, 241, 238,
    236, 234, 231, 228, 225, 222, 219, 216, 212, 209, 205, 201, 197, 193, 189, 185,
    181, 176, 171, 167, 162, 157, 152, 147, 142, 136, 131, 126, 120, 115, 109, 103,
    97, 92, 86, 80, 74, 68, 62, 56, 49, 43, 37, 31, 25, 18, 12, 6,
    0, -6, -12, -18, -25, -31, -37, -43, -49, -56, -62, -68, -74, -80, -86, -92,
    -97, -103, -109, -115, -120, -126, -131, -136, -142, -147, -152, -157, -162, -167, -171, -176,
    -181, -185, -189, -193, -197, -201, -205, -209, -212, -216, -219, -222, -225, -228, -231, -234,
    -236, -238, -241, -243, -244, -246, -248, -249, -251, -252, -253, -254, -254, -255, -255, -255,
    -256, -255, -255, -255, -254, -254, -253, -252, -251, -249, -248, -246, -244, -243, -241, -238,
    -236, -234, -231, -228, -225, -222, -219, -216, -212, -209, -205, -201, -197, -193, -189, -185,
    -181, -176, -171, -167, -162, -157, -152, -147, -142, -136, -131, -126, -120, -115, -109, -103,
    -97, -92, -86, -80, -74, -68, -62, -56, -49, -43, -37, -31, -25, -18, -12, -6,
    0, 6, 12, 18, 25, 31, 37, 43, 49, 56, 62, 68, 74, 80, 86, 92,
    97, 103, 109, 115, 120, 126, 131, 136, 142, 147, 152, 157, 162, 167, 171, 176,
    181, 185, 189, 193, 197, 201, 205, 209, 212, 216, 219, 222, 225, 228, 231, 234,
    236, 238, 241, 243, 244, 246, 248, 249, 251, 252, 253, 254, 254, 255, 255, 255,
};
/* 0x02100D08 */
const s16 gSineTable[256] = {
    0, 6, 12, 18, 25, 31, 37, 43, 49, 56, 62, 68, 74, 80, 86, 92,
    97, 103, 109, 115, 120, 126, 131, 136, 142, 147, 152, 157, 162, 167, 171, 176,
    181, 185, 189, 193, 197, 201, 205, 209, 212, 216, 219, 222, 225, 228, 231, 234,
    236, 238, 241, 243, 244, 246, 248, 249, 251, 252, 253, 254, 254, 255, 255, 255,
    256, 255, 255, 255, 254, 254, 253, 252, 251, 249, 248, 246, 244, 243, 241, 238,
    236, 234, 231, 228, 225, 222, 219, 216, 212, 209, 205, 201, 197, 193, 189, 185,
    181, 176, 171, 167, 162, 157, 152, 147, 142, 136, 131, 126, 120, 115, 109, 103,
    97, 92, 86, 80, 74, 68, 62, 56, 49, 43, 37, 31, 25, 18, 12, 6,
    0, -6, -12, -18, -25, -31, -37, -43, -49, -56, -62, -68, -74, -80, -86, -92,
    -97, -103, -109, -115, -120, -126, -131, -136, -142, -147, -152, -157, -162, -167, -171, -176,
    -181, -185, -189, -193, -197, -201, -205, -209, -212, -216, -219, -222, -225, -228, -231, -234,
    -236, -238, -241, -243, -244, -246, -248, -249, -251, -252, -253, -254, -254, -255, -255, -255,
    -256, -255, -255, -255, -254, -254, -253, -252, -251, -249, -248, -246, -244, -243, -241, -238,
    -236, -234, -231, -228, -225, -222, -219, -216, -212, -209, -205, -201, -197, -193, -189, -185,
    -181, -176, -171, -167, -162, -157, -152, -147, -142, -136, -131, -126, -120, -115, -109, -103,
    -97, -92, -86, -80, -74, -68, -62, -56, -49, -43, -37, -31, -25, -18, -12, -6,
};
/* 0x0211D970 overlay number by index OVERLAY_..., for Overlay_Load */
s32 gOverlayNumbers[18] = { 2, 0, 1, 6, 7, 3, 8, 9, 10, 11, 12, 13, 14, 17, 16, 15, 4, 5 };
/* Places of the choice lists, one entry per number of rows and kind. NOBODY READS IT IN THIS GAME. The sister game has the
 * same table (02137814, only the last byte differs) right behind its overlay table too, and its choice list reads it there
 * (its 020AD254, 020AD750, 020AD7B4: bytes 4 and 5 are a place, 6 the visible rows, 7 the number of a window or text). What the
 * first four bytes mean cannot be decided: neither game reads them. */
/* 0x0211D9B8 */
ChoicePlace gUnusedChoicePlaces[10] = {
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 4, 0x1e },
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 4, 0x22 },
    { 0x13, 0xf, 0xb, 8, 0x11, 7, 3, 0x23 },
    { 0x13, 0x10, 0xb, 6, 0x11, 7, 2, 0x25 },
    { 0x13, 2, 0xd, 0xa, 0x12, 0xd, 4, 0xbe },
    { 0x13, 2, 0xd, 0xa, 0x12, 0xd, 3, 0xbf },
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 3, 0x24 },
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 4, 0x20 },
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 4, 0x1f },
    { 0x13, 2, 0xd, 0xa, 0x11, 7, 4, 0x21 },
};

/* 0x0202A56C prepares what every part of the game needs: new save data, cursor places, windows, play time. NitroMain calls it. */
void Game_InitData(void)
{
    SaveData_Init(&gSaveData);
    Cursor_ClearSpots();
    Window_Init(0, 1);
    Text_InitNothing();
    PlayTime_StartTask();
    MapDrag_Init();
    BattleSetup_Init();
}

/* 0x0202A5A0 the number that the text code 0xffe7 inserts as twelve digits. Guess: a sample for testing. */
unsigned long long Text_GetSampleNumber(void)
{
    return 112233445566ULL;
}

/* 0x0202A5B0 empties the overlay slots and loads the four overlays the game starts with. */
void Overlay_LoadFirst(void)
{
    sOverlaySlot1 = OVERLAY_NONE;
    sOverlaySlot3 = OVERLAY_NONE;
    sOverlaySlot2 = OVERLAY_NONE;
    sOverlaySlot5 = OVERLAY_NONE;
    Overlay_Load(OVERLAY_MAP);
    Overlay_Load(OVERLAY_OV04_ALIAS);
    Overlay_Load(OVERLAY_OV06);
    Overlay_Load(OVERLAY_OV17);
}

/* 0x0202A5F4 true while the overlay of the maps is loaded; many functions count the used heap only then. */
s32 Overlay_IsMapLoaded(void)
{
    return sOverlaySlot1 == OVERLAY_MAP;
}

/* 0x0202A610 loads an overlay (OVERLAY_...) into the slot of its group and unloads the one that was there. Nothing if it is there
 * already. */
void Overlay_Load(s32 index)
{
    s32 loaded;

    switch (index) {
    case OVERLAY_MAP:
    case OVERLAY_OV01:
        loaded = sOverlaySlot1;
        if (loaded == index) {
            return;
        }
        if (loaded != OVERLAY_NONE) {
            FS_UnloadOverlay(0, gOverlayNumbers[loaded]);
        }
        FS_LoadOverlay(0, gOverlayNumbers[index]);
        sOverlaySlot1 = index;
        if (index == OVERLAY_MAP) {
            MapSprite_Init();
        }
        return;
    case OVERLAY_BATTLE:
    case OVERLAY_WIRELESS:
    case OVERLAY_OV04_ALIAS:
        loaded = sOverlaySlot3;
        if (index == OVERLAY_OV04_ALIAS) {
            index = OVERLAY_OV04;
        }
        if (loaded == index) {
            return;
        }
        if (loaded != OVERLAY_NONE) {
            FS_UnloadOverlay(0, gOverlayNumbers[loaded]);
        }
        FS_LoadOverlay(0, gOverlayNumbers[index]);
        sOverlaySlot3 = index;
        return;
    case OVERLAY_OV06:
    case OVERLAY_OV07:
    case OVERLAY_OV08:
    case OVERLAY_SHOP:
        loaded = sOverlaySlot2;
        if (loaded == index) {
            return;
        }
        if (loaded != OVERLAY_NONE) {
            FS_UnloadOverlay(0, gOverlayNumbers[loaded]);
        }
        FS_LoadOverlay(0, gOverlayNumbers[index]);
        sOverlaySlot2 = index;
        return;
    case OVERLAY_OV10:
    case OVERLAY_OV11:
    case OVERLAY_OV12:
    case OVERLAY_OV13:
    case OVERLAY_OV14:
    case OVERLAY_OV17:
    case OVERLAY_OV16:
    case OVERLAY_OV15:
        loaded = sOverlaySlot5;
        if (loaded == index) {
            return;
        }
        if (loaded != OVERLAY_NONE) {
            FS_UnloadOverlay(0, gOverlayNumbers[loaded]);
        }
        FS_LoadOverlay(0, gOverlayNumbers[index]);
        sOverlaySlot5 = index;
        return;
    }
}

/* 0x0202A7A0 frees all places of all cursors. */
void Cursor_ClearSpots(void)
{
    s32 i;

    for (i = 0; i < MAX_SPOTS; i++) {
        sCursorSpots[i].flags = 0;
    }
}

/* 0x0202A7C4 makes a cursor without places, which Cursor_AddRect and its sisters give it. flags: CURSOR_..., start: the place it
 * stands on first, onStep: a CursorFn that is called in every frame, or 0. Answers the task's id, by which all others know it. */
s32 Cursor_Create(s16 flags, s32 start, void *onStep)
{
    CursorTask *task;
    s32 i;

    task = Task_Create(Cursor_Task, 0x11b);
    task->state = CURSOR_WAITING_RELEASE;
    task->wait = 0;
    task->flags = flags;
    task->count = 0;
    task->result = -1;
    task->cursor = start;
    task->repeat = 0;
    task->onStep = onStep;
    for (i = 0; i < MAX_SPOTS; i++) {
        task->spots[i] = NO_SPOT;
    }
    for (i = 0; i < 8; i++) {
        task->userData[i] = 0;
    }
    task->userWord = 0;
    Touch_Reset();
    return Task_GetId(task);
}

/* 0x0202A85C the task of a cursor: waits until no key and no pen is down, then takes the rectangles again, calls onStep and looks
 * at pen and keys in every frame. */
void Cursor_Task(void)
{
    CursorTask *task;
    CursorFn onStep;

    task = Task_GetCurrent();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    if ((task->flags & CURSOR_PAUSED) != 0) {
        return;
    }
    switch (task->state) {
    case CURSOR_WAITING_RELEASE:
        if (Keys_Pressed() != 0 || Touch_IsPressed() != 0) {
            return;
        }
        task->state = CURSOR_RUNNING;
        /* fall through */
    case CURSOR_RUNNING:
        Cursor_UpdateSpots(task);
        onStep = task->onStep;
        if (onStep != 0) {
            onStep(task->result, task->cursor, task);
        }
        Cursor_Update(task);
        break;
    }
}

/* 0x0202A8F0 looks which place lies under the pen and puts the cursor there; without the pen the keys move it. A sprite is hit only
 * on one of its parts, not anywhere in the rectangle around it. */
void Cursor_Update(CursorTask *task)
{
    s32 i;
    s16 found;
    s32 mainOnTop;
    s32 penX;
    s32 penY;
    u32 spotIndex;
    CursorSpot *spot;
    Sprite *sprite;
    Cell *cell;
    s32 part;
    u16 flags;

    mainOnTop = (reg_GX_POWCNT & POWCNT_MAIN_ON_TOP) >> 15;
    found = -1;
    if (Touch_IsHeld() != 0) {
        penX = Touch_GetX();
        penY = Touch_GetY();
        for (i = 0; i < MAX_SPOTS; i++) {
            spotIndex = task->spots[i];
            if (spotIndex == NO_SPOT) {
                continue;
            }
            spot = &sCursorSpots[spotIndex];
            flags = spot->flags;
            if ((flags & SPOT_DISABLED) != 0) {
                continue;
            }
            if ((flags & SPOT_RECT) != 0) {
                if (penX >= spot->x && penY >= spot->y && penX < spot->x + spot->w && penY < spot->y + spot->h) {
                    found = i;
                    break;
                }
            } else if ((flags & SPOT_SPRITE) != 0) {
                if (mainOnTop == 1) {
                    sprite = Sprite_GetSub(spot->id);
                } else {
                    sprite = Sprite_GetMain(spot->id);
                }
                cell = sprite->anim->cell;
                for (part = 0; part < cell->count; part++) {
                    u16 attr0;
                    u16 attr1;
                    s32 x;
                    s32 y;
                    s32 left;
                    s32 top;
                    s32 shape;
                    s32 size;
                    s32 w;
                    s32 h;

                    attr0 = cell->parts[part].attr0;
                    attr1 = cell->parts[part].attr1;
                    y = attr0 & ATTR0_Y;
                    if (y & 0xff80) {
                        y |= ~0x7f;
                    }
                    x = attr1 & ATTR1_X;
                    top = y + sprite->y;
                    if (x & 0xff00) {
                        x |= ~0xff;
                    }
                    left = x + sprite->x;
                    shape = attr0 >> ATTR_SHAPE;
                    size = attr1 >> ATTR_SHAPE;
                    w = gSpriteWidths[shape][size];
                    h = gSpriteHeights[shape][size];
                    if (penX >= left && penY >= top && penX < left + w && penY < top + h) {
                        found = i;
                    }
                }
            } else if ((flags & 4) == 0 && (flags & SPOT_CHARACTER) != 0) {
                if (penX >= spot->x && penY >= spot->y && penX < spot->x + spot->w && penY < spot->y + spot->h) {
                    found = i;
                    break;
                }
            }
            if (found != -1) {
                break;
            }
        }
        if (task->result != found) {
            if (found != -1 && found != task->cursor && (task->flags & CURSOR_SILENT) == 0
                && (sCursorSpots[(s16)task->spots[found]].flags & SPOT_PEN_ONLY) == 0) {
                Sound_PlayEffect(SOUND_CURSOR);
            }
        } else {
            task->repeat++;
        }
        task->result = found;
        if (found == -1) {
            return;
        }
        if ((sCursorSpots[(s16)task->spots[found]].flags & SPOT_PEN_ONLY) != 0) {
            return;
        }
        task->cursor = found;
    } else {
        task->result = -1;
        task->repeat = 0;
        Cursor_MoveByKeys(task);
    }
}

/* 0x0202AC48 takes the rectangles of the sprites and characters again, because they may have moved. */
void Cursor_UpdateSpots(CursorTask *task)
{
    Rect16 box;
    s32 i;
    CursorSpot *spot;
    s32 mainOnTop;

    mainOnTop = (reg_GX_POWCNT & POWCNT_MAIN_ON_TOP) >> 15;

    for (i = 0; i < MAX_SPOTS; i++) {
        s32 id = task->spots[i];

        if (id == NO_SPOT) {
            continue;
        }
        spot = &sCursorSpots[id];
        if (spot->flags & SPOT_SPRITE) {
            if (mainOnTop == 1) {
                box = Sprite_GetBoxSub(spot->id);
            } else {
                box = Sprite_GetBoxMain(spot->id);
            }
            spot->x = box.x;
            spot->y = box.y;
            spot->w = box.w;
            spot->h = box.h;
        } else if (spot->flags & SPOT_CHARACTER) {
            if (mainOnTop == 1) {
                box = Character_GetBoxSub(spot->id);
            } else {
                box = Character_GetBoxMain(spot->id);
            }
            spot->x = box.x;
            spot->y = box.y;
            spot->w = box.w;
            spot->h = box.h;
        }
    }
}

/* 0x0202AD38 moves the cursor to the nearest place in the direction of the key. If there is none and wrapping is allowed, to the
 * farthest place in the other direction. */
void Cursor_MoveByKeys(CursorTask *task)
{
    NearSpot list[MAX_SPOTS];
    SpotPoints *points;
    s32 cx;
    s32 cy;
    s32 count;
    s16 best = -1;
    s32 i;
    s32 limit;          /* nearest so far, then farthest so far when wrapping round */

    points = Cursor_GetPoints(task);
    count = points->count;
    if (count == 0) {
        task->cursor = 0;
        task->result = -1;
        return;
    }
    cx = points->xy[task->cursor * 2];
    cy = points->xy[task->cursor * 2 + 1];
    for (i = 0; i < count; i++) {
        if (points->xy[i * 2] == -1) {
            list[i].valid = 0;
        } else {
            list[i].dx = points->xy[i * 2] - cx;
            list[i].dy = points->xy[i * 2 + 1] - cy;
            list[i].distance = list[i].dx * list[i].dx + list[i].dy * list[i].dy;
            list[i].valid = 1;
        }
    }

    if (Keys_Repeated() & KEY_RIGHT) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dx > 0 && (!(task->flags & CURSOR_SAME_ROW) || cy == points->xy[i * 2 + 1])
                && list[i].distance < limit) {
                limit = list[i].distance;
                best = i;
            }
        }
        if (best == -1 && !(task->flags & (CURSOR_NO_WRAP | CURSOR_NO_WRAP_X))) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dx < 0 && (!(task->flags & CURSOR_SAME_ROW) || cy == points->xy[i * 2 + 1])
                    && list[i].distance > limit) {
                    limit = list[i].distance;
                    best = i;
                }
            }
        }
    } else if (Keys_Repeated() & KEY_LEFT) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dx < 0 && (!(task->flags & CURSOR_SAME_ROW) || cy == points->xy[i * 2 + 1])
                && list[i].distance < limit) {
                limit = list[i].distance;
                best = i;
            }
        }
        if (best == -1 && !(task->flags & (CURSOR_NO_WRAP | CURSOR_NO_WRAP_X))) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dx > 0 && (!(task->flags & CURSOR_SAME_ROW) || cy == points->xy[i * 2 + 1])
                    && list[i].distance > limit) {
                    limit = list[i].distance;
                    best = i;
                }
            }
        }
    } else if (Keys_Repeated() & KEY_DOWN) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dy > 0) {
                s32 off = cx - points->xy[i * 2];

                if ((!(task->flags & CURSOR_SAME_COLUMN) || off == 0) && list[i].distance < limit) {
                    limit = list[i].distance;
                    best = i;
                }
            }
        }
        if (best == -1 && !(task->flags & (CURSOR_NO_WRAP | CURSOR_NO_WRAP_Y))) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dy < 0) {
                    s32 off = points->xy[i * 2] - cx;

                    if ((!(task->flags & CURSOR_SAME_COLUMN) || off == 0) && list[i].distance > limit) {
                        limit = list[i].distance;
                        best = i;
                    }
                }
            }
        }
    } else if (Keys_Repeated() & KEY_UP) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dy < 0) {
                s32 off = points->xy[i * 2] - cx;

                if ((!(task->flags & CURSOR_SAME_COLUMN) || off == 0) && list[i].distance < limit) {
                    limit = list[i].distance;
                    best = i;
                }
            }
        }
        if (best == -1 && !(task->flags & (CURSOR_NO_WRAP | CURSOR_NO_WRAP_Y))) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dy > 0) {
                    s32 off = cx - points->xy[i * 2];

                    if ((!(task->flags & CURSOR_SAME_COLUMN) || off == 0) && list[i].distance > limit) {
                        limit = list[i].distance;
                        best = i;
                    }
                }
            }
        }
    }

    if (best == -1) {
        return;
    }
    if (task->cursor != best && !(task->flags & CURSOR_SILENT)) {
        Sound_PlayEffect(SOUND_CURSOR);
    }
    task->cursor = best;
    task->result = best;
}

/* 0x0202B2A4 the point of every place by which the keys compare: the upper left corner, the middle with CURSOR_USE_MIDDLES, or the
 * feet of a character. Places the keys skip get -1. The list lives for this frame only. */
SpotPoints *Cursor_GetPoints(CursorTask *task)
{
    SpotPoints *points;
    s32 k;
    s32 i;
    CursorSpot *spot;
    MapCharacter *character;
    s16 scrollX[2];     /* [1] = pixels */
    s16 scrollY[2];

    points = Video_AllocForFrame(0x81);
    i = 0;
    points->count = 0;
    k = i;
    for (; i < MAX_SPOTS && task->spots[i] != NO_SPOT; i++) {
        points->xy[k] = -1;
        points->xy[k + 1] = -1;
        spot = &sCursorSpots[(s16)task->spots[i]];
        if (spot->flags != 0 && (spot->flags & (SPOT_DISABLED | SPOT_PEN_ONLY)) == 0) {
            points->count = i + 1;
            if ((spot->flags & SPOT_CHARACTER) != 0 && (spot->flags & SPOT_AT_FEET) != 0) {
                if (((reg_GX_POWCNT & POWCNT_MAIN_ON_TOP) >> 15) == 1) {
                    character = Character_GetSub(spot->id);
                } else {
                    character = Character_GetMain(spot->id);
                }
                Map_GetScrollSub(scrollX, scrollY, 0, 0);
                points->xy[k] = character->x - scrollX[1];
                points->xy[k + 1] = character->y - scrollY[1];
            } else {
                points->xy[k] = spot->x;
                points->xy[k + 1] = spot->y;
                if ((task->flags & CURSOR_USE_MIDDLES) != 0) {
                    points->xy[k] += spot->w / 2;
                    points->xy[k + 1] += spot->h / 2;
                }
            }
        }
        k += 2;
    }
    return points;
}

/* 0x0202B404 frees the places of a cursor and ends its task. */
void Cursor_End(s32 id)
{
    s32 i;

    for (i = 0; i < MAX_SPOTS; i++) {
        Cursor_RemoveSpot((s16)i, id);
    }
    Task_EndById(id);
}

/* 0x0202B438 */
Rect16 Sprite_GetBoxMain(s32 id)
{
    return Sprite_GetBox(Sprite_GetMain(id));
}

/* 0x0202B484 */
Rect16 Sprite_GetBoxSub(s32 id)
{
    return Sprite_GetBox(Sprite_GetSub(id));
}

/* 0x0202B4D0 the rectangle around all parts of a sprite on the screen. */
Rect16 Sprite_GetBox(Sprite *sprite)
{
    Rect16 box;
    Cell *cell;
    s32 minx;
    s32 i;
    s32 miny;
    s32 maxx;
    s32 maxy;

    cell = sprite->cells[1];
    minx = 9999;
    miny = 9999;
    maxx = 0;
    maxy = 0;
    for (i = 0; i < cell->count; i++) {
        s32 attr0;
        s32 attr1;
        long x;         /* first inside the picture, then on the screen */
        long y;
        s32 shape;
        s32 size;
        s32 w;
        s32 h;

        attr0 = cell->parts[i].attr0;
        attr1 = cell->parts[i].attr1;
        y = attr0 & ATTR0_Y;
        if (y & 0xff80) {
            y |= ~0x7f;
        }
        y += sprite->y;
        x = attr1 & ATTR1_X;
        if (x & 0xff00) {
            x |= ~0xff;
        }
        x += sprite->x;
        shape = attr0 >> ATTR_SHAPE;
        size = attr1 >> ATTR_SHAPE;
        w = gSpriteWidths[shape][size];
        h = gSpriteHeights[shape][size];
        if (x < minx) {
            minx = x;
        }
        if (y < miny) {
            miny = y;
        }
        if (x + w > minx + maxx) {
            maxx = x + w;
        }
        if (y + h > miny + maxy) {
            maxy = y + h;
        }
    }
    box.x = minx;
    box.y = miny;
    box.w = maxx - minx;
    box.h = maxy - miny;
    return box;
}

/* 0x0202B618 the rectangle of a map character on the screen, 64 pixels high if it has no height; without the character a small one
 * in the middle of the screen. */
Rect16 Character_GetBoxMain(s32 id)
{
    Rect16 box;
    FixedPlace scrollX;
    FixedPlace scrollY;
    MapCharacter *character;

    character = Character_GetMain(id);
    if (character == 0) {
        box.x = SCREEN_WIDTH / 2 - 8;
        box.y = SCREEN_HEIGHT / 2 - 8;
        box.w = 16;
        box.h = 16;
    } else {
        Map_GetScrollMain(&scrollX, &scrollY, 0, 0);
        box.w = character->shape->halfWidth * 2;
        box.h = character->shape->height;
        if (box.h < 1) {
            box.h = 64;
        }
        box.x = (character->x - scrollX.pixels) - box.w / 2;
        box.y = (character->y - scrollY.pixels) - box.h;
    }
    return box;
}

/* 0x0202B6E8 the same for the sub screen. */
Rect16 Character_GetBoxSub(s32 id)
{
    Rect16 box;
    FixedPlace scrollX;
    FixedPlace scrollY;
    MapCharacter *character;

    character = Character_GetSub(id);
    if (character == 0) {
        box.x = SCREEN_WIDTH / 2 - 8;
        box.y = SCREEN_HEIGHT / 2 - 8;
        box.w = 16;
        box.h = 16;
    } else {
        Map_GetScrollSub(&scrollX, &scrollY, 0, 0);
        box.w = character->shape->halfWidth * 2;
        box.h = character->shape->height;
        if (box.h < 1) {
            box.h = 64;
        }
        box.x = (character->x - scrollX.pixels) - box.w / 2;
        box.y = (character->y - scrollY.pixels) - box.h;
    }
    return box;
}

/* 0x0202B7B8 stops a cursor until Cursor_Resume. */
void Cursor_Pause(s32 id)
{
    CursorTask *task = Task_GetById(id);

    if (task != 0) {
        task->flags |= CURSOR_PAUSED;
    }
}

/* 0x0202B7D4 lets a cursor go on after one frame. */
void Cursor_Resume(s32 id)
{
    CursorTask *task = Task_GetById(id);

    if (task == NULL) {
        return;
    }
    task->wait = 1;
    task->flags &= ~CURSOR_PAUSED;
}

/* 0x0202B7FC puts a cursor on one of its places. */
void Cursor_Select(s32 place, s32 id)
{
    CursorTask *task;

    task = Task_GetById(id);
    if (task == NULL) {
        return;
    }
    task->result = (s16)place;
    task->cursor = (s16)place;
}

/* 0x0202B828 1 if the pen tapped one of the places; the tap is used up then. */
s32 Cursor_TakeTap(s32 id)
{
    CursorTask *task;
    s32 tapped;

    task = Task_GetById(id);
    tapped = 0;
    if (task != 0 && Touch_IsTapped() == 1 && task->result != -1) {
        Touch_Reset();
        tapped = 1;
    }
    return tapped;
}

/* 0x0202B868 the same without using the tap up. */
s32 Cursor_IsTapped(s32 id)
{
    CursorTask *task;
    s32 tapped;

    task = Task_GetById(id);
    tapped = 0;
    if (task != 0 && Touch_IsTapped() == 1 && task->result != -1) {
        tapped = 1;
    }
    return tapped;
}

/* 0x0202B8A0 */
s32 Cursor_GetChoiceById(s32 id)
{
    return Cursor_GetChoice(Task_GetById(id));
}

/* 0x0202B8B0 the place that was chosen in this frame, by A or by a tap, else -1. */
s32 Cursor_GetChoice(void *cursor)
{
    CursorTask *task = cursor;
    s32 choice = -1;

    if (task != 0) {
        if (Keys_Pressed() & KEY_A) {
            choice = task->cursor;
        } else if (Touch_IsTapped() == 1 && task->result != -1) {
            Touch_Reset();
            choice = task->result;
        }
    }
    return choice;
}

/* 0x0202B8FC the CursorSpot of a place, 0 if there is none. */
void *Cursor_GetSpot(s32 place, s32 id)
{
    CursorTask *task;
    u32 spot;

    task = Task_GetById(id);
    if (task == 0) {
        return 0;
    }
    spot = task->spots[place];
    if (spot == NO_SPOT) {
        return 0;
    }
    return &sCursorSpots[spot];
}

/* 0x0202B93C gives a cursor a place with a fixed rectangle in pixels. flags: SPOT_... Answers the number of the place. */
s32 Cursor_AddRect(s32 x, s32 y, s32 w, s32 h, u16 flags, s32 id)
{
    CursorTask *task;
    s32 i;
    s32 place;

    task = Task_GetById(id);
    if (task == 0) {
        return 0;
    }
    i = 0;
    while (i < MAX_SPOTS && sCursorSpots[i].flags != 0) {
        i++;
    }
    for (place = 0; place < MAX_SPOTS; place++) {
        if (task->spots[place] == NO_SPOT) {
            task->spots[place] = i;
            sCursorSpots[i].flags = flags | SPOT_RECT;
            sCursorSpots[i].x = x;
            sCursorSpots[i].y = y;
            sCursorSpots[i].w = w;
            sCursorSpots[i].h = h;
            task->count++;
            break;
        }
    }
    return place;
}

/* 0x0202BA14 the same for a sprite, whose rectangle follows it. Stops the game if all 32 places are in use. */
s32 Cursor_AddSprite(s16 spriteId, u16 flags, s32 id)
{
    s32 mainOnTop;
    s32 i;
    s32 place;
    CursorTask *task;
    CursorSpot *spot;
    Rect16 box;

    mainOnTop = (s32)(reg_GX_POWCNT & POWCNT_MAIN_ON_TOP) >> 15;
    task = Task_GetById(id);
    if (task == 0) {
        return 0;
    }
    for (i = 0, spot = sCursorSpots; i < MAX_SPOTS && spot->flags != 0; i++) {
        spot++;
    }
    if (i == MAX_SPOTS) {
        OS_Terminate();
    }
    for (place = 0; place < MAX_SPOTS; place++) {
        if (task->spots[place] == NO_SPOT) {
            task->spots[place] = i;
            sCursorSpots[i].flags = flags | SPOT_SPRITE;
            sCursorSpots[i].id = spriteId;
            if (mainOnTop == 1) {
                box = Sprite_GetBoxSub(spriteId);
            } else {
                box = Sprite_GetBoxMain(spriteId);
            }
            sCursorSpots[i].x = box.x;
            sCursorSpots[i].y = box.y;
            sCursorSpots[i].w = box.w;
            sCursorSpots[i].h = box.h;
            task->count++;
            break;
        }
    }
    return place;
}

/* 0x0202BB44 the same for a map character; its rectangle is taken in the next step. */
s32 Cursor_AddCharacter(s16 characterId, s32 flags, s32 id)
{
    CursorTask *task = Task_GetById(id);
    s32 i;
    s32 place;
    CursorSpot *spot;

    if (task == 0) {
        return 0;
    }
    for (i = 0, spot = sCursorSpots; i < MAX_SPOTS && spot->flags != 0; i++) {
        spot++;
    }
    for (place = 0; place < MAX_SPOTS; place++) {
        if (task->spots[place] == NO_SPOT) {
            task->spots[place] = i;
            sCursorSpots[i].flags = flags | SPOT_CHARACTER;
            sCursorSpots[i].id = characterId;
            task->count++;
            break;
        }
    }
    return place;
}

/* 0x0202BBEC takes one place from a cursor, or all with -1. The others keep their numbers. Answers how many are left. */
s32 Cursor_RemoveSpot(s32 place, s32 id)
{
    CursorTask *task = Task_GetById(id);
    s32 i;

    if (task == 0) {
        return 0;
    }
    if (place == -1) {
        for (i = 0; i < MAX_SPOTS; i++) {
            u8 spot = task->spots[i];

            if (spot == NO_SPOT) {
                continue;
            }
            sCursorSpots[spot].flags = 0;
            task->spots[i] = NO_SPOT;
            task->count--;
        }
    } else {
        u8 spot = task->spots[place];

        if (spot != NO_SPOT) {
            sCursorSpots[spot].flags = 0;
            task->spots[place] = NO_SPOT;
            task->count--;
        }
    }
    return task->count;
}

/* 0x0202BCA4 neither pen nor keys reach the place until Cursor_EnableSpot. */
void Cursor_DisableSpot(s32 place, s32 id)
{
    CursorTask *task = Task_GetById(id);
    u32 spot;

    if (task == NULL) {
        return;
    }
    spot = task->spots[place];
    if (spot != NO_SPOT) {
        sCursorSpots[spot].flags |= SPOT_DISABLED;
    }
}

/* 0x0202BCE8 */
void Cursor_EnableSpot(s32 place, s32 id)
{
    CursorTask *task = Task_GetById(id);
    u32 spot;

    if (task == NULL) {
        return;
    }
    spot = task->spots[place];
    if (spot != NO_SPOT) {
        sCursorSpots[spot].flags &= ~SPOT_DISABLED;
    }
}

/* 0x0202BD2C sets a bit in a row of halfwords. */
void Bits_Set(s32 bit, void *bits)
{
    u16 *words = bits;

    words[bit / 16] |= gBitMasks[bit % 16];
}

/* 0x0202BD68 */
void Bits_Clear(s32 bit, void *bits)
{
    u16 *words = bits;

    words[bit / 16] &= (gBitMasks[bit % 16] ^ -1);  /* ^ -1 and not ~: the ROM takes the -1 from memory */
}

/* 0x0202BDAC */
s32 Bits_Test(s32 bit, void *bits)
{
    u16 *words = bits;
    u16 word;
    u16 mask;

    word = words[bit / 16];
    mask = gBitMasks[bit % 16];
    return (word & mask) != 0;
}

/* 0x0202BDEC prepares a way in a number of steps. points: x and y of the start, of the control point and of the end. It is a quadratic
 * Bezier curve: the control point only pulls it, after half the steps the place is (start + 2 * control + end) / 4. */
void Curve_Start(s16 steps, s16 *points, Curve *curve)
{
    s32 controlX = points[2];
    s32 controlY = points[3];
    s32 endX = points[4];
    s32 startX = points[0];
    s32 startY = points[1];
    s32 endY = points[5];
    s32 startY12;       /* in 4096ths */
    s32 controlX12;
    s32 controlY12;
    s32 square = steps * steps;

    curve->x = startX;
    curve->y = points[1];
    curve->endX = points[4];
    curve->endY = points[5];
    controlX12 = controlX << 12;
    curve->startX = startX << 12;
    startY12 = startY << 12;
    controlY12 = controlY << 12;
    curve->accelX = (-2 * controlX12 + (startX << 12) + (endX << 12)) / square;
    curve->speedX = (controlX12 - (startX << 12)) / (steps / 2) - curve->accelX;
    curve->startY = startY12;
    curve->accelY = (-2 * controlY12 + startY12 + (endY << 12)) / square;
    curve->speedY = (controlY12 - startY12) / (steps / 2) - curve->accelY;
    curve->step = 0;
    curve->steps = steps;
    Curve_Step(curve);
}

/* 0x0202BEE8 goes one step on. 0 = the end was reached before. */
s32 Curve_Step(Curve *curve)
{
    if (curve->step >= curve->steps) {
        curve->x = curve->endX;
        curve->y = curve->endY;
        return 0;
    }
    curve->speedX += curve->accelX;
    curve->x = (curve->speedX * curve->step + curve->startX) / 4096;
    curve->speedY += curve->accelY;
    curve->y = (curve->speedY * curve->step + curve->startY) / 4096;
    curve->step++;
    return 1;
}

/* 0x0202BF7C true if the pen tapped the sprite. Which engine the sprite belongs to follows from the one that draws the lower
 * screen now. */
s32 Sprite_IsTapped(u16 id)
{
    s32 mainOnTop = (reg_GX_POWCNT & POWCNT_MAIN_ON_TOP) >> 15;
    s16 x;
    s16 y;

    if (Touch_IsTapped() == 0) {
        return 0;
    }
    x = Touch_GetX();
    y = Touch_GetY();
    if (mainOnTop == 1) {
        return Sprite_ContainsSub(id, x, y);
    }
    return Sprite_ContainsMain(id, x, y);
}

/* 0x0202BFE0 the same, again and again while the pen stays down. */
s32 Sprite_IsTouchRepeated(u16 id)
{
    s32 mainOnTop = (reg_GX_POWCNT & POWCNT_MAIN_ON_TOP) >> 15;
    s16 x;
    s16 y;

    if (Touch_IsRepeated() == 0) {
        return 0;
    }
    x = Touch_GetX();
    y = Touch_GetY();
    if (mainOnTop == 1) {
        return Sprite_ContainsSub(id, x, y);
    }
    return Sprite_ContainsMain(id, x, y);
}

/* 0x0202C044 */
s32 Sprite_ContainsMain(u16 id, s16 x, s16 y)
{
    return Sprite_Contains(Sprite_GetMain(id), x, y);
}

/* 0x0202C064 */
s32 Sprite_ContainsSub(u16 id, s16 x, s16 y)
{
    return Sprite_Contains(Sprite_GetSub(id), x, y);
}

/* 0x0202C084 true if the point lies on one of the parts of the sprite's picture. */
s32 Sprite_Contains(Sprite *sprite, s32 px, s32 py)
{
    SpritePart *part;
    Cell *cell;
    u16 attr0;
    long x;             /* first inside the picture, then on the screen */
    long y;
    u16 attr1;
    s32 shape;
    s32 size;
    u16 width;
    u16 height;
    s32 i;

    if (sprite == NULL) {
        return 0;
    }
    cell = sprite->anim->cell;
    for (i = 0; i < cell->count; i++) {
        part = &cell->parts[i];
        attr0 = part->attr0;
        attr1 = part->attr1;
        y = attr0 & ATTR0_Y;
        if (y & 0xff80) {
            y |= ~0x7f;
        }
        y += sprite->y;
        x = attr1 & ATTR1_X;
        if (x & 0xff00) {
            x |= ~0xff;
        }
        x += sprite->x;
        shape = attr0 >> ATTR_SHAPE;
        size = attr1 >> ATTR_SHAPE;
        width = gSpriteWidths[shape][size];
        height = gSpriteHeights[shape][size];
        if (px >= x && py >= y && px < x + width && py < y + height) {
            break;
        }
    }
    return i != cell->count;
}

/* ---- the box with a text and two answers; it is panel 1 of 0x020537C8, so only one is open at a time ---- */

/* 0x0202C174 opens the box with a text of gSystemTexts and one answer. */
void Dialog_OpenSystemQuestion(s32 textId, s32 paletteSlot, s32 spritePriority, u32 flags)
{
    Dialog_OpenSystemText(textId, 0, 0, paletteSlot, spritePriority, (u16)(flags | DIALOG_ONE_ANSWER));
}

/* 0x0202C1A8 opens the box with a text of gSystemTexts. */
void Dialog_OpenSystemText(s32 textId, s32 choice, s32 unused, s32 paletteSlot, s32 spritePriority, u16 flags)
{
    Dialog_Open(Dialog_GetSystemText(textId), (s16)choice, (s8)paletteSlot, (s8)spritePriority, flags);
}

/* 0x0202C1EC opens the box: choice is the answer the cursor starts on, flags are DIALOG_... If the box is open already, it only
 * gets the new text. */
void Dialog_Open(u16 *text, s16 choice, s8 paletteSlot, s8 spritePriority, u16 flags)
{
    DialogTask *dialog;

    if (Menu_IsOpen(MENU_DIALOG) != 0) {
        Dialog_SetText(text, choice, flags);
        return;
    }
    dialog = Task_Create(Dialog_Task, 0x10b);
    dialog->state = DIALOG_OPENING;
    dialog->wait = 0;
    dialog->unusedA = 0xffff;
    dialog->unusedB = 0xffff;
    dialog->text = text;
    dialog->choice = choice;
    dialog->paletteSlot = paletteSlot;
    dialog->spritePriority = spritePriority;
    dialog->flags = flags;
    dialog->answer = -1;
    dialog->cursorId = NO_CURSOR;
    sDialogTaskId = Task_GetId(dialog);
    Menu_SetOpen(MENU_DIALOG);
}

/* 0x0202C294 the task of the box: slides the window in, makes the cursor or the arrow, waits for the answer. It stays open until
 * Dialog_Close, only a notice slides out by itself. */
void Dialog_Task(void)
{
    DialogTask *dialog = Task_GetCurrent();
    u32 keys = Keys_Pressed();

    if (dialog->wait > 0) {
        dialog->wait--;
        return;
    }

    switch (dialog->state) {
    case DIALOG_OPENING: {
        WindowDesc desc;
        s8 palette;

        if (dialog->flags & DIALOG_FULL_WIDTH) {
            dialog->x = 0;
            dialog->y = 0;
            dialog->answersX = 3;
            dialog->answersY = 19;
            dialog->answersW = DIALOG_FRAME_W;
            dialog->answersH = DIALOG_FRAME_H;
            dialog->textX = 1;
            dialog->textY = 1;
            dialog->textW = 30;
            dialog->textH = 16;
            dialog->arrowX = 30;
            dialog->arrowY = 17;
            desc.graphicX = 32;
            desc.graphicY = 1;
            desc.width = SCREEN_TILES_X;
            desc.height = SCREEN_TILES_Y;
            desc.textTiles = 480;
        } else {
            if (dialog->flags & DIALOG_UPPER) {
                dialog->x = 3;
                dialog->y = 3;
            } else if (dialog->flags & DIALOG_PASSING_NOTE) {
                dialog->x = 3;
                dialog->y = 7;
            } else {
                dialog->x = 3;
                dialog->y = 5;
            }
            dialog->answersX = 0;
            dialog->answersY = 11;
            dialog->answersW = DIALOG_FRAME_W;
            dialog->answersH = DIALOG_FRAME_H;
            if (dialog->flags & DIALOG_WIDE_TEXT) {
                dialog->textX = 1;
                dialog->textY = 2;
                dialog->textW = 24;
                dialog->textH = 6;
                desc.textTiles = 206;
            } else {
                dialog->textX = 3;
                dialog->textY = 2;
                dialog->textW = 20;
                dialog->textH = 6;
                desc.textTiles = 134;
            }
            dialog->arrowX = 23;
            dialog->arrowY = 8;
            desc.graphicX = 1;
            desc.graphicY = 0;
            desc.width = 26;
            desc.height = 16;
        }
        if (dialog->flags & DIALOG_PALETTE_LOADED) {
            palette = -dialog->paletteSlot;
        } else {
            palette = dialog->paletteSlot;
        }
        if (dialog->flags & DIALOG_MAIN) {
            dialog->graphic = WindowGraphic_LoadTextLayerMain(0xa8, -1, palette);
            desc.flags = WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT;
        } else {
            dialog->graphic = WindowGraphic_LoadTextLayerSub(0xa8, -1, palette);
            desc.flags = WINDOW_SUB | WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT;
        }
        /* outside the screen: a passing note comes from the left, all others from below */
        if (dialog->flags & DIALOG_PASSING_NOTE) {
            desc.x = dialog->x - SCREEN_TILES_X;
            desc.y = dialog->y;
            desc.height = 9;
        } else {
            desc.x = dialog->x;
            desc.y = dialog->y + SCREEN_TILES_Y;
        }
        desc.graphic = dialog->graphic;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.frameTiles = NO_TILES;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        dialog->window = Window_Open(&desc);
        {
            WindowRec *window = Window_Get(dialog->window);

            if (!(dialog->flags & DIALOG_PASSING_NOTE)) {
                Window_FillText(dialog->window, dialog->answersX, dialog->answersY, dialog->answersW, dialog->answersH,
                                window->textFill);
            }
        }
        Window_DrawTextColored(dialog->window, dialog->textX, dialog->textY, dialog->textW, dialog->textH, dialog->text, 0,
                               dialog->paletteSlot, 3, 2, 0);
        Window_SlideTo(dialog->window, dialog->x, dialog->y, 4, 2);
        dialog->state++;
        break;
    }

    case DIALOG_SLIDING_IN:
        if (Window_IsMoving(dialog->window) == 0) {
            dialog->state = DIALOG_ASKING;
        }
        break;

    case DIALOG_ASKING: {
        WindowRec *window = Window_Get(dialog->window);

        Window_AddSprite(IMAGE_NEXT_ARROW, 999, 999, dialog->spritePriority, 0, 0, 0, 0, dialog->window, 0);
        if (dialog->flags & DIALOG_PASSING_NOTE) {
            dialog->wait = 120;
            dialog->blinkId = -1;
            dialog->state = DIALOG_LEAVING;
            return;
        }
        if (!(dialog->flags & DIALOG_NO_QUESTION)) {
            Rect16 frame;

            if (dialog->flags & DIALOG_ONE_ANSWER) {
                dialog->choices = 1;
                dialog->cursorId = Cursor_Create(CURSOR_NO_WRAP | CURSOR_SAME_ROW | CURSOR_SAME_COLUMN, dialog->choice,
                                                 Dialog_OnCursor);
                dialog->spot0 = Cursor_AddRect(window->x * 8 + 120, window->y * 8 + 96, 88, 32, 0, dialog->cursorId);
                frame.x = 1;
                frame.y = DIALOG_FRAMES_Y + 2 * DIALOG_FRAME_H;
                frame.w = DIALOG_FRAME_W;
                frame.h = DIALOG_FRAME_H;
                Window_DrawTextGraphic(dialog->window, dialog->graphic, frame, 0, 11);
                Window_Redraw(dialog->window);
            } else {
                dialog->choices = 2;
                dialog->cursorId = Cursor_Create(CURSOR_NO_WRAP | CURSOR_SAME_ROW | CURSOR_SAME_COLUMN, dialog->choice,
                                                 Dialog_OnCursor);
                dialog->spot0 = Cursor_AddRect((s16)((window->x + dialog->answersX) * 8),
                                               (s16)((window->y + dialog->answersY) * 8), 96, 32, 0, dialog->cursorId);
                dialog->spot1 = Cursor_AddRect((s16)((window->x + dialog->answersX) * 8 + 112),
                                               (s16)((window->y + dialog->answersY) * 8), 96, 32, 0, dialog->cursorId);
                frame.x = 1;
                frame.y = dialog->choice * DIALOG_FRAME_H + DIALOG_FRAMES_Y;
                frame.w = DIALOG_FRAME_W;
                frame.h = DIALOG_FRAME_H;
                Window_DrawTextGraphic(dialog->window, dialog->graphic, frame, dialog->answersX, dialog->answersY);
                Window_Redraw(dialog->window);
            }
            if (dialog->flags & DIALOG_MAIN) {
                dialog->blinkId = PaletteBlink_StartMain(dialog->paletteSlot * 16 + 15, 1, COLOR_WHITE, 100, 0, 2, 10000);
            } else {
                dialog->blinkId = PaletteBlink_StartSub(dialog->paletteSlot * 16 + 15, 1, COLOR_WHITE, 100, 0, 2, 10000);
            }
            dialog->state = DIALOG_WAITING_ANSWER;
        } else if (dialog->flags & DIALOG_STAY) {
            dialog->state = DIALOG_ANSWERED;
        } else {
            Window_SetSpritePosition(dialog->window, 0, (window->x + dialog->arrowX) * 8,
                                     (window->y + dialog->arrowY) * 8);
            dialog->state = DIALOG_WAITING_KEY;
            dialog->blinkId = -1;
        }
        break;
    }

    case DIALOG_WAITING_ANSWER:
        if (dialog->answer > -1) {
            dialog->state = DIALOG_ANSWERED;
        }
        break;

    case DIALOG_WAITING_KEY:
        if ((keys & (KEY_A | KEY_B)) || Touch_IsPressed() != 0) {
            Sound_PlayEffect(SOUND_CONFIRM);
            dialog->answer = 0;
            dialog->state = DIALOG_ANSWERED;
        }
        break;

    case DIALOG_ANSWERED:
        break;

    case DIALOG_LEAVING:
        Window_SlideTo(dialog->window, dialog->x + 30, dialog->y, 4, 0);
        dialog->state++;
        break;

    case DIALOG_SLIDING_OUT:
        if (Window_IsMoving(dialog->window) != 0) {
            break;
        }
        /* fall through */
    case DIALOG_CLOSING:
        Dialog_Close();
        break;
    }
}

/* 0x0202CA54 the cursor of the box calls it in every frame: keeps the answer and draws the frame around the other answer when the
 * cursor has moved. */
void Dialog_OnCursor(s32 unused, s16 choice, CursorTask *cursor)
{
    DialogTask *dialog;
    s32 answer;
    Rect16 frame;

    dialog = Task_GetById(sDialogTaskId);
    if (dialog == 0) {
        return;
    }
    Window_Get(dialog->window);
    answer = Cursor_GetChoiceById(cursor->id);
    if (answer >= 0) {
        dialog->answer = answer;
        Sound_PlayEffect(SOUND_CONFIRM);
    }
    if (dialog->choice == choice) {
        return;
    }
    dialog->choice = choice;
    frame.x = 1;
    frame.y = dialog->choice * DIALOG_FRAME_H + DIALOG_FRAMES_Y;
    frame.w = DIALOG_FRAME_W;
    frame.h = DIALOG_FRAME_H;
    Window_DrawTextGraphic(dialog->window, dialog->graphic, frame, dialog->answersX, dialog->answersY);
    Window_Redraw(dialog->window);
}

/* 0x0202CB34 closes the box with all that belongs to it. Nothing if none is open. */
void Dialog_Close(void)
{
    DialogTask *dialog;

    if (Menu_IsOpen(MENU_DIALOG) == 0) {
        return;
    }
    dialog = Task_GetById(sDialogTaskId);
    if (dialog == 0) {
        return;
    }
    if (dialog->blinkId != -1) {
        if ((dialog->flags & DIALOG_MAIN) != 0) {
            PaletteEffect_EndMain(dialog->blinkId);
        } else {
            PaletteEffect_EndSub(dialog->blinkId);
        }
    }
    if (dialog->cursorId != NO_CURSOR) {
        Cursor_End(dialog->cursorId);
    }
    Window_CloseAndClear(&dialog->window);
    WindowGraphic_Release(dialog->graphic);
    Task_End(dialog);
    Menu_SetClosed(MENU_DIALOG);
}

/* 0x0202CBC4 the chosen answer, ANSWER_WAITING or, without a box, ANSWER_CANCELLED. */
s32 Dialog_GetAnswer(void)
{
    DialogTask *dialog;

    if (Menu_IsOpen(MENU_DIALOG) != 0) {
        dialog = Task_GetById(sDialogTaskId);
        return dialog->answer;
    }
    return ANSWER_CANCELLED;
}

/* 0x0202CBF8 */
u32 Dialog_IsWindowMoving(void)
{
    DialogTask *dialog;

    if (Menu_IsOpen(MENU_DIALOG) != 0) {
        dialog = Task_GetById(sDialogTaskId);
        return Window_IsMoving(dialog->window);
    }
    return 0;
}

/* 0x0202CC2C */
void Dialog_SetSystemText(s16 textId, s32 choice, s32 flags)
{
    Dialog_SetText(Dialog_GetSystemText(textId), choice, flags);
}

/* 0x0202CC4C asks something else in the open box. choice: answer to start on, -1 = as it is. flags: DIALOG_NO_QUESTION and
 * DIALOG_STAY are taken anew, the others are added. */
void Dialog_SetText(u16 *text, s32 choice, u32 flags)
{
    DialogTask *dialog;
    WindowRec *window;
    Rect16 frame;

    if (Menu_IsOpen(MENU_DIALOG) == 0) {
        return;
    }
    dialog = Task_GetById(sDialogTaskId);
    window = Window_Get(dialog->window);
    dialog->flags &= ~(DIALOG_NO_QUESTION | DIALOG_STAY | 0x80);
    dialog->flags |= flags;
    dialog->text = text;
    dialog->answer = -1;
    if (choice > -1) {
        dialog->choice = choice;
    }
    if (dialog->cursorId != NO_CURSOR) {
        if ((dialog->flags & DIALOG_MAIN) != 0) {
            PaletteEffect_EndMain(dialog->blinkId);
            Palette_RestoreMain(dialog->paletteSlot * 16 + 15, 1);
        } else {
            PaletteEffect_EndSub(dialog->blinkId);
            Palette_RestoreSub(dialog->paletteSlot * 16 + 15, 1);
        }
        Cursor_End(dialog->cursorId);
        dialog->cursorId = NO_CURSOR;
        dialog->blinkId = -1;
        Window_FillText(dialog->window, dialog->answersX, dialog->answersY, dialog->answersW, dialog->answersH,
                        window->textFill);
    }
    Window_DrawTextColored(dialog->window, dialog->textX, dialog->textY, dialog->textW, dialog->textH, dialog->text, 0,
                           dialog->paletteSlot, 3, 2, 0);
    Window_SetSpritePosition(dialog->window, 0, 999, 999);
    if ((flags & DIALOG_NO_QUESTION) == 0) {
        dialog->choices = 2;
        dialog->cursorId = Cursor_Create(CURSOR_NO_WRAP | CURSOR_SAME_ROW | CURSOR_SAME_COLUMN, dialog->choice,
                                         Dialog_OnCursor);
        dialog->spot0 = Cursor_AddRect((window->x + dialog->answersX) * 8, (window->y + dialog->answersY) * 8, 96, 32, 0,
                                       dialog->cursorId);
        dialog->spot1 = Cursor_AddRect((window->x + dialog->answersX) * 8 + 112, (window->y + dialog->answersY) * 8, 96, 32, 0,
                                       dialog->cursorId);
        frame.x = 1;
        frame.y = dialog->choice * DIALOG_FRAME_H + DIALOG_FRAMES_Y;
        frame.w = DIALOG_FRAME_W;
        frame.h = DIALOG_FRAME_H;
        Window_DrawTextGraphic(dialog->window, dialog->graphic, frame, dialog->answersX, dialog->answersY);
        Window_Redraw(dialog->window);
        /* the arrow goes beside the screen */
        Window_SetSpritePosition(dialog->window, 0, (window->x + 23) * 8 + SCREEN_WIDTH, (window->y + 7) * 8);
        dialog->state = DIALOG_WAITING_ANSWER;
    } else if ((dialog->flags & DIALOG_STAY) != 0) {
        dialog->state = DIALOG_ANSWERED;
    } else {
        Window_SetSpritePosition(dialog->window, 0, (window->x + dialog->arrowX) * 8, (window->y + dialog->arrowY) * 8);
        dialog->state = DIALOG_WAITING_KEY;
    }
}

/* 0x0202CF5C draws the text of the open box again and a second one of seven tiles below it. */
void Dialog_Redraw(u16 *text, u16 *lowerText)
{
    DialogTask *dialog;

    if (Menu_IsOpen(MENU_DIALOG) == 0) {
        return;
    }
    dialog = Task_GetById(sDialogTaskId);
    Window_DrawTextColored(dialog->window, dialog->textX, dialog->textY, dialog->textW, dialog->textH, text, 0,
                           dialog->paletteSlot, 3, 2, 0);
    Window_DrawTextColored(dialog->window, 4, 13, 7, 2, lowerText, 120, dialog->paletteSlot + 1, 5, 2, 2);
}

/* ---- the box whose answers are texts of the caller ---- */

/* 0x0202D01C opens the box on the sub screen with two answers and no question. */
void ChoiceBox_OpenOnSub(u16 flags, u16 *answer0, u16 *answer1)
{
    ChoiceBox_Open((u16)(flags | CHOICE_SUB), 0, answer0, answer1, 0xe, 0xf, 0xf);
}

/* 0x0202D05C the same as ChoiceBox_GetAnswer. */
s32 ChoiceBox_GetResult(void)
{
    return ChoiceBox_GetAnswer();
}

/* 0x0202D068 opens the box: flags CHOICE_..., a missing question or answer is left out. The texts are copied, 0x100 letters at
 * most. Answers the id of the task, or 0 if a box is open already. */
s32 ChoiceBox_Open(u16 flags, u16 *question, u16 *answer0, u16 *answer1, s16 paletteSlot, s16 fontPalette, s16 spritePriority)
{
    ChoiceBoxTask *task;
    void *copy;
    s32 id;
    u32 used;

    if (gMessageBoxMainTaskId != 0) {
        return 0;
    }
    task = Task_Create(ChoiceBox_Task, 0x120);
    task->step = CHOICE_OPENING;
    task->wait = 0;
    task->flags = flags;
    task->question = question;
    task->answerText0 = answer0;
    task->answerText1 = answer1;
    task->paletteSlot = paletteSlot;
    task->fontPalette = fontPalette;
    task->spritePriority = spritePriority;
    if (answer0 == 0 || answer1 == 0) {
        task->flags |= CHOICE_NO_ANSWERS;
    }
    if (question == 0) {
        task->flags |= CHOICE_NO_QUESTION;
    }
    if ((task->flags & CHOICE_NO_QUESTION) == 0) {
        copy = NNS_FndAllocFromExpHeapEx(gHeap, CHOICE_TEXT_LENGTH * sizeof(u16), 4);
        if (copy != 0) {
            Heap_CountAlloc();
        }
        if (Overlay_IsMapLoaded() != 0) {
            used = Heap_GetUsedSize();
            if (used <= gHeapPeak) {
                used = gHeapPeak;
            }
            gHeapPeak = used;
        }
        task->question = copy;
        Text_Copy(question, copy);
    }
    if ((task->flags & CHOICE_NO_ANSWERS) == 0) {
        copy = NNS_FndAllocFromExpHeapEx(gHeap, CHOICE_TEXT_LENGTH * sizeof(u16), 4);
        if (copy != 0) {
            Heap_CountAlloc();
        }
        if (Overlay_IsMapLoaded() != 0) {
            used = Heap_GetUsedSize();
            if (used <= gHeapPeak) {
                used = gHeapPeak;
            }
            gHeapPeak = used;
        }
        task->answerText0 = copy;
        copy = NNS_FndAllocFromExpHeapEx(gHeap, CHOICE_TEXT_LENGTH * sizeof(u16), 4);
        if (copy != 0) {
            Heap_CountAlloc();
        }
        if (Overlay_IsMapLoaded() != 0) {
            used = Heap_GetUsedSize();
            if (used <= gHeapPeak) {
                used = gHeapPeak;
            }
            gHeapPeak = used;
        }
        task->answerText1 = copy;
        Text_Copy(answer0, task->answerText0);
        Text_Copy(answer1, task->answerText1);
    }
    sChoiceBoxAnswer = 0;
    id = Task_GetId(task);
    gMessageBoxMainTaskId = id;
    return id;
}

/* 0x0202D24C the task of the box: opens the windows, blends them in, waits for the answer, lets the chosen one blink for 30 frames,
 * blends out and frees everything. Blending is left out if the map uses it for its own layers. */
void ChoiceBox_Task(void)
{
    /* 0x02100A78 question, chosen answer, other answer */
    WindowDesc tab[3] = {
        { WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT, 0, 2, 1, 0, { 0, 0, 0 }, 0, 0, 28, 8, 0, 0, 312, NO_TILES, NO_TILES, 0, 0 },
        { WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT, 0, 3, 10, 0, { 0, 0, 0 }, 0, 10, 26, 6, 0, 0, 192, NO_TILES, NO_TILES, 0, 0 },
        { WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT, 0, 3, 16, 0, { 0, 0, 0 }, 0, 18, 26, 6, 0, 0, 192, NO_TILES, NO_TILES, 0, 0 },
    };
    WindowDesc questionDesc;
    WindowDesc answerDesc0;
    WindowDesc answerDesc1;
    ChoiceBoxTask *task;
    WindowRec *window;
    MapConfig *map;
    s32 i;
    u16 *text;
    s32 screen;
    s32 x;
    s32 y;

    task = Task_GetCurrent();
    if (task->wait != 0) {
        task->wait--;
        return;
    }

    switch (task->step) {
    case CHOICE_OPENING:
        map = gMapConfigSub;
        if (map != 0 && (map->layers[0].blend | map->layers[1].blend | map->layers[2].blend) != 0) {
            task->flags |= CHOICE_NO_BLEND;
            task->blendLevel = NO_BLEND_LEVEL;
        } else {
            task->blendLevel = 0;
        }
        task->windows[0] = NO_WINDOW;
        task->windows[1] = NO_WINDOW;
        task->windows[2] = NO_WINDOW;
        task->blinkId = NO_BLINK;
        task->choice = (task->flags & CHOICE_START_SECOND) ? 1 : 0;
        task->answer = -1;

        if (task->flags & CHOICE_SUB) {
            screen = WINDOW_SUB;
            Window_SetLayersSub(0, 1);
            task->graphic = WindowGraphic_LoadTextLayerSub(0x10e, -1, task->paletteSlot);
            Font_LoadSub(FONT_DG, -1, task->fontPalette);
            Font_LoadSub(FONT_00, -1, task->fontPalette);
        } else {
            screen = 0;
            Window_SetLayersMain(0, 1);
            task->graphic = WindowGraphic_LoadTextLayerMain(0x10e, -1, task->paletteSlot);
            Font_LoadMain(FONT_DG, -1, task->fontPalette);
            Font_LoadMain(FONT_00, -1, task->fontPalette);
        }

        if (!(task->flags & CHOICE_NO_QUESTION)) {
            questionDesc = tab[0];
            questionDesc.flags |= screen;
            questionDesc.graphic = task->graphic;
            if (task->flags & CHOICE_NO_ANSWERS) {
                questionDesc.x = 2;
                questionDesc.y = 8;
            }
            task->windows[0] = Window_Open(&questionDesc);
        }

        if (!(task->flags & CHOICE_NO_ANSWERS)) {
            if (task->choice == 0) {
                answerDesc0 = tab[1];
                answerDesc1 = tab[2];
            } else {
                answerDesc0 = tab[2];
                answerDesc1 = tab[1];
            }
            if (task->flags & CHOICE_NO_QUESTION) {
                answerDesc0.x = 3;
                answerDesc0.y = 5;
                answerDesc1.x = 3;
                answerDesc1.y = 12;
            } else {
                answerDesc0.x = 3;
                answerDesc0.y = 10;
                answerDesc1.x = 3;
                answerDesc1.y = 16;
            }
            answerDesc0.flags |= screen;
            answerDesc0.graphic = task->graphic;
            task->windows[1] = Window_Open(&answerDesc0);
            answerDesc1.flags |= screen;
            answerDesc1.graphic = task->graphic;
            task->windows[2] = Window_Open(&answerDesc1);

            if (task->flags & CHOICE_SUB) {
                task->blinkId = PaletteBlink_StartSub(task->paletteSlot * 16 + 11, 1, COLOR_WHITE, 100, 0, 2, 10000);
            } else {
                task->blinkId = PaletteBlink_StartMain(task->paletteSlot * 16 + 11, 1, COLOR_WHITE, 100, 0, 2, 10000);
            }
        }

        ChoiceBox_DrawTexts(task);
        if (!(task->flags & CHOICE_SILENT)) {
            if (task->flags & CHOICE_OTHER_SOUND) {
                Sound_PlayEffect(SOUND_ERROR);
            } else {
                Sound_PlayEffect(0x2a);
            }
        }
        task->step++;
        break;

    case CHOICE_BLENDING_IN:
        if (!(task->flags & CHOICE_NO_BLEND)) {
            task->blendLevel += 15;
            if (task->flags & CHOICE_SUB) {
                Blend_SetLevelSub(1, task->blendLevel);
            } else {
                Blend_SetLevelMain(1, task->blendLevel);
            }
        }
        if (task->blendLevel > 100) {
            if (!(task->flags & CHOICE_NO_BLEND)) {
                if (task->flags & CHOICE_SUB) {
                    Blend_EndSub();
                } else {
                    Blend_EndMain();
                }
            }
            task->step++;
        }
        break;

    case CHOICE_MAKING_CURSOR:
        task->cursorId = Cursor_Create(CURSOR_NO_WRAP, task->choice, ChoiceBox_OnCursor);
        if (task->flags & CHOICE_NO_ANSWERS) {
            window = Window_Get(task->windows[0]);
            Cursor_AddRect(window->x * 8, window->y * 8, window->w * 8, window->h * 8, 0, task->cursorId);
            x = (window->x + window->w) * 8;
            y = (window->y + window->h) * 8;
            Window_AddSprite(IMAGE_NEXT_ARROW, x - 16, y - 16, task->spritePriority, 0, 0, 0, 0, task->windows[0], 0);
        } else {
            window = Window_Get(task->windows[1]);
            Cursor_AddRect(window->x * 8, window->y * 8, window->w * 8, window->h * 8, 0, task->cursorId);
            window = Window_Get(task->windows[2]);
            Cursor_AddRect(window->x * 8, window->y * 8, window->w * 8, window->h * 8, 0, task->cursorId);
        }
        task->step = CHOICE_WAITING;
        break;

    case CHOICE_WAITING:
        if (task->answer != -1) {
            Cursor_End(task->cursorId);
            if (task->blinkId != NO_BLINK) {
                if (task->flags & CHOICE_SUB) {
                    PaletteEffect_EndSub(task->blinkId);
                    Palette_RestoreSub(task->paletteSlot * 16 + 11, 1);
                    task->blinkId = PaletteBlink_StartSub(task->paletteSlot * 16 + 11, 1, COLOR_CHOSEN, 70, 0, 8, 10000);
                } else {
                    PaletteEffect_EndMain(task->blinkId);
                    Palette_RestoreMain(task->paletteSlot * 16 + 11, 1);
                    task->blinkId = PaletteBlink_StartMain(task->paletteSlot * 16 + 11, 1, COLOR_CHOSEN, 70, 0, 8, 10000);
                }
            }
            Window_DeleteSprite(task->windows[0], 0);
            task->wait = 30;
            task->step = CHOICE_LEAVING;
        }
        break;

    case CHOICE_LEAVING:
        if (task->flags & CHOICE_NO_BLEND) {
            task->step = CHOICE_CLOSING;
        } else {
            task->blendLevel = 100;
            task->step = CHOICE_BLENDING_OUT;
        }
        break;

    case CHOICE_BLENDING_OUT:
        task->blendLevel -= 10;
        if (task->flags & CHOICE_SUB) {
            Blend_SetLevelSub(1, task->blendLevel);
        } else {
            Blend_SetLevelMain(1, task->blendLevel);
        }
        if (task->blendLevel < 0) {
            task->step++;
        }
        break;

    case CHOICE_CLOSING:
        text = task->question;
        if (text != 0) {
            HeapFree(text);
        }
        text = task->answerText0;
        if (text != 0) {
            HeapFree(text);
        }
        text = task->answerText1;
        if (text != 0) {
            HeapFree(text);
        }
        for (i = 0; i < 3; i++) {
            if (task->windows[i] != NO_WINDOW) {
                Window_Close(task->windows[i]);
            }
        }
        if (task->flags & CHOICE_SUB) {
            if (task->blinkId != NO_BLINK) {
                PaletteEffect_EndSub(task->blinkId);
            }
            Graphic_Release(task->graphic);
            Font_ReleaseSub(FONT_DG);
            Font_ReleaseSub(FONT_00);
        } else {
            if (task->blinkId != NO_BLINK) {
                PaletteEffect_EndMain(task->blinkId);
            }
            Graphic_Release(task->graphic);
            Font_ReleaseMain(FONT_DG);
            Font_ReleaseMain(FONT_00);
        }
        if (!(task->flags & CHOICE_NO_BLEND)) {
            if (task->flags & CHOICE_SUB) {
                Blend_EndSub();
            } else {
                Blend_EndMain();
            }
        }
        task->step++;
        break;

    case CHOICE_ENDING:
        sChoiceBoxAnswer = task->answer;
        Task_End(task);
        gMessageBoxMainTaskId = 0;
        break;
    }
}

/* 0x0202DB0C draws the three texts, each in the middle of its window by the number of its lines. */
void ChoiceBox_DrawTexts(ChoiceBoxTask *task)
{
    u16 questionFlags;
    u16 answerFlags;
    u16 *text;
    s32 lines;

    answerFlags = 0;
    questionFlags = 0;
    if ((task->flags & CHOICE_QUESTION_LEFT) == 0) {
        questionFlags |= DRAW_CENTERED;
    }
    if ((task->flags & CHOICE_ANSWERS_LEFT) == 0) {
        answerFlags |= DRAW_CENTERED;
    }
    if ((task->flags & CHOICE_NO_QUESTION) == 0) {
        text = Text_Expand(task->question);
        lines = Text_CountLines(text);
        Window_DrawTextColored(task->windows[0], 1, 4 - lines, 24, lines * 2, text, 0,
                               task->paletteSlot, 3, 2, questionFlags);
    }
    if ((task->flags & CHOICE_NO_ANSWERS) == 0) {
        text = Text_Expand(task->answerText0);
        lines = Text_CountLines(text);
        Window_DrawTextColored(task->windows[1], 1, 3 - lines, 24, lines * 2, text, 144,
                               task->paletteSlot, 14, 2, answerFlags);
        text = Text_Expand(task->answerText1);
        lines = Text_CountLines(text);
        Window_DrawTextColored(task->windows[2], 1, 3 - lines, 24, lines * 2, text, 240,
                               task->paletteSlot, 14, 2, answerFlags);
    }
}

/* 0x0202DC5C the cursor of the box calls it in every frame: keeps the answer (B = ANSWER_CANCELLED) and, when the cursor stands on
 * another answer, draws both frames again. */
void ChoiceBox_OnCursor(s32 result, s32 choice, CursorTask *cursor)
{
    u32 keys;
    ChoiceBoxTask *task;
    Rect16 frame;

    keys = Keys_Pressed();
    task = Task_GetById(gMessageBoxMainTaskId);
    Window_Get(task->windows[1]);
    Window_Get(task->windows[2]);
    if (Cursor_TakeTap(Task_GetId(cursor)) == 1 || (keys & KEY_A) != 0) {
        Sound_PlayEffect(SOUND_CONFIRM);
        task->answer = choice;
    }
    if ((task->flags & CHOICE_NO_CANCEL) == 0 && (keys & KEY_B) != 0) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->answer = ANSWER_CANCELLED;
    }
    if (result != choice) {
        return;
    }
    task->choice = result;
    if ((task->flags & CHOICE_NO_ANSWERS) != 0) {
        return;
    }
    if (task->choice == 0) {
        frame.x = 0;
        frame.y = 10;
    } else {
        frame.x = 0;
        frame.y = 18;
    }
    frame.w = 26;
    frame.h = 6;
    Window_DrawTextGraphic(task->windows[1], task->graphic, frame, 0, 0);
    if (task->choice == 1) {
        frame.x = 0;
        frame.y = 10;
    } else {
        frame.x = 0;
        frame.y = 18;
    }
    frame.w = 26;
    frame.h = 6;
    Window_DrawTextGraphic(task->windows[2], task->graphic, frame, 0, 0);
    ChoiceBox_DrawTexts(task);
    Window_Redraw(task->windows[1]);
    Window_Redraw(task->windows[2]);
}

/* 0x0202DE1C 0 or 1, ANSWER_CANCELLED, or ANSWER_WAITING while the box is open. */
s32 ChoiceBox_GetAnswer(void)
{
    return gMessageBoxMainTaskId != 0 ? ANSWER_WAITING : sChoiceBoxAnswer;
}

/* ---- clearing and fading a screen ---- */

/* 0x0202DE40 makes the main screen empty: video memory now, colours in the next vertical blank. */
void Screen_ClearMain(void)
{
    Palette_UnmarkChangedMain();
    Screen_ClearVideoMain();
    VBlank_Call(Screen_ClearPaletteMain);
}

/* 0x0202DE5C the same for the sub screen. */
void Screen_ClearSub(void)
{
    Palette_UnmarkChangedSub();
    Screen_ClearVideoSub();
    VBlank_Call(Screen_ClearPaletteSub);
}

/* 0x0202DE78 */
void Screen_ClearPaletteMain(void)
{
    MIi_CpuClearFast(0, (void *)HW_PLTT, HW_PLTT_SIZE);
}

/* 0x0202DE90 */
void Screen_ClearPaletteSub(void)
{
    MIi_CpuClearFast(0, (void *)HW_DB_PLTT, HW_PLTT_SIZE);
}

/* 0x0202DEAC clears tiles, maps and sprite list of the main screen, gives its video memory back and sets blending, scroll values and
 * priorities to their first values. */
void Screen_ClearVideoMain(void)
{
    MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    reg_G2_BLDCNT = 0;
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetPrioritiesMain(0, 1, 2, 3);
}

/* 0x0202DF54 the same for the sub screen. */
void Screen_ClearVideoSub(void)
{
    MIi_CpuClearFast(0, (void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    reg_G2S_DB_BLDCNT = 0;
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
    Background_SetPrioritiesSub(0, 1, 2, 3);
}

/* The four fades below give color, interval and step to the palette functions for every group of palettes: backgrounds, (fading out
 * only) extended backgrounds, sprites, extended sprites. */

/* 0x0202E000 */
void Screen_FadeInMain(u16 color, s32 interval, s32 step)
{
    Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, color, interval, step);
    Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, color, interval, step);
    Palette_FadeInMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, color, interval, step);
}

/* 0x0202E088 */
void Screen_FadeInSub(u16 color, s32 interval, s32 step)
{
    Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, color, interval, step);
    Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, color, interval, step);
    Palette_FadeInSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, color, interval, step);
}

/* 0x0202E110 */
void Screen_FadeOutMain(u16 color, s32 interval, s32 step)
{
    Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, color, interval, step);
    Palette_FadeOutMain(COLORS_BG_EXT, EXT_PALETTE_COLORS, color, interval, step);
    Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, color, interval, step);
    Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, color, interval, step);
}

/* 0x0202E1BC */
void Screen_FadeOutSub(u16 color, s32 interval, s32 step)
{
    Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, color, interval, step);
    Palette_FadeOutSub(COLORS_BG_EXT, EXT_PALETTE_COLORS, color, interval, step);
    Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, color, interval, step);
    Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, color, interval, step);
}

/* ---- blending: layers and behind are the bits of the hardware, 1 to 8 the backgrounds, 0x10 sprites, 0x20 the back colour ---- */

/* 0x0202E268 shows the layers with level percent over all others, which get the rest. */
void Blend_SetLevelMain(u32 layers, s32 level)
{
    if (level < 0) {
        level = 0;
    }
    if (level > 100) {
        level = 100;
    }
    Blend_SetMain(layers, ~layers & LAYERS_ALL, level, 100 - level);
}

/* 0x0202E298 */
void Blend_SetLevelSub(u32 layers, s32 level)
{
    if (level < 0) {
        level = 0;
    }
    if (level > 100) {
        level = 100;
    }
    Blend_SetSub(layers, ~layers & LAYERS_ALL, level, 100 - level);
}

/* 0x0202E2C8 the same with the percentage of the others given by the caller. */
void Blend_SetAgainstRestSub(s32 layers, s32 level, s16 behindLevel)
{
    Blend_SetSub(layers, ~layers & LAYERS_ALL, level, behindLevel);
}

/* 0x0202E2E8 blends the layers with those behind them, both in percent; the registers are written in the next vertical blank. */
void Blend_SetMain(s32 layers, u16 behind, s32 level, s16 behindLevel)
{
    s16 *values = Video_AllocForFrame(4 * sizeof(s16));

    if (level < 0) {
        level = 0;
    }
    if (level > 100) {
        level = 100;
    }
    if (behindLevel < 0) {
        behindLevel = 0;
    }
    if (behindLevel > 100) {
        behindLevel = 100;
    }
    values[0] = layers;
    values[1] = behind;
    values[2] = level * 16 / 100;       /* the hardware counts in 16ths */
    values[3] = behindLevel * 16 / 100;
    VBlank_CallWith(Blend_ApplyMain, values);
}

/* 0x0202E370 the same for the sub screen. */
void Blend_SetSub(s32 layers, u16 behind, s32 level, s16 behindLevel)
{
    s16 *values = Video_AllocForFrame(4 * sizeof(s16));

    if (level < 0) {
        level = 0;
    }
    if (level > 100) {
        level = 100;
    }
    if (behindLevel < 0) {
        behindLevel = 0;
    }
    if (behindLevel > 100) {
        behindLevel = 100;
    }
    values[0] = layers;
    values[1] = behind;
    values[2] = level * 16 / 100;       /* the hardware counts in 16ths */
    values[3] = behindLevel * 16 / 100;
    VBlank_CallWith(Blend_ApplySub, values);
}

/* 0x0202E3F8 writes the four values of Blend_SetMain into the registers. */
void Blend_ApplyMain(s16 *values)
{
    G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, values[0], values[1], values[2], values[3]);
}

/* 0x0202E424 */
void Blend_ApplySub(s16 *values)
{
    G2x_SetBlendAlpha_(REG_DB_BLDCNT_ADDR, values[0], values[1], values[2], values[3]);
}

/* 0x0202E450 ends blending in the next vertical blank. */
void Blend_EndMain(void)
{
    VBlank_Call(Blend_ApplyEndMain);
}

/* 0x0202E464 */
void Blend_EndSub(void)
{
    VBlank_Call(Blend_ApplyEndSub);
}

/* 0x0202E478 */
void Blend_ApplyEndMain(void)
{
    reg_G2_BLDCNT = 0;
}

/* 0x0202E48C */
void Blend_ApplyEndSub(void)
{
    reg_G2S_DB_BLDCNT = 0;
}

/* ---- small helpers of the menus ---- */

/* 0x0202E4A0 makes a sprite as 0x0207A944 does and sets order, priority and animation in one go. */
s32 Sprite_CreateWithAnimMain(u16 image, s32 x, s32 y, u16 palette, u16 paletteRow, s16 order, u16 priority, s16 anim)
{
    s32 id;

    if (order < 0) {
        order = 0;
    }
    id = Sprite_CreateMain(image, x, y, palette, paletteRow);
    Sprite_SetPriorityMain(id, priority);
    Sprite_SetOrderMain(id, order);
    Sprite_SetAnimMain(id, anim, -1);
    return id;
}

/* 0x0202E4F8 the same for the sub screen. */
s32 Sprite_CreateWithAnimSub(u16 image, s32 x, s32 y, u16 palette, u16 paletteRow, s16 order, u16 priority, s16 anim)
{
    s32 id;

    if (order < 0) {
        order = 0;
    }
    id = Sprite_CreateSub(image, x, y, palette, paletteRow);
    Sprite_SetPrioritySub(id, priority);
    Sprite_SetOrderSub(id, order);
    Sprite_SetAnimSub(id, anim, -1);
    return id;
}

/* 0x0202E550 closes the window whose number stands in the byte and writes NO_WINDOW into it. */
void Window_CloseAndClear(void *window)
{
    u8 *number = window;

    if (*number == NO_WINDOW) {
        return;
    }
    Window_Close(*number);
    *number = NO_WINDOW;
}

/* 0x0202E574 */
u16 *Dialog_GetSystemText(s16 textId)
{
    return Text_Get(gSystemTexts, textId);
}

/* ---- farms: DigimonData.farmEvents holds what a Digimon wants to talk about ---- */

/* 0x0202E58C the SaveFarm with this id, 0 if there is none. */
void *Farm_Find(s32 id)
{
    s32 i;

    for (i = 0; i < SAVE_FARM_COUNT; i++) {
        if (id == gSaveData.farms[i].id) {
            break;
        }
    }
    if (i == SAVE_FARM_COUNT) {
        return 0;
    }
    return &gSaveData.farms[i];
}

/* 0x0202E5D4 */
void Digimon_AddFarmEvents(s32 digimonId, u32 events)
{
    DigimonData *digimon = Digimon_Find(digimonId);

    digimon->farmEvents |= events;
}

/* 0x0202E5F0 */
void Digimon_ClearFarmEvents(s32 digimonId, u32 events)
{
    DigimonData *digimon = Digimon_Find(digimonId);

    digimon->farmEvents &= ~events;
}

/* 0x0202E610 sets the events for every member of a farm except one Digimon; answers how many got them. */
s32 Farm_AddMemberEvents(s32 farmId, s32 exceptId, u32 events)
{
    SaveFarm *farm;
    s32 i;
    s32 members;
    s32 count;

    farm = Farm_Find(farmId);
    members = Farm_CountMembers(farm);
    for (i = 0, count = 0; i < members; i++) {
        DigimonData *digimon = Digimon_Find(farm->members[i]);

        if (digimon->id != exceptId) {
            count++;
            digimon->farmEvents |= events;
        }
    }
    return count;
}

/* 0x0202E678 clears the events for every member of a farm. */
void Farm_ClearMemberEvents(s32 farmId, u32 events)
{
    SaveFarm *farm;
    s32 i;
    s32 members;

    farm = Farm_Find(farmId);
    members = Farm_CountMembers(farm);
    for (i = 0; i < members; i++) {
        DigimonData *digimon = Digimon_Find(farm->members[i]);

        digimon->farmEvents &= ~events;
    }
}

/* 0x0202E6C8 clears the events for every Digimon of the player. */
void Digimon_ClearFarmEventsOfAll(u32 events)
{
    DigimonData *digimon;
    s32 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        digimon = Digimon_GetByIndex(i);
        if (digimon->id != 0) {
            digimon->farmEvents &= ~events;
        }
    }
}

/* 0x0202E700 the id of the first Digimon with one of these flags (DIGIMON_...), 0 if there is none. */
s32 Digimon_FindByFlags(u32 flags)
{
    s32 i;
    DigimonData *digimon;

    for (i = 0; i < MAX_DIGIMON; i++) {
        digimon = Digimon_GetByIndex(i);
        if (digimon->id != 0 && (flags & Digimon_GetFlags(digimon)) != 0) {
            return digimon->id;
        }
    }
    return 0;
}
