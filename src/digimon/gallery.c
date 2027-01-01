/* Gallery_: the list of all species (overlay 7, 0x0229DC28-0x022A42C4), opened from the tamer info (tamer_info.c). The
 * pictures of the game call it "DigimonGallery".
 * First the list on the main screen, with a dial that chooses its order (Digimon No., Scan, Species, Name), and on the sub
 * screen how many species were encountered and allied. A chosen species gets its picture and a menu on the main screen
 * (Profile, Scan Info, View Stats, Return to List) and its texts on the sub screen. View Stats is a screen of its own
 * (0x0229AE90), for which this one is taken away and made again.
 *
 *   .rodata 0x022A4668-0x022A474C  areas for the stylus (x, y, width, height), sprites of the menu, places of the list rows
 *   .bss    0x022A4880-0x022A4CA0  sorted by size: 6 halfwords, 5 words, then the arrays
 * Evidence that the .bss is one file: every variable of it is reached from 0x022A4880 (0x022A4980 and 0x022A4A80 are that
 * start + 0x100 and + 0x200, for the short offsets of the halfword loads).
 * No flags: with -ipa file the unread tables fall away and the variables stand in another order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/background_files.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/digimon_tables.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/maps.h"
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
#include "shared/video.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* GalleryTask.state */
enum {
    GALLERY_OPEN_LIST = 0,
    GALLERY_FADE_IN = 1,
    GALLERY_SLIDE_LIST = 2,
    GALLERY_START_LIST = 3,
    GALLERY_LIST_READY = 4,
    GALLERY_LIST = 10,                  /* waits for a choice, see Gallery_OnRowCursor */
    GALLERY_CLOSE_LIST = 11,            /* a species was chosen */
    GALLERY_LIST_CLOSED = 12,
    GALLERY_OPEN_SPECIES = 20,
    GALLERY_SLIDE_LIST_OUT = 21,
    GALLERY_SLIDE_PICTURE = 22,
    GALLERY_SEND_WALKER = 23,
    GALLERY_SLIDE_MENU = 24,
    GALLERY_SPECIES_READY = 25,
    GALLERY_START_SPECIES = 30,
    GALLERY_SPECIES = 31,               /* waits for a choice, see Gallery_OnMenuCursor */
    GALLERY_LEAVE = 900,
    GALLERY_LEAVE_FREE = 901,
    GALLERY_LEAVE_END = 902,
    GALLERY_BACK = 1030,                /* back to the list */
    GALLERY_BACK_SHRINK = 1031,
    GALLERY_BACK_SLIDE = 1032,
    GALLERY_BACK_SLIDE_WAIT = 1033,
    GALLERY_BACK_DONE = 1034,
    GALLERY_STATS = 2030,               /* View Stats */
    GALLERY_STATS_OPEN = 2031,
    GALLERY_STATS_WAIT = 2032,
    GALLERY_REOPEN_PICTURE = 2033,      /* back from it */
    GALLERY_REOPEN_INFO = 2034,
    GALLERY_REOPEN_TEXTS = 2035,
    GALLERY_REOPEN_CURSORS = 2036,
    GALLERY_REOPEN_FADE_IN = 2037,
    GALLERY_REOPEN_FADE_WAIT = 2038,
    GALLERY_REOPEN_DONE = 2039
};

/* GalleryTask.tab: the notches of the dial, also the numbers in tabSprites, but there in the order number, name, family,
 * scan */
enum {
    TAB_BETWEEN = -1,                   /* the dial is not at a notch */
    TAB_NUMBER = 0,                     /* "Digimon No." */
    TAB_SCAN = 1,                       /* "Scan" */
    TAB_FAMILY = 2,                     /* "Species" */
    TAB_NAME = 3                        /* "Name" */
};

/* GalleryData.lists, and two numbers in them instead of a species: what a list task knows as -2 and -1, here in 16 bits */
enum {
    LIST_BY_NUMBER = 0,
    LIST_BY_NAME = 1,
    LIST_BY_FAMILY = 2,
    LIST_BY_SCAN = 3,
    LIST_NOTHING = 4,

    LIST_DASHES = (u16)TEXT_LIST_DASHES,    /* a species the player has not met */
    LIST_EMPTY = (u16)TEXT_LIST_EMPTY
};

/* GalleryTask.choice and page: the menu of a species */
enum {
    MENU_PROFILE = 0,
    MENU_SCAN_INFO = 1,
    MENU_VIEW_STATS = 2,
    MENU_RETURN = 3,
    MENU_ROWS = 4
};

/* GalleryTask.turn: L and R turn the dial by one notch */
enum {
    TURN_NONE = 0,
    TURN_L = 1,
    TURN_R = 2
};

/* GalleryTask.walkerState */
enum {
    WALKER_NONE = 0,                    /* no figure, or it stands */
    WALKER_CREATE = 1,
    WALKER_COMES = 2,
    WALKER_ARRIVED = 3,
    WALKER_LEAVE = 1001,
    WALKER_LEAVES = 1002,
    WALKER_GONE = 1003
};

/* numbers of the sprites of the main screen and of the sub screen */
enum {
    SPRITE_TITLE = 0,                   /* on both screens */
    SPRITE_ARROW_UP = 3,
    SPRITE_ARROW_DOWN = 4,
    SPRITE_GROUND = 5,                  /* the circle below the picture of the species */
    SPRITE_PROFILE = 6,
    SPRITE_SCAN_INFO = 7,
    SPRITE_VIEW_STATS = 8,
    SPRITE_RETURN = 9,
    SPRITE_SORT_LINE = 10,
    SPRITE_DIAL_ARROWS = 11,
    SPRITE_PREVIOUS = 12,
    SPRITE_NEXT = 13,
    SPRITE_BACK_HINT = 14,
    SPRITE_SMALL_TITLE = 16,
    SPRITE_BUTTON_HINTS = 17,

    SUB_GROUND = 1,
    SUB_HABITAT = 3,                    /* labels of the scan info, from here on */
    SUB_BEFRIENDED = 4,
    SUB_MET = 5,
    SUB_DEFEATED = 6,
    SUB_SCAN_DATA = 7,
    SUB_ONES = 8,                       /* the digits of the scan data */
    SUB_TENS = 9,
    SUB_HUNDREDS = 10,
    SUB_PERCENT = 11
};

/* pictures of sprites */
enum {
    IMAGE_NEXT = 0x16a,
    IMAGE_PREVIOUS = 0x16b,
    IMAGE_BACK_HINT = 0x16c,            /* only Back */
    IMAGE_SMALL_TITLE = 0x18a,          /* "DigimonGallery", in the frame at the lower edge */
    IMAGE_NO_HABITAT = 0x191,           /* "NO DATA" */
    IMAGE_TITLE = 0x1e8,                /* "DigimonGallery" */
    IMAGE_OWNED_MARK = 0x240,           /* a dot in front of the species the player has had */
    IMAGE_PROFILE = 0x248,              /* the menu; animation 1 = chosen */
    IMAGE_SCAN_INFO = 0x249,
    IMAGE_VIEW_STATS = 0x24a,
    IMAGE_RETURN = 0x24b,               /* "Return to List" */
    IMAGE_HABITAT = 0x24d,
    IMAGE_BEFRIENDED = 0x24e,           /* "Tamers Befriended" */
    IMAGE_MET = 0x24f,                  /* "Number Met" */
    IMAGE_DEFEATED = 0x250,             /* "Number Defeated" */
    IMAGE_SCAN_DATA = 0x251,
    IMAGE_PERCENT = 0x252,
    IMAGE_DIGITS = 0x253                /* animation = digit */
};

/* pictures of Background_GetFiles */
enum {
    BACKGROUND_WINDOWS = 0x7b           /* frames of the windows */
};

/* sizes and other numbers */
enum {
    LIST_ROWS = 8,
    PAGE_ROWS = 7,                      /* left and right scroll that far */
    ARROW_DELAY = 32,                   /* frames from row to row at first, then ARROW_DELAY_STEP less each time */
    ARROW_DELAY_STEP = 8,
    ARROW_DELAY_LEAST = 4,
    WHEEL_X = -96,                      /* sGalleryWheelX beside the list */
    WHEEL_X_HIDDEN = -208,
    PICTURE_X = 72,                     /* middle of the circle below the picture */
    PICTURE_Y = 144,
    MENU_X = 152,
    WALKER_X_HIDDEN = -32,
    WALKER_X = 224,
    WALKER_Y = 56,
    ROW_COLORS = 0x31,                  /* one colour for each row, so that the chosen one can shine */
    GLOW_MAX = 64,                      /* GalleryCursor.glow, 8 times the brightness */
    GLOW_STEP = 4,
    PLACE_COUNT = 20,                   /* the last habitat that has a picture */
    TEXT_GROUP_PROFILES = 24            /* text files with the profiles, 100 species in each */
};

/* ---- types ---- */

typedef struct GalleryData {
    u16 lists[5][932];      /* 0x0000: species in the order of LIST_, or LIST_DASHES, LIST_EMPTY */
    Species species[932];   /* 0x2468: SPECIES_END are filled */
    s16 wait;               /* 0x11bf8: frames in GALLERY_STATS */
    u8 pad11bfa[2];
} GalleryData;

/* the task */
typedef struct GalleryTask {
    u8 pad0[0x10];
    s32 onEnd;              /* 0x10: here always 0 */
    u8 pad14[4];
    u16 priority;           /* 0x18: of the task, handed on to the tasks that load the pictures */
    u8 pad1a[2];
    GalleryData *data;      /* 0x1c */
    u16 state;              /* 0x20: GALLERY_ */
    u8 pad22[2];
    s32 knob;               /* 0x24: sprite of the scroll bar */
    s32 scrollBar;          /* 0x28 */
    s32 list;               /* 0x2c: TextList_Create */
    s32 rowCursor;          /* 0x30: this one and the next five: cursors, -1 = none */
    s32 stepCursor;         /* 0x34: the arrows above and below the list, one row */
    s32 pageCursor;         /* 0x38: one page */
    s32 menuCursor;         /* 0x3c: menu of a species */
    s32 neighborCursor;     /* 0x40: the arrows to the previous and the next species */
    s32 pictureCursor;      /* 0x44: the picture of the species */
    s32 dial;               /* 0x48 */
    s32 tabSprites[4];      /* 0x4c: the words around the dial */
    s16 angle;              /* 0x5c: of the dial, 0 to 255 */
    u8 listWindow;          /* 0x5e: this one and the next four: windows, NO_WINDOW = none */
    u8 countWindow;         /* 0x5f: sub screen: species encountered and allied */
    u8 infoWindow;          /* 0x60: sub screen: profile or scan info */
    u8 pictureWindowSub;    /* 0x61: the same window on both screens, it comes from above through the sub screen */
    u8 pictureWindowMain;   /* 0x62 */
    s8 row;                 /* 0x63: selected row, from the first one shown */
    s8 rows;                /* 0x64: LIST_ROWS */
    u8 pad65;
    s16 top;                /* 0x66: the entry in the first row */
    s16 lastTop;            /* 0x68: the same when the list was last drawn */
    s16 topMax;             /* 0x6a: largest top */
    s16 choice;             /* 0x6c: MENU_, the selected row */
    s16 page;               /* 0x6e: MENU_, what the info window shows */
    u16 **names;            /* 0x70: Species_MakeNameTable */
    u16 *numbers;           /* 0x74: Species_MakeRunningNumbers; nothing here reads them */
    s16 tab;                /* 0x78: TAB_ */
    u8 redraw;              /* 0x7a: 1 = another species is selected, load its picture */
    u8 turn;                /* 0x7b: TURN_ */
    u16 walkerState;        /* 0x7c: WALKER_ */
    s16 openingTurn;        /* 0x7e: how far the wheel has turned while the list opens */
    s16 encountered;        /* 0x80: species registered */
    s16 allied;             /* 0x82: species owned */
    u8 pad84[4];
    s16 faded;              /* 0x88: 1 = the screens have been faded in */
} GalleryTask;

/* a CursorTask (cursor_dialogs.c) with what this screen keeps in its userData, from 0x50 on */
typedef struct GalleryCursor {
    u8 pad0[0x50];
    s16 count;              /* 0x50: frames since the last step */
    s16 delay;              /* 0x52: frames from step to step, shorter the longer the stylus stays */
    u8 pad54[6];
    s16 glow;               /* 0x5a: the selected row shines up and down: 0 to GLOW_MAX */
    s16 glowStep;           /* 0x5c */
    s16 locked;             /* 0x5e: 1 = the stylus went down outside the places, wait until it is lifted */
} GalleryCursor;

/* a written text, as in menu_panels.c */
typedef struct Text {
    s32 flags;              /* 0x00: DRAW_ */
    s16 bg;                 /* 0x04 */
    u8 pad6[4];
    s16 tile;               /* 0x0a */
    s16 font;               /* 0x0c: FONT_ */
    u8 padE[4];
    s16 width;              /* 0x12: 0 = not in use */
    s16 height;             /* 0x14 */
    u8 pad16[6];
    void *buffer;           /* 0x1c */
    void *map;              /* 0x20 */
    s32 priorities;
} Text;

/* record of Sprite_GetMain and Sub; the same fields stand in that of BattleSprite_Get (021FD930), 0x58 bytes */
typedef struct Sprite {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
    u8 pad8[0x18];
    u16 kind;           /* 0x20: only of a battle sprite: its picture, as Species_GetBattleSprite gives it */
} Sprite;

/* record of Window_Get */
typedef struct WindowRecord {
    u8 pad0[0xe];
    s16 x;              /* 0x0e: tiles */
    s16 y;
} WindowRecord;

/* the round dial and its parameters, as in background_loading.c; angles are 0 to 255 */
typedef struct Dial {
    u8 pad0[0x1e];
    u8 dragging;        /* 0x1e: the stylus holds it */
    u8 rolling;         /* 0x1f: it rolls to the next notch */
    u8 pad20[0x16];
    s16 step;           /* 0x36: angle from notch to notch */
} Dial;

/* ---- tables and variables ---- */

/* The compiler sorts all variables of the file by size with an unstable sort, so the order of the definitions decides the
 * places of those of equal size. The order here gives the ROM's places; others do too, so the original's is
 * UNDECIDABLE. */

/* No code reads the first four tables (0x022A4668-0x022A468A). Evidence that they stand in this file: their sizes run up
 * again after the previous file's last table, the first one holds the four numbers Gallery_StartPictureCursor uses, and
 * only with them does sGalleryStepAreas stand 2 bytes after a word. UNDECIDABLE: where one ends and the next begins,
 * because nothing reads them. */
/* the areas: x, y, width, height of each place */
/* 0x022A4668 the picture */
static const s16 sGalleryUnusedPictureArea[4] = {32, 8, 82, 128};
/* 0x022A4670 */
static const s16 sGalleryUnusedNumbersA[4] = {4, 8, 4, 8};
/* 0x022A4678 */
static const s16 sGalleryUnusedNumbersB[4] = {3, 3, 7, 7};
/* 0x022A4680 */
static const s16 sGalleryUnusedNumbersC[5] = {0, 4, 8, 12, 16};
/* 0x022A46AC the arrows to the previous and the next species */
static const s16 sGalleryNeighborAreas[8] = {0, 78, 32, 32, 114, 92, 32, 32};
/* 0x022A46BC both ends of the scroll bar: one page up, one page down */
static const s16 sGalleryPageAreas[8] = {232, 16, 24, 16, 232, 136, 24, 16};
/* 0x022A468A the arrows above and below the list: one row */
static const s16 sGalleryStepAreas[8] = {168, 0, 16, 16, 168, 144, 16, 16};
/* 0x022A469C */
static const s32 sGalleryMenuSprites[4] = {SPRITE_PROFILE, SPRITE_SCAN_INFO, SPRITE_VIEW_STATS, SPRITE_RETURN};
/* 0x022A46CC x, y of the text of each row, in tiles of the window */
static const s16 sGalleryRowPlaces[16] = {2, 1, 2, 3, 2, 5, 2, 7, 2, 9, 2, 11, 2, 13, 2, 15};
/* 0x022A46EC */
static const s16 sGalleryMenuAreas[16] = {
    152, 64, 88, 16, 152, 80, 88, 16,
    152, 96, 88, 16, 152, 112, 88, 16,
};
/* 0x022A470C */
static const s16 sGalleryRowAreas[32] = {
    128, 16, 96, 16, 128, 32, 96, 16,
    128, 48, 96, 16, 128, 64, 96, 16,
    128, 80, 96, 16, 128, 96, 96, 16,
    128, 112, 96, 16, 128, 128, 96, 16,
};

/* 0x022A4920 Gallery_StartMove: the variables that move, sGalleryMoveSteps their steps, sGalleryMoveTargets their targets */
static s16 *sGalleryMoveVariables[8] = { 0 };
/* 0x022A4940 "Number Met" and "Number Defeated" as text */
static u16 sGalleryNumberTexts[2][8] = { 0 };
/* 0x022A4960 IMAGE_OWNED_MARK of each row */
static s32 sGalleryRowSprites[8] = { 0 };
/* the unused texts are cleared and freed, but nothing is ever written into them */
/* 0x022A4980 */
static Text sGalleryUnusedTextA = { 0 };
/* 0x022A49A8 */
static Text sGalleryProfileText = { 0 };
/* 0x022A49D0 */
static Text sGalleryNameText = { 0 };
/* 0x022A49F8 */
static Text sGalleryFullNameText = { 0 };
/* 0x022A4A20 */
static Text sGalleryCountsText = { 0 };
/* 0x022A4A48 */
static Text sGalleryUnusedTextD = { 0 };
/* 0x022A4A70 */
static Text sGalleryUnusedTextC = { 0 };
/* 0x022A4A98 */
static Text sGalleryUnusedTextB = { 0 };
/* 0x022A48C0 */
static s32 sGalleryUnusedWords[6] = { 0 };
/* 0x022A48D8 the round picture of the dial, on the background that can turn */
static BgGraphics sGalleryWheel = { 0 };
/* 0x022A48F0 the pattern behind everything, both screens */
static BgGraphics sGalleryBackground = { 0 };
/* 0x022A4908 the frame at the lower edge of the main screen */
static BgGraphics sGalleryHelpFrame = { 0 };
/* 0x022A4B60 */
static Text sGalleryRowTexts[8] = { 0 };
/* 0x022A4AC0 */
static Text sGalleryUnusedTexts[4] = { 0 };
/* 0x022A4880 place of the wheel */
static s16 sGalleryWheelX = 0;
/* 0x022A4882 how far the picture of the species and its circle have come down through the two screens */
static s16 sGalleryPictureX = 0;
/* 0x022A488A the same for the title, which goes up and out */
static s16 sGalleryTitleX = 0;
/* 0x022A4884 */
static s16 sGalleryWheelY = 0;
/* 0x022A4886 */
static s16 sGalleryPictureY = 0;
/* 0x022A4888 */
static s16 sGalleryTitleY = 0;
/* 0x022A488C */
static s32 sGalleryHabitatSprite = 0;
/* 0x022A4890 the list of the current tab */
static u16 *sGalleryTabList = 0;
/* 0x022A4894 0 = the screen is closed */
static GalleryTask *sGalleryTask = 0;
/* 0x022A4898 */
static s32 sGalleryPaletteCycleMain = 0;
/* 0x022A489C */
static s32 sGalleryPaletteCycleSub = 0;
/* 0x022A48A0 */
static s16 sGalleryMoveSteps[8] = { 0 };
/* 0x022A48B0 */
static s16 sGalleryMoveTargets[8] = { 0 };

/* ---- the functions of this file ---- */

void Gallery_Free(GalleryTask *task);
void Gallery_Reopen(void);
void Gallery_FreeScreen(GalleryTask *task);
void Gallery_Task(void);
void Gallery_UpdateTab(GalleryTask *task);
void Gallery_PlaceTabs(GalleryTask *task);
void Gallery_RequestPicture(void);
void Gallery_UpdatePicture(GalleryTask *task);
void Gallery_PlacePicture(void);
void Gallery_StartWalker(void);
void Gallery_EndWalker(void);
void Gallery_UpdateWalker(GalleryTask *task);
void Gallery_PlaceSprites(GalleryTask *task);
void Gallery_LoadBackgrounds(void);
void Gallery_FreeBackgrounds(void);
void Gallery_ShowBackgrounds(void);
void Gallery_ClearVideo(void);
void Gallery_LoadWheel(void);
void Gallery_FreeWheel(void);
void Gallery_ShowWheel(void);
void Gallery_ShowHabitatPicture(GalleryTask *task);
void Gallery_DeleteHabitatPicture(void);
void Gallery_DoNothing(void);
void Gallery_HideHabitatPicture(void);
void Gallery_LoadWindowGraphics(void);
void Gallery_OpenListWindow(GalleryTask *task);
void Gallery_CloseListWindow(GalleryTask *task);
BOOL Gallery_SlideListWindowIn(GalleryTask *task);
BOOL Gallery_SlideListWindowOut(GalleryTask *task);
void Gallery_OpenCountWindow(GalleryTask *task);
void Gallery_CloseCountWindow(GalleryTask *task);
BOOL Gallery_SlideCountWindowIn(GalleryTask *task);
void Gallery_OpenPictureWindowSub(GalleryTask *task);
void Gallery_ClosePictureWindowSub(GalleryTask *task);
BOOL Gallery_SlidePictureWindowSub(GalleryTask *task);
void Gallery_OpenPictureWindowMain(GalleryTask *task);
BOOL Gallery_SlidePictureWindowMain(GalleryTask *task);
void Gallery_OpenInfoWindow(GalleryTask *task);
s32 Gallery_SlideInfoWindowIn(GalleryTask *task);
void Gallery_ClearInfoWindow(GalleryTask *task);
void Gallery_CreateDial(GalleryTask *task);
void Gallery_DeleteDial(GalleryTask *task);
void Gallery_CreateScrollBar(GalleryTask *task);
void Gallery_DeleteScrollBar(GalleryTask *task);
void Gallery_CreateList(GalleryTask *task);
void Gallery_DeleteList(GalleryTask *task);
void Gallery_StartPageCursor(GalleryTask *task);
void Gallery_EndPageCursor(GalleryTask *task);
void Gallery_OnPageCursor(s32 result, s32 place, GalleryCursor *cursor);
void Gallery_StartStepCursor(GalleryTask *task);
void Gallery_EndStepCursor(GalleryTask *task);
void Gallery_OnStepCursor(s32 result, s32 place, GalleryCursor *cursor);
void Gallery_StartRowCursor(GalleryTask *task);
void Gallery_EndRowCursor(GalleryTask *task);
void Gallery_OnRowCursor(s32 result, s32 place, GalleryCursor *cursor);
void Gallery_StartMenuCursor(GalleryTask *task);
void Gallery_EndMenuCursor(GalleryTask *task);
void Gallery_OnMenuCursor(s32 result, s32 place, GalleryCursor *cursor);
void Gallery_StartNeighborCursor(GalleryTask *task);
void Gallery_EndNeighborCursor(GalleryTask *task);
void Gallery_OnNeighborCursor(s32 result, s32 place, GalleryCursor *cursor);
void Gallery_StartPictureCursor(GalleryTask *task);
void Gallery_EndPictureCursor(GalleryTask *task);
void Gallery_OnPictureCursor(s32 result, s32 place, GalleryCursor *cursor);
s32 Gallery_IsTouchInAreas(const s16 *areas, s32 count);
s16 Gallery_CountEntries(void);
void Gallery_ListByNumber(u16 *out);
void Gallery_ListByName(u16 *out);
void Gallery_ListByFamily(u16 *out);
void Gallery_ListByScanData(u16 *out);
void Gallery_ListNothing(u16 *out);
Species *Gallery_GetSpecies(s32 id);
void Gallery_CopySpecies(GalleryTask *task);
void Gallery_LoadFonts(void);
void Gallery_ReleaseFonts(void);
void Gallery_ShowFullName(GalleryTask *task);
void Gallery_FreeFullName(void);
void Gallery_ShowName(GalleryTask *task);
void Gallery_FreeName(void);
void Gallery_BeginProfile(void);
void Gallery_EndProfile(void);
void Gallery_ShowProfile(GalleryTask *task);
void Gallery_FreeProfile(void);
void Gallery_DrawCounts(GalleryTask *task);
void Gallery_FreeCounts(void);
void Gallery_ShowCounts(GalleryTask *task);
void Gallery_FreeCountTexts(void);
void Gallery_ShowScanInfo(GalleryTask *task);
void Gallery_FreeScanInfo(void);
void Gallery_CreateMenu(void);
void Gallery_DeleteMenu(void);
void Gallery_CreateScanLabels(void);
void Gallery_ShowScanLabels(void);
void Gallery_HideScanLabels(void);
void Gallery_SetScanDigits(GalleryTask *task);
u8 Gallery_SlideMenuIn(void);
void Gallery_StartMove(s32 move, s16 *value, s16 target, s16 step);
s32 Gallery_StepMove(s32 move);
void Gallery_DrawRowNumber(u16 number, s16 x, s16 y, s16 tile, u8 window);

/* ---- functions ---- */

/* 0x0229DC28 1 = the screen is closed */
u8 Gallery_IsClosed(void)
{
    return sGalleryTask == 0;
}

/* frees the memory of a field of the task; the second test is needed for the same bytes */
#define FREE(field) do { \
    void *memory = task->field; \
    if (memory != 0) { \
        if (memory != 0) { \
            Heap_CountFree(); \
        } \
        NNS_FndFreeToExpHeap(gHeap, memory); \
        task->field = 0; \
    } \
} while (0)

/* closes a window at once if it is there */
#define CLOSE(field) do { \
    if (task->field != NO_WINDOW) { \
        Window_Close(task->field); \
        task->field = NO_WINDOW; \
    } \
} while (0)

/* ends a cursor if it is there */
#define END(field) do { \
    if (task->field != -1) { \
        Cursor_End(task->field); \
        task->field = -1; \
    } \
} while (0)

/* 0x0229DC48 frees everything when the screen is left */
void Gallery_Free(GalleryTask *task)
{
    GalleryData *data = task->data;

    if (data != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, data);
    task->data = 0;
    FREE(names);
    FREE(numbers);
    PaletteCycle_StopSub(sGalleryPaletteCycleSub);
    PaletteCycle_StopMain(sGalleryPaletteCycleMain);
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
    BattleSprite_End();
    Character_RemoveAllSub();
    Character_StopSub();
    Gallery_DeleteScrollBar(task);
    Gallery_FreeBackgrounds();
    Gallery_FreeWheel();
    Gallery_DeleteHabitatPicture();
    Gallery_DeleteDial(task);
    CLOSE(listWindow);
    CLOSE(countWindow);
    CLOSE(pictureWindowSub);
    CLOSE(pictureWindowMain);
    CLOSE(infoWindow);
    END(pageCursor);
    END(stepCursor);
    END(rowCursor);
    END(menuCursor);
    END(neighborCursor);
    END(pictureCursor);
    Gallery_DeleteList(task);
    Gallery_FreeFullName();
    Gallery_FreeName();
    Gallery_EndProfile();
    Gallery_FreeProfile();
    Gallery_FreeCounts();
    Gallery_FreeCountTexts();
    Gallery_FreeScanInfo();
    Graphic_ReleaseAll();
}

/* memory from the heap, counted for the statistics of the heap. align below 0 = from the end of the heap */
static inline void *Alloc(u32 size, s32 align)
{
    void *memory = NNS_FndAllocFromExpHeapEx(gHeap, size, align);

    if (memory) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded()) {
        u32 used = Heap_GetUsedSize();

        gHeapPeak = (used > gHeapPeak) ? used : gHeapPeak;
    }
    return memory;
}

/* 0x0229DE7C opens the screen: the task, copies of all species records, the five lists, backgrounds and sprites */
void Gallery_Open(void)
{
    GalleryTask *task;
    GalleryData *data;

    Overlay_Load(OVERLAY_OV01);
    Overlay_Load(OVERLAY_OV07);

    __clear(sGalleryUnusedWords, sizeof(sGalleryUnusedWords));
    sGalleryHabitatSprite = -1;
    __clear(sGalleryUnusedTexts, sizeof(sGalleryUnusedTexts));
    __clear(&sGalleryCountsText, sizeof(sGalleryCountsText));
    __clear(&sGalleryFullNameText, sizeof(sGalleryFullNameText));
    __clear(&sGalleryNameText, sizeof(sGalleryNameText));
    __clear(&sGalleryProfileText, sizeof(sGalleryProfileText));
    __clear(&sGalleryUnusedTextB, sizeof(sGalleryUnusedTextB));
    __clear(&sGalleryUnusedTextD, sizeof(sGalleryUnusedTextD));
    __clear(sGalleryRowTexts, sizeof(sGalleryRowTexts));

    Screen_SetMode(8);
    Character_StartSizedSub(64);
    BattleSprite_Start(512, -1);
    BattleSprite_Start(-1, 512);

    task = Task_Create(Gallery_Task, 0x11d);
    sGalleryTask = task;
    task->onEnd = 0;
    task->faded = 0;

    data = Alloc(sizeof(GalleryData), 4);
    task->data = data;
    memset(data, 0, sizeof(GalleryData));

    Gallery_CopySpecies(task);
    sGalleryTabList = task->data->lists[LIST_BY_NUMBER];
    Gallery_ListByNumber(task->data->lists[LIST_BY_NUMBER]);
    Gallery_ListByName(task->data->lists[LIST_BY_NAME]);
    Gallery_ListByFamily(task->data->lists[LIST_BY_FAMILY]);
    Gallery_ListByScanData(task->data->lists[LIST_BY_SCAN]);
    Gallery_ListNothing(task->data->lists[LIST_NOTHING]);

    task->dial = -1;
    task->angle = 0;
    task->listWindow = NO_WINDOW;
    task->row = 0;
    task->rows = LIST_ROWS;
    task->top = 0;
    task->lastTop = -1;
    task->topMax = SPECIES_END - task->rows;
    task->redraw = 0;
    task->walkerState = WALKER_NONE;
    task->tab = TAB_NUMBER;
    task->turn = TURN_NONE;
    task->openingTurn = 0;
    task->allied = Species_CountOwned();
    task->encountered = Species_CountRegistered();

    task->scrollBar = -1;
    task->list = -1;
    task->rowCursor = -1;
    task->stepCursor = -1;
    task->pageCursor = -1;
    task->menuCursor = -1;
    task->neighborCursor = -1;
    task->pictureCursor = -1;
    task->dial = -1;
    task->listWindow = NO_WINDOW;
    task->countWindow = NO_WINDOW;
    task->pictureWindowSub = NO_WINDOW;
    task->pictureWindowMain = NO_WINDOW;
    task->infoWindow = NO_WINDOW;
    task->names = 0;
    task->numbers = 0;

    Gallery_LoadBackgrounds();
    Gallery_ShowBackgrounds();

    sGalleryPictureX = 0;
    sGalleryPictureY = 0;
    sGalleryTitleX = 0;
    sGalleryTitleY = 0;
    sGalleryWheelX = 0;
    sGalleryWheelY = 0;

    Gallery_LoadFonts();
    Gallery_LoadWheel();
    Gallery_ShowWheel();

    sGalleryWheelX = WHEEL_X_HIDDEN;
    Background_SetAffineScrollMain(WHEEL_X_HIDDEN, sGalleryWheelY);

    Sprite_CreateAtMain(IMAGE_SMALL_TITLE, 164, 176, 12, 0, SPRITE_SMALL_TITLE);
    Sprite_SetPriorityMain(SPRITE_SMALL_TITLE, 0);
    Sprite_CreateAtMain(IMAGE_TITLE, 0, 0, 0, 0, SPRITE_TITLE);
    Sprite_CreateAtSub(IMAGE_TITLE, 0, 288, 0, 0, SPRITE_TITLE);
    Sprite_CreateAtMain(IMAGE_GROUND, PICTURE_X, -PICTURE_Y, 5, 0, SPRITE_GROUND);
    Sprite_SetPriorityMain(SPRITE_GROUND, 1);
    Sprite_CreateAtSub(IMAGE_GROUND, PICTURE_X, PICTURE_Y, 1, 0, SUB_GROUND);
    Sprite_SetPrioritySub(5, 0);                    /* not SUB_GROUND: the number that the circle has on the main screen */

    task->tabSprites[0] = Sprite_CreateMain(IMAGE_TAB_NUMBER, 0, 0, 2, 0);
    task->tabSprites[1] = Sprite_CreateMain(IMAGE_TAB_NAME, 0, 0, 2, 0);
    task->tabSprites[2] = Sprite_CreateMain(IMAGE_TAB_FAMILY, 0, 0, 2, 0);
    task->tabSprites[3] = Sprite_CreateMain(IMAGE_TAB_SCAN, 0, 0, 2, 0);

    Sprite_CreateAtMain(IMAGE_SORT_LINE, 78, 92, 7, 0, SPRITE_SORT_LINE);
    Sprite_CreateAtMain(IMAGE_DIAL_ARROWS, 68, 58, 8, 0, SPRITE_DIAL_ARROWS);
    Sprite_AddFlagsMain(SPRITE_DIAL_ARROWS, SPRITE_HIDDEN);
    Sprite_SetPriorityMain(SPRITE_DIAL_ARROWS, 1);
    Gallery_CreateScanLabels();
    Sprite_CreateAtMain(IMAGE_BACK_HINT, 12, 168, 10, 0, SPRITE_BACK_HINT);
    Sprite_CreateAtMain(IMAGE_BUTTON_HINTS, 68, 168, 10, 0, SPRITE_BUTTON_HINTS);
    Palette_LockMain();
    Palette_LockSub();
}

/* 0x0229E3C8 makes backgrounds, sprites and the menu of the species again after View Stats; the task and its lists are still
 * there */
void Gallery_Reopen(void)
{
    GalleryTask *task;
    Sprite *sprite;

    Screen_SetMode(8);
    BattleSprite_Start(512, -1);
    BattleSprite_Start(-1, 512);
    Character_StartSizedSub(64);
    task = sGalleryTask;
    Gallery_LoadBackgrounds();
    Gallery_ShowBackgrounds();
    Gallery_LoadFonts();
    Gallery_LoadWheel();
    Gallery_ShowWheel();
    sGalleryWheelX = WHEEL_X_HIDDEN;
    Background_SetAffineScrollMain(WHEEL_X_HIDDEN, sGalleryWheelY);
    Sprite_CreateAtMain(IMAGE_SMALL_TITLE, 164, 176, 12, 0, SPRITE_SMALL_TITLE);
    Sprite_SetPriorityMain(SPRITE_SMALL_TITLE, 0);
    Sprite_CreateAtMain(IMAGE_TITLE, 0, 0, 0, 0, SPRITE_TITLE);
    Sprite_CreateAtSub(IMAGE_TITLE, 0, 288, 0, 0, SPRITE_TITLE);
    Sprite_CreateAtMain(IMAGE_GROUND, PICTURE_X, -PICTURE_Y, 5, 0, SPRITE_GROUND);
    Sprite_SetPriorityMain(SPRITE_GROUND, 1);
    Sprite_CreateAtSub(IMAGE_GROUND, sGalleryPictureX + PICTURE_X, sGalleryPictureY + PICTURE_Y, 1, 0, SUB_GROUND);
    Sprite_SetPrioritySub(5, 0);                    /* not SUB_GROUND: the number that the circle has on the main screen */
    task->tabSprites[0] = Sprite_CreateMain(IMAGE_TAB_NUMBER, 0, 0, 2, 0);
    task->tabSprites[1] = Sprite_CreateMain(IMAGE_TAB_NAME, 0, 0, 2, 0);
    task->tabSprites[2] = Sprite_CreateMain(IMAGE_TAB_FAMILY, 0, 0, 2, 0);
    task->tabSprites[3] = Sprite_CreateMain(IMAGE_TAB_SCAN, 0, 0, 2, 0);
    Sprite_CreateAtMain(IMAGE_SORT_LINE, 78, 92, 7, 0, SPRITE_SORT_LINE);
    Sprite_CreateAtMain(IMAGE_DIAL_ARROWS, 68, 58, 8, 0, SPRITE_DIAL_ARROWS);
    Sprite_AddFlagsMain(SPRITE_DIAL_ARROWS, SPRITE_HIDDEN);
    Sprite_SetPriorityMain(SPRITE_DIAL_ARROWS, 1);
    Gallery_CreateScanLabels();
    Gallery_CreateMenu();
    sprite = Sprite_GetMain(SPRITE_PROFILE);
    sprite->x = MENU_X;
    sprite = Sprite_GetMain(SPRITE_SCAN_INFO);
    sprite->x = MENU_X;
    sprite = Sprite_GetMain(SPRITE_VIEW_STATS);
    sprite->x = MENU_X;
    sprite = Sprite_GetMain(SPRITE_RETURN);
    sprite->x = MENU_X;
    Sprite_CreateAtMain(IMAGE_BACK_HINT, 12, 168, 10, 0, SPRITE_BACK_HINT);
    Sprite_CreateAtMain(IMAGE_BUTTON_HINTS, 68, 168, 10, 0, SPRITE_BUTTON_HINTS);
    Gallery_StartWalker();
    Palette_LockMain();
    Palette_LockSub();
    task->state++;
}

/* 0x0229E688 takes the screen away for View Stats; the task and its lists stay */
void Gallery_FreeScreen(GalleryTask *task)
{
    FREE(names);
    FREE(numbers);
    PaletteCycle_StopSub(sGalleryPaletteCycleSub);
    PaletteCycle_StopMain(sGalleryPaletteCycleMain);
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
    BattleSprite_End();
    Character_RemoveAllSub();
    Character_StopSub();
    Gallery_FreeBackgrounds();
    Gallery_FreeWheel();
    Gallery_DeleteHabitatPicture();
    Gallery_DeleteDial(task);
    CLOSE(listWindow);
    CLOSE(countWindow);
    CLOSE(pictureWindowSub);
    CLOSE(pictureWindowMain);
    CLOSE(infoWindow);
    END(pageCursor);
    END(stepCursor);
    END(rowCursor);
    END(menuCursor);
    END(neighborCursor);
    END(pictureCursor);
    Gallery_ReleaseFonts();
    Gallery_FreeFullName();
    Gallery_FreeName();
    Gallery_EndProfile();
    Gallery_FreeProfile();
    Gallery_FreeScanInfo();
    Gallery_FreeCounts();
    Gallery_FreeCountTexts();
    Graphic_ReleaseAll();
    Gallery_ClearVideo();
}

/* 0x0229E88C the task, one step of GALLERY_ per frame; then places the wheel, the pictures and the sprites that move */
void Gallery_Task(void)
{
    s32 windowDone;             /* these four: 1 = has arrived; what moves is different in each state */
    GalleryTask *task;
    s32 moveDone;
    s32 otherDone;
    s32 lastDone;
    s16 angle;
    Dial *dial;
    s32 i;
    s32 no;
    WindowRecord *window;
    WindowShrinkSetup shrinkCounts;
    WindowShrinkSetup shrink;

    task = Task_GetCurrent();
    switch (task->state) {
    case GALLERY_OPEN_LIST:
        Gallery_OpenListWindow(task);
        Gallery_OpenCountWindow(task);
        Gallery_ShowCounts(task);
        Gallery_CreateList(task);
        Gallery_StartMove(0, &sGalleryWheelX, WHEEL_X, 6);
        task->openingTurn = 0;
        task->angle -= 160;
        task->state++;
        break;
    case GALLERY_FADE_IN:
        if (task->faded == 0) {
            Screen_FadeInMain(0, 0, 4);
            Screen_FadeInSub(0, 0, 4);
            task->faded = 1;
        }
        task->state++;
        break;
    case GALLERY_SLIDE_LIST:
        windowDone = Gallery_SlideListWindowIn(task);
        moveDone = Gallery_StepMove(0);
        otherDone = Gallery_SlideCountWindowIn(task);
        if (task->openingTurn > -96) {
            task->openingTurn -= 4;
            task->angle -= 4;
            angle = task->angle;
            if (angle < 0) {
                angle += 256;
            }
            angle %= 256;
            Background_RotateMain(angle);
            task->angle = angle;
            lastDone = 0;
        } else {
            lastDone = 1;
        }
        if (windowDone != 0 && moveDone != 0 && otherDone != 0 && lastDone != 0) {
            task->state++;
        }
        break;
    case GALLERY_START_LIST:
        Gallery_CreateDial(task);
        Gallery_CreateScrollBar(task);
        Gallery_StartPageCursor(task);
        Gallery_StartStepCursor(task);
        Gallery_StartRowCursor(task);
        Sprite_SetAnimMain(SPRITE_SORT_LINE, 1, 1);
        Sprite_ClearFlagsMain(SPRITE_DIAL_ARROWS, SPRITE_HIDDEN);
        task->state++;
        break;
    case GALLERY_LIST_READY:
        task->state = GALLERY_LIST;
        break;
    case GALLERY_LIST:
        dial = Dial_Get(task->dial);
        if (dial->dragging == 0 && dial->rolling == 0 && task->turn == TURN_NONE) {
            if (Keys_Pressed() & KEY_L) {
                task->turn = TURN_L;
            } else if (Keys_Pressed() & KEY_R) {
                task->turn = TURN_R;
            }
        }
        switch (task->turn) {
        case TURN_L:
            if (Touch_IsHeld() != 0) {
                task->turn = TURN_NONE;
            } else {
                Dial_Turn(task->dial, 4);
                if (Dial_GetAngle(task->dial) % dial->step == 0) {
                    task->turn = TURN_NONE;
                    dial->rolling = 1;
                }
            }
            break;
        case TURN_R:
            if (Touch_IsHeld() != 0) {
                task->turn = TURN_NONE;
            } else {
                Dial_Turn(task->dial, -4);
                if (Dial_GetAngle(task->dial) % dial->step == 0) {
                    task->turn = TURN_NONE;
                    dial->rolling = 1;
                }
            }
            break;
        }
        if (dial->dragging != 0 || task->turn != TURN_NONE) {
            Sprite_SetAnimMain(SPRITE_SORT_LINE, 0, 1);
        } else if (dial->rolling == 1) {
            if (Sprite_GetAnimMain(SPRITE_SORT_LINE) == 0) {
                Sprite_SetAnimMain(SPRITE_SORT_LINE, 1, 1);
            }
        }
        task->angle = Dial_GetAngle(task->dial);
        task->top = ScrollBar_GetValue(task->scrollBar);
        TextList_SetTop(task->list, task->top);
        if (task->top != task->lastTop) {
            task->lastTop = task->top;
            Gallery_RequestPicture();
            for (i = 0; i < LIST_ROWS; i++) {
                if (sGalleryTabList[task->top + i] == LIST_DASHES || sGalleryTabList[task->top + i] == LIST_EMPTY
                    || Species_WasOwned(sGalleryTabList[task->top + i]) == 0) {
                    Sprite_AddFlagsMain(sGalleryRowSprites[i], SPRITE_HIDDEN);
                } else {
                    Sprite_ClearFlagsMain(sGalleryRowSprites[i], SPRITE_HIDDEN);
                }
                if (sGalleryTabList[task->top + i] != LIST_DASHES && sGalleryTabList[task->top + i] != LIST_EMPTY) {
                    if (task->tab == TAB_NUMBER) {
                        no = task->top + i;
                    } else if (task->tab == TAB_SCAN || task->tab == TAB_FAMILY || task->tab == TAB_NAME) {
                        for (no = 0; no < SPECIES_END; no++) {
                            if (task->data->lists[LIST_BY_NUMBER][no] == sGalleryTabList[task->top + i]) {
                                break;
                            }
                        }
                    }
                    no++;
                } else {
                    no = sGalleryTabList[task->top + i];
                }
                Gallery_DrawRowNumber(no, 12, i * 2 + 1, i * 10 + 0x91, task->listWindow);
            }
        }
        Gallery_UpdateTab(task);
        break;
    case GALLERY_CLOSE_LIST:
        MenuButtons_End();
        Gallery_DeleteDial(task);
        Gallery_DeleteScrollBar(task);
        Gallery_EndPageCursor(task);
        Gallery_EndStepCursor(task);
        Gallery_EndRowCursor(task);
        Sprite_SetAnimMain(SPRITE_SORT_LINE, 0, 1);
        Sprite_AddFlagsMain(SPRITE_DIAL_ARROWS, SPRITE_HIDDEN);
        task->state++;
        break;
    case GALLERY_LIST_CLOSED:
        task->state = GALLERY_OPEN_SPECIES;
        break;
    case GALLERY_OPEN_SPECIES:
        Gallery_CreateMenu();
        Gallery_StartMove(0, &sGalleryPictureY, 288, 8);
        Gallery_StartMove(1, &sGalleryTitleY, -288, -8);
        Gallery_StartMove(2, &sGalleryWheelX, WHEEL_X_HIDDEN, -6);
        Gallery_OpenPictureWindowSub(task);
        Gallery_OpenPictureWindowMain(task);
        Gallery_BeginProfile();
        shrinkCounts.window = task->countWindow;
        shrinkCounts.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrinkCounts);
        task->state++;
        break;
    case GALLERY_SLIDE_LIST_OUT:
        moveDone = Gallery_StepMove(2);
        windowDone = Gallery_SlideListWindowOut(task);
        otherDone = WindowShrink_IsDone(task->countWindow);
        if (moveDone != 0 && otherDone != 0 && windowDone != 0) {
            Gallery_CloseListWindow(task);
            Gallery_CloseCountWindow(task);
            Gallery_DeleteList(task);
            Gallery_FreeCountTexts();
            task->state++;
        }
        break;
    case GALLERY_SLIDE_PICTURE:
        lastDone = Gallery_StepMove(0);
        moveDone = Gallery_StepMove(1);
        windowDone = Gallery_SlidePictureWindowSub(task);
        otherDone = Gallery_SlidePictureWindowMain(task);
        if (lastDone != 0 && moveDone != 0 && windowDone != 0 && otherDone != 0) {
            Gallery_OpenInfoWindow(task);
            task->state++;
        }
        break;
    case GALLERY_SEND_WALKER:
        Gallery_StartWalker();
        task->state++;
        break;
    case GALLERY_SLIDE_MENU:
        windowDone = Gallery_SlideInfoWindowIn(task);
        otherDone = Gallery_SlideMenuIn();
        if (windowDone != 0 && otherDone != 0) {
            task->state++;
        }
        break;
    case GALLERY_SPECIES_READY:
        task->state = GALLERY_START_SPECIES;
        break;
    case GALLERY_START_SPECIES:
        Gallery_StartMenuCursor(task);
        Gallery_StartNeighborCursor(task);
        Gallery_StartPictureCursor(task);
        Gallery_ShowName(task);
        Gallery_ShowFullName(task);
        Gallery_ShowProfile(task);
        MenuButtons_Start(&task->state, GALLERY_BACK, KEY_B, 0, 0);
        task->state++;
        break;
    case GALLERY_SPECIES:
        break;
    case GALLERY_BACK:
        Sound_PlayEffect(SOUND_CANCEL);
        Gallery_HideScanLabels();
        Gallery_FreeFullName();
        Gallery_FreeName();
        Gallery_FreeProfile();
        Gallery_EndProfile();
        Gallery_EndMenuCursor(task);
        Gallery_EndNeighborCursor(task);
        Gallery_EndPictureCursor(task);
        Gallery_EndWalker();
        Gallery_DeleteMenu();
        Gallery_HideHabitatPicture();
        shrink.window = task->infoWindow;
        shrink.flags = SHRINK_CLEAR_TEXT | SHRINK_CLOSE_WINDOW;
        WindowShrink_Start(&shrink);
        shrink.window = task->pictureWindowMain;
        shrink.flags = SHRINK_CLEAR_TEXT | SHRINK_CLOSE_WINDOW;
        WindowShrink_Start(&shrink);
        task->state++;
        break;
    case GALLERY_BACK_SHRINK:
        windowDone = WindowShrink_IsDone(task->infoWindow);
        WindowShrink_IsDone(task->pictureWindowMain);
        if (windowDone != 0) {
            Gallery_ClosePictureWindowSub(task);
            task->infoWindow = NO_WINDOW;
            task->pictureWindowMain = NO_WINDOW;
            reg_G2S_DB_BLDCNT = 0;
            task->state++;
        }
        break;
    case GALLERY_BACK_SLIDE:
        Gallery_StartMove(0, &sGalleryPictureY, 0, -8);
        Gallery_StartMove(1, &sGalleryTitleY, 0, 8);
        task->state++;
        break;
    case GALLERY_BACK_SLIDE_WAIT:
        windowDone = Gallery_StepMove(0);
        moveDone = Gallery_StepMove(1);
        if (windowDone != 0 && moveDone != 0) {
            task->state++;
        }
        break;
    case GALLERY_BACK_DONE:
        task->state = GALLERY_OPEN_LIST;
        break;
    case GALLERY_STATS:
        END(pageCursor);
        END(stepCursor);
        END(rowCursor);
        END(menuCursor);
        END(neighborCursor);
        END(pictureCursor);
        if (task->data->wait++ < 16) {
            break;
        }
        MenuButtons_End();
        Gallery_FreeScreen(task);
        task->state++;
        return;
    case GALLERY_STATS_OPEN:
        SpeciesStats_Open(sGalleryTabList[task->top + task->row]);
        task->state++;
        return;
    case GALLERY_STATS_WAIT:
        if (SpeciesStats_IsClosed() == 0) {
            return;
        }
        Gallery_Reopen();
        Video_HideLayersMain(0x1f);
        Video_HideLayersSub(0x1f);
        return;
    case GALLERY_REOPEN_PICTURE:
        Gallery_OpenPictureWindowSub(task);
        window = Window_Get(task->pictureWindowSub);
        Window_MoveTo(task->pictureWindowSub, window->x, 33);
        Gallery_OpenPictureWindowMain(task);
        window = Window_Get(task->pictureWindowMain);
        Window_MoveTo(task->pictureWindowMain, window->x, 3);
        task->state++;
        break;
    case GALLERY_REOPEN_INFO:
        Gallery_OpenInfoWindow(task);
        window = Window_Get(task->infoWindow);
        Window_MoveTo(task->infoWindow, 1, window->y);
        G2x_SetBlendAlpha_(REG_DB_BLDCNT_ADDR, 2, 0x3d, 10, 6);
        Gallery_BeginProfile();
        task->state++;
        break;
    case GALLERY_REOPEN_TEXTS:
        Gallery_ShowFullName(task);
        Gallery_ShowName(task);
        Gallery_ShowProfile(task);
        task->state++;
        break;
    case GALLERY_REOPEN_CURSORS:
        Gallery_StartMenuCursor(task);
        Gallery_StartNeighborCursor(task);
        Gallery_StartPictureCursor(task);
        task->state++;
        break;
    case GALLERY_REOPEN_FADE_IN:
        Video_ShowLayersMain(0x1f);
        Video_ShowLayersSub(0x1f);
        Screen_FadeInMain(0, 0, 2);
        Screen_FadeInSub(0, 0, 2);
        task->state++;
        break;
    case GALLERY_REOPEN_FADE_WAIT:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1 || Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            break;
        }
        Gallery_RequestPicture();
        task->state++;
        break;
    case GALLERY_REOPEN_DONE:
        MenuButtons_Start(&task->state, GALLERY_BACK, KEY_B, 0, 0);
        task->state = GALLERY_SPECIES;
        break;
    case GALLERY_LEAVE:
        task->state++;
        break;
    case GALLERY_LEAVE_FREE:
        Gallery_Free(task);
        task->state++;
        return;
    case GALLERY_LEAVE_END:
        Gallery_ClearVideo();
        Task_End(sGalleryTask);
        sGalleryTask = 0;
        return;
    }
    Background_SetAffineScrollMain(sGalleryWheelX, sGalleryWheelY);
    Background_SetAffineCenterMain(100, 100);
    Background_RotateMain(task->angle);
    Gallery_UpdatePicture(task);
    Gallery_PlacePicture();
    Gallery_PlaceSprites(task);
    Gallery_UpdateWalker(task);
    Gallery_PlaceTabs(task);
}

/* 0x0229F5C8 when the dial stands at another notch: gives its list to the rows and draws their marks and numbers anew */
void Gallery_UpdateTab(GalleryTask *task)
{
    s32 i;
    s32 no;
    s32 tab;

    tab = Dial_GetSelected(task->dial);
    if (tab == task->tab) {
        return;
    }
    task->tab = tab;
    switch (task->tab) {
    case TAB_NUMBER:
        sGalleryTabList = task->data->lists[LIST_BY_NUMBER];
        TextList_SetEntries(task->list, sGalleryTabList);
        Gallery_RequestPicture();
        break;
    case TAB_NAME:
        sGalleryTabList = task->data->lists[LIST_BY_NAME];
        TextList_SetEntries(task->list, sGalleryTabList);
        Gallery_RequestPicture();
        break;
    case TAB_FAMILY:
        sGalleryTabList = task->data->lists[LIST_BY_FAMILY];
        TextList_SetEntries(task->list, sGalleryTabList);
        Gallery_RequestPicture();
        break;
    case TAB_SCAN:
        sGalleryTabList = task->data->lists[LIST_BY_SCAN];
        TextList_SetEntries(task->list, sGalleryTabList);
        Gallery_RequestPicture();
        break;
    case TAB_BETWEEN:
        sGalleryTabList = task->data->lists[LIST_NOTHING];
        TextList_SetEntries(task->list, sGalleryTabList);
        Gallery_RequestPicture();
        break;
    }
    for (i = 0; i < LIST_ROWS; i++) {
        if (sGalleryTabList[task->top + i] == LIST_DASHES || sGalleryTabList[task->top + i] == LIST_EMPTY
            || Species_WasOwned(sGalleryTabList[task->top + i]) == 0) {
            Sprite_AddFlagsMain(sGalleryRowSprites[i], SPRITE_HIDDEN);
        } else {
            Sprite_ClearFlagsMain(sGalleryRowSprites[i], SPRITE_HIDDEN);
        }
        if (sGalleryTabList[task->top + i] != LIST_DASHES && sGalleryTabList[task->top + i] != LIST_EMPTY) {
            if (task->tab == TAB_NUMBER) {
                no = task->top + i;
            } else if (task->tab == TAB_SCAN || task->tab == TAB_FAMILY || task->tab == TAB_NAME) {
                for (no = 0; no < SPECIES_END; no++) {
                    if (task->data->lists[LIST_BY_NUMBER][no] == sGalleryTabList[task->top + i]) {
                        break;
                    }
                }
            }
            no++;
        } else {
            no = sGalleryTabList[task->top + i];
        }
        Gallery_DrawRowNumber(no, 12, i * 2 + 1, i * 10 + 0x91, task->listWindow);
    }
    if (task->tab != TAB_BETWEEN) {
        Sound_PlayEffect(SOUND_SORT);
    }
}

/* 0x0229F820 places the four words in a ring around the wheel and makes each one larger the nearer it is to the right side,
 * where the chosen one stands. The same code as ov11 0x022A67C4 */
void Gallery_PlaceTabs(GalleryTask *task)
{
    s16 angle;                  /* of the word's place */
    s16 fromChosen;             /* angle between the word and the chosen place */
    s16 x;
    s16 y;
    Fx32 sx1;
    Fx32 sy1;
    Fx32 sy4;
    Fx32 sy3;
    Fx32 sy2;
    Fx32 sx4;
    Fx32 sx3;
    Fx32 sx2;

    Sprite_SetPriorityMain(task->tabSprites[0], 1);
    angle = 224 - task->angle;
    if (angle < 0) {
        angle += 256;
    }
    angle %= 256;
    x = gCosineTable[angle] * 88 / 256;
    y = gSineTable[angle] * 88 / 256;
    x += sGalleryWheelX + 100;
    y += sGalleryWheelY + 100;
    Sprite_SetPosMain(task->tabSprites[0], x, y);
    fromChosen = 256 - task->angle;
    if (fromChosen < 0) {
        fromChosen += 256;
    }
    fromChosen %= 256;
    if (fromChosen > 192) {
        sx1.v = sy1.v = ((fromChosen - 192) * 0x400) / 2 + 0x8000;
    } else if (fromChosen < 64) {
        sx1.v = sy1.v = ((64 - fromChosen) * 0x400) / 2 + 0x8000;
    } else {
        sx1.v = sy1.v = 0x8000;
    }
    Sprite_SetScaleMain(task->tabSprites[0], sx1, sy1);

    Sprite_SetPriorityMain(task->tabSprites[1], 1);
    angle -= 64;
    if (angle < 0) {
        angle += 256;
    }
    angle %= 256;
    x = gCosineTable[angle] * 88 / 256;
    y = gSineTable[angle] * 88 / 256;
    x += sGalleryWheelX + 100;
    y += sGalleryWheelY + 100;
    Sprite_SetPosMain(task->tabSprites[1], x, y);
    fromChosen -= 64;
    if (fromChosen < 0) {
        fromChosen += 256;
    }
    fromChosen %= 256;
    if (fromChosen > 192) {
        sx2.v = sy2.v = ((fromChosen - 192) * 0x400) / 2 + 0x8000;
    } else if (fromChosen < 64) {
        sx2.v = sy2.v = ((64 - fromChosen) * 0x400) / 2 + 0x8000;
    } else {
        sx2.v = sy2.v = 0x8000;
    }
    Sprite_SetScaleMain(task->tabSprites[1], sx2, sy2);

    Sprite_SetPriorityMain(task->tabSprites[2], 1);
    angle -= 64;
    if (angle < 0) {
        angle += 256;
    }
    angle %= 256;
    x = gCosineTable[angle] * 88 / 256;
    y = gSineTable[angle] * 88 / 256;
    x += sGalleryWheelX + 100;
    y += sGalleryWheelY + 100;
    Sprite_SetPosMain(task->tabSprites[2], x, y);
    fromChosen -= 64;
    if (fromChosen < 0) {
        fromChosen += 256;
    }
    fromChosen %= 256;
    if (fromChosen > 192) {
        sx3.v = sy3.v = ((fromChosen - 192) * 0x400) / 2 + 0x8000;
    } else if (fromChosen < 64) {
        sx3.v = sy3.v = ((64 - fromChosen) * 0x400) / 2 + 0x8000;
    } else {
        sx3.v = sy3.v = 0x8000;
    }
    Sprite_SetScaleMain(task->tabSprites[2], sx3, sy3);

    Sprite_SetPriorityMain(task->tabSprites[3], 1);
    angle -= 64;
    if (angle < 0) {
        angle += 256;
    }
    angle %= 256;
    x = gCosineTable[angle] * 88 / 256;
    y = gSineTable[angle] * 88 / 256;
    x += sGalleryWheelX + 100;
    y += sGalleryWheelY + 100;
    Sprite_SetPosMain(task->tabSprites[3], x, y);
    fromChosen -= 64;
    if (fromChosen < 0) {
        fromChosen += 256;
    }
    fromChosen %= 256;
    if (fromChosen > 192) {
        sx4.v = sy4.v = ((fromChosen - 192) * 0x400) / 2 + 0x8000;
    } else if (fromChosen < 64) {
        sx4.v = sy4.v = ((64 - fromChosen) * 0x400) / 2 + 0x8000;
    } else {
        sx4.v = sy4.v = 0x8000;
    }
    Sprite_SetScaleMain(task->tabSprites[3], sx4, sy4);
}

/* 0x0229FD44 lets the task load the picture of the species that is selected now */
void Gallery_RequestPicture(void)
{
    GalleryTask *task = sGalleryTask;

    if (task != 0) {
        task->redraw = 1;
    }
}

/* 0x0229FD60 does what Gallery_RequestPicture asked for: starts loading the battle sprite of the selected species for both
 * screens, or takes that of the sub screen away in a row without one. (species + 2) <= 1 means LIST_DASHES or LIST_EMPTY,
 * here and below */
void Gallery_UpdatePicture(GalleryTask *task)
{
    u16 species;
    s32 picture;
    PictureOffset *offset;
    Sprite *ground;

    if (task->redraw == 0) {
        return;
    }
    task->redraw = 0;
    species = sGalleryTabList[task->top + task->row];
    if ((u16)(species + 2) <= 1) {
        BattleSprite_Delete(0, BATTLE_SPRITE_SUB);
        return;
    }
    picture = Species_GetBattleSprite(species);
    offset = BattlePicture_GetOffset(picture);
    ground = Sprite_GetSub(SUB_GROUND);
    BattleSprite_CreateLater(picture, ground->x + offset->x, ground->y + offset->y, 0, 0, 0, 0, 0, 4, task->priority, 1,
                             BATTLE_SPRITE_SUB);
    ground = Sprite_GetMain(SPRITE_GROUND);
    BattleSprite_CreateLater(picture, ground->x + offset->x, ground->y + offset->y, 0, 0, 0, 0, 0, 8, task->priority, 0,
                             BATTLE_SPRITE_MAIN);
}

/* 0x0229FEAC places the pictures of the species and the circles below them on both screens */
void Gallery_PlacePicture(void)
{
    Sprite *groundSub;
    Sprite *groundMain;
    Sprite *pictureSub;
    Sprite *pictureMain;
    PictureOffset *offset;

    pictureSub = BattleSprite_Get(0, BATTLE_SPRITE_SUB);
    pictureMain = BattleSprite_Get(0, BATTLE_SPRITE_MAIN);
    groundSub = Sprite_GetSub(SUB_GROUND);
    groundMain = Sprite_GetMain(SPRITE_GROUND);
    if (groundSub != 0) {
        groundSub->x = sGalleryPictureX + PICTURE_X;
        groundSub->y = sGalleryPictureY + PICTURE_Y;
    }
    if (pictureSub != 0) {
        offset = BattlePicture_GetOffset(pictureSub->kind);
        pictureSub->x = groundSub->x + offset->x;
        pictureSub->y = groundSub->y - 96 + offset->y;
    }
    if (groundMain != 0) {
        groundMain->x = sGalleryPictureX + PICTURE_X;
        groundMain->y = sGalleryPictureY - PICTURE_Y;
    }
    if (pictureMain != 0) {
        offset = BattlePicture_GetOffset(pictureMain->kind);
        pictureMain->x = groundMain->x + offset->x;
        pictureMain->y = groundMain->y - 96 + offset->y;
    }
    Sprite_SetPrioritySub(SUB_GROUND, 3);
    Sprite_SetPriorityMain(SPRITE_GROUND, 3);
    BattleSprite_SetPriority(0, 3, BATTLE_SPRITE_SUB);
    BattleSprite_SetPriority(0, 3, BATTLE_SPRITE_MAIN);
}

/* 0x0229FFD8 lets the small figure of the species walk in on the sub screen */
void Gallery_StartWalker(void)
{
    GalleryTask *task = sGalleryTask;

    if (task != 0) {
        task->walkerState = WALKER_CREATE;
    }
}

/* 0x0229FFF4 lets it walk out again */
void Gallery_EndWalker(void)
{
    GalleryTask *task = sGalleryTask;

    if (task != 0) {
        task->walkerState = WALKER_LEAVE;
    }
}

/* 0x022A0014 moves the small figure, one step of WALKER_ per frame: from the left edge to the right side and back */
void Gallery_UpdateWalker(GalleryTask *task)
{
    void *character;

    switch (task->walkerState) {
    case WALKER_NONE:
        break;
    case WALKER_CREATE:
        if ((u16)(sGalleryTabList[task->top + task->row] + 2) <= 1) {
            task->walkerState = WALKER_NONE;
            return;
        }
        task->walkerState++;
        Character_CreateAtSub(Species_GetCharacter(sGalleryTabList[task->top + task->row]), WALKER_X_HIDDEN, WALKER_Y, 16,
                              0);
        Character_SetMapPrioritySub(0, 0);
        Character_WalkToSub(0, 0, WALKER_X, WALKER_Y, 2);
        break;
    case WALKER_COMES:
        if (Character_GetSub(0) == 0) {
            task->walkerState = WALKER_NONE;
            return;
        }
        if (Character_IsWalkDoneSub(0) == 0) {
            return;
        }
        task->walkerState++;
        break;
    case WALKER_ARRIVED:
        character = Character_GetSub(0);
        if (character == 0) {
            task->walkerState = WALKER_NONE;
            return;
        }
        Character_TurnOffSub(0);
        Character_SetPose(character, POSE_CHEER);
        task->walkerState = WALKER_NONE;
        break;
    case WALKER_LEAVE:
        Character_StopWalkSub(0);
        Character_TurnOnSub(0);
        Character_WalkToSub(0, 0, WALKER_X_HIDDEN, WALKER_Y, 3);
        task->walkerState++;
        break;
    case WALKER_LEAVES:
        if (Character_GetSub(0) == 0) {
            task->walkerState = WALKER_NONE;
            return;
        }
        if (Character_IsWalkDoneSub(0) == 0) {
            return;
        }
        task->walkerState++;
        break;
    case WALKER_GONE:
        Character_RemoveSub(0);
        task->walkerState = WALKER_NONE;
        break;
    }
}

/* 0x022A0210 places the titles, and the marks of the rows, which slide with the list window */
void Gallery_PlaceSprites(GalleryTask *task)
{
    Sprite *titleSub = Sprite_GetSub(SPRITE_TITLE);
    Sprite *titleMain = Sprite_GetMain(SPRITE_TITLE);
    s32 i;
    WindowRecord *window;

    if (titleSub != 0 && titleMain != 0) {
        titleSub->x = sGalleryTitleX;
        titleSub->y = sGalleryTitleY + 288;
        titleMain->x = sGalleryTitleX;
        titleMain->y = sGalleryTitleY;
    }
    window = Window_Get(task->listWindow);
    if (window == 0) {
        return;
    }
    for (i = 0; i < LIST_ROWS; i++) {
        Sprite *mark = Sprite_GetMain(sGalleryRowSprites[i]);

        mark->x = window->x * 8 + 8;
        mark->y = (window->y + (i * 2 + 1)) * 8;
    }
}

/* 0x022A02C0 loads the files of the two backgrounds and the frames of the windows */
void Gallery_LoadBackgrounds(void)
{
    char *const *files;

    Gallery_LoadWindowGraphics();
    files = Background_GetFiles(BACKGROUND_PATTERN);
    sGalleryBackground.paletteFile = File_LoadPalette(&sGalleryBackground.palette, files[0]);
    sGalleryBackground.charFile = File_LoadChars(&sGalleryBackground.chars, files[1]);
    sGalleryBackground.screenFile = File_LoadScreen(&sGalleryBackground.screen, files[2]);
    files = Background_GetFiles(BACKGROUND_LOWER_FRAME);
    sGalleryHelpFrame.paletteFile = File_LoadPalette(&sGalleryHelpFrame.palette, files[0]);
    sGalleryHelpFrame.charFile = File_LoadChars(&sGalleryHelpFrame.chars, files[1]);
    sGalleryHelpFrame.screenFile = File_LoadScreen(&sGalleryHelpFrame.screen, files[2]);
}

/* frees a loaded file; the second test is needed for the same bytes */
#define FREE_FILE(field) do { \
    void *file = (field); \
    if (file != 0) { \
        if (file != 0) { \
            Heap_CountFree(); \
        } \
        NNS_FndFreeToExpHeap(gHeap, file); \
        (field) = 0; \
    } \
} while (0)

/* 0x022A0378 frees them */
void Gallery_FreeBackgrounds(void)
{
    FREE_FILE(sGalleryBackground.paletteFile);
    FREE_FILE(sGalleryBackground.charFile);
    FREE_FILE(sGalleryBackground.screenFile);
    FREE_FILE(sGalleryHelpFrame.paletteFile);
    FREE_FILE(sGalleryHelpFrame.charFile);
    FREE_FILE(sGalleryHelpFrame.screenFile);
}

/* 0x022A04C0 puts the pattern on background 0 of both screens and the frame on background 2 of the main screen */
void Gallery_ShowBackgrounds(void)
{
    VramRequest request = {0};
    ScreenCopy copy = {0};
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;
    u32 colorCount;

    chars = sGalleryBackground.chars;
    request.src = chars->data;
    request.dst = G2_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = sGalleryBackground.palette;
    colorCount = Palette_GetSize(sGalleryBackground.paletteFile, palette) / 2;
    Palette_LoadMain(COLORS_BG, (u16)colorCount, palette->data);
    sGalleryPaletteCycleMain = PaletteCycle_StartMain(2, 14, 6, 1, PALETTE_ENDLESS);
    screen = sGalleryBackground.screen;
    copy.bg = 0;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = SCREEN_TILES_X;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = SCREEN_TILES_X;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);

    chars = sGalleryHelpFrame.chars;
    request.src = chars->data;
    request.dst = (u8 *)G2_GetBG2CharPtr() + 0x7000;    /* tile 0x380 */
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = sGalleryHelpFrame.palette;
    colorCount = Palette_GetSize(sGalleryHelpFrame.paletteFile, palette) / 2;
    Palette_LoadMain(COLORS_BG + 13 * 16, (u16)colorCount, palette->data);
    screen = sGalleryHelpFrame.screen;
    copy.bg = 2;
    copy.firstTile = 0x380;
    copy.palette = 13;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = SCREEN_TILES_X;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = SCREEN_TILES_X;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);

    chars = sGalleryBackground.chars;
    request.src = chars->data;
    request.dst = G2S_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = sGalleryBackground.palette;
    colorCount = Palette_GetSize(sGalleryBackground.paletteFile, palette) / 2;
    Palette_LoadSub(COLORS_BG, (u16)colorCount, palette->data);
    sGalleryPaletteCycleSub = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
    screen = sGalleryBackground.screen;
    copy.bg = 0;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = SCREEN_TILES_X;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = SCREEN_TILES_X;
    copy.srcHeight = 32;
    Background_CopyScreenSub(&copy);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
}

/* 0x022A076C empties the video memory of both screens and switches its banks off */
void Gallery_ClearVideo(void)
{
    MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    reg_G2_BLDCNT = 0;
    MIi_CpuClearFast(0, (void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x022A0814 loads the files of the wheel */
void Gallery_LoadWheel(void)
{
    char *const *files = Background_GetFiles(BACKGROUND_WHEEL);

    sGalleryWheel.paletteFile = File_LoadPalette(&sGalleryWheel.palette, files[0]);
    sGalleryWheel.charFile = File_LoadChars(&sGalleryWheel.chars, files[1]);
    sGalleryWheel.screenFile = File_LoadScreen(&sGalleryWheel.screen, files[2]);
}

/* 0x022A0874 frees them */
void Gallery_FreeWheel(void)
{
    void *file;

    file = sGalleryWheel.paletteFile;
    if (file != 0) {
        HeapFree(file);
        sGalleryWheel.paletteFile = 0;
    }
    file = sGalleryWheel.charFile;
    if (file != 0) {
        HeapFree(file);
        sGalleryWheel.charFile = 0;
    }
    file = sGalleryWheel.screenFile;
    if (file != 0) {
        HeapFree(file);
        sGalleryWheel.screenFile = 0;
    }
}

/* 0x022A0920 puts the wheel on background 3 of the main screen, which can turn */
void Gallery_ShowWheel(void)
{
    CharacterData *chars;
    PaletteData *palette;
    VramRequest request = {0};
    ScreenCopy copy = {0};

    chars = sGalleryWheel.chars;
    request.src = chars->data;
    request.dst = G2_GetBG3CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = sGalleryWheel.palette;
    Palette_LoadMain(COLORS_BG_EXT, (u16)(Palette_GetSize(sGalleryWheel.paletteFile, palette) / 2), palette->data);
    copy.bg = 3;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = SCREEN_TILES_X;
    copy.height = 32;
    copy.src = sGalleryWheel.screen->data;
    copy.srcWidth = SCREEN_TILES_X;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);
    sGalleryWheelX = WHEEL_X;
    sGalleryWheelY = 46;
    Background_SetAffineScrollMain(WHEEL_X, 46);
    Background_SetAffineCenterMain(100, 100);
    Background_RotateMain(0);
}

/* 0x022A0A40 scan info: shows the picture of the place where the species lives, "NO DATA" if it has none */
void Gallery_ShowHabitatPicture(GalleryTask *task)
{
    u32 image;
    u8 habitat;

    Gallery_DeleteHabitatPicture();
    Sprite_DeleteSub(sGalleryHabitatSprite);
    sGalleryHabitatSprite = -1;
    habitat = Gallery_GetSpecies(sGalleryTabList[task->top + task->row])->habitat;
    if (habitat > PLACE_COUNT) {
        image = IMAGE_NO_HABITAT;
    } else {
        image = Destination_GetPicture(habitat);
    }
    sGalleryHabitatSprite = Sprite_CreateSub(image, 24, 56, 7, 0);
}

/* 0x022A0AD0 takes it away */
void Gallery_DeleteHabitatPicture(void)
{
    Sprite_DeleteSub(sGalleryHabitatSprite);
    sGalleryHabitatSprite = -1;
}

/* 0x022A0AF4 empty; called after Gallery_ShowHabitatPicture */
void Gallery_DoNothing(void)
{
}

/* 0x022A0AF8 the same as Gallery_DeleteHabitatPicture */
void Gallery_HideHabitatPicture(void)
{
    Sprite_DeleteSub(sGalleryHabitatSprite);
    sGalleryHabitatSprite = -1;
}

/* 0x022A0B1C loads the frames of the windows, graphic 0 for the main screen and 1 for the sub screen */
void Gallery_LoadWindowGraphics(void)
{
    char *const *files = Background_GetFiles(BACKGROUND_WINDOWS);

    Window_SetLayersMain(2, 1);
    WindowGraphic_Release(0);
    WindowGraphic_LoadFilesMain(files, 0, NEW_TILES, 2);
    Window_SetLayersSub(2, 1);
    WindowGraphic_Release(1);
    WindowGraphic_LoadFilesSub(files, 1, NEW_TILES, 2);
}

/* 0x022A0B80 opens the window of the list, right of the main screen */
void Gallery_OpenListWindow(GalleryTask *task)
{
    WindowDesc desc;

    desc.flags = 0;
    desc.x = 32;
    desc.y = 1;
    desc.graphic = 0;
    desc.graphicX = 0;
    desc.graphicY = 0;
    desc.width = 18;
    desc.height = 18;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->listWindow = Window_Open(&desc);
}

/* 0x022A0BEC closes it */
void Gallery_CloseListWindow(GalleryTask *task)
{
    if (task->listWindow == NO_WINDOW) {
        return;
    }
    Window_Close(task->listWindow);
    task->listWindow = NO_WINDOW;
}

/* 0x022A0C10 one step of the list window to its place, as in all functions of this kind; 1 = it is there */
BOOL Gallery_SlideListWindowIn(GalleryTask *task)
{
    BOOL done = 0;
    WindowRecord *window = Window_Get(task->listWindow);
    s32 newX;
    s32 x;
    s32 y;

    if (window == 0) {
        return 1;
    }
    x = window->x;
    y = window->y;
    newX = (s16)(x - 1);
    if (newX <= 14) {
        newX = 14;
        done = 1;
    }
    Window_MoveTo(task->listWindow, newX, y);
    return done;
}

/* 0x022A0C60 the same out of the screen */
BOOL Gallery_SlideListWindowOut(GalleryTask *task)
{
    BOOL done = 0;
    WindowRecord *window = Window_Get(task->listWindow);
    s32 newX;
    s32 x;
    s32 y;

    if (window == 0) {
        return 1;
    }
    x = window->x;
    y = window->y;
    newX = (s16)(x + 1);
    if (newX >= 32) {
        newX = 32;
        done = 1;
    }
    Window_MoveTo(task->listWindow, newX, y);
    return done;
}

/* 0x022A0CB0 opens the window with the numbers of species, right of the sub screen */
void Gallery_OpenCountWindow(GalleryTask *task)
{
    WindowDesc desc;

    desc.flags = WINDOW_SUB;
    desc.x = 32;
    desc.y = 4;
    desc.graphic = 1;
    desc.graphicX = 18;
    desc.graphicY = 0;
    desc.width = 15;
    desc.height = 18;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->countWindow = Window_Open(&desc);
}

/* 0x022A0D24 closes it */
void Gallery_CloseCountWindow(GalleryTask *task)
{
    if (task->countWindow == NO_WINDOW) {
        return;
    }
    Window_Close(task->countWindow);
    task->countWindow = NO_WINDOW;
}

/* 0x022A0D48 one step to its place; 1 = it is there */
BOOL Gallery_SlideCountWindowIn(GalleryTask *task)
{
    BOOL done = 0;
    WindowRecord *window = Window_Get(task->countWindow);
    s32 newX;
    s32 x;
    s32 y;

    if (window == 0) {
        return 1;
    }
    x = window->x;
    y = window->y;
    newX = (s16)(x - 1);
    if (newX <= 17) {
        newX = 17;
        done = 1;
    }
    Window_MoveTo(task->countWindow, newX, y);
    return done;
}

/* 0x022A0D98 opens the frame around the picture of the species above the sub screen. It moves down through the sub screen,
 * and its partner on the main screen starts so much higher that both look like one window that comes down over both
 * screens */
void Gallery_OpenPictureWindowSub(GalleryTask *task)
{
    WindowDesc desc;

    desc.flags = WINDOW_SUB;
    desc.x = 16;
    desc.y = -14;
    desc.graphic = 1;
    desc.graphicX = 0;
    desc.graphicY = 18;
    desc.width = 17;
    desc.height = 14;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->pictureWindowSub = Window_Open(&desc);
}

/* 0x022A0E10 closes it */
void Gallery_ClosePictureWindowSub(GalleryTask *task)
{
    if (task->pictureWindowSub == NO_WINDOW) {
        return;
    }
    Window_Close(task->pictureWindowSub);
    task->pictureWindowSub = NO_WINDOW;
}

/* 0x022A0E34 one step down; 1 = it is below the sub screen */
BOOL Gallery_SlidePictureWindowSub(GalleryTask *task)
{
    BOOL done = 0;
    WindowRecord *window = Window_Get(task->pictureWindowSub);
    s32 newY;
    s32 x;
    s32 y;

    if (window == 0) {
        return 1;
    }
    y = window->y;
    x = window->x;
    newY = (s16)(y + 1);
    if (newY >= 33) {
        newY = 33;
        done = 1;
    }
    Window_MoveTo(task->pictureWindowSub, x, newY);
    return done;
}

/* 0x022A0E84 the same window for the main screen, where it stays */
void Gallery_OpenPictureWindowMain(GalleryTask *task)
{
    WindowDesc desc;

    desc.flags = 0;
    desc.x = 16;
    desc.y = -44;
    desc.graphic = 1;
    desc.graphicX = 0;
    desc.graphicY = 18;
    desc.width = 17;
    desc.height = 14;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->pictureWindowMain = Window_Open(&desc);
}

/* 0x022A0EFC one step down; 1 = it is at its place */
BOOL Gallery_SlidePictureWindowMain(GalleryTask *task)
{
    BOOL done = 0;
    WindowRecord *window = Window_Get(task->pictureWindowMain);
    s32 newY;
    s32 x;
    s32 y;

    if (window == 0) {
        return 1;
    }
    y = window->y;
    x = window->x;
    newY = (s16)(y + 1);
    if (newY >= 3) {
        newY = 3;
        done = 1;
    }
    Window_MoveTo(task->pictureWindowMain, x, newY);
    return done;
}

/* 0x022A0F4C opens the window with the texts of the species, left of the sub screen */
void Gallery_OpenInfoWindow(GalleryTask *task)
{
    WindowDesc desc;

    desc.flags = WINDOW_SUB;
    desc.x = -32;
    desc.y = 4;
    desc.graphic = 1;
    desc.graphicX = 33;
    desc.graphicY = 0;
    desc.width = 31;
    desc.height = 19;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->infoWindow = Window_Open(&desc);
}

/* 0x022A0FC4 one step to its place, translucent over the background; 1 = it is there */
s32 Gallery_SlideInfoWindowIn(GalleryTask *task)
{
    WindowRecord *window;
    s32 done;
    s16 newX;
    s32 y;

    done = 0;
    window = Window_Get(task->infoWindow);
    if (window == 0) {
        return 1;
    }
    y = window->y;
    newX = window->x + 2;
    if (newX >= 1) {
        newX = 1;
        done = 1;
    }
    Window_MoveTo(task->infoWindow, newX, y);
    G2x_SetBlendAlpha_(REG_DB_BLDCNT_ADDR, 2, 0x3d, 10, 6);
    return done;
}

/* 0x022A1034 empties it below the first line, where the name stays */
void Gallery_ClearInfoWindow(GalleryTask *task)
{
    Window_FillText(task->infoWindow, 0, 3, 32, 20, 0);
    Window_Redraw(task->infoWindow);
}

/* 0x022A1070 makes the dial, which stands at the tab that was chosen last */
void Gallery_CreateDial(GalleryTask *task)
{
    DialSetup setup;

    setup.centerX = 4;
    setup.centerY = 146;
    setup.outer = 100;
    setup.inner = 32;
    setup.count = 4;
    setup.notchWidth = 48;
    setup.selected = task->tab;
    task->dial = Dial_Create(&setup);
}

/* 0x022A10C4 takes the dial away */
void Gallery_DeleteDial(GalleryTask *task)
{
    Dial_Delete(task->dial);
    task->dial = -1;
}

/* 0x022A10E0 makes the scroll bar of the list and its knob */
void Gallery_CreateScrollBar(GalleryTask *task)
{
    ScrollBarSetup setup;

    task->knob = Sprite_CreateMain(IMAGE_SCROLL_KNOB, 0, 0, 1, 0);
    setup.value = task->top;
    setup.visible = task->rows;
    setup.count = task->topMax + task->rows;
    setup.x = 232;
    setup.y = 16;
    setup.width = 16;
    setup.height = 128;
    setup.knobSprite = task->knob;
    setup.knobOffsetX = 0;
    setup.knobOffsetY = -8;
    task->scrollBar = ScrollBar_Create(0, &setup);
}

/* 0x022A1170 takes both away */
void Gallery_DeleteScrollBar(GalleryTask *task)
{
    Sprite_DeleteMain(task->knob);
    ScrollBar_Delete(task->scrollBar);
    task->scrollBar = -1;
}

/* 0x022A1194 opens the list of 8 rows: selects the list of the current tab, allocates one text per row, places the marks of
 * the owned species and writes the row numbers. In the lists of the other tabs the number is searched in LIST_BY_NUMBER */
void Gallery_CreateList(GalleryTask *task)
{
    TextListSetup list;
    WindowRecord *window;
    s32 i;
    s32 no;

    WindowGraphic_Release(2);
    Font_LoadMain(FONT_DG, 2, 14);
    if (task->names == 0) {
        task->names = Species_MakeNameTable();
        task->numbers = Species_MakeRunningNumbers(task->names);
    }
    switch (task->tab) {
    case TAB_NUMBER:
        sGalleryTabList = task->data->lists[LIST_BY_NUMBER];
        break;
    case TAB_NAME:
        sGalleryTabList = task->data->lists[LIST_BY_NAME];
        break;
    case TAB_FAMILY:
        sGalleryTabList = task->data->lists[LIST_BY_FAMILY];
        break;
    case TAB_SCAN:
        sGalleryTabList = task->data->lists[LIST_BY_SCAN];
        break;
    case TAB_BETWEEN:
        sGalleryTabList = task->data->lists[LIST_NOTHING];
        break;
    }
    list.bg = 2;
    task->rows = LIST_ROWS;
    task->topMax = Gallery_CountEntries() - task->rows;
    list.width = 9;
    list.tile = 1;
    list.font = FONT_DG;
    list.texts = task->names;
    list.order = sGalleryTabList;
    list.unreadE = -1;
    list.visible = task->rows;
    list.total = task->topMax + task->rows;
    list.places = sGalleryRowPlaces;
    list.first = task->top;
    list.window = task->listWindow;
    list.flags = 0;
    list.isWhite = 0;
    window = Window_Get(task->listWindow);
    for (i = 0; i < list.visible; i++) {
        sGalleryRowTexts[i].bg = list.bg;
        sGalleryRowTexts[i].tile = list.tile;
        sGalleryRowTexts[i].font = FONT_DG;
        sGalleryRowTexts[i].width = list.width;
        sGalleryRowTexts[i].height = 2;
        sGalleryRowTexts[i].buffer = Alloc(list.width * 2 * 32, -8);
        sGalleryRowTexts[i].map = Alloc(list.width * 2 * 2, -8);
        Heap_FreeLater(sGalleryRowTexts[i].buffer);
        Heap_FreeLater(sGalleryRowTexts[i].map);
        sGalleryRowTexts[i].flags = DRAW_NORMAL;
        sGalleryRowSprites[i] =
            Sprite_CreateMain(IMAGE_OWNED_MARK, window->x * 8 + 8, (window->y + (i * 2 + 1)) * 8, 4, 0);
        if (sGalleryTabList[task->top + i] == LIST_DASHES || sGalleryTabList[task->top + i] == LIST_EMPTY
            || !Species_WasOwned(sGalleryTabList[task->top + i])) {
            Sprite_AddFlagsMain(sGalleryRowSprites[i], SPRITE_HIDDEN);
        }
        if (sGalleryTabList[task->top + i] != LIST_DASHES && sGalleryTabList[task->top + i] != LIST_EMPTY) {
            if (task->tab == TAB_NUMBER) {
                no = task->top + i;
            } else if (task->tab == TAB_SCAN || task->tab == TAB_FAMILY || task->tab == TAB_NAME) {
                for (no = 0; no < SPECIES_END; no++) {
                    if (task->data->lists[LIST_BY_NUMBER][no] == sGalleryTabList[task->top + i]) {
                        break;
                    }
                }
            }
            no++;
        } else {
            no = sGalleryTabList[task->top + i];
        }
        Gallery_DrawRowNumber(no, 12, i * 2 + 1, i * 10 + 0x91, task->listWindow);
    }
    list.lines = sGalleryRowTexts;
    for (i = 0; i < LIST_ROWS; i++) {
        list.rowColors[i] = TEXT_LIST_ROW_NORMAL;
    }
    task->list = TextList_Create(&list);
}

/* 0x022A1598 takes the list and the marks of its rows away */
void Gallery_DeleteList(GalleryTask *task)
{
    s32 i;

    WindowGraphic_Release(2);
    TextList_Delete(task->list);
    for (i = 0; i < LIST_ROWS; i++) {
        Sprite_DeleteMain(sGalleryRowSprites[i]);
        sGalleryRowSprites[i] = -1;
    }
    task->list = -1;
}

/* ---- cursors: the stylus and the keys ---- */

/* 0x022A15E0 makes the cursor that scrolls by a page: left and right, and both ends of the scroll bar */
void Gallery_StartPageCursor(GalleryTask *task)
{
    s32 i;
    GalleryCursor *cursor;

    task->pageCursor = Cursor_Create(CURSOR_SAME_ROW | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, Gallery_OnPageCursor);
    for (i = 0; i < 2; i++) {
        Cursor_AddRect(sGalleryPageAreas[i * 4], sGalleryPageAreas[i * 4 + 1], sGalleryPageAreas[i * 4 + 2],
                       sGalleryPageAreas[i * 4 + 3], 0, task->pageCursor);
    }
    cursor = Task_GetById(task->pageCursor);
    cursor->count = ARROW_DELAY;
    cursor->delay = ARROW_DELAY;
}

/* 0x022A166C ends it */
void Gallery_EndPageCursor(GalleryTask *task)
{
    if (task->pageCursor == -1) {
        return;
    }
    Cursor_End(task->pageCursor);
    task->pageCursor = -1;
}

/* 0x022A1694 its onStep. As long as the stylus stays on an end of the scroll bar, the list scrolls faster and faster */
void Gallery_OnPageCursor(s32 result, s32 place, GalleryCursor *cursor)
{
    GalleryTask *task = sGalleryTask;

    if (Gallery_IsTouchInAreas(sGalleryPageAreas, 2) == 0) {
        if (Touch_IsHeld() != 0) {
            return;
        }
        if ((Keys_Repeated() & KEY_LEFT) || (Keys_Repeated() & KEY_RIGHT)) {
            if (Keys_Repeated() & KEY_LEFT) {
                if (task->top <= 0) {
                    return;
                }
                task->top -= PAGE_ROWS;
                if (task->top < 0) {
                    task->top = 0;
                }
                ScrollBar_SetValue(task->scrollBar, task->top);
                Gallery_RequestPicture();
                Sound_PlayEffect(SOUND_CURSOR);
            } else if (Keys_Repeated() & KEY_RIGHT) {
                if (task->top >= task->topMax) {
                    return;
                }
                task->top += PAGE_ROWS;
                if (task->top > task->topMax) {
                    task->top = task->topMax;
                }
                ScrollBar_SetValue(task->scrollBar, task->top);
                Gallery_RequestPicture();
                Sound_PlayEffect(SOUND_CURSOR);
            }
        }
        return;
    }
    if (result == -1) {
        cursor->count = ARROW_DELAY;
        cursor->delay = ARROW_DELAY;
    }
    switch (result) {
    case 0:
        if (task->top <= 0) {
            return;
        }
        cursor->count++;
        if (cursor->count < cursor->delay) {
            return;
        }
        task->top -= PAGE_ROWS;
        if (task->top < 0) {
            task->top = 0;
        }
        ScrollBar_SetValue(task->scrollBar, task->top);
        Gallery_RequestPicture();
        cursor->count = 0;
        cursor->delay -= ARROW_DELAY_STEP;
        if (cursor->delay < ARROW_DELAY_LEAST) {
            cursor->delay = ARROW_DELAY_LEAST;
        }
        return;
    case 1:
        if (task->top >= task->topMax) {
            return;
        }
        cursor->count++;
        if (cursor->count < cursor->delay) {
            return;
        }
        task->top += PAGE_ROWS;
        if (task->top > task->topMax) {
            task->top = task->topMax;
        }
        ScrollBar_SetValue(task->scrollBar, task->top);
        Gallery_RequestPicture();
        cursor->count = 0;
        cursor->delay -= ARROW_DELAY_STEP;
        if (cursor->delay < ARROW_DELAY_LEAST) {
            cursor->delay = ARROW_DELAY_LEAST;
        }
        return;
    }
}

/* 0x022A18A8 makes the arrows above and below the list, which scroll by one row, and their cursor */
void Gallery_StartStepCursor(GalleryTask *task)
{
    s32 i;
    GalleryCursor *cursor;

    task->stepCursor = Cursor_Create(CURSOR_SAME_ROW | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, Gallery_OnStepCursor);
    for (i = 0; i < 2; i++) {
        Cursor_AddRect(sGalleryStepAreas[i * 4], sGalleryStepAreas[i * 4 + 1], sGalleryStepAreas[i * 4 + 2],
                       sGalleryStepAreas[i * 4 + 3], 0, task->stepCursor);
    }
    cursor = Task_GetById(task->stepCursor);
    cursor->count = ARROW_DELAY;
    cursor->delay = ARROW_DELAY;
    Sprite_CreateAtMain(IMAGE_ARROW_UP, 168, 0, 4, 0, SPRITE_ARROW_UP);
    Sprite_CreateAtMain(IMAGE_ARROW_DOWN, 168, 144, 4, 0, SPRITE_ARROW_DOWN);
    Sprite_AddFlagsMain(SPRITE_ARROW_UP, SPRITE_HIDDEN);
    Sprite_AddFlagsMain(SPRITE_ARROW_DOWN, SPRITE_HIDDEN);
}

/* 0x022A198C ends it and takes the arrows away */
void Gallery_EndStepCursor(GalleryTask *task)
{
    if (task->stepCursor != -1) {
        Cursor_End(task->stepCursor);
        task->stepCursor = -1;
    }
    Sprite_DeleteMain(SPRITE_ARROW_UP);
    Sprite_DeleteMain(SPRITE_ARROW_DOWN);
}

/* 0x022A19C4 onStep of the two arrows, faster and faster like the other */
void Gallery_OnStepCursor(s32 result, s32 place, GalleryCursor *cursor)
{
    GalleryTask *task = sGalleryTask;

    if (Gallery_IsTouchInAreas(sGalleryStepAreas, 2) == 0) {
        return;
    }
    if (result == -1) {
        cursor->count = ARROW_DELAY;
        cursor->delay = ARROW_DELAY;
    }
    switch (result) {
    case 0:
        if (task->top <= 0) {
            return;
        }
        cursor->count++;
        if (cursor->count < cursor->delay) {
            return;
        }
        task->top--;
        ScrollBar_SetValue(task->scrollBar, task->top);
        Gallery_RequestPicture();
        cursor->count = 0;
        cursor->delay -= ARROW_DELAY_STEP;
        if (cursor->delay < ARROW_DELAY_LEAST) {
            cursor->delay = ARROW_DELAY_LEAST;
        }
        return;
    case 1:
        if (task->top >= task->topMax) {
            return;
        }
        cursor->count++;
        if (cursor->count < cursor->delay) {
            return;
        }
        task->top++;
        ScrollBar_SetValue(task->scrollBar, task->top);
        Gallery_RequestPicture();
        cursor->count = 0;
        cursor->delay -= ARROW_DELAY_STEP;
        if (cursor->delay < ARROW_DELAY_LEAST) {
            cursor->delay = ARROW_DELAY_LEAST;
        }
        return;
    }
}

/* 0x022A1AF8 makes the cursor over the rows of the list */
void Gallery_StartRowCursor(GalleryTask *task)
{
    s32 i;
    GalleryCursor *cursor;

    task->rowCursor = Cursor_Create(CURSOR_SAME_ROW | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->row, Gallery_OnRowCursor);
    for (i = 0; i < LIST_ROWS; i++) {
        Cursor_AddRect(sGalleryRowAreas[i * 4], sGalleryRowAreas[i * 4 + 1], sGalleryRowAreas[i * 4 + 2],
                       sGalleryRowAreas[i * 4 + 3], 0, task->rowCursor);
    }
    cursor = Task_GetById(task->rowCursor);
    cursor->count = ARROW_DELAY;
    cursor->delay = ARROW_DELAY;
    cursor->glow = GLOW_MAX;
    cursor->glowStep = -GLOW_STEP;
    cursor->locked = 0;
}

/* 0x022A1B9C ends it */
void Gallery_EndRowCursor(GalleryTask *task)
{
    if (task->rowCursor == -1) {
        return;
    }
    Cursor_End(task->rowCursor);
    task->rowCursor = -1;
}

/* 0x022A1BC4 onStep of the cursor over the rows: selects the row, scrolls with up and down at the edges, opens the species
 * (not in a row of dashes) with A, a tap on the row or a tap on "Confirm", leaves the screen with B or a tap on "Back", and
 * lets the selected row shine up and down */
void Gallery_OnRowCursor(s32 result, s32 place, GalleryCursor *cursor)
{
    s32 i;
    s32 moved;
    s32 chosen;
    GalleryTask *task;
    s32 id;

    task = sGalleryTask;
    id = Task_GetId(cursor);
    moved = 0;
    chosen = 0;

    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetX();
        Touch_GetY();
        if (Touch_IsReleased() != 0) {
            cursor->locked = 0;
        }
        for (i = 0; i < LIST_ROWS; i++) {
            Palette_SetBrightnessMain(i + ROW_COLORS, 1, 0);
        }
        Palette_MarkChangedMain();
    }
    if (Gallery_IsTouchInAreas(sGalleryRowAreas, LIST_ROWS) == 0 && Touch_IsPressed() != 0) {
        cursor->locked = 1;
    }
    if (cursor->locked == 1) {
        return;
    }

    if ((Keys_Pressed() & KEY_A) || Touch_IsTapInside(56, 168, 56, 16) != 0) {
        if (sGalleryTabList[task->top + task->row] != LIST_DASHES && sGalleryTabList[task->top + task->row] != LIST_EMPTY) {
            chosen = 1;
            task->state++;
            MenuButtons_End();
            Gallery_EndRowCursor(task);
        }
        Gallery_RequestPicture();
    } else if (Cursor_IsTapped(id) != 0) {
        if (sGalleryTabList[task->top + task->row] != LIST_DASHES && sGalleryTabList[task->top + task->row] != LIST_EMPTY) {
            chosen = 1;
            task->state++;
            MenuButtons_End();
            Gallery_EndRowCursor(task);
        }
    } else if ((Keys_Pressed() & KEY_B) || Touch_IsTapInside(0, 168, 56, 16) != 0) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->state = GALLERY_LEAVE;
        Gallery_EndRowCursor(task);
    }

    if (result == -1) {
        cursor->count = ARROW_DELAY;
        cursor->delay = ARROW_DELAY;
    }
    if (task->top <= 0) {
        Sprite_AddFlagsMain(SPRITE_ARROW_UP, SPRITE_HIDDEN);
    } else {
        Sprite_ClearFlagsMain(SPRITE_ARROW_UP, SPRITE_HIDDEN);
    }
    if (task->top >= task->topMax) {
        Sprite_AddFlagsMain(SPRITE_ARROW_DOWN, SPRITE_HIDDEN);
    } else {
        Sprite_ClearFlagsMain(SPRITE_ARROW_DOWN, SPRITE_HIDDEN);
    }

    switch (task->row) {
    case 0:
        if (task->top > 0 && (Keys_Repeated() & KEY_UP) && Gallery_IsTouchInAreas(sGalleryRowAreas, LIST_ROWS) != 1) {
            task->top--;
            ScrollBar_SetValue(task->scrollBar, task->top);
            Gallery_RequestPicture();
            Sound_PlayEffect(SOUND_CURSOR);
            moved = 1;
        }
        break;
    case LIST_ROWS - 1:
        if (task->top < task->topMax && (Keys_Repeated() & KEY_DOWN)
            && Gallery_IsTouchInAreas(sGalleryRowAreas, LIST_ROWS) != 1) {
            task->top++;
            ScrollBar_SetValue(task->scrollBar, task->top);
            Gallery_RequestPicture();
            Sound_PlayEffect(SOUND_CURSOR);
            moved = 1;
        }
        break;
    }

    if (chosen != 1) {
        switch (result) {
        case 0:
        case LIST_ROWS - 1:
            if (task->row != result) {
                task->row = result;
                Gallery_RequestPicture();
                moved = 1;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            cursor->count = ARROW_DELAY;
            cursor->delay = ARROW_DELAY;
            if (task->row != result) {
                task->row = result;
                Gallery_RequestPicture();
                moved = 1;
            }
            break;
        }
    }

    if (chosen == 1) {
        for (i = 0; i < LIST_ROWS; i++) {
            Palette_SetBrightnessMain(i + ROW_COLORS, 1, 0);
        }
        Palette_MarkChangedMain();
        Sound_PlayEffect(SOUND_CONFIRM);
    } else if (moved == 1) {
        cursor->glow = GLOW_MAX;
        cursor->glowStep = -GLOW_STEP;
        for (i = 0; i < LIST_ROWS; i++) {
            if (task->row == i) {
                Palette_SetBrightnessMain(i + ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
            } else {
                Palette_SetBrightnessMain(i + ROW_COLORS, 1, 0);
            }
        }
        Palette_MarkChangedMain();
    } else {
        cursor->glow += cursor->glowStep;
        if (cursor->glow < 0) {
            cursor->glow = 0;
            cursor->glowStep *= -1;
        } else if (cursor->glow > GLOW_MAX) {
            cursor->glow = GLOW_MAX;
            cursor->glowStep *= -1;
        }
        Palette_SetBrightnessMain(task->row + ROW_COLORS, 1, cursor->glow / 8);
        Palette_MarkChangedMain();
    }
}

/* 0x022A2068 makes the cursor over the menu of a species, on the main screen */
void Gallery_StartMenuCursor(GalleryTask *task)
{
    s32 i;
    GalleryCursor *cursor;

    task->menuCursor = Cursor_Create(CURSOR_SAME_ROW | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, Gallery_OnMenuCursor);
    for (i = 0; i < MENU_ROWS; i++) {
        Cursor_AddRect(sGalleryMenuAreas[i * 4], sGalleryMenuAreas[i * 4 + 1], sGalleryMenuAreas[i * 4 + 2],
                       sGalleryMenuAreas[i * 4 + 3], 0, task->menuCursor);
    }
    task->choice = MENU_PROFILE;
    task->page = MENU_PROFILE;
    cursor = Task_GetById(task->menuCursor);
    cursor->locked = 0;
    Sprite_SetAnimMain(sGalleryMenuSprites[task->choice], 1, ANIM_FOREVER);
}

/* 0x022A2118 ends it */
void Gallery_EndMenuCursor(GalleryTask *task)
{
    if (task->menuCursor == -1) {
        return;
    }
    Cursor_End(task->menuCursor);
    task->menuCursor = -1;
}

/* 0x022A2140 its onStep: marks the selected row and does what it says when it is chosen */
void Gallery_OnMenuCursor(s32 result, s32 place, GalleryCursor *cursor)
{
    s32 i;
    GalleryTask *task;
    s32 id;
    s32 changed;

    task = sGalleryTask;
    id = Task_GetId(cursor);
    changed = 0;
    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetX();
        Touch_GetY();
        if (Touch_IsReleased() != 0) {
            cursor->locked = 0;
        }
    }
    if (Gallery_IsTouchInAreas(sGalleryMenuAreas, MENU_ROWS) == 0 && Touch_IsPressed() != 0) {
        cursor->locked = 1;
    }
    if (cursor->locked == 1) {
        return;
    }
    switch (result) {
    case MENU_PROFILE:
        if (task->choice != result) {
            task->choice = result;
            changed = 1;
        }
        break;
    case MENU_SCAN_INFO:
        if (task->choice != result) {
            task->choice = result;
            changed = 1;
        }
        break;
    case MENU_VIEW_STATS:
        if (task->choice != result) {
            task->choice = result;
            changed = 1;
        }
        break;
    case MENU_RETURN:
        if (task->choice != result) {
            task->choice = result;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        for (i = 0; i < MENU_ROWS; i++) {
            if (task->choice == i) {
                Sprite_SetAnimMain(sGalleryMenuSprites[task->choice], 1, ANIM_FOREVER);
            } else {
                Sprite_SetAnimMain(sGalleryMenuSprites[i], 0, ANIM_FOREVER);
            }
        }
    }
    if ((Keys_Pressed() & KEY_A) == 0 && Touch_IsTapInside(56, 168, 56, 16) == 0 && Cursor_IsTapped(id) == 0) {
        return;
    }
    Gallery_HideScanLabels();
    Sound_PlayEffect(SOUND_CONFIRM);
    switch (task->choice) {
    case MENU_PROFILE:
        Gallery_HideHabitatPicture();
        Gallery_ClearInfoWindow(task);
        Gallery_ShowProfile(task);
        break;
    case MENU_SCAN_INFO:
        Gallery_ClearInfoWindow(task);
        Gallery_ShowHabitatPicture(task);
        Gallery_DoNothing();
        Gallery_SetScanDigits(task);
        Gallery_ShowScanLabels();
        Gallery_ShowScanInfo(task);
        break;
    case MENU_VIEW_STATS:
        task->state = GALLERY_STATS;
        task->data->wait = 0;
        MenuButtons_End();
        break;
    case MENU_RETURN:
        MenuButtons_End();
        task->state = GALLERY_BACK;
        break;
    }
    task->page = task->choice;
}

/* 0x022A237C makes the two arrows beside the picture, which go to the previous and the next species, and their cursor */
void Gallery_StartNeighborCursor(GalleryTask *task)
{
    s32 i;
    GalleryCursor *cursor;
    s32 id;

    task->neighborCursor = Cursor_Create(CURSOR_SAME_COLUMN | CURSOR_SILENT | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0,
                                         Gallery_OnNeighborCursor);
    Sprite_CreateAtMain(IMAGE_PREVIOUS, 0, 78, 9, 0, SPRITE_PREVIOUS);
    Sprite_SetPriorityMain(SPRITE_PREVIOUS, 2);
    Sprite_CreateAtMain(IMAGE_NEXT, 114, 92, 9, 0, SPRITE_NEXT);
    Sprite_SetPriorityMain(SPRITE_PREVIOUS, 2);     /* this one again, not SPRITE_NEXT */
    Sprite_AddFlagsMain(SPRITE_PREVIOUS, SPRITE_HIDDEN);
    Sprite_AddFlagsMain(SPRITE_NEXT, SPRITE_HIDDEN);
    for (i = 0; i < 2; i++) {
        Cursor_AddRect(sGalleryNeighborAreas[i * 4], sGalleryNeighborAreas[i * 4 + 1], sGalleryNeighborAreas[i * 4 + 2],
                       sGalleryNeighborAreas[i * 4 + 3], 0, task->neighborCursor);
    }
    cursor = Task_GetById(task->neighborCursor);
    cursor->count = ARROW_DELAY;
    cursor->delay = ARROW_DELAY;
    cursor->locked = 0;
    id = Task_GetId(cursor);
    Cursor_DisableSpot(0, id);
    Cursor_DisableSpot(1, id);
}

/* 0x022A24AC ends it and takes the arrows away */
void Gallery_EndNeighborCursor(GalleryTask *task)
{
    if (task->neighborCursor != -1) {
        Cursor_End(task->neighborCursor);
        task->neighborCursor = -1;
    }
    Sprite_DeleteMain(SPRITE_PREVIOUS);
    Sprite_DeleteMain(SPRITE_NEXT);
}

/* 0x022A24E4 its onStep, for the stylus and for left and right: goes to the next row of the list that is not dashes, and
 * shows its species on the page that is open. An arrow without such a species behind it is hidden */
void Gallery_OnNeighborCursor(s32 result, s32 place, GalleryCursor *cursor)
{
    s32 id;
    s32 changed;
    GalleryTask *task;
    s8 oldRow;
    u16 oldTop;
    s32 moved;
    s32 entry;                  /* place in the list */
    s32 i;
    s32 found;

    task = sGalleryTask;
    id = Task_GetId(cursor);
    changed = 0;
    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetX();
        Touch_GetY();
        if (Touch_IsReleased() != 0) {
            cursor->locked = 0;
        }
    }
    if (Gallery_IsTouchInAreas(sGalleryNeighborAreas, 2) == 0) {
        if ((Keys_Held() & KEY_LEFT) != 0) {
            result = 0;
        } else if ((Keys_Held() & KEY_RIGHT) != 0) {
            result = 1;
        } else if (Touch_IsPressed() != 0) {
            cursor->locked = 1;
        }
    }
    if (cursor->locked == 1) {
        return;
    }
    if (result == -1) {
        cursor->count = ARROW_DELAY;
        cursor->delay = ARROW_DELAY;
    }
    switch (result) {
    case 0:
        cursor->count++;
        if (cursor->count < cursor->delay) {
            break;
        }
        oldRow = task->row;
        oldTop = task->top;
        moved = 1;
        for (;;) {
            task->row--;
            if (task->row < 0) {
                task->row = 0;
                task->top--;
                if (task->top < 0) {
                    task->top = 0;
                    moved = 0;
                }
                if (task->top != task->lastTop) {
                    task->lastTop = task->top;
                }
            }
            entry = task->top + task->row;
            /* this order of the branches is needed for the same bytes, here and below */
            if (sGalleryTabList[entry] == LIST_DASHES || sGalleryTabList[entry] == LIST_EMPTY) {
                if (entry <= 0) {
                    Sprite_AddFlagsMain(SPRITE_PREVIOUS, SPRITE_HIDDEN);
                    task->row = oldRow;
                    task->top = oldTop;
                    moved = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (moved != 0) {
            Sprite_ClearFlagsMain(SPRITE_PREVIOUS, SPRITE_HIDDEN);
            Gallery_RequestPicture();
            Gallery_StartWalker();
        }
        cursor->count = 0;
        cursor->delay -= ARROW_DELAY_STEP;
        if (cursor->delay < ARROW_DELAY_LEAST) {
            cursor->delay = ARROW_DELAY_LEAST;
        }
        if (moved != 0) {
            changed = 1;
        }
        break;
    case 1:
        cursor->count++;
        if (cursor->count < cursor->delay) {
            break;
        }
        oldRow = task->row;
        oldTop = task->top;
        moved = 1;
        for (;;) {
            task->row++;
            if (task->row > task->rows - 1) {
                task->row = task->rows - 1;
                task->top++;
                if (task->top > task->topMax) {
                    task->top = task->topMax;
                    moved = 0;
                }
                if (task->top != task->lastTop) {
                    task->lastTop = task->top;
                }
            }
            entry = task->top + task->row;
            if (sGalleryTabList[entry] == LIST_DASHES || sGalleryTabList[entry] == LIST_EMPTY) {
                if (entry >= task->topMax + task->rows - 1) {
                    Sprite_AddFlagsMain(SPRITE_NEXT, SPRITE_HIDDEN);
                    task->row = oldRow;
                    task->top = oldTop;
                    moved = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (moved != 0) {
            Sprite_ClearFlagsMain(SPRITE_NEXT, SPRITE_HIDDEN);
            Gallery_RequestPicture();
            Gallery_StartWalker();
        }
        cursor->count = 0;
        cursor->delay -= ARROW_DELAY_STEP;
        if (cursor->delay < ARROW_DELAY_LEAST) {
            cursor->delay = ARROW_DELAY_LEAST;
        }
        if (moved != 0) {
            changed = 1;
        }
        break;
    }

    found = 0;
    for (i = 0; i < task->row + task->top; i++) {
        if (sGalleryTabList[i] != LIST_DASHES && sGalleryTabList[i] != LIST_EMPTY) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        Sprite_AddFlagsMain(SPRITE_PREVIOUS, SPRITE_HIDDEN);
        Cursor_DisableSpot(0, id);
    } else {
        Sprite_ClearFlagsMain(SPRITE_PREVIOUS, SPRITE_HIDDEN);
        Cursor_EnableSpot(0, id);
    }
    found = 0;
    for (i = task->row + task->top + 1; i < task->rows + task->topMax; i++) {
        if (sGalleryTabList[i] != LIST_DASHES && sGalleryTabList[i] != LIST_EMPTY) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        Sprite_AddFlagsMain(SPRITE_NEXT, SPRITE_HIDDEN);
        Cursor_DisableSpot(1, id);
    } else {
        Sprite_ClearFlagsMain(SPRITE_NEXT, SPRITE_HIDDEN);
        Cursor_EnableSpot(1, id);
    }
    if (changed != 1) {
        return;
    }
    Sound_PlayEffect(SOUND_CURSOR);
    Gallery_ShowFullName(task);
    Gallery_ShowName(task);
    Gallery_HideScanLabels();
    switch (task->page) {
    case MENU_PROFILE:
        Gallery_HideHabitatPicture();
        Gallery_ClearInfoWindow(task);
        Gallery_ShowProfile(task);
        return;
    case MENU_SCAN_INFO:
        Gallery_ClearInfoWindow(task);
        Gallery_ShowHabitatPicture(task);
        Gallery_DoNothing();
        Gallery_SetScanDigits(task);
        Gallery_ShowScanLabels();
        Gallery_ShowScanInfo(task);
        return;
    case MENU_VIEW_STATS:
        Gallery_HideHabitatPicture();
        Gallery_ClearInfoWindow(task);
        return;
    }
}

/* 0x022A29A0 makes the cursor over the picture of the species; the area is sGalleryUnusedPictureArea in numbers */
void Gallery_StartPictureCursor(GalleryTask *task)
{
    GalleryCursor *cursor;

    task->pictureCursor = Cursor_Create(CURSOR_SAME_COLUMN | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0,
                                        Gallery_OnPictureCursor);
    Cursor_AddRect(32, 8, 82, 128, 0, task->pictureCursor);
    cursor = Task_GetById(task->pictureCursor);
    cursor->count = 0;
    cursor->locked = 0;
}

/* 0x022A2A04 ends it and puts the battle sprite back to animation 0 */
void Gallery_EndPictureCursor(GalleryTask *task)
{
    if (task->pictureCursor != -1) {
        Cursor_End(task->pictureCursor);
        task->pictureCursor = -1;
    }
    BattleSprite_SetAnim(0, 0, ANIM_FOREVER, BATTLE_SPRITE_MAIN);
}

/* 0x022A2A40 its onStep: a tap on the picture, or Y, plays animation 1 of the battle sprite once */
void Gallery_OnPictureCursor(s32 result, s32 place, GalleryCursor *cursor)
{
    if (Cursor_IsTapped(Task_GetId(cursor)) != 0 || (Keys_Pressed() & KEY_Y) != 0) {
        BattleSprite_SetAnim(0, 1, 1, BATTLE_SPRITE_MAIN);
    }
    if (BattleSprite_IsAnimDone(0, BATTLE_SPRITE_MAIN) != 0) {
        BattleSprite_SetAnim(0, 0, ANIM_FOREVER, BATTLE_SPRITE_MAIN);
    }
}

/* 0x022A2AA4 1 = the stylus is in one of the areas */
s32 Gallery_IsTouchInAreas(const s16 *areas, s32 count)
{
    s32 x = -1;
    s32 y = -1;
    s32 i;

    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        x = (s16)Touch_GetX();
        y = (s16)Touch_GetY();
    }
    for (i = 0; i < count; i++) {
        if (areas[i * 4] <= x && areas[i * 4] + areas[i * 4 + 2] >= x
            && areas[i * 4 + 1] <= y && areas[i * 4 + 1] + areas[i * 4 + 3] >= y) {
            return 1;
        }
    }
    return 0;
}

/* ---- the five lists of species ---- */

/* 0x022A2B54 number of species that stand in the gallery */
s16 Gallery_CountEntries(void)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = SPECIES_FIRST; i < SPECIES_END; i++) {
        if (Gallery_GetSpecies(i)->inGallery != 0) {
            count++;
        }
    }
    return count;
}

/* 0x022A2B94 fills a list in the order of the species numbers; a species that was neither owned nor registered becomes
 * LIST_DASHES */
void Gallery_ListByNumber(u16 *out)
{
    s32 i;
    s32 count;
    s32 owned;
    s32 registered;

    memset(out, -1, SPECIES_END * sizeof(u16));
    count = 0;
    for (i = 0; i < SPECIES_END; i++) {
        if (Gallery_GetSpecies(i)->inGallery != 0) {
            owned = Species_WasOwned(i);
            registered = Species_IsRegistered(i);
            if (owned != 0 || registered != 0) {
                out[count] = i;
            } else {
                out[count] = LIST_DASHES;
            }
            count++;
        }
    }
}

/* 0x022A2C18 the same in the order of gSpeciesList, which is by name */
void Gallery_ListByName(u16 *out)
{
    s32 count;
    s32 *list;
    s32 listSize;
    s32 i;
    s32 owned;
    s32 registered;

    memset(out, -1, SPECIES_END * sizeof(u16));
    list = Species_GetList();
    listSize = Species_GetListSize();
    count = 0;
    for (i = 0; i < listSize; i++) {
        if (Gallery_GetSpecies(list[i])->inGallery != 0) {
            owned = Species_WasOwned(list[i]);
            registered = Species_IsRegistered(list[i]);
            if (owned != 0 || registered != 0) {
                out[count] = list[i];
            } else {
                out[count] = LIST_DASHES;
            }
            count++;
        }
    }
}

/* 0x022A2CB4 the same by family, the smallest number first; the rows without a species go to the end */
void Gallery_ListByFamily(u16 *out)
{
    s16 i;
    s16 j;

    Gallery_ListByNumber(out);
    for (i = 0; i < SPECIES_END; i++) {
        for (j = SPECIES_END - 1; i < j; j--) {
            u16 lower = out[j];
            u16 upper = out[j - 1];

            if ((s16)lower >= 0) {
                if ((s16)upper < 0) {
                    out[j] = upper;
                    out[j - 1] = lower;
                } else {
                    Species *lowerSpecies = Gallery_GetSpecies(lower);
                    Species *upperSpecies = Gallery_GetSpecies(upper);

                    if (lowerSpecies->family < upperSpecies->family) {
                        u16 swap = out[j];

                        out[j] = out[j - 1];
                        out[j - 1] = swap;
                    }
                }
            }
        }
    }
}

/* 0x022A2D70 the same by scan data, the highest first */
void Gallery_ListByScanData(u16 *out)
{
    s16 i;
    s16 j;

    Gallery_ListByNumber(out);
    for (i = 0; i < SPECIES_END; i++) {
        for (j = SPECIES_END - 1; i < j; j--) {
            u16 lower = out[j];
            u16 upper = out[j - 1];

            if ((s16)lower >= 0) {
                if ((s16)upper < 0) {
                    out[j] = upper;
                    out[j - 1] = lower;
                } else {
                    SpeciesCount *lowerCount = SpeciesCount_Get(lower);
                    SpeciesCount *upperCount = SpeciesCount_Get(upper);

                    if (lowerCount->scanData > upperCount->scanData) {
                        u16 swap = out[j];

                        out[j] = out[j - 1];
                        out[j - 1] = swap;
                    }
                }
            }
        }
    }
}

/* 0x022A2E34 an empty list, for the time the dial is between two notches */
void Gallery_ListNothing(u16 *out)
{
    memset(out, -1, SPECIES_END * sizeof(u16));
}

/* 0x022A2E4C copy of the record of a species */
Species *Gallery_GetSpecies(s32 id)
{
    return &sGalleryTask->data->species[id];
}

/* 0x022A2E70 copies the records of all species */
void Gallery_CopySpecies(GalleryTask *task)
{
    s32 i;

    for (i = 0; i < SPECIES_END; i++) {
        MI_CpuCopy8(Species_GetRecord(i), &task->data->species[i], sizeof(Species));
    }
}

/* ---- text windows ---- */

/* 0x022A2EC0 loads the fonts, which lie in the places of the window graphics: 3 and 4 for the sub screen, 5 and 6 for the
 * main screen */
void Gallery_LoadFonts(void)
{
    WindowGraphic_Release(4);
    Font_LoadSub(FONT_DG, 4, 14);
    WindowGraphic_Release(3);
    Font_LoadSub(FONT_00, 3, 14);
    WindowGraphic_Release(5);
    Font_LoadMain(FONT_DG, 5, 14);
    WindowGraphic_Release(6);
    Font_LoadMain(FONT_N, 6, 14);
}

/* 0x022A2F28 releases two of them, FONT_00 and FONT_N */
void Gallery_ReleaseFonts(void)
{
    WindowGraphic_Release(3);
    WindowGraphic_Release(6);
}

/* 0x022A2F40 writes the full name of the species into the info window */
void Gallery_ShowFullName(GalleryTask *task)
{
    Text *text;
    u16 *string;

    if ((u16)(sGalleryTabList[task->top + task->row] + 2) <= 1) {
        return;
    }
    Gallery_FreeFullName();
    string = Species_GetFullName((s16)sGalleryTabList[task->top + task->row]);
    text = &sGalleryFullNameText;
    sGalleryFullNameText.bg = 2;
    sGalleryFullNameText.tile = 1;
    sGalleryFullNameText.font = FONT_DG;
    sGalleryFullNameText.width = 28;
    sGalleryFullNameText.height = 2;
    text->buffer = Alloc(28 * 2 * 32, -8);
    text->map = Alloc(28 * 2 * 2, -8);
    Heap_FreeLater(text->buffer);
    Heap_FreeLater(text->map);
    text->flags = DRAW_SUB;
    Text_Init(text);
    Text_Draw(text, string, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(text, 2, 1, task->infoWindow);
}

/* 0x022A30C4 frees the text of the full name */
void Gallery_FreeFullName(void)
{
    if (sGalleryFullNameText.width != 0 && sGalleryFullNameText.height != 0) {
        Text_Free(&sGalleryFullNameText);
        __clear(&sGalleryFullNameText, sizeof(sGalleryFullNameText));
    }
}

/* 0x022A3114 writes the short name into the window of the picture. That is on the main screen, but the flag is DRAW_SUB */
void Gallery_ShowName(GalleryTask *task)
{
    Text *text;
    u16 *string;

    if ((u16)(sGalleryTabList[task->top + task->row] + 2) <= 1) {
        return;
    }
    Gallery_FreeName();
    string = Species_GetName(sGalleryTabList[task->top + task->row]);
    text = &sGalleryNameText;
    sGalleryNameText.bg = 2;
    sGalleryNameText.tile = 1;
    sGalleryNameText.font = FONT_DG;
    sGalleryNameText.width = 10;
    sGalleryNameText.height = 2;
    text->buffer = Alloc(10 * 2 * 32, -8);
    text->map = Alloc(10 * 2 * 2, -8);
    Heap_FreeLater(text->buffer);
    Heap_FreeLater(text->map);
    text->flags = DRAW_SUB;
    Text_Init(text);
    Text_Draw(text, string, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(text, 3, 1, task->pictureWindowMain);
}

/* 0x022A3298 frees the text of the short name */
void Gallery_FreeName(void)
{
    if (sGalleryNameText.width != 0 && sGalleryNameText.height != 0) {
        Text_Free(&sGalleryNameText);
        __clear(&sGalleryNameText, sizeof(sGalleryNameText));
    }
}

/* 0x022A32E8 without effect, like the next one: what they call is empty */
void Gallery_BeginProfile(void)
{
    TextFile_BeginNothing();
}

/* 0x022A32F4 see Gallery_BeginProfile */
void Gallery_EndProfile(void)
{
    TextFile_EndNothing();
}

/* 0x022A3300 page "Profile": writes the text about the species below its full name */
void Gallery_ShowProfile(GalleryTask *task)
{
    Text *text;
    u16 *string;

    if ((u16)(sGalleryTabList[task->top + task->row] + 2) <= 1) {
        return;
    }
    Gallery_FreeProfile();
    string = TextFile_GetCopyFromGroup(TEXT_GROUP_PROFILES, (s16)sGalleryTabList[task->top + task->row], 100);
    text = &sGalleryProfileText;
    sGalleryProfileText.bg = 2;
    sGalleryProfileText.tile = sGalleryFullNameText.width * sGalleryFullNameText.height + 1;
    sGalleryProfileText.font = FONT_00;
    sGalleryProfileText.width = 28;
    sGalleryProfileText.height = 12;
    text->buffer = Alloc(29 * 12 * 32, -8);         /* one column more than the text has */
    text->map = Alloc(29 * 12 * 2, -8);
    Heap_FreeLater(text->buffer);
    Heap_FreeLater(text->map);
    text->flags = DRAW_WHITE | DRAW_CENTERED | DRAW_SUB;
    Text_Init(text);
    Text_Draw(text, string, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(text, 1, 3, task->infoWindow);
}

/* 0x022A349C frees the text of the profile */
void Gallery_FreeProfile(void)
{
    if (sGalleryProfileText.width != 0 && sGalleryProfileText.height != 0) {
        Text_Free(&sGalleryProfileText);
        __clear(&sGalleryProfileText, sizeof(sGalleryProfileText));
    }
}

/* 0x022A34EC writes "Digimon Encountered" and "Allied Digimon", each as a number of SPECIES_LIST_COUNT */
void Gallery_DrawCounts(GalleryTask *task)
{
    Text *text;
    u16 *string;

    Gallery_FreeCounts();
    string = Text_Get(&gEncounterTexts, 0);
    sGalleryCountsText.bg = 2;
    sGalleryCountsText.tile = 1;
    sGalleryCountsText.font = FONT_00;
    sGalleryCountsText.width = 13;
    sGalleryCountsText.height = 16;
    text = &sGalleryCountsText;
    text->buffer = Alloc(sGalleryCountsText.width * sGalleryCountsText.height * 32, -8);
    text->map = Alloc(text->width * text->height * 2, -8);
    Heap_FreeLater(text->buffer);
    Heap_FreeLater(text->map);
    text->flags = DRAW_RIGHT | DRAW_SUB;
    Text_Init(text);
    TextInsert_SetNumber(0, task->encountered, 3);
    TextInsert_SetNumber(1, SPECIES_LIST_COUNT, 3);
    TextInsert_SetNumber(2, task->allied, 3);
    TextInsert_SetNumber(3, SPECIES_LIST_COUNT, 3);
    Text_DrawExpanded(text, string);
    Text_ShowInWindow(text, 0, 1, task->countWindow);
}

/* 0x022A3678 frees the text of the two numbers */
void Gallery_FreeCounts(void)
{
    if (sGalleryCountsText.width != 0 && sGalleryCountsText.height != 0) {
        Text_Free(&sGalleryCountsText);
        __clear(&sGalleryCountsText, sizeof(sGalleryCountsText));
    }
}

/* 0x022A36C8 the same in white letters */
void Gallery_ShowCounts(GalleryTask *task)
{
    Gallery_FreeCountTexts();
    Text_StartWhite();
    Gallery_DrawCounts(task);
    Text_EndWhite();
}

/* 0x022A36E8 frees the text of the numbers, and sGalleryUnusedTexts, which are never filled */
void Gallery_FreeCountTexts(void)
{
    s32 i;

    Gallery_FreeCounts();
    for (i = 0; i < 4; i++) {
        if (sGalleryUnusedTexts[i].width != 0 && sGalleryUnusedTexts[i].height != 0) {
            Text_Free(&sGalleryUnusedTexts[i]);
            memset(&sGalleryUnusedTexts[i], 0, sizeof(Text));
        }
    }
}

/* 0x022A3744 page "Scan Info": writes the place where the species lives, who befriended it (dashes, the player or "Tamer
 * Friend"), how often it was met and how often defeated. The scan data are sprites, see Gallery_SetScanDigits */
void Gallery_ShowScanInfo(GalleryTask *task)
{
    u16 speciesId;
    Species *species;
    u16 *string;

    speciesId = sGalleryTabList[task->top + task->row];
    species = Gallery_GetSpecies(speciesId);
    Gallery_FreeScanInfo();
    string = Text_Get(&gPlaceNames, species->habitat);
    Window_DrawText(task->infoWindow, 19, 5, 10, 2, string,
                    sGalleryFullNameText.width * sGalleryFullNameText.height + 1 + ABSOLUTE_TILE, FONT_00,
                    DRAW_WHITE | DRAW_RIGHT);
    if (Species_WasOwned(species->id) == 0) {
        string = Text_Get(&gGroundTexts, 6);
    } else if (Species_WasGotFromFriend(species->id) == 0) {
        string = (u16 *)gSaveData.name;
    } else {
        string = Text_Get(&gGroundTexts, 5);
    }
    Window_DrawText(task->infoWindow, 19, 9, 10, 2, string,
                    sGalleryFullNameText.width * sGalleryFullNameText.height + 21 + ABSOLUTE_TILE, FONT_00,
                    DRAW_WHITE | DRAW_RIGHT);
    Text_FromNumber(gSaveData.speciesCounts[speciesId].met, 3, sGalleryNumberTexts[0], 0);
    Window_DrawText(task->infoWindow, 26, 11, 3, 2, sGalleryNumberTexts[0],
                    sGalleryFullNameText.width * sGalleryFullNameText.height + 41 + ABSOLUTE_TILE, FONT_00, DRAW_WHITE);
    Text_FromNumber(gSaveData.speciesCounts[speciesId].defeated, 3, sGalleryNumberTexts[1], 0);
    Window_DrawText(task->infoWindow, 26, 13, 3, 2, sGalleryNumberTexts[1],
                    sGalleryFullNameText.width * sGalleryFullNameText.height + 47 + ABSOLUTE_TILE, FONT_00, DRAW_WHITE);
}

/* 0x022A3950 frees four texts that are never filled: Gallery_ShowScanInfo writes straight into the window */
void Gallery_FreeScanInfo(void)
{
    if (sGalleryUnusedTextA.width != 0 && sGalleryUnusedTextA.height != 0) {
        Text_Free(&sGalleryUnusedTextA);
        __clear(&sGalleryUnusedTextA, sizeof(sGalleryUnusedTextA));
    }
    if (sGalleryUnusedTextB.width != 0 && sGalleryUnusedTextB.height != 0) {
        Text_Free(&sGalleryUnusedTextB);
        __clear(&sGalleryUnusedTextB, sizeof(sGalleryUnusedTextB));
    }
    if (sGalleryUnusedTextC.width != 0 && sGalleryUnusedTextC.height != 0) {
        Text_Free(&sGalleryUnusedTextC);
        __clear(&sGalleryUnusedTextC, sizeof(sGalleryUnusedTextC));
    }
    if (sGalleryUnusedTextD.width != 0 && sGalleryUnusedTextD.height != 0) {
        Text_Free(&sGalleryUnusedTextD);
        __clear(&sGalleryUnusedTextD, sizeof(sGalleryUnusedTextD));
    }
}

/* ---- sprites of the menu and of the numbers ---- */

/* 0x022A3A70 makes the four rows of the menu, right of the main screen */
void Gallery_CreateMenu(void)
{
    Sprite_CreateAtMain(IMAGE_PROFILE, 280, 64, 6, 0, SPRITE_PROFILE);
    Sprite_CreateAtMain(IMAGE_SCAN_INFO, 280, 80, 6, 0, SPRITE_SCAN_INFO);
    Sprite_CreateAtMain(IMAGE_VIEW_STATS, 280, 96, 6, 0, SPRITE_VIEW_STATS);
    Sprite_CreateAtMain(IMAGE_RETURN, 280, 112, 6, 0, SPRITE_RETURN);
}

/* 0x022A3B10 takes the menu away */
void Gallery_DeleteMenu(void)
{
    Sprite_DeleteMain(SPRITE_PROFILE);
    Sprite_DeleteMain(SPRITE_SCAN_INFO);
    Sprite_DeleteMain(SPRITE_VIEW_STATS);
    Sprite_DeleteMain(SPRITE_RETURN);
}

/* 0x022A3B38 makes the labels of the page "Scan Info" and the digits of the scan data, all hidden */
void Gallery_CreateScanLabels(void)
{
    Sprite_CreateAtSub(IMAGE_HABITAT, 128, 56, 2, 0, SUB_HABITAT);
    Sprite_CreateAtSub(IMAGE_BEFRIENDED, 128, 88, 2, 0, SUB_BEFRIENDED);
    Sprite_CreateAtSub(IMAGE_MET, 128, 120, 2, 0, SUB_MET);
    Sprite_CreateAtSub(IMAGE_DEFEATED, 128, 136, 2, 0, SUB_DEFEATED);
    Sprite_CreateAtSub(IMAGE_SCAN_DATA, 88, 160, 2, 0, SUB_SCAN_DATA);
    Sprite_CreateAtSub(IMAGE_DIGITS, 198, 152, 3, 0, SUB_ONES);
    Sprite_CreateAtSub(IMAGE_DIGITS, 176, 152, 3, 0, SUB_TENS);
    Sprite_CreateAtSub(IMAGE_DIGITS, 154, 152, 3, 0, SUB_HUNDREDS);
    Sprite_CreateAtSub(IMAGE_PERCENT, 220, 152, 3, 0, SUB_PERCENT);
    Sprite_AddFlagsSub(SUB_HABITAT, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_BEFRIENDED, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_MET, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_DEFEATED, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_SCAN_DATA, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_ONES, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_TENS, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_HUNDREDS, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_PERCENT, SPRITE_HIDDEN);
}

/* 0x022A3D04 shows the labels and the digits */
void Gallery_ShowScanLabels(void)
{
    Sprite_ClearFlagsSub(SUB_HABITAT, SPRITE_HIDDEN);
    Sprite_ClearFlagsSub(SUB_BEFRIENDED, SPRITE_HIDDEN);
    Sprite_ClearFlagsSub(SUB_MET, SPRITE_HIDDEN);
    Sprite_ClearFlagsSub(SUB_DEFEATED, SPRITE_HIDDEN);
    Sprite_ClearFlagsSub(SUB_SCAN_DATA, SPRITE_HIDDEN);
    Sprite_ClearFlagsSub(SUB_ONES, SPRITE_HIDDEN);
    Sprite_ClearFlagsSub(SUB_TENS, SPRITE_HIDDEN);
    Sprite_ClearFlagsSub(SUB_HUNDREDS, SPRITE_HIDDEN);
    Sprite_ClearFlagsSub(SUB_PERCENT, SPRITE_HIDDEN);
}

/* 0x022A3D78 hides them */
void Gallery_HideScanLabels(void)
{
    Sprite_AddFlagsSub(SUB_HABITAT, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_BEFRIENDED, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_MET, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_DEFEATED, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_SCAN_DATA, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_ONES, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_TENS, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_HUNDREDS, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(SUB_PERCENT, SPRITE_HIDDEN);
}

/* 0x022A3DEC sets the three digits of the scan data, in percent */
void Gallery_SetScanDigits(GalleryTask *task)
{
    SpeciesCount *counts = &gSaveData.speciesCounts[sGalleryTabList[task->top + task->row]];
    s32 scanData = counts->scanData;

    Sprite_SetAnimSub(SUB_ONES, (s8)(scanData % 10), ANIM_FOREVER);
    Sprite_SetAnimSub(SUB_TENS, (s8)(scanData % 100 / 10), ANIM_FOREVER);
    Sprite_SetAnimSub(SUB_HUNDREDS, (s8)(scanData % 1000 / 100), ANIM_FOREVER);
}

/* one step of a row of the menu; 1 = it is in place */
static inline u8 SlideIn(s32 sprite)
{
    u8 done = 0;
    Sprite *record = Sprite_GetMain(sprite);

    record->x -= 16;
    if (record->x <= MENU_X) {
        record->x = MENU_X;
        done |= 1;
    }
    return done;
}

/* 0x022A3EE4 the menu slides in, a row starts when the one above it has arrived. 1 = all in place */
u8 Gallery_SlideMenuIn(void)
{
    u8 done = 0;                /* one bit per row */

    if (SlideIn(SPRITE_PROFILE) == 1) {
        done |= 1;
    }
    if ((done & 1) && SlideIn(SPRITE_SCAN_INFO) == 1) {
        done |= 2;
    }
    if ((done & 2) && SlideIn(SPRITE_VIEW_STATS) == 1) {
        done |= 4;
    }
    if ((done & 4) && SlideIn(SPRITE_RETURN) == 1) {
        done |= 8;
    }
    return done == 0xf;
}

/* ---- values that move ---- */

/* 0x022A4018 lets a value move to a target; Gallery_StepMove does one step */
void Gallery_StartMove(s32 move, s16 *value, s16 target, s16 step)
{
    sGalleryMoveVariables[move] = value;
    sGalleryMoveTargets[move] = target;
    sGalleryMoveSteps[move] = step;
}

/* 0x022A4048 one step; 1 = the variable has reached its target */
s32 Gallery_StepMove(s32 move)
{
    *sGalleryMoveVariables[move] += sGalleryMoveSteps[move];
    if (sGalleryMoveSteps[move] > 0) {
        if (*sGalleryMoveVariables[move] >= sGalleryMoveTargets[move]) {
            *sGalleryMoveVariables[move] = sGalleryMoveTargets[move];
            return 1;
        }
    } else if (sGalleryMoveSteps[move] < 0) {
        if (*sGalleryMoveVariables[move] <= sGalleryMoveTargets[move]) {
            *sGalleryMoveVariables[move] = sGalleryMoveTargets[move];
            return 1;
        }
    } else {
        *sGalleryMoveVariables[move] = sGalleryMoveTargets[move];
        return 1;
    }
    return 0;
}

/* 0x022A40F0 writes ":" and the number of a row in white; for LIST_DASHES and LIST_EMPTY spaces instead of the number */
void Gallery_DrawRowNumber(u16 number, s16 x, s16 y, s16 tile, u8 window)
{
    Text text;
    u16 *string;

    string = Video_AllocForFrame(10);
    string[0] = LETTER_COLON;
    if ((u16)(number + 2) <= 1) {
        string[3] = LETTER_SPACE;
        string[2] = LETTER_SPACE;
        string[1] = LETTER_SPACE;
        string[4] = LETTER_END;
    } else {
        Text_FromNumber(number, 3, string + 1, NUMBER_ZEROS);
    }
    Text_StartWhite();
    text.bg = 2;
    text.tile = tile + 1;
    text.font = FONT_N;
    text.width = 4;
    text.height = 2;
    text.buffer = Alloc(4 * 2 * 32, -8);
    text.map = Alloc(4 * 2 * 2, -8);
    Heap_FreeLater(text.buffer);
    Heap_FreeLater(text.map);
    text.flags = DRAW_NORMAL;
    Text_Init(&text);
    Text_Draw(&text, string, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(&text, x, y, window);
    Text_EndWhite();
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __clear(&text, sizeof(text));
    }
}
