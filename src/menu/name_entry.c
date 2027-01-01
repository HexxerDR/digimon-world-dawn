/* Name entry screen: keyboard, text cursor, delete and OK, for the player, a Digimon, a friend, a farm, a friend code and the
 * secret codes. A screen calls NameEntry_SetUp, NameEntry_SetPalettes, NameEntry_UseMainScreen or ..SubScreen, then
 * NameEntry_Start, and waits for NameEntry_IsDone; the text is then in its buffer.
 *
 * arm9 0x02056C7C-0x02058908, 28 functions. */
#include "types.h"
#include "shared/battle.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/menu.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* states of NameEntry_Task */
enum {
    ENTRY_CREATE = 0,
    ENTRY_SHOW = 1,
    ENTRY_INPUT = 2,
    ENTRY_WAIT_ANSWER = 3,
    ENTRY_WAIT_NOTICE = 4,
    ENTRY_CLOSE = 5,
    ENTRY_ENDED = 6
};

/* what a key or the pen does in one frame */
enum {
    ACTION_NONE = 0,
    ACTION_PRESS = 1,           /* the key under the cursor */
    ACTION_DELETE = 2
};
enum {
    CARET_STAYS = 0,
    CARET_LEFT = 1,
    CARET_RIGHT = 2
};

/* places in NameEntry.sprites */
enum {
    ENTRY_SPRITE_CURSOR = 0,
    ENTRY_SPRITE_LEFT = 1,
    ENTRY_SPRITE_RIGHT = 2,
    ENTRY_SPRITE_DELETE = 3,
    ENTRY_SPRITE_OK = 4,
    ENTRY_SPRITE_PAGE = 5,      /* 5 to 7: buttons for three pages; the table has none, so these calls change nothing */
    ENTRY_SPRITE_UNDERSCORE = 8, /* 8 to 19: the line under each letter */
    ENTRY_SPRITES = 20,

    NO_ENTRY_SPRITE = 0xff,
    ANY_SUB_ID = 0xfe,          /* QueuedSprite_Create: any free place on the sub or main screen */
    ANY_MAIN_ID = 0xff,
    QUEUED_SPRITES = 256
};

/* pictures and animations of these sprites */
enum {
    IMAGE_ENTRY_ARROWS = 360,
    IMAGE_ENTRY_BUTTONS = 523,  /* delete and OK */
    IMAGE_ENTRY_MARKS = 525,    /* the cursor on the keyboard and the lines under the letters */

    ANIM_LEFT = 0,
    ANIM_LEFT_CHOSEN = 1,
    ANIM_RIGHT = 2,
    ANIM_RIGHT_CHOSEN = 3,

    ANIM_DELETE = 0,
    ANIM_DELETE_CHOSEN = 1,
    ANIM_OK = 2,
    ANIM_OK_CHOSEN = 3,

    ANIM_CARET = 0,             /* the line under the letter that is written next */
    ANIM_UNDERSCORE = 1,
    ANIM_KEY_CURSOR = 2,

    ANIM_PAGE_0 = 4,            /* of the buttons that are not there */
    ANIM_PAGE_1 = 6,
    ANIM_PAGE_2 = 8,
    ANIM_PAGE_0_CHOSEN = 10,
    ANIM_PAGE_1_CHOSEN = 11,
    ANIM_PAGE_2_CHOSEN = 12
};

/* The keyboard: rows 0 to 3 have columns 0 to 12, row 4 has 0 to 11, rows 5 and 6 have 0 to 10. Columns 0 to 4 and 5 to 9 are two
 * blocks of letters, 10 to 12 the digits. */
enum {
    COLUMN_LAST_OF_FIRST = 4,   /* the last one of the first block */
    COLUMN_SECOND_BLOCK = 5,
    COLUMN_LAST_LETTER = 9,
    COLUMN_DIGITS = 10,
    COLUMN_LAST_DIGIT = 12,

    ROW_LAST_DIGIT = 3,
    ROW_ARROWS = 4,
    COLUMN_LEFT = 10,           /* in row 4 */
    COLUMN_RIGHT = 11,
    ROW_DELETE = 5,
    ROW_OK = 6,
    COLUMN_BUTTONS = 10,        /* in row 5 delete, in row 6 OK */

    KEYBOARD_ROWS = 7,
    KEYBOARD_COLUMNS = 11,      /* of gNameEntryLetters: with the gap between the two blocks */
    KEYBOARD_GAP = 5,
    DIGIT_ROWS = 4,
    DIGIT_COLUMNS = 3
};

/* pixels: size of a key and where the first keys of the three blocks stand */
enum {
    KEY_SIZE = 16,
    FIRST_BLOCK_X = 16,
    SECOND_BLOCK_X = 104,
    DIGITS_X = 192,
    KEYBOARD_Y = 48
};

enum {
    TEXT_ENTRY_TITLE = 0x34,    /* menu text: plus NAME_ENTRY_... */

    TEXT_ASK_PLAYER = 0xc1,     /* system texts */
    TEXT_ASK_DIGIMON = 0xc2,
    TEXT_ASK_FARM = 0xc3,
    TEXT_CODE_ACCEPTED = 0xc8,
    TEXT_CODE_USED = 0xc9,
    TEXT_CODE_WRONG = 0xca,
    NO_QUESTION = 0xffff,

    FLAG_CODE_USED = 0xe61,     /* plus the number of the secret code */
    SECRET_CODES = 4,

    MAX_TEXT = 13,              /* letters with the end */
    GRAPHIC_NAME_ENTRY = 0xad,
    FRAMES_WAITING = 30
};

/* ---- types ---- */

/* Task object (0x118 bytes) of the name entry screen. */
typedef struct {
    u8 pad0[0x1c];
    u8 onSubScreen;
    u8 state;           /* ENTRY_... */
    u8 step;
    u8 pad1F[2];
    u8 mode;            /* NAME_ENTRY_... */
    u8 bgPalette;
    u8 spritePalette;
    u8 windowGraphic;
    u8 titleWindow;     /* title and text */
    u8 keyboardWindow;
    s8 normalFont;
    s8 wideFont;
    u8 page;            /* always 2; 0 and 1 would show other pages */
    u8 length;
    u8 caret;           /* the letter that is written next */
    u8 maxLength;
    u8 column;
    u8 row;
    u8 pad2F;
    u16 sprites[ENTRY_SPRITES]; /* ENTRY_SPRITE_...; first the number of the entry, later the id */
    u16 *text;
    u16 ownText[14];    /* used when the caller has no buffer */
    s32 wait;
} NameEntry;

/* Task object of NameEntry_OuterTask */
typedef struct {
    u8 pad0[0x1c];
    s32 step;
    s32 wait;
} NameEntryOuterTask;

/* what NameEntry_SetUp and its sisters store */
typedef struct {
    u8 maxLength;
    u8 mode;
    u8 isClosed;
    u8 progress;        /* NAME_ENTRY_FROM_SCRIPT, NAME_ENTRY_FROM_MENU, NAME_ENTRY_DONE */
    u8 onSubScreen;
    u8 bgPalette;
    u8 spritePalette;
    u16 *text;
    u32 digimonId;
} NameEntrySettings;

/* start of a queued sprite (queued_sprites.c) */
typedef struct {
    u8 pad0[0xc];
    s32 id;
} QueuedSpriteHead;

/* the task object of Script_GetTask, with the farm's name of a script */
typedef struct {
    u8 pad0[0x3a];
    u16 name[1];
} ScriptTask;

/* like WindowDesc, but graphic is signed here */
typedef struct {
    u16 flags;
    u16 pad2;
    s32 x;
    s32 y;
    s8 graphic;
    u8 padD[3];
    s32 graphicX;
    s32 graphicY;
    s32 width;
    s32 height;
    u16 textFill;
    u16 frameFill;
    u16 textTiles;
    u16 frameTiles;
    u16 objTiles;
    u16 pad2A;
    s32 callback;
} EntryWindowDesc;

/* a row of gNameEntrySprites */
typedef struct {
    s32 index;          /* ENTRY_SPRITE_... */
    u16 image;
    s16 x;
    s16 y;
    u16 palette;        /* added to NameEntry.spritePalette */
    u16 paletteRow;
    u16 anim;
    u16 priority;
    u16 isShown;
} EntrySprite;

/* ---- the functions of this file ---- */

void NameEntry_Task(void);
void NameEntry_DrawTitle(NameEntry *entry);
void NameEntry_DrawText(NameEntry *entry);
void NameEntry_DrawKeyboard(NameEntry *entry);
void NameEntry_CreateScreen(NameEntry *entry);
void NameEntry_Show(NameEntry *entry);
void NameEntry_HandleInput(NameEntry *entry);
s32 NameEntry_FindCode(NameEntry *entry);
void NameEntry_WaitAnswer(NameEntry *entry);
void NameEntry_WaitNotice(NameEntry *entry);
void NameEntry_Close(NameEntry *entry);
void NameEntry_SetClosed(u8 isClosed);
u8 NameEntry_GetScreen(void);
u8 NameEntry_GetMode(void);
u8 NameEntry_GetMaxLength(void);
u16 *NameEntry_GetBuffer(void);
u8 NameEntry_GetBgPalette(void);
u8 NameEntry_GetSpritePalette(void);
void NameEntry_Open(void);

/* ---- tables and variables ---- */

/* The compiler sorts tables of one size by their order here; it is the one that gives the ROM's. */

/* 0x0211F530 */
u32 gSecretCodes[SECRET_CODES] = {
    70307991, 2619020, 82607991, 19970628
};
/* 0x0211F558 the keys of the other pages in place of the digits: never shown */
u16 gNameEntrySymbols[DIGIT_ROWS * DIGIT_COLUMNS] = {
    105, 106, 26, 19, 20, 27, 107, 108, 16, 102, 103, 104
};
/* 0x0211F540 the letters 1 to 9 and 0 */
u16 gNameEntryDigits[DIGIT_ROWS * DIGIT_COLUMNS] = {
    2, 3, 4, 5, 6, 7, 8, 9, 10, 1, 0, 0
};
/* 0x0211F570 gNameEntryAreas0 to 6: where the pen touches the keys of a row; in rows 4 to 6 the last ones are the buttons */
TouchArea gNameEntryAreas5[11] = {
    { 12, 128, 27, 143 },
    { 28, 128, 43, 143 },
    { 44, 128, 59, 143 },
    { 60, 128, 75, 143 },
    { 76, 128, 91, 143 },
    { 100, 128, 115, 143 },
    { 116, 128, 131, 143 },
    { 132, 128, 147, 143 },
    { 148, 128, 163, 143 },
    { 164, 128, 179, 143 },
    { 188, 148, 235, 164 }
};
/* 0x0211F5C8 */
TouchArea gNameEntryAreas6[11] = {
    { 12, 144, 27, 159 },
    { 28, 144, 43, 159 },
    { 44, 144, 59, 159 },
    { 60, 144, 75, 159 },
    { 76, 144, 91, 159 },
    { 100, 144, 115, 159 },
    { 116, 144, 131, 159 },
    { 132, 144, 147, 159 },
    { 148, 144, 163, 159 },
    { 164, 144, 179, 159 },
    { 188, 168, 235, 183 }
};
/* 0x0211F620 */
TouchArea gNameEntryAreas4[12] = {
    { 12, 112, 27, 127 },
    { 28, 112, 43, 127 },
    { 44, 112, 59, 127 },
    { 60, 112, 75, 127 },
    { 76, 112, 91, 127 },
    { 100, 112, 115, 127 },
    { 116, 112, 131, 127 },
    { 132, 112, 147, 127 },
    { 148, 112, 163, 127 },
    { 164, 112, 179, 127 },
    { 196, 128, 211, 143 },
    { 212, 128, 227, 143 }
};
/* 0x0211F680 */
TouchArea gNameEntryAreas0[13] = {
    { 12, 48, 27, 63 },
    { 28, 48, 43, 63 },
    { 44, 48, 59, 63 },
    { 60, 48, 75, 63 },
    { 76, 48, 91, 63 },
    { 100, 48, 115, 63 },
    { 116, 48, 131, 63 },
    { 132, 48, 147, 63 },
    { 148, 48, 163, 63 },
    { 164, 48, 179, 63 },
    { 188, 48, 203, 63 },
    { 204, 48, 219, 63 },
    { 220, 48, 235, 63 }
};
/* 0x0211F750 */
TouchArea gNameEntryAreas2[13] = {
    { 12, 80, 27, 95 },
    { 28, 80, 43, 95 },
    { 44, 80, 59, 95 },
    { 60, 80, 75, 95 },
    { 76, 80, 91, 95 },
    { 100, 80, 115, 95 },
    { 116, 80, 131, 95 },
    { 132, 80, 147, 95 },
    { 148, 80, 163, 95 },
    { 164, 80, 179, 95 },
    { 188, 80, 203, 95 },
    { 204, 80, 219, 95 },
    { 220, 80, 235, 95 }
};
/* 0x0211F7B8 */
TouchArea gNameEntryAreas3[13] = {
    { 12, 96, 27, 111 },
    { 28, 96, 43, 111 },
    { 44, 96, 59, 111 },
    { 60, 96, 75, 111 },
    { 76, 96, 91, 111 },
    { 100, 96, 115, 111 },
    { 116, 96, 131, 111 },
    { 132, 96, 147, 111 },
    { 148, 96, 163, 111 },
    { 164, 96, 179, 111 },
    { 188, 96, 203, 111 },
    { 204, 96, 219, 111 },
    { 220, 96, 235, 111 }
};
/* 0x0211F6E8 */
TouchArea gNameEntryAreas1[13] = {
    { 12, 64, 27, 79 },
    { 28, 64, 43, 79 },
    { 44, 64, 59, 79 },
    { 60, 64, 75, 79 },
    { 76, 64, 91, 79 },
    { 100, 64, 115, 79 },
    { 116, 64, 131, 79 },
    { 132, 64, 147, 79 },
    { 148, 64, 163, 79 },
    { 164, 64, 179, 79 },
    { 188, 64, 203, 79 },
    { 204, 64, 219, 79 },
    { 220, 64, 235, 79 }
};
/* 0x0211F820 the seven rows of KEYBOARD_COLUMNS letters each, 0 = empty: A to J, K to T, U to Z, a to j, k to t, u to z, signs;
 * the last 0 belongs to no row */
u16 gNameEntryLetters[KEYBOARD_ROWS * KEYBOARD_COLUMNS + 1] = {
    0x20, 0x21, 0x22, 0x23, 0x24, 0x0, 0x25, 0x26, 0x27, 0x28, 0x29,
    0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x0, 0x2f, 0x30, 0x31, 0x32, 0x33,
    0x34, 0x35, 0x36, 0x37, 0x38, 0x0, 0x39, 0x0, 0x0, 0x0, 0x0,
    0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x0, 0x3f, 0x40, 0x41, 0x42, 0x43,
    0x44, 0x45, 0x46, 0x47, 0x48, 0x0, 0x49, 0x4a, 0x4b, 0x4c, 0x4d,
    0x4e, 0x4f, 0x50, 0x51, 0x52, 0x0, 0x53, 0x0, 0x0, 0x0, 0x0,
    LETTER_PERIOD, LETTER_COMMA, LETTER_MIDDLE_DOT, LETTER_APOSTROPHE, LETTER_QUOTE, LETTER_SPACE,
    LETTER_MINUS, LETTER_SLASH, LETTER_EXCLAMATION, LETTER_QUESTION, LETTER_STAR,
    0x0
};
/* 0x0211F8BC */
EntrySprite gNameEntrySprites[17] = {
    { ENTRY_SPRITE_CURSOR, IMAGE_ENTRY_MARKS, 16, 48, 0, 0, ANIM_KEY_CURSOR, 1, 1 },
    { ENTRY_SPRITE_LEFT, IMAGE_ENTRY_ARROWS, 196, 128, 1, 0, ANIM_LEFT, 1, 1 },
    { ENTRY_SPRITE_RIGHT, IMAGE_ENTRY_ARROWS, 212, 128, 1, 0, ANIM_RIGHT, 1, 1 },
    { ENTRY_SPRITE_DELETE, IMAGE_ENTRY_BUTTONS, 192, 148, 2, 0, ANIM_DELETE, 1, 1 },
    { ENTRY_SPRITE_OK, IMAGE_ENTRY_BUTTONS, 192, 168, 2, 0, ANIM_OK, 1, 1 },
    { ENTRY_SPRITE_UNDERSCORE, IMAGE_ENTRY_MARKS, 136, 16, 0, 0, ANIM_CARET, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 1, IMAGE_ENTRY_MARKS, 144, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 2, IMAGE_ENTRY_MARKS, 152, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 3, IMAGE_ENTRY_MARKS, 160, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 4, IMAGE_ENTRY_MARKS, 168, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 5, IMAGE_ENTRY_MARKS, 176, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 6, IMAGE_ENTRY_MARKS, 184, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 7, IMAGE_ENTRY_MARKS, 192, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 8, IMAGE_ENTRY_MARKS, 200, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 9, IMAGE_ENTRY_MARKS, 208, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 10, IMAGE_ENTRY_MARKS, 216, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 },
    { ENTRY_SPRITE_UNDERSCORE + 11, IMAGE_ENTRY_MARKS, 224, 16, 0, 0, ANIM_UNDERSCORE, 1, 0 }
};

/* 0x0216CF5C */
NameEntrySettings gNameEntrySetup;

/* ---- functions ---- */

/* 0x02056C7C creates the task of the screen from the stored settings; the text starts with what is in the caller's buffer */
void NameEntry_Open(void)
{
    NameEntry *entry;
    u16 *text;
    s32 i;

    entry = Task_Create(NameEntry_Task, 0x118);
    entry->length = 0;
    entry->mode = NameEntry_GetMode();
    if (NameEntry_GetScreen() == 0) {
        entry->onSubScreen = 0;
    } else {
        entry->onSubScreen = 1;
    }
    entry->bgPalette = NameEntry_GetBgPalette();
    entry->spritePalette = NameEntry_GetSpritePalette();
    entry->maxLength = NameEntry_GetMaxLength();
    text = NameEntry_GetBuffer();
    entry->text = text;
    if (text == 0) {
        entry->text = entry->ownText;
        entry->ownText[0] = LETTER_END;
    } else if (entry->mode <= NAME_ENTRY_FARM) {
        for (i = 0; i < entry->maxLength; i++) {
            entry->ownText[i] = text[i];
            text = entry->text;
            if (text[i] == LETTER_END) {
                break;
            }
        }
        entry->length = i;
    }
    if (entry->mode <= NAME_ENTRY_FRIEND_CODE) {
        for (i = 0; i < entry->maxLength; i++) {
            if (entry->text[i] == LETTER_END) {
                break;
            }
        }
        entry->length = i;
    }
    text = entry->text;
    for (i = 0; text[i] != LETTER_END; i++) {
    }
    for (; i < entry->maxLength; i++) {
        entry->text[i] = LETTER_END;
    }
    entry->state = ENTRY_CREATE;
    entry->page = 2;
    entry->caret = 0;
    entry->row = 0;
    entry->column = 0;
    for (i = 0; i < ENTRY_SPRITES; i++) {
        entry->sprites[i] = NO_ENTRY_SPRITE;
    }
    QueuedSprite_InitAll();
}

/* 0x02056E24 task of the screen */
void NameEntry_Task(void)
{
    NameEntry *entry = Task_GetCurrent();

    switch (entry->state) {
    case ENTRY_CREATE:
        NameEntry_CreateScreen(entry);
        break;
    case ENTRY_SHOW:
        NameEntry_Show(entry);
        break;
    case ENTRY_INPUT:
        NameEntry_HandleInput(entry);
        break;
    case ENTRY_WAIT_ANSWER:
        NameEntry_WaitAnswer(entry);
        break;
    case ENTRY_WAIT_NOTICE:
        NameEntry_WaitNotice(entry);
        break;
    case ENTRY_CLOSE:
        NameEntry_Close(entry);
        break;
    case ENTRY_ENDED:
        break;
    }
    QueuedSprite_UpdateAll();
}

/* 0x02056E8C the headline, one text for each mode */
void NameEntry_DrawTitle(NameEntry *entry)
{
    u16 *title = Text_GetMenuText(entry->mode + TEXT_ENTRY_TITLE);

    Window_DrawFrameTextColored(entry->titleWindow, 1, 0, 16, 2, title, 0, entry->bgPalette, 4, FONT_B00, DRAW_NORMAL);
}

/* 0x02056EF0 the text that has been written; a farm's name with LETTER_FARM behind it */
void NameEntry_DrawText(NameEntry *entry)
{
    u16 text[MAX_TEXT];
    s32 i;

    for (i = 0; i < MAX_TEXT; i++) {
        text[i] = entry->text[i];
    }
    if (entry->mode == NAME_ENTRY_FARM) {
        for (i = 0; i < entry->maxLength; i++) {
            /* The same test twice is on purpose, don't simplify it. The ROM works i * 2 out again for the store (at +0x54,
               +0x60), which the compiler only does when the store can be reached from two tests; it then merges the two
               compares into one. A different second value would leave a second compare. The same studio's Digimon World DS
               has such doubled tests, visible in its ROM (link_screen.c, training_menu.c, cmd_farm.c). Perhaps a slip in
               the original. */
            if (text[i] == LETTER_END || text[i] == LETTER_END) {
                text[i] = LETTER_SPACE;
            }
        }
        text[entry->maxLength] = LETTER_SPACE;
        text[entry->maxLength + 1] = LETTER_FARM;
        text[entry->maxLength + 2] = LETTER_END;
    }
    Window_DrawFrameTextColored(entry->titleWindow, 17, 1, 12, 2, text, 32, entry->bgPalette + 2, 3, FONT_00,
                                DRAW_WHITE | DRAW_FIXED_WIDTH);
}

/* 0x02056FF8 the letters of the keyboard (in another colour for the codes, which have only digits) and the block of digits
 * beside them */
void NameEntry_DrawKeyboard(NameEntry *entry)
{
    u16 line[KEYBOARD_COLUMNS * 2];
    s32 row;
    s32 column;
    u8 length;
    u8 palette;
    u16 *letters;

    letters = gNameEntryLetters;
    if (entry->mode <= NAME_ENTRY_FARM) {
        palette = entry->bgPalette + 1;
    } else {
        palette = entry->bgPalette + 2;
    }
    for (row = 0; row < KEYBOARD_ROWS; row++) {
        length = 0;
        for (column = 0; column < KEYBOARD_COLUMNS; letters++, column++) {
            line[length++] = *letters;
            if (column != KEYBOARD_GAP) {
                line[length++] = LETTER_SPACE;
            }
        }
        line[length] = LETTER_END;
        Window_DrawFrameTextColored(entry->keyboardWindow, 1, row * 2 + 1, 20, 2, line, row * 42, palette, 3, FONT_00,
                                    DRAW_FIXED_WIDTH);
    }
    if (entry->page == 2) {
        letters = gNameEntryDigits;
    } else {
        letters = gNameEntrySymbols;
    }
    for (row = 0; row < DIGIT_ROWS; row++) {
        length = 0;
        for (column = 0; column < DIGIT_COLUMNS; column++) {
            line[length++] = *letters++;
            line[length++] = LETTER_SPACE;
        }
        line[length] = LETTER_END;
        Window_DrawFrameTextColored(entry->keyboardWindow, 23, row * 2 + 1, 5, 2, line, KEYBOARD_ROWS * 42 + row * 10,
                                    entry->bgPalette + 1, 3, FONT_00, DRAW_FIXED_WIDTH);
    }
}

/* 0x020571A0 creates sprites, fonts and the two windows */
void NameEntry_CreateScreen(NameEntry *entry)
{
    EntryWindowDesc desc;
    u32 i;
    EntrySprite *sprite;
    s32 anyId;

    sprite = gNameEntrySprites;
    if (entry->onSubScreen & 1) {
        anyId = ANY_SUB_ID;
    } else {
        anyId = ANY_MAIN_ID;
    }
    for (i = 0; i < 17; i++) {
        if (entry->mode >= NAME_ENTRY_FRIEND_CODE && sprite->index >= ENTRY_SPRITE_PAGE &&
            sprite->index <= ENTRY_SPRITE_PAGE + 2) {
            sprite++;
            continue;
        }
        entry->sprites[sprite->index] = QueuedSprite_Create(
            sprite->image, sprite->x, sprite->y, entry->spritePalette + sprite->palette, sprite->paletteRow, anyId);
        if (sprite->anim != 0) {
            QueuedSprite_SetEntryAnim(entry->sprites[sprite->index], sprite->anim);
        }
        if (sprite->priority != 0) {
            QueuedSprite_SetEntryPriority(entry->sprites[sprite->index], sprite->priority);
        }
        if (sprite->isShown == 1) {
            QueuedSprite_ShowEntry(entry->sprites[sprite->index]);
        }
        sprite++;
    }
    for (i = 0; (s32)i < entry->maxLength; i++) {
        QueuedSprite_ShowEntry(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i]);
        if (entry->caret == i) {
            QueuedSprite_SetEntryOrder(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], 0);
        } else {
            QueuedSprite_SetEntryOrder(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], 1);
        }
    }
    if (entry->onSubScreen & 1) {
        Background_SetScrollSub(0, 0, 0);
        Background_SetScrollSub(1, 0, 0);
        entry->normalFont = Font_LoadSub(FONT_00, -1, entry->bgPalette + 3);
        entry->wideFont = Font_LoadSub(FONT_B00, -1, entry->bgPalette + 4);
        Window_SetLayersSub(0, 1);
        entry->windowGraphic = WindowGraphic_LoadSub(GRAPHIC_NAME_ENTRY, NEW_TILES, entry->bgPalette);
        desc.flags = WINDOW_SUB;
    } else {
        Background_SetScrollMain(0, 0, 0);
        Background_SetScrollMain(1, 0, 0);
        entry->normalFont = Font_LoadMain(FONT_00, -1, entry->bgPalette + 3);
        entry->wideFont = Font_LoadMain(FONT_B00, -1, entry->bgPalette + 4);
        Window_SetLayersMain(0, 1);
        entry->windowGraphic = WindowGraphic_LoadMain(GRAPHIC_NAME_ENTRY, NEW_TILES, entry->bgPalette);
        desc.flags = 0;
    }
    desc.x = 0;
    desc.y = 1;
    desc.graphic = entry->windowGraphic;
    desc.graphicX = 0;
    desc.graphicY = 1;
    desc.width = 32;
    desc.height = 4;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = 58;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    entry->titleWindow = Window_Open(&desc);
    desc.x = 1;
    desc.y = 5;
    desc.graphic = entry->windowGraphic;
    desc.graphicX = 1;
    if (entry->mode <= NAME_ENTRY_FARM) {
        desc.graphicY = 5;
    } else {
        desc.graphicY = 22;
    }
    desc.width = 29;
    desc.height = 17;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = 318;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    entry->keyboardWindow = Window_Open(&desc);
    entry->state = ENTRY_SHOW;
    entry->step = 0;
}

/* 0x020574CC waits half a second; after the first frame the sprites have their ids, then it draws the texts */
void NameEntry_Show(NameEntry *entry)
{
    s32 i;

    switch (entry->step) {
    case 0:
        entry->wait = FRAMES_WAITING;
        entry->step++;
        break;
    case 1:
        entry->wait--;
        if (entry->wait == FRAMES_WAITING - 1) {
            for (i = 0; i < ENTRY_SPRITES; i++) {
                if (entry->sprites[i] != NO_ENTRY_SPRITE) {
                    entry->sprites[i] = ((QueuedSpriteHead *)QueuedSprite_GetEntry(entry->sprites[i]))->id;
                }
            }
            NameEntry_DrawKeyboard(entry);
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_PAGE], ANIM_PAGE_0_CHOSEN);
            NameEntry_DrawTitle(entry);
            NameEntry_DrawText(entry);
            if (entry->mode >= NAME_ENTRY_FRIEND_CODE) {
                QueuedSprite_SetPos(entry->sprites[ENTRY_SPRITE_CURSOR], DIGITS_X, KEYBOARD_Y);
                entry->column = COLUMN_DIGITS;
                entry->row = 0;
            }
        }
        if (entry->wait <= 0) {
            entry->state = ENTRY_INPUT;
        }
        break;
    }
}

/* 0x020575AC one frame of the keyboard: first the pen on each of the seven rows, without it the buttons; then the action, the
   sprites and the sounds. OK asks for confirmation or checks the code. With a code (from NAME_ENTRY_FRIEND_CODE on) the
   columns of the letters are locked. In row 6 several branches can never run: the mode is tested again and again, and `tapped`
   is TOUCH_NONE where it is compared with COLUMN_BUTTONS. */
void NameEntry_HandleInput(NameEntry *entry)
{
    s32 action;
    u8 oldColumn;
    u8 oldRow;
    u8 oldCaret;
    s32 caretMove;
    s32 isTouched;
    u16 touch;
    s32 tapped;
    s32 held;
    s32 i;

    oldColumn = entry->column;
    oldRow = entry->row;
    action = ACTION_NONE;
    oldCaret = entry->caret;
    caretMove = CARET_STAYS;
    isTouched = 0;

    touch = TouchArea_Check(gNameEntryAreas0, 13);
    tapped = touch >> 8;
    if (tapped != TOUCH_NONE) {
        if (entry->mode <= NAME_ENTRY_FARM || tapped >= COLUMN_DIGITS) {
            action = ACTION_PRESS;
            entry->column = tapped;
            entry->row = 0;
            isTouched = 1;
        }
    } else {
        held = touch & 0xff;
        if (held != TOUCH_NONE) {
            if (entry->mode <= NAME_ENTRY_FARM || held >= COLUMN_DIGITS) {
                entry->column = held;
                entry->row = 0;
                isTouched = 1;
            }
        }
    }

    touch = TouchArea_Check(gNameEntryAreas1, 13);
    tapped = touch >> 8;
    if (tapped != TOUCH_NONE) {
        if (entry->mode <= NAME_ENTRY_FARM || tapped >= COLUMN_DIGITS) {
            action = ACTION_PRESS;
            entry->column = tapped;
            entry->row = 1;
            isTouched = 1;
        }
    } else {
        held = touch & 0xff;
        if (held != TOUCH_NONE) {
            if (entry->mode <= NAME_ENTRY_FARM || held >= COLUMN_DIGITS) {
                entry->column = held;
                entry->row = 1;
                isTouched = 1;
            }
        }
    }

    touch = TouchArea_Check(gNameEntryAreas2, 13);
    tapped = touch >> 8;
    if (tapped != TOUCH_NONE) {
        if (entry->mode <= NAME_ENTRY_FARM || tapped >= COLUMN_DIGITS) {
            action = ACTION_PRESS;
            entry->column = tapped;
            entry->row = 2;
            isTouched = 1;
        }
    } else {
        held = touch & 0xff;
        if (held != TOUCH_NONE) {
            if (entry->mode <= NAME_ENTRY_FARM || held >= COLUMN_DIGITS) {
                entry->column = held;
                entry->row = 2;
                isTouched = 1;
            }
        }
    }

    touch = TouchArea_Check(gNameEntryAreas3, 13);
    tapped = touch >> 8;
    if (tapped != TOUCH_NONE) {
        if (entry->mode <= NAME_ENTRY_FARM || tapped >= COLUMN_DIGITS) {
            action = ACTION_PRESS;
            entry->column = tapped;
            entry->row = 3;
            isTouched = 1;
        }
    } else {
        held = touch & 0xff;
        if (held != TOUCH_NONE) {
            if (entry->mode <= NAME_ENTRY_FARM || held >= COLUMN_DIGITS) {
                entry->column = held;
                entry->row = 3;
                isTouched = 1;
            }
        }
    }

    touch = TouchArea_Check(gNameEntryAreas4, 12);
    tapped = touch >> 8;
    if (tapped != TOUCH_NONE) {
        if (entry->mode <= NAME_ENTRY_FARM || tapped >= COLUMN_DIGITS) {
            entry->column = tapped;
            entry->row = ROW_ARROWS;
            if (entry->column == COLUMN_LEFT) {
                caretMove = CARET_LEFT;
            } else if (entry->column == COLUMN_RIGHT) {
                caretMove = CARET_RIGHT;
            } else {
                action = ACTION_PRESS;
            }
            isTouched = 1;
        }
    } else {
        held = touch & 0xff;
        if (held != TOUCH_NONE) {
            if (entry->mode <= NAME_ENTRY_FARM || held >= COLUMN_DIGITS) {
                entry->column = held;
                entry->row = ROW_ARROWS;
                isTouched = 1;
            }
        }
    }

    touch = TouchArea_Check(gNameEntryAreas5, 11);
    tapped = touch >> 8;
    if (tapped != TOUCH_NONE) {
        if (entry->mode <= NAME_ENTRY_FARM || tapped >= COLUMN_DIGITS) {
            entry->column = tapped;
            entry->row = ROW_DELETE;
            if (entry->column == COLUMN_BUTTONS) {
                action = ACTION_DELETE;
            } else {
                action = ACTION_PRESS;
            }
            isTouched = 1;
        }
    } else {
        held = touch & 0xff;
        if (held != TOUCH_NONE) {
            if (entry->mode <= NAME_ENTRY_FARM || held >= COLUMN_DIGITS) {
                entry->column = held;
                entry->row = ROW_DELETE;
                isTouched = 1;
            }
        }
    }

    touch = TouchArea_Check(gNameEntryAreas6, 11);
    tapped = touch >> 8;
    if (tapped != TOUCH_NONE) {
        if (entry->mode <= NAME_ENTRY_FARM) {
            if (entry->mode <= NAME_ENTRY_FARM || tapped >= COLUMN_DIGITS) {
                entry->column = tapped;
                entry->row = ROW_OK;
                if (entry->column == COLUMN_BUTTONS) {
                    oldColumn = COLUMN_BUTTONS;
                    entry->column = COLUMN_BUTTONS;
                    entry->row = ROW_OK;
                }
            }
            oldRow = 5;
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_DELETE], ANIM_DELETE);
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_OK], ANIM_OK);
            action = ACTION_PRESS;
            isTouched = 1;
        } else {
            if (entry->mode > NAME_ENTRY_FARM) {
                oldColumn = COLUMN_BUTTONS;
                entry->column = COLUMN_BUTTONS;
                entry->row = ROW_OK;
                oldRow = 5;
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_DELETE], ANIM_DELETE);
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_OK], ANIM_OK);
                action = ACTION_PRESS;
                isTouched = 1;
            } else {
                if (entry->mode <= NAME_ENTRY_FARM || (touch & 0xff) >= COLUMN_DIGITS) {
                    entry->column = touch;
                    entry->row = ROW_OK;
                    isTouched = 1;
                    if (entry->column == COLUMN_BUTTONS) {
                        oldColumn = COLUMN_BUTTONS;
                        entry->column = COLUMN_BUTTONS;
                        entry->row = ROW_OK;
                        oldRow = 5;
                        QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_DELETE], ANIM_DELETE);
                        QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_OK], ANIM_OK);
                        action = isTouched;
                    }
                }
            }
        }
    } else {
        held = touch & 0xff;
        if (held != TOUCH_NONE) {
            if (entry->mode <= NAME_ENTRY_FARM) {
                if (entry->mode <= NAME_ENTRY_FARM || held >= COLUMN_DIGITS) {
                    entry->column = held;
                    entry->row = ROW_OK;
                }
                if (tapped == COLUMN_BUTTONS) {
                    entry->column = COLUMN_BUTTONS;
                    entry->row = ROW_OK;
                }
                isTouched = 1;
            } else {
                if (entry->mode <= NAME_ENTRY_FARM || held >= COLUMN_DIGITS) {
                    entry->column = held;
                    entry->row = ROW_OK;
                }
                if (tapped == COLUMN_BUTTONS) {
                    entry->column = COLUMN_BUTTONS;
                    entry->row = ROW_OK;
                }
                isTouched = 1;
            }
        }
    }

    if (isTouched) {
        if (!(entry->column == COLUMN_LEFT && entry->row == ROW_ARROWS)) {
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_LEFT], ANIM_LEFT);
        }
        if (!(entry->column == COLUMN_RIGHT && entry->row == ROW_ARROWS)) {
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_RIGHT], ANIM_RIGHT);
        }
    }

    if (action == ACTION_NONE && entry->column == oldColumn && entry->row == oldRow) {
        if (Keys_Pressed() & KEY_A) {
            if (entry->column == COLUMN_BUTTONS && entry->row == ROW_DELETE) {
                action = ACTION_DELETE;
            } else if (entry->column == COLUMN_LEFT && entry->row == ROW_ARROWS) {
                caretMove = CARET_LEFT;
            } else if (entry->column == COLUMN_RIGHT && entry->row == ROW_ARROWS) {
                caretMove = CARET_RIGHT;
            } else {
                action = ACTION_PRESS;
            }
        } else if (Keys_Pressed() & KEY_B) {
            action = ACTION_DELETE;
        } else if (Keys_Repeated() & KEY_UP) {
            if (entry->row != 0) {
                entry->row--;
            }
        } else if (Keys_Repeated() & KEY_DOWN) {
            if (entry->row < ROW_OK) {
                if (entry->row == ROW_ARROWS) {
                    if (entry->column == COLUMN_RIGHT) {
                        entry->column = COLUMN_BUTTONS;
                    }
                } else if (entry->row == ROW_LAST_DIGIT && entry->column == COLUMN_LAST_DIGIT) {
                    entry->column = COLUMN_RIGHT;
                }
                entry->row++;
            }
        } else if (Keys_Repeated() & KEY_LEFT) {
            if (entry->mode <= NAME_ENTRY_FARM) {
                if (entry->column != 0) {
                    entry->column--;
                }
            } else if (entry->row < KEYBOARD_ROWS) {
                if (entry->column > COLUMN_DIGITS) {
                    entry->column--;
                }
            }
        } else if (Keys_Repeated() & KEY_RIGHT) {
            if (entry->mode <= NAME_ENTRY_FARM) {
                if (entry->row <= ROW_LAST_DIGIT) {
                    if (entry->column < COLUMN_LAST_DIGIT) {
                        entry->column++;
                    }
                } else if (entry->row == ROW_ARROWS) {
                    if (entry->column < COLUMN_RIGHT) {
                        entry->column++;
                    }
                } else if (entry->row >= ROW_DELETE) {
                    if (entry->column < COLUMN_BUTTONS) {
                        entry->column++;
                    }
                }
            } else {
                if (entry->row == ROW_ARROWS) {
                    if (entry->column == COLUMN_LEFT) {
                        entry->column++;
                    }
                } else if (entry->row < DIGIT_ROWS) {
                    if (entry->column < COLUMN_LAST_DIGIT) {
                        entry->column++;
                    }
                }
            }
        }

        if ((Keys_Pressed() & KEY_L) || caretMove == CARET_LEFT) {
            if (entry->caret != 0) {
                entry->caret--;
            }
        }
        if ((Keys_Pressed() & KEY_R) || caretMove == CARET_RIGHT) {
            if (entry->caret < entry->maxLength - 1 && entry->caret < entry->length) {
                entry->caret++;
            }
        }
        if (Keys_Pressed() & KEY_START) {
            oldColumn = COLUMN_BUTTONS;
            entry->column = COLUMN_BUTTONS;
            entry->row = ROW_OK;
            oldRow = 5;
            if (entry->page == 0) {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_PAGE], ANIM_PAGE_0_CHOSEN);
            } else {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_PAGE], ANIM_PAGE_0);
            }
            if (entry->page == 1) {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_PAGE + 1], ANIM_PAGE_1_CHOSEN);
            } else {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_PAGE + 1], ANIM_PAGE_1);
            }
            if (entry->page == 2) {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_PAGE + 2], ANIM_PAGE_2_CHOSEN);
            } else {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_PAGE + 2], ANIM_PAGE_2);
            }
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_LEFT], ANIM_LEFT);
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_RIGHT], ANIM_RIGHT);
        }
    }

    if (action == ACTION_PRESS) {
        if (entry->row == ROW_OK && entry->column == COLUMN_BUTTONS) {
            u16 dialogFlags;
            u8 numSpaces;
            s32 length;
            s32 message;

            if (entry->onSubScreen & 1) {
                dialogFlags = 0;
            } else {
                dialogFlags = DIALOG_MAIN;
            }
            numSpaces = 0;
            length = entry->length;
            for (i = 0; i < length; i++) {
                if (entry->text[i] == LETTER_SPACE) {
                    numSpaces++;
                }
            }
            if (length != 0 && numSpaces != length && entry->mode <= NAME_ENTRY_FARM) {
                TextInsert_ClearAll();
                TextInsert_SetText(0, entry->text);
                message = NO_QUESTION;
                switch (entry->mode) {
                case NAME_ENTRY_PLAYER:
                    message = TEXT_ASK_PLAYER;
                    break;
                case NAME_ENTRY_DIGIMON:
                    TextInsert_SetText(
                        1, Species_GetName(((DigimonData *)Digimon_Find(NameEntry_GetDigimonId()))->species));
                    message = TEXT_ASK_DIGIMON;
                    break;
                case NAME_ENTRY_FRIEND:
                    break;
                case NAME_ENTRY_FARM:
                    message = TEXT_ASK_FARM;
                    break;
                }
                if (message != NO_QUESTION) {
                    Dialog_OpenSystemText(message, 1, -1, entry->bgPalette + 5, entry->spritePalette + 3, dialogFlags);
                    entry->state = ENTRY_WAIT_ANSWER;
                    Sound_PlayEffect(SOUND_CONFIRM);
                } else {
                    entry->state = ENTRY_CLOSE;
                    Sound_PlayEffect(SOUND_CONFIRM);
                }
            } else if (entry->mode == NAME_ENTRY_FRIEND_CODE) {
                Sound_PlayEffect(SOUND_CONFIRM);
                entry->state = ENTRY_CLOSE;
            } else if (entry->mode == NAME_ENTRY_SECRET_CODE) {
                s32 code = -1;

                if (length == entry->maxLength && numSpaces != length) {
                    code = NameEntry_FindCode(entry);
                }
                if (code >= 0) {
                    s32 flag = code + FLAG_CODE_USED;

                    if (Flag_Test(flag) == 0) {
                        Sound_PlayEffect(SOUND_CODE_ACCEPTED);
                        Flag_Set(flag);
                        message = TEXT_CODE_ACCEPTED;
                    } else {
                        message = TEXT_CODE_USED;
                        Sound_PlayEffect(SOUND_ERROR);
                    }
                } else {
                    message = TEXT_CODE_WRONG;
                    Sound_PlayEffect(SOUND_ERROR);
                }
                Dialog_OpenSystemText(message, 1, -1, entry->bgPalette + 5, entry->spritePalette + 3,
                                      dialogFlags | DIALOG_NO_QUESTION);
                entry->state = ENTRY_WAIT_NOTICE;
            } else {
                Sound_PlayEffect(SOUND_ERROR);
            }
        } else {
            if (entry->column <= COLUMN_LAST_LETTER) {
                u8 letter;
                u16 *letters = gNameEntryLetters;

                entry->page = 2;
                letter = entry->column;
                if (letter >= KEYBOARD_GAP) {
                    letter++;
                }
                entry->text[entry->caret] = letters[entry->row * KEYBOARD_COLUMNS + letter];
            } else {
                entry->page = 2;
                entry->text[entry->caret] = gNameEntryDigits[(entry->column - COLUMN_DIGITS) + entry->row * DIGIT_COLUMNS];
            }
            entry->caret++;
            if (entry->maxLength <= entry->caret) {
                entry->caret = entry->maxLength - 1;
            }
            for (i = 0; i < entry->maxLength; i++) {
                /* The same test twice is on purpose, don't simplify it: the ROM works index and literal out again for the
                   store (at +0xa84, +0xa9c). Reason and evidence: see 0x02056EF0. */
                if (entry->text[i] == LETTER_END || entry->text[i] == LETTER_END) {
                    entry->length = i;
                    entry->text[i] = LETTER_END;
                    break;
                }
            }
            if (i == entry->maxLength) {
                entry->length = entry->maxLength;
                entry->text[entry->length] = LETTER_END;
            }
            NameEntry_DrawText(entry);
            for (i = 0; i < entry->maxLength; i++) {
                if (i == entry->caret) {
                    QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], ANIM_CARET);
                    QueuedSprite_SetOrder(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], 0);
                } else {
                    QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], ANIM_UNDERSCORE);
                    QueuedSprite_SetOrder(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], 1);
                }
            }
            Sound_PlayEffect(SOUND_CONFIRM);
        }
    } else if (action == ACTION_DELETE) {
        /* the same test twice is on purpose, as above (at +0xb74, +0xb90) */
        if (entry->text[entry->caret] == LETTER_END || entry->text[entry->caret] == LETTER_END) {
            if (entry->caret != 0) {
                entry->text[entry->caret] = LETTER_END;
                entry->caret--;
                entry->text[entry->caret] = LETTER_END;
            }
        } else {
            for (i = entry->caret; i < entry->maxLength; i++) {
                entry->text[i] = entry->text[i + 1];
            }
            if (entry->text[i] != LETTER_END) {
                entry->text[i] = LETTER_END;
            }
        }
        NameEntry_DrawText(entry);
        for (i = 0; i < entry->maxLength; i++) {
            if (i == entry->caret) {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], ANIM_CARET);
                QueuedSprite_SetOrder(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], 0);
            } else {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], ANIM_UNDERSCORE);
                QueuedSprite_SetOrder(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], 1);
            }
        }
        if (entry->length != 0) {
            entry->length--;
        }
        Sound_PlayEffect(SOUND_CANCEL);
    }

    if (entry->column != oldColumn || entry->row != oldRow) {
        s16 x;
        s16 y;

        x = y = -1;
        QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_DELETE], ANIM_DELETE);
        QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_OK], ANIM_OK);
        if (entry->row == ROW_DELETE && entry->column == COLUMN_BUTTONS) {
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_DELETE], ANIM_DELETE_CHOSEN);
        } else if (entry->row == ROW_OK && entry->column == COLUMN_BUTTONS) {
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_OK], ANIM_OK_CHOSEN);
        }
        if (entry->column <= COLUMN_LAST_OF_FIRST) {
            if (entry->row <= ROW_OK) {
                x = entry->column * KEY_SIZE + FIRST_BLOCK_X;
                y = entry->row * KEY_SIZE + KEYBOARD_Y;
            }
        } else if (entry->column <= COLUMN_LAST_LETTER) {
            if (entry->row <= ROW_OK) {
                x = (entry->column - COLUMN_SECOND_BLOCK) * KEY_SIZE + SECOND_BLOCK_X;
                y = entry->row * KEY_SIZE + KEYBOARD_Y;
            }
        } else if (entry->row <= ROW_LAST_DIGIT) {
            x = (entry->column - COLUMN_DIGITS) * KEY_SIZE + DIGITS_X;
            y = entry->row * KEY_SIZE + KEYBOARD_Y;
        } else if (entry->row == ROW_ARROWS) {
            if (entry->column == COLUMN_LEFT) {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_LEFT], ANIM_LEFT_CHOSEN);
            } else {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_RIGHT], ANIM_RIGHT_CHOSEN);
            }
        }
        if (oldRow == ROW_ARROWS) {
            if (oldColumn == COLUMN_LEFT) {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_LEFT], ANIM_LEFT);
            } else if (oldColumn == COLUMN_RIGHT) {
                QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_RIGHT], ANIM_RIGHT);
            }
        }
        if (action == ACTION_NONE) {
            Sound_PlayEffect(SOUND_CURSOR);
        }
        if (x != -1 && y != -1) {
            QueuedSprite_SetPos(entry->sprites[ENTRY_SPRITE_CURSOR], x, y);
            QueuedSprite_Show(entry->sprites[ENTRY_SPRITE_CURSOR]);
            return;
        } else {
            QueuedSprite_Hide(entry->sprites[ENTRY_SPRITE_CURSOR]);
            return;
        }
    }
    if (entry->caret == oldCaret) {
        return;
    }
    for (i = 0; i < entry->maxLength; i++) {
        if (i == entry->caret) {
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], ANIM_CARET);
            QueuedSprite_SetOrder(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], 0);
        } else {
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], ANIM_UNDERSCORE);
            QueuedSprite_SetOrder(entry->sprites[ENTRY_SPRITE_UNDERSCORE + i], 1);
        }
    }
    if (action != ACTION_NONE) {
        return;
    }
    Sound_PlayEffect(SOUND_CURSOR);
}

/* 0x020584DC reads the eight digits as a number and looks for it in gSecretCodes: its place there, or -1 */
s32 NameEntry_FindCode(NameEntry *entry)
{
    s32 i;
    u32 number;
    u32 factor;
    u32 code;

    number = 0;
    factor = 10000000;
    for (i = 0; i < entry->maxLength; i++) {
        number += factor * (entry->text[i] - LETTER_ZERO);
        factor /= 10;
    }
    for (code = 0; code < SECRET_CODES; code++) {
        if (number == gSecretCodes[code]) {
            return code;
        }
    }
    return -1;
}

/* 0x0205855C waits for the answer to "is this name right?": yes closes the screen, no goes back to the keyboard */
void NameEntry_WaitAnswer(NameEntry *entry)
{
    switch (Dialog_GetAnswer()) {
    case ANSWER_YES:
        Sound_PlayEffect(SOUND_CONFIRM);
        Dialog_Close();
        entry->state = ENTRY_CLOSE;
        break;
    case ANSWER_NO:
    case ANSWER_CANCELLED:
        Dialog_Close();
        if (entry->page == 0) {
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_PAGE], ANIM_PAGE_0_CHOSEN);
        } else if (entry->page == 1) {
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_PAGE + 1], ANIM_PAGE_1_CHOSEN);
        } else if (entry->page == 2) {
            QueuedSprite_SetAnim(entry->sprites[ENTRY_SPRITE_PAGE + 2], ANIM_PAGE_2_CHOSEN);
        }
        entry->state = ENTRY_INPUT;
        break;
    }
}

/* 0x020585F8 waits until the message about the secret code is confirmed, then closes the screen */
void NameEntry_WaitNotice(NameEntry *entry)
{
    if (Dialog_GetAnswer() != ANSWER_YES) {
        return;
    }
    Dialog_Close();
    entry->state = ENTRY_CLOSE;
}

/* 0x0205861C after half a second frees everything and ends the task. Deletes all queued sprites, also those of others. */
void NameEntry_Close(NameEntry *entry)
{
    s32 i;

    switch (entry->step) {
    case 0:
        entry->wait = FRAMES_WAITING;
        entry->step++;
        break;
    case 1:
        entry->wait--;
        if (entry->wait > 0) {
            return;
        }
        Graphic_Release(entry->windowGraphic);
        Window_Close(entry->titleWindow);
        Window_Close(entry->keyboardWindow);
        for (i = QUEUED_SPRITES - 1; i >= 0; i--) {
            QueuedSprite_Delete(i);
        }
        if (entry->onSubScreen & 1) {
            Font_ReleaseSlotSub(entry->normalFont);
            Font_ReleaseSlotSub(entry->wideFont);
        } else {
            Font_ReleaseSlotMain(entry->normalFont);
            Font_ReleaseSlotMain(entry->wideFont);
        }
        NameEntry_SetClosed(1);
        Task_End(Task_GetCurrent());
        entry->state = ENTRY_ENDED;
        break;
    }
}

/* 0x020586DC starts the name entry with the settings made before */
void NameEntry_Start(void)
{
    NameEntryOuterTask *task = Task_Create(NameEntry_OuterTask, 0x118);

    task->step = 0;
    task->wait = 0;
}

/* 0x02058700 */
s32 NameEntry_IsDone(void)
{
    return gNameEntrySetup.progress == NAME_ENTRY_DONE;
}

/* 0x0205871C task around the screen: opens it, waits until it is closed and lets the script go on; it also stores the name of
 * a farm */
void NameEntry_OuterTask(void)
{
    NameEntryOuterTask *task = Task_GetCurrent();

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->step) {
    case 0:
        NameEntry_SetClosed(0);
        task->wait = 32;
        task->step++;
        break;
    case 1:
        task->step++;
        break;
    case 2:
        NameEntry_Open();
        task->step++;
        break;
    case 3:
        if (gNameEntrySetup.isClosed != 0) {
            task->step++;
        }
        break;
    case 4:
        if (gNameEntrySetup.progress == NAME_ENTRY_FROM_SCRIPT) {
            Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MAP_BACK);
            if (NameEntry_GetMode() == NAME_ENTRY_FARM) {
                ScriptTask *script = Script_GetTask();
                Farm_SetName(Farm_Get(Script_GetVar(SCRIPT_VAR_FARM)), script->name);
            }
        }
        gNameEntrySetup.progress = NAME_ENTRY_DONE;
        Task_End(task);
        break;
    }
}

/* 0x02058820 */
void NameEntry_SetClosed(u8 isClosed)
{
    gNameEntrySetup.isClosed = isClosed;
}

/* 0x02058830 0 = main screen, 1 = sub screen */
u8 NameEntry_GetScreen(void)
{
    return gNameEntrySetup.onSubScreen;
}

/* 0x02058840 */
void NameEntry_UseMainScreen(void)
{
    gNameEntrySetup.onSubScreen = 0;
}

/* 0x02058854 */
void NameEntry_UseSubScreen(void)
{
    gNameEntrySetup.onSubScreen = 1;
}

/* 0x02058868 */
u8 NameEntry_GetMode(void)
{
    return gNameEntrySetup.mode;
}

/* 0x02058878 */
u8 NameEntry_GetMaxLength(void)
{
    return gNameEntrySetup.maxLength;
}

/* 0x02058888 */
u16 *NameEntry_GetBuffer(void)
{
    return gNameEntrySetup.text;
}

/* 0x02058898 what is entered (NAME_ENTRY_PLAYER ...), who waits for it (NAME_ENTRY_FROM_SCRIPT, NAME_ENTRY_FROM_MENU), and
   the buffer: it holds the old text, gets the new one and needs maxLength + 1 letters */
void NameEntry_SetUp(u8 mode, u8 caller, u8 maxLength, void *text)
{
    gNameEntrySetup.mode = mode;
    gNameEntrySetup.progress = caller;
    gNameEntrySetup.maxLength = maxLength;
    gNameEntrySetup.text = text;
}

/* 0x020588B4 */
u8 NameEntry_GetBgPalette(void)
{
    return gNameEntrySetup.bgPalette;
}

/* 0x020588C4 */
u8 NameEntry_GetSpritePalette(void)
{
    return gNameEntrySetup.spritePalette;
}

/* 0x020588D4 first palettes that the screen may use */
void NameEntry_SetPalettes(u8 bgPalette, u8 spritePalette)
{
    gNameEntrySetup.bgPalette = bgPalette;
    gNameEntrySetup.spritePalette = spritePalette;
}

/* 0x020588E8 */
u32 NameEntry_GetDigimonId(void)
{
    return gNameEntrySetup.digimonId;
}

/* 0x020588F8 the Digimon that gets the name, for the question at the end */
void NameEntry_SetDigimonId(u32 digimonId)
{
    gNameEntrySetup.digimonId = digimonId;
}
