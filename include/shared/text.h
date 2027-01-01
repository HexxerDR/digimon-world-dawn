/* Texts: finding, building and measuring them, letters and control codes. */
#ifndef SHARED_TEXT_H
#define SHARED_TEXT_H
#include "types.h"
#include "shared/common.h"

/* ---- constants ---- */

/* Letters of the texts, u16, as the pictures in font00 show them. 1 to 10 are the digits, 0x20 to 0x39 the capitals, 0x3a to 0x53 the
 * small letters */
enum {
    LETTER_SPACE = 0,
    LETTER_ZERO = 1,
    LETTER_SLASH = 0xb,
    LETTER_PERCENT = 0xc,
    LETTER_COLON = 0xd,
    LETTER_APOSTROPHE = 0xe,
    LETTER_QUOTE = 0xf,
    LETTER_MIDDLE_DOT = 0x10,
    LETTER_COMMA = 0x11,
    LETTER_PERIOD = 0x12,
    LETTER_EXCLAMATION = 0x13,
    LETTER_QUESTION = 0x14,
    LETTER_OPEN_PAREN = 0x15,
    LETTER_CLOSE_PAREN = 0x16,
    LETTER_PLUS = 0x17,
    LETTER_MINUS = 0x18,
    LETTER_EQUALS = 0x19,
    LETTER_TILDE = 0x1b,            /* behind a number: "or more" */
    LETTER_ELLIPSIS = 0x1c,
    LETTER_OPEN_BRACKET = 0x1d,     /* around names */
    LETTER_CLOSE_BRACKET = 0x1e,
    LETTER_PLUS_MINUS = 0x1f,
    LETTER_A = 0x20,
    LETTER_L = 0x2b,                /* "LV" in front of a level */
    LETTER_V = 0x35,
    LETTER_X = 0x37,
    LETTER_SMALL_A = 0x3a,
    LETTER_ARROW_RIGHT = 0x57,
    LETTER_ARROW_LEFT = 0x58,
    LETTER_ARROW_UP = 0x59,
    LETTER_ARROW_DOWN = 0x5a,
    LETTER_AND = 0x5b,
    LETTER_MONEY = 0x5c,            /* the sign for BIT */
    LETTER_FOOD = 0x5d,             /* a piece of meat, behind every amount of DigiFood */
    LETTER_FARM = 0x5e,             /* behind the name of a farm: "Is." in one picture, for Island */
    LETTER_HEART = 0x66,
    LETTER_NOTE = 0x67,
    LETTER_STAR = 0x68              /* also in front of the lines of a list */
};

/* Control codes in the texts. The colour codes and CODE_FONT_DG switch their DRAW_ flag on, the next one switches it off */
enum {
    CODE_CYAN = 0xffe6,
    CODE_SAMPLE_NUMBER = 0xffe7,    /* guess: Text_Expand puts the fixed number 112233445566 here, which looks like a test */
    CODE_ORANGE = 0xffe8,
    CODE_WHITE = 0xffe9,
    CODE_GREEN = 0xffea,
    CODE_GREY = 0xffeb,
    CODE_DIGIMON_NAME = 0xffec,
    CODE_PLAYER_NAME = 0xffed,
    CODE_RED = 0xffee,
    CODE_FONT_DG = 0xffef,
    CODE_INSERT_0 = 0xfff0,         /* 0xfff0 to 0xfff7: the texts of TextInsert_SetText and its sisters */
    CODE_INSERT_1 = 0xfff1,
    CODE_INSERT_2 = 0xfff2,
    CODE_INSERT_3 = 0xfff3,
    CODE_INSERT_4 = 0xfff4,
    CODE_INSERT_5 = 0xfff5,
    CODE_INSERT_6 = 0xfff6,
    CODE_INSERT_7 = 0xfff7,
    CODE_SKIPPED = 0xfff8,          /* no effect found */
    CODE_NEW_LINE = 0xfffd,
    CODE_PAGE_END = 0xfffe,         /* ends the text like LETTER_END, but TypedText_Task lets the player confirm first */
    LETTER_END = 0xffff
};

/* Flags of Text_FromNumber, Text_FromNumber64 and TextInsert_SetNumberWithFlags */
enum {
    NUMBER_ZEROS = 1,               /* zeros in front instead of spaces */
    NUMBER_PERCENT = 2,             /* LETTER_PERCENT behind the number */
    NUMBER_FOOD = 4,                /* LETTER_FOOD behind it */
    NUMBER_MONEY = 8                /* LETTER_MONEY behind it */
};

/* Flags of Text_FromNumberShort: which signs it writes in front */
enum {
    SIGN_MINUS = 1,
    SIGN_PLUS = 2,
    SIGN_ZERO = 4                   /* LETTER_PLUS_MINUS in front of 0 */
};

/* Third parameter of Text_MeasureWord: the whole line instead of one word */
enum {
    MEASURE_LINE = 0x10000
};

/* Flags of TypedText_Start; the last two come from the player */
enum {
    TYPED_SUB = 1,                  /* on the sub screen; TypedText_Start sets it itself for such a window */
    TYPED_ON_FRAME = 2,             /* into the frame map of the window instead of the text map */
    TYPED_ALONE = 4,                /* does not wait for the player: 70 frames for each page */
    TYPED_CONFIRMED = 8,
    TYPED_FAST = 0x10
};

/* Numbers of gSystemTexts that several files show */
enum {
    TEXT_PARTY = 0x12,
    TEXT_BANK = 0x13,               /* "DigiBank" */
    SYSTEM_TEXT_NOT_WITH_EGG = 0x45,
    TEXT_FREE_PLACE = 0x10b,        /* dashes */
    TEXT_EFFECT_WORDS = 0x123       /* plus the low byte of FarmEffect.kind */
};

/* ---- variables ---- */

extern const u16 gOamShapes[][4];       /* shape and size of a sprite for OAM. Without the number of rows: with it SpriteText_CreateMain
                                           and its neighbours load in another order */

extern const u32 gSystemTexts[];        /* the 405 texts that are always there, for Text_Get */
extern const u16 gLetterOrder[0x66];    /* place of each letter in the alphabet, for Text_Compare */
extern u16 gLoadedTextFile;             /* number of the loaded text table, 0xffff = none */
extern void *gLoadedTexts;              /* that table: distances, then texts */

/* ---- functions, by the file that defines them ---- */

/* text/texts.c */
void Text_InitNothing(void);
/* u16 * is always the address of a text, a row of halfwords up to LETTER_END */
u16 *Text_GetMenuText(s16 i);
s32 TypedText_Start(u16 *str, s32 window, s32 x, s32 y, s16 width, s16 height, u16 font, u16 flags); /* TYPED_...; returns its task */
u16 *Text_Expand(u16 *src); /* puts the inserted texts in */
void Text_WrapLines(u16 *str, void *text, s16 width); /* writes line ends into str */
/* These two return the number that the next functions take as id */
s32 SpriteText_CreateMain(void *str, s32 x, s32 y, u16 palette, u16 priority, u16 objPriority, u16 font, u16 flags);
s32 SpriteText_CreateSub(void *str, s32 x, s32 y, u16 palette, u16 priority, u16 objPriority, u16 font, u16 flags);
void SpriteText_SetPosition(s32 id, Split32 x, Split32 y); /* only the upper halves, the pixels, count */
void SpriteText_DeleteMain(s32 id);
void SpriteText_DeleteSub(s32 id);
s32 SpriteText_GetWidth(s32 id);
s32 TypedText_IsRunning(s32 id);
void TypedText_End(s32 id);
void TextFile_Open(void);
void TextFile_OpenAndLoad(s32 file);
void *TextFile_Load(s32 file);
void TextFile_Close(void);
u16 *TextFile_GetText(s32 i);
u16 *TextFile_CopyText(s32 i, u16 *dst);
void TextFile_BeginNothing(void);
u16 *Text_GetByNumber(s16 number);
u16 *TextFile_GetCopy(s16 file, s16 i);
u16 *TextFile_GetCopyFromGroup(s32 firstFile, s32 i, s32 textsPerFile);
void TextFile_EndNothing(void);
u16 *Item_GetName(s16 item);
u16 *Item_GetDescription(s16 item);
u16 *Farm_GetNameById(s32 id);
u16 *Text_GetNotice(s16 notice, u16 *insert0, u16 *insert1, u16 *insert2); /* or 0 */
u16 *Text_Get(const void *table, u32 i); /* table: distances, then texts */
u16 *Species_GetName(s16 species);
u16 *Species_GetFullName(s32 species);
u16 *Person_GetName(s16 person);
u16 *Digimon_GetNameByIndex(s16 index);
u16 *Digimon_GetNameById(s32 id);
u16 *Move_GetName(s16 move);
u16 *Move_GetDescription(s16 move);
u16 *Trait_GetName(s16 trait);
u16 *Trait_GetDescription(s16 trait);
/* These return the place behind what they have written. flags: NUMBER_..., of the last SIGN_... */
u16 *Text_Copy(u16 *src, u16 *dst);
u16 *Text_FromNumber(u32 value, s32 digits, u16 *dst, u32 flags);
u16 *Text_FromNumber64(unsigned long long value, s32 digits, u16 *dst, u32 flags);
u16 *Text_FromSignedNumber(s32 value, s32 digits, u16 *dst);
u16 *Text_FromNumberShort(s32 value, u16 *dst, u32 flags);
s32 Text_CountLetters(const u16 *str);
s32 Text_GetLineWidth(const u16 *str, void *text);
s32 Text_CountLines(u16 *str);
void TextInsert_ClearAll(void);
/* insert: 0 to 7, for CODE_INSERT_0 ... */
u16 *TextInsert_SetText(s16 insert, u16 *str);
u16 *TextInsert_SetNumber(s16 insert, s32 value, s32 digits);
void TextInsert_SetNumberShort(s16 insert, s32 value);
u16 *TextInsert_SetNumberWithFlags(s16 insert, u32 value, s32 digits, u32 flags); /* NUMBER_... */
u16 *Family_GetName(u32 family);
u16 *Personality_GetName(u32 personality);
u16 *Stage_GetName(u16 stage);
u16 *GrowthType_GetName(u32 type);
u16 *TamerRank_GetName(u32 rank);
u16 *Place_GetName(u16 place);
u16 *Text_GetSystemText(u16 i);
u16 *Farm_GetBoardName(u16 board);
u16 *Training_GetName(u16 i);
u16 *Goods_GetName(u16 goods);
u16 *Wireless_GetText(u16 i);
u16 *Help_GetText(s32 i);

#endif
