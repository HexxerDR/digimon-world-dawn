/* The main menu, which script command 185 opens over the map: on the main screen six buttons with a help line, on the sub
 * screen the party (three active Digimon in large panels, the reserve in small ones), the money and the place. The buttons
 * lead to screens of ov00, ov07, ov16 and to saving; when such a screen is closed, the menu is built again.
 *
 * arm9 0x02039204-0x0203BFA8, 30 functions; compiled with -ipa file. A name that is not proven has "guess" in its comment. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/quest.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* the six buttons; the numbers are also those of their help texts */
enum {
    BUTTON_DIGIMON = 0,         /* "Check Digimon progress" */
    BUTTON_INVENTORY = 1,
    BUTTON_QUEST = 2,
    BUTTON_FARM = 3,            /* only if the player has a farm */
    BUTTON_TAMER = 4,           /* "Check info for" the player */
    BUTTON_SAVE = 5,
    BUTTON_COUNT = 6
};

/* MainMenu.state */
enum {
    STATE_OPEN = 0,
    STATE_FADE_IN = 1,
    STATE_START_INPUT = 2,
    STATE_MENU = 10,
    STATE_OPEN_SCREEN = 20,
    STATE_WAIT_SCREEN = 21,
    STATE_SCREEN_CLOSED = 22,
    STATE_REOPEN = 30,
    STATE_FADE_OUT = 900,
    STATE_WAIT_DARK = 901,
    STATE_CLOSE = 902,
    STATE_END = 903,
    STATE_CHOSEN = 1010,        /* a button was chosen: frees the menu and fades out */
    STATE_CHOSEN_WAIT_DARK = 1011,
    STATE_CHOSEN_DARK = 1012,
    STATE_BACK = 9010
};

enum {
    MENU_TASK_PRIORITY = 0x11d,
    NO_GRAPHIC = -1,
    NO_CURSOR = -1,
    PARTY_PANELS = 3,           /* of each sort */
    FADED_EXT_COLORS = 0x7fd,   /* the fades leave out the last three of the 0x800 extended colours */
    FRAME_FIRST_TILE = 0x380,   /* of BACKGROUND_LOWER_FRAME */
    FRAME_PALETTE = 5,

    MENU_TEXT_HELP = 0,         /* MenuWork.texts */
    MENU_TEXT_MONEY = 1,        /* 2 is not used */
    MENU_TEXT_PLACE = 3
};

/* flags of the panels */
enum {
    PANEL_SUB = 1               /* on the sub screen */
};

/* ActivePanel.state, ReservePanel.state */
enum {
    PANEL_OPEN = 1,
    PANEL_REDRAW = 2            /* write the texts again with the next update */
};

/* sizes in tiles */
enum {
    ACTIVE_PANEL_WIDTH = 13,
    RESERVE_PANEL_WIDTH = 10,
    PANEL_HEIGHT = 4,

    ACTIVE_PANEL_TILES = 41,    /* tiles that the texts and gauges of a panel take */
    RESERVE_PANEL_TILES = 23
};

/* Gauge.kind */
enum {
    GAUGE_HP = 0,
    GAUGE_MP = 1
};

/* number of a graphic (Background_GetFiles). The other two are BACKGROUND_PATTERN (m_bg02) and BACKGROUND_LOWER_FRAME
 * (md_flame00) */
enum {
    GRAPHIC_MENU_WINDOW = 0x79          /* m_win_2 */
};

/* images of the sprites; the names of the six are those of the screens that they lead to */
enum {
    IMAGE_TITLE_MAIN_MENU = 0x17c,      /* "Main Menu", in the lower right corner */
    IMAGE_BUTTON_DIGIMON = 0x1dd,
    IMAGE_BUTTON_FARM = 0x1de,
    IMAGE_BUTTON_INVENTORY = 0x1df,
    IMAGE_BUTTON_SAVE = 0x1e0,
    IMAGE_BUTTON_QUEST = 0x1e1,
    IMAGE_BUTTON_TAMER = 0x1e2,
    IMAGE_HELP_FRAME = 0x1e3            /* lies behind the help line */
};

/* animations of these images */
enum {
    ANIM_NORMAL = 0,
    ANIM_CHOSEN = 1,                    /* a button */
    ANIM_HINTS_MENU = 1,                /* IMAGE_BUTTON_HINTS */
    ANIM_LABELS_SMALL = 2               /* IMAGE_HP_LABELS for a small panel */
};

/* ---- types ---- */

/* one text window, as handed to Text_Init (Text of windows.c) */
typedef struct Text28 {
    u32 flags;          /* DRAW_... */
    u16 bg;
    u16 palette;
    u16 color;
    u16 tile;
    u16 font;
    s16 spacing;
    u16 fixedWidth;
    s16 width;          /* tiles; 0 = not in use */
    s16 height;
    u16 x;
    u16 y;
    u8 pad1A[2];
    void *buffer;
    u16 *map;
    u8 pad24[4];
} Text28;

typedef struct { /* PaletteData */
    u8 pad0[0xc];
    void *data;
} MenuPalette;

typedef struct { /* CharacterData */
    u8 pad0[0x10];
    u32 size;
    void *data;
} MenuChars;

typedef struct { /* ScreenData */
    u8 pad0[0xc];
    u16 data[1];
} MenuScreen;

/* the files of a background and what they hold; as BgGraphics of Digimon World DS */
typedef struct {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    MenuPalette *palette;
    MenuChars *chars;
    MenuScreen *screen;
} MenuGraphics;

/* the screen's work area */
typedef struct MenuWork {
    MenuGraphics graphics[2];
    s32 buttons[6];     /* 0x30: sprites, by BUTTON_... */
    s32 helpFrame;      /* IMAGE_HELP_FRAME */
    s32 buttonsSprite;  /* IMAGE_BUTTON_HINTS; MenuButtons_Start has its touch areas there */
    s32 titleSprite;    /* IMAGE_TITLE_MAIN_MENU */
    Text28 texts[4];    /* 0x54: MENU_TEXT_... */
} MenuWork; /* 0xf4 */

/* what was chosen; it stays when the menu opens a screen */
typedef struct MenuChoice {
    u8 unused0[8];
    s16 button;         /* BUTTON_... */
    u8 unusedA[4];
} MenuChoice; /* 0xe */

/* the task's record */
typedef struct MainMenu {
    u8 pad0[0x10];
    s32 onEnd;          /* Task.onEnd, 0 = nothing to do */
    u8 pad14[8];
    MenuWork *work;     /* 0x1c */
    MenuChoice *choice;
    u16 state;          /* 0x24: STATE_... */
    u16 unusedA;        /* only set to 0 */
    u8 partyWindow;     /* NO_WINDOW = none */
    u8 pad29[3];
    s32 cursor;         /* NO_CURSOR = none */
    s32 cycleSub;       /* the rotating colours of the background */
    s32 cycleMain;
} MainMenu;

/* Gauge of battle_panels.c */
typedef struct {
    u8 kind;            /* GAUGE_... */
    u8 bg;
    s16 tile;
    u8 palette;
    u8 backColor;
    u8 width;           /* tiles */
    u8 pad7;
    s32 value;
    s32 value2;
    s32 max;
    u8 rest[0x90];      /* only the gauge itself uses it */
} PanelGauge; /* 0xa4 */

/* the large panel of an active Digimon */
typedef struct ActivePanel {
    u8 window;
    u8 state;           /* PANEL_OPEN, PANEL_REDRAW */
    s16 x;              /* tiles, in the window */
    s16 y;
    u8 pad6[2];
    DigimonData *digimon;
    s32 hpLabels;       /* sprite of IMAGE_HP_LABELS. Each sprite with its palette */
    u16 hpLabelPalette;
    u8 pad12[2];
    s32 face;
    u16 facePalette;
    u8 pad1A[2];
    s32 familyIcon;
    u16 familyIconPalette;
    u16 gaugePalette;
    u16 priority;       /* of the sprites */
    s16 bg;             /* where the texts and gauges take their tiles, and the first one */
    s16 tile;
    u16 flags;          /* PANEL_SUB; also handed to the texts as DRAW_SUB */
    u16 tileCount;      /* guess: ACTIVE_PANEL_TILES; nobody reads it */
    u8 pad2E[2];
    Text28 unusedText;  /* never drawn */
    Text28 text;        /* the level, then the name: both are written with this one */
    Text28 hpText;
    Text28 mpText;
    PanelGauge hpGauge;
    PanelGauge mpGauge;
} ActivePanel; /* 0x218 */

/* the small panel of a Digimon of the reserve; fields as in ActivePanel */
typedef struct ReservePanel {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *digimon;
    s32 hpLabels;
    u16 hpLabelPalette;
    u16 gaugePalette;
    u16 priority;
    s16 bg;
    s16 tile;
    u16 flags;
    u16 tileCount;      /* guess, as there */
    u8 pad1e[2];
    Text28 unusedText;  /* never drawn */
    Text28 text;
    PanelGauge hpGauge; /* 0x70 */
} ReservePanel; /* 0x114 */

typedef struct { /* Sprite */
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
} PanelSprite;

typedef struct { /* Window (windows.c) */
    u8 pad0[0xe];
    s16 x;
    s16 y;
} PanelWindow;

/* argument of MainMenu_OpenActive */
typedef struct ActiveSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    DigimonData *digimon;
    u16 hpLabelPalette;
    u16 facePalette;
    u16 familyIconPalette;
    u16 gaugePalette;
    u16 priority;
    s16 bg;
    s16 tile;
    u16 flags;
} ActiveSetup;

/* argument of MainMenu_OpenReserve */
typedef struct ReserveSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    DigimonData *digimon;
    u16 hpLabelPalette;
    u16 gaugePalette;
    u16 priority;
    s16 bg;
    s16 tile;
    u16 flags;
} ReserveSetup;

typedef struct { /* WindowDesc with a signed graphic */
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
} MenuWindowDesc;

/* VramRequest; VramCopy of Digimon World DS */
typedef struct {
    u16 flags;
    void *src;
    void *dst;
    s16 dstTile;
    u16 unusedE;
    u16 rowSize;
    u16 rows;
    u16 size;
} MenuVramRequest;

/* ScreenCopy, also in Digimon World DS */
typedef struct {
    u8 bg;
    s16 firstTile;
    s16 palette;
    s16 x;
    s16 y;
    s16 srcX;
    s16 srcY;
    s16 width;
    s16 height;
    u16 *src;
    s16 srcWidth;
    s16 srcHeight;
} MenuScreenCopy;

typedef struct { /* the same with a number in place of the source */
    u8 bg;
    s16 firstTile;
    s16 palette;
    s16 x;
    s16 y;
    s16 srcX;
    s16 srcY;
    s16 width;
    s16 height;
    s32 src;            /* 0 fills the place with one tile (ScreenData_CopyPartTo) */
    s16 srcWidth;
    s16 srcHeight;
} HelpScreenCopy;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void MainMenu_Open(void);
void MainMenu_Reopen(void);
void MainMenu_Close(MainMenu *menu);
void MainMenu_Leave(MainMenu *menu);
void MainMenu_Task(void);
void MainMenu_LoadBackgrounds(MainMenu *menu);
void MainMenu_FreeBackgrounds(MainMenu *menu);
void MainMenu_ShowBackgrounds(MainMenu *menu);
/* the parameter of the next three is unused; the callers load it (ROM) */
void MainMenu_ClearVideo(MainMenu *menu);
void MainMenu_LoadFonts(MainMenu *menu);
void MainMenu_ReleaseFonts(MainMenu *menu);
void MainMenu_CreateButtons(MainMenu *menu);
void MainMenu_StartCursor(MainMenu *menu);
void MainMenu_OnCursor(s32 button, s32 unused, u8 *task);
void MainMenu_ShowInfo(MainMenu *menu);
void MainMenu_CloseParty(void);
void MainMenu_LoadWindowGraphic(s8 slot, s8 palette);
void MainMenu_ReleaseWindowGraphic(void);
s32 MainMenu_OpenWindow(s32 area, s32 flags, s32 x, s32 y);
void MainMenu_OpenActive(s32 place, ActiveSetup *setup);
void MainMenu_CloseActive(s16 place);
void MainMenu_DeleteActiveSprites(s16 place);
void MainMenu_UpdateActive(void);
void MainMenu_OpenReserve(s32 place, ReserveSetup *setup);
void MainMenu_CloseReserve(s16 place);
void MainMenu_DeleteReserveSprites(s16 place);
void MainMenu_UpdateReserve(void);
void MainMenu_ShowHelp(MainMenu *menu, s16 x, s16 y, s16 bg, u16 tile, u16 flags);

/* ---- tables and variables ---- */

extern const s16 gMainMenuWindowAreas[8];

/* The ROM reaches the five variables from the start of their area. They are not one struct: with one, two literals of
 * MainMenu_Open would change places. Of two variables of the same size the one defined first stands behind the other. */

/* 0x0213D915 slot of the window graphic that MainMenu_OpenWindow takes for WINDOW_SUB, NO_GRAPHIC = none */
s8 gMainMenuGraphicSub;

/* 0x0213D914 the same for the main screen; nothing here sets it, it stays 0 */
s8 gMainMenuGraphicMain;

/* 0x0213D918 the open menu, 0 = closed */
MainMenu *gMainMenu;

/* 0x0213D91C */
ReservePanel gMainMenuReserve[PARTY_PANELS];

/* 0x0213DC58 */
ActivePanel gMainMenuActive[PARTY_PANELS];

/* ---- functions ---- */

/* 0x02039204 opens the menu, for the script command */
void MainMenu_Start(void)
{
    MainMenu_Open();
}

/* 0x02039210 is the menu open, or a screen that was opened from it */
s32 MainMenu_IsOpen(void)
{
    return gMainMenu != 0;
}

/* 0x0203922C makes the task and its work areas and loads the graphics */
void MainMenu_Open(void)
{
    MainMenu *menu;
    MenuWork *work;
    u8 *choice;

    Overlay_Load(OVERLAY_OV07);
    Screen_SetMode(9);
    menu = Task_Create(MainMenu_Task, MENU_TASK_PRIORITY);
    menu->onEnd = 0;
    gMainMenu = menu;
    work = HeapAlloc(sizeof(MenuWork), 4);
    menu->work = work;
    memset(work, 0, sizeof(MenuWork));
    choice = HeapAlloc(sizeof(MenuChoice), 4);
    menu->choice = (MenuChoice *)choice;
    choice[0] = 0;      /* byte by byte in the ROM; a loop or memset gives other code */
    choice[1] = 0;
    choice[2] = 0;
    choice[3] = 0;
    choice[4] = 0;
    choice[5] = 0;
    choice[6] = 0;
    choice[7] = 0;
    choice[8] = 0;
    choice[9] = 0;
    choice[10] = 0;
    choice[11] = 0;
    choice[12] = 0;
    choice[13] = 0;
    menu->state = STATE_OPEN;
    menu->unusedA = 0;
    menu->partyWindow = NO_WINDOW;
    Window_SetLayersSub(2, 1);
    Window_SetLayersMain(2, 1);
    MainMenu_LoadWindowGraphic(0, 2);
    MainMenu_LoadBackgrounds(menu);
    MainMenu_LoadFonts(menu);
    MenuPanels_Start();
}

/* 0x020393A4 loads the graphics again after a screen that was opened from the menu; the chosen button stays */
void MainMenu_Reopen(void)
{
    MainMenu *menu;

    Screen_SetMode(9);
    menu = gMainMenu;
    menu->state = STATE_OPEN;
    menu->unusedA = 0;
    menu->partyWindow = NO_WINDOW;
    Window_SetLayersSub(2, 1);
    Window_SetLayersMain(2, 1);
    MainMenu_LoadWindowGraphic(0, 2);
    MainMenu_LoadBackgrounds(menu);
    MainMenu_LoadFonts(menu);
}

/* 0x02039408 frees everything that the menu has, at its end */
void MainMenu_Close(MainMenu *menu)
{
    MenuWork *work;
    void *memory;

    MainMenu_CloseParty();
    MainMenu_ReleaseWindowGraphic();
    if (menu->partyWindow != NO_WINDOW) {
        Window_Close(menu->partyWindow);
        menu->partyWindow = NO_WINDOW;
    }
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    if (menu->cursor != NO_CURSOR) {
        Cursor_End(menu->cursor);
        menu->cursor = NO_CURSOR;
    }
    MainMenu_FreeBackgrounds(menu);
    MainMenu_ReleaseFonts(menu);
    work = menu->work;
    if (work->texts[0].width != 0 && work->texts[0].height != 0) {
        Text_Free(&work->texts[0]);
        memset(&menu->work->texts[0], 0, sizeof(Text28));
    }
    work = menu->work;
    if (work->texts[1].width != 0 && work->texts[1].height != 0) {
        Text_Free(&work->texts[1]);
        memset(&menu->work->texts[1], 0, sizeof(Text28));
    }
    work = menu->work;
    if (work->texts[2].width != 0 && work->texts[2].height != 0) {
        Text_Free(&work->texts[2]);
        memset(&menu->work->texts[2], 0, sizeof(Text28));
    }
    work = menu->work;
    if (work->texts[3].width != 0 && work->texts[3].height != 0) {
        Text_Free(&work->texts[3]);
        memset(&menu->work->texts[3], 0, sizeof(Text28));
    }
    MainMenu_ClearVideo(menu);
    memory = menu->work;
    HeapFree(memory);
    memory = menu->choice;
    HeapFree(memory);
    MenuPanels_Stop();
}

/* 0x02039588 the same before a screen opens: work areas and menu panels stay */
void MainMenu_Leave(MainMenu *menu)
{
    MenuWork *work;

    MainMenu_CloseParty();
    MainMenu_ReleaseWindowGraphic();
    if (menu->partyWindow != NO_WINDOW) {
        Window_Close(menu->partyWindow);
        menu->partyWindow = NO_WINDOW;
    }
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    if (menu->cursor != NO_CURSOR) {
        Cursor_End(menu->cursor);
        menu->cursor = NO_CURSOR;
    }
    MainMenu_FreeBackgrounds(menu);
    MainMenu_ReleaseFonts(menu);
    work = menu->work;
    if (work->texts[0].width != 0 && work->texts[0].height != 0) {
        Text_Free(&work->texts[0]);
        memset(&menu->work->texts[0], 0, sizeof(Text28));
    }
    work = menu->work;
    if (work->texts[1].width != 0 && work->texts[1].height != 0) {
        Text_Free(&work->texts[1]);
        memset(&menu->work->texts[1], 0, sizeof(Text28));
    }
    work = menu->work;
    if (work->texts[2].width != 0 && work->texts[2].height != 0) {
        Text_Free(&work->texts[2]);
        memset(&menu->work->texts[2], 0, sizeof(Text28));
    }
    work = menu->work;
    if (work->texts[3].width != 0 && work->texts[3].height != 0) {
        Text_Free(&work->texts[3]);
        memset(&menu->work->texts[3], 0, sizeof(Text28));
    }
    MainMenu_ClearVideo(menu);
}

/* 0x020396C0 the task of the menu: opens it, waits for a button, runs the screen of that button and builds the menu again */
void MainMenu_Task(void)
{
    MainMenu *menu = Task_GetCurrent();

    switch (menu->state) {
    case STATE_OPEN:
        Overlay_Load(OVERLAY_MAP);
        Overlay_Load(OVERLAY_OV04_ALIAS);
        Overlay_Load(OVERLAY_OV07);
        if (Farm_Count() != 0) {
            Flag_Set(FLAG_MENU_HAS_FARM);
        }
        Sound_PlayMusic(MUSIC_MENU);
        MainMenu_ShowBackgrounds(menu);
        menu->partyWindow = MainMenu_OpenWindow(0, WINDOW_SUB, 0, 0);
        MainMenu_ShowInfo(menu);
        menu->work->buttonsSprite = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
        Sprite_SetAnimMain(menu->work->buttonsSprite, ANIM_HINTS_MENU, ANIM_FOREVER);
        menu->work->titleSprite = Sprite_CreateMain(IMAGE_TITLE_MAIN_MENU, 164, 176, 14, 0);
        MainMenu_CreateButtons(menu);
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        menu->state++;
        break;
    case STATE_FADE_IN:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        menu->cycleSub = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
        menu->cycleMain = PaletteCycle_StartMain(2, 14, 6, 1, PALETTE_ENDLESS);
        menu->state++;
        break;
    case STATE_START_INPUT:
        MainMenu_StartCursor(menu);
        MenuButtons_Start(&menu->state, STATE_BACK, KEY_B, STATE_CHOSEN, KEY_A); /* the two buttons at the lower edge */
        menu->state = STATE_MENU;
        break;
    case STATE_MENU:
        break;
    case STATE_CHOSEN:
        MainMenu_Leave(menu);
        Sound_PlayEffect(SOUND_CONFIRM);
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        menu->state++;
        break;
    case STATE_CHOSEN_WAIT_DARK:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        menu->state++;
        break;
    case STATE_CHOSEN_DARK:
        menu->state = STATE_OPEN_SCREEN;
        return;
    case STATE_BACK:
        Sound_PlayEffect(SOUND_CANCEL);
        menu->state = STATE_FADE_OUT;
        return;
    case STATE_OPEN_SCREEN:
        switch (menu->choice->button) {
        case BUTTON_DIGIMON:
            DigimonMenu_Open();
            break;
        case BUTTON_INVENTORY:
            Inventory_Open();
            break;
        case BUTTON_QUEST:
            QuestScreen_Open(10);
            break;
        case BUTTON_FARM:
            Overlay_Load(OVERLAY_OV16);
            MainMenuFarm_Open();
            break;
        case BUTTON_TAMER:
            TamerInfo_Open();
            break;
        case BUTTON_SAVE:
            SaveScreen_Open();
            break;
        }
        menu->state++;
        return;
    case STATE_WAIT_SCREEN:
        switch (menu->choice->button) {
        case BUTTON_DIGIMON:
            if (DigimonMenu_IsClosed() == 1) {
                menu->state++;
            }
            break;
        case BUTTON_INVENTORY:
            if (Inventory_IsClosed() == 1) {
                menu->state++;
            }
            break;
        case BUTTON_QUEST:
            if (QuestScreen_IsOpen() == 0) {
                Overlay_Load(OVERLAY_MAP);
                menu->state++;
            }
            break;
        case BUTTON_FARM:
            if (MainMenuFarm_IsClosed() != 0) {
                menu->state++;
            }
            break;
        case BUTTON_TAMER:
            if (TamerInfo_IsClosed() == 1) {
                menu->state++;
            }
            break;
        case BUTTON_SAVE:
            if (SaveScreen_IsClosed() == 1) {
                menu->state++;
            }
            break;
        }
        return;
    case STATE_SCREEN_CLOSED:
        if (Flag_Test(FLAG_CLOSE_MAIN_MENU) != 0) {
            menu->state = STATE_CLOSE;
        } else {
            menu->state = STATE_REOPEN;
        }
        return;
    case STATE_REOPEN:
        MainMenu_Reopen();
        break;
    case STATE_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        menu->state++;
        break;
    case STATE_WAIT_DARK:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        menu->state++;
        break;
    case STATE_CLOSE:
        MainMenu_Close(menu);
        menu->state++;
        return;
    case STATE_END:
        Task_End(menu);
        gMainMenu = 0;
        return;
    }
    MainMenu_UpdateActive();
    MainMenu_UpdateReserve();
}

/* 0x02039DBC loads the files of the two backgrounds */
void MainMenu_LoadBackgrounds(MainMenu *menu)
{
    char *const *files = Background_GetFiles(BACKGROUND_PATTERN);

    menu->work->graphics[0].paletteFile = File_LoadPalette(&menu->work->graphics[0].palette, files[0]);
    menu->work->graphics[0].charFile = File_LoadChars(&menu->work->graphics[0].chars, files[1]);
    menu->work->graphics[0].screenFile = File_LoadScreen(&menu->work->graphics[0].screen, files[2]);
    files = Background_GetFiles(BACKGROUND_LOWER_FRAME);
    menu->work->graphics[1].paletteFile = File_LoadPalette(&menu->work->graphics[1].palette, files[0]);
    menu->work->graphics[1].charFile = File_LoadChars(&menu->work->graphics[1].chars, files[1]);
    menu->work->graphics[1].screenFile = File_LoadScreen(&menu->work->graphics[1].screen, files[2]);
}

/* 0x02039E70 stops the rotating colours and frees the files */
void MainMenu_FreeBackgrounds(MainMenu *menu)
{
    void *file;

    PaletteCycle_StopSub(menu->cycleSub);
    PaletteCycle_StopMain(menu->cycleMain);
    file = menu->work->graphics[0].paletteFile;
    if (file != 0) {
        HeapFree(file);
        menu->work->graphics[0].paletteFile = 0;
    }
    file = menu->work->graphics[0].charFile;
    if (file != 0) {
        HeapFree(file);
        menu->work->graphics[0].charFile = 0;
    }
    file = menu->work->graphics[0].screenFile;
    if (file != 0) {
        HeapFree(file);
        menu->work->graphics[0].screenFile = 0;
    }
    file = menu->work->graphics[1].paletteFile;
    if (file != 0) {
        HeapFree(file);
        menu->work->graphics[1].paletteFile = 0;
    }
    file = menu->work->graphics[1].charFile;
    if (file != 0) {
        HeapFree(file);
        menu->work->graphics[1].charFile = 0;
    }
    file = menu->work->graphics[1].screenFile;
    if (file != 0) {
        HeapFree(file);
        menu->work->graphics[1].screenFile = 0;
    }
}

/* 0x02039FC8 shows the first background on both screens and the second one on another layer of the main screen */
void MainMenu_ShowBackgrounds(MainMenu *menu)
{
    MenuVramRequest request = {0};
    MenuScreenCopy copy = {0};
    MenuChars *chars;
    MenuPalette *palette;
    MenuScreen *screen;
    u32 paletteSize;

    chars = menu->work->graphics[0].chars;
    request.src = chars->data;
    request.dst = G2S_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = menu->work->graphics[0].palette;
    paletteSize = Palette_GetSize(menu->work->graphics[0].paletteFile, palette);
    Palette_LoadSub(0, (u16)(paletteSize / 2), palette->data);
    screen = menu->work->graphics[0].screen;
    copy.bg = 0;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 32;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenSub(&copy);

    chars = menu->work->graphics[0].chars;
    request.src = chars->data;
    request.dst = G2_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = menu->work->graphics[0].palette;
    paletteSize = Palette_GetSize(menu->work->graphics[0].paletteFile, palette);
    Palette_LoadMain(0, (u16)(paletteSize / 2), palette->data);
    screen = menu->work->graphics[0].screen;
    copy.bg = 0;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 32;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);

    chars = menu->work->graphics[1].chars;
    request.src = chars->data;
    request.dst = (u8 *)G2_GetBG2CharPtr() + FRAME_FIRST_TILE * TILE_BYTES_16;
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = menu->work->graphics[1].palette;
    paletteSize = Palette_GetSize(menu->work->graphics[1].paletteFile, palette);
    Palette_LoadMain(COLORS_BG + FRAME_PALETTE * 16,(u16)(paletteSize / 2), palette->data);
    screen = menu->work->graphics[1].screen;
    copy.bg = 2;
    copy.firstTile = FRAME_FIRST_TILE;
    copy.palette = FRAME_PALETTE;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 32;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
}

/* 0x0203A280 clears the video memory of both screens (backgrounds, sprites, OAM) and takes its banks away */
void MainMenu_ClearVideo(MainMenu *menu)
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

/* 0x0203A328 loads the fonts of the menu */
void MainMenu_LoadFonts(MainMenu *menu)
{
    Font_LoadSub(FONT_DG, 2, 15);
    Font_LoadSub(FONT_00, 3, 15);
    Font_LoadSub(FONT_S, 4, 15);
    Font_LoadSub(FONT_S2, 5, 15);
    Font_LoadMain(FONT_00, 6, 15);
}

/* 0x0203A380 releases them */
void MainMenu_ReleaseFonts(MainMenu *menu)
{
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
    Font_ReleaseMain(FONT_00);
}

/* 0x0203A3B0 makes the sprites of the six buttons, in two rows; without a farm its button stands outside the screen */
void MainMenu_CreateButtons(MainMenu *menu)
{
    menu->work->buttons[BUTTON_DIGIMON] = Sprite_CreateMain(IMAGE_BUTTON_DIGIMON, 48, 40, 0, 0);
    menu->work->buttons[BUTTON_INVENTORY] = Sprite_CreateMain(IMAGE_BUTTON_INVENTORY, 128, 40, 0, 0);
    menu->work->buttons[BUTTON_QUEST] = Sprite_CreateMain(IMAGE_BUTTON_QUEST, 208, 40, 0, 0);
    if (Flag_Test(FLAG_MENU_HAS_FARM) != 0) {
        menu->work->buttons[BUTTON_FARM] = Sprite_CreateMain(IMAGE_BUTTON_FARM, 48, 96, 0, 0);
    } else {
        menu->work->buttons[BUTTON_FARM] = Sprite_CreateMain(IMAGE_BUTTON_FARM, -208, 96, 0, 0);
    }
    menu->work->buttons[BUTTON_TAMER] = Sprite_CreateMain(IMAGE_BUTTON_TAMER, 128, 96, 0, 0);
    menu->work->buttons[BUTTON_SAVE] = Sprite_CreateMain(IMAGE_BUTTON_SAVE, 208, 96, 0, 0);
    menu->work->helpFrame = Sprite_CreateMain(IMAGE_HELP_FRAME, 0, 120, 1, 0);
    Sprite_SetPriorityMain(menu->work->helpFrame, 2);
}

/* 0x0203A4E8 starts the cursor over the buttons and marks the one that was chosen last. Without a farm the keys skip its button */
void MainMenu_StartCursor(MainMenu *menu)
{
    s32 i;

    menu->cursor = Cursor_Create(CURSOR_SAME_ROW | CURSOR_SAME_COLUMN, menu->choice->button, MainMenu_OnCursor);
    for (i = 0; i < BUTTON_COUNT; i++) {
        if (Flag_Test(FLAG_MENU_HAS_FARM) == 0 && i == BUTTON_FARM) {
            Cursor_AddSprite(menu->work->buttons[i], SPOT_PEN_ONLY, menu->cursor);
        } else {
            Cursor_AddSprite(menu->work->buttons[i], 0, menu->cursor);
        }
    }
    Sprite_SetAnimMain(menu->work->buttons[menu->choice->button], ANIM_CHOSEN, ANIM_FOREVER);
    MainMenu_ShowHelp(menu, 6, 16, 2, 1, DRAW_CENTERED);
}

/* 0x0203A5CC called by the cursor: marks another button and shows its help, or opens the button when it is tapped again */
void MainMenu_OnCursor(s32 button, s32 unused, u8 *task)
{
    MainMenu *menu = gMainMenu;
    s32 taskId = Task_GetId(task);
    s32 changed;
    s32 i;

    if (button != -1 && button != menu->choice->button) {
        menu->choice->button = button;
        changed = 1;
    } else {
        changed = 0;
    }
    if (changed == 1) {
        for (i = 0; i < BUTTON_COUNT; i++) {
            Sprite_SetAnimMain(menu->work->buttons[i], ANIM_NORMAL, ANIM_FOREVER);
        }
        Sprite_SetAnimMain(menu->work->buttons[menu->choice->button], ANIM_CHOSEN, ANIM_FOREVER);
        MainMenu_ShowHelp(menu, 6, 16, 2, 1, DRAW_CENTERED);
    } else if (Cursor_TakeTap(taskId) != 0) {
        MenuButtons_End();
        menu->state = STATE_CHOSEN;
    }
}

/* 0x0203A6B8 fills the window on the sub screen: opens a panel for each of the first three active Digimon and of the reserve,
 * writes the money and the name of the place */
void MainMenu_ShowInfo(MainMenu *menu)
{
    ActiveSetup active;
    ReserveSetup reserve;
    void *digimon;
    void *money;
    MenuWork *work;
    u16 *place;
    Text28 *text;

    active.window = menu->partyWindow;
    active.gaugePalette = 14;
    active.bg = 2;
    active.flags = PANEL_SUB;
    active.priority = 2;
    digimon = Digimon_Find(Party_GetActive(0));
    if (digimon != 0) {
        active.digimon = digimon;
        active.x = 1;
        active.y = 3;
        active.hpLabelPalette = 0;
        active.facePalette = 1;
        active.familyIconPalette = 2;
        active.tile = 0;
        MainMenu_OpenActive(0, &active);
    }

    digimon = Digimon_Find(Party_GetActive(1));
    if (digimon != 0) {
        active.digimon = digimon;
        active.x = 1;
        active.y = 8;
        active.hpLabelPalette = 3;
        active.facePalette = 4;
        active.familyIconPalette = 5;
        active.tile = ACTIVE_PANEL_TILES;
        MainMenu_OpenActive(1, &active);
    }

    digimon = Digimon_Find(Party_GetActive(2));
    if (digimon != 0) {
        active.digimon = digimon;
        active.x = 1;
        active.y = 13;
        active.hpLabelPalette = 6;
        active.facePalette = 7;
        active.familyIconPalette = 8;
        active.tile = 2 * ACTIVE_PANEL_TILES;
        MainMenu_OpenActive(2, &active);
    }

    reserve.window = menu->partyWindow;
    reserve.gaugePalette = 14;
    reserve.bg = 2;
    reserve.flags = PANEL_SUB;
    reserve.priority = 2;
    digimon = Digimon_Find(Party_GetReserve(0));
    if (digimon != 0) {
        reserve.digimon = digimon;
        reserve.x = 21;
        reserve.y = 6;
        reserve.hpLabelPalette = 0;
        reserve.tile = 3 * ACTIVE_PANEL_TILES;
        MainMenu_OpenReserve(0, &reserve);
    }

    digimon = Digimon_Find(Party_GetReserve(1));
    if (digimon != 0) {
        reserve.digimon = digimon;
        reserve.x = 21;
        reserve.y = 9;
        reserve.hpLabelPalette = 3;
        reserve.tile = 3 * ACTIVE_PANEL_TILES + RESERVE_PANEL_TILES;
        MainMenu_OpenReserve(1, &reserve);
    }

    digimon = Digimon_Find(Party_GetReserve(2));
    if (digimon != 0) {
        reserve.digimon = digimon;
        reserve.x = 21;
        reserve.y = 12;
        reserve.hpLabelPalette = 6;
        reserve.tile = 3 * ACTIVE_PANEL_TILES + 2 * RESERVE_PANEL_TILES;
        MainMenu_OpenReserve(2, &reserve);
    }

    Text_StartWhite();
    Window_FillText(menu->partyWindow, 4, 19, 7, 2, 0);

    if (menu->work->texts[MENU_TEXT_MONEY].width != 0 && menu->work->texts[MENU_TEXT_MONEY].height != 0) {
        Text_Free(&menu->work->texts[MENU_TEXT_MONEY]);
        memset(&menu->work->texts[MENU_TEXT_MONEY], 0, sizeof(Text28));
    }

    money = Video_AllocForFrame(8 * sizeof(u16));
    Text_FromNumber(gSaveData.money, 7, money, 0);

    work = menu->work;
    work->texts[MENU_TEXT_MONEY].bg = 2;
    work->texts[MENU_TEXT_MONEY].tile = 193;
    work->texts[MENU_TEXT_MONEY].font = FONT_00;
    work->texts[MENU_TEXT_MONEY].width = 7;
    work->texts[MENU_TEXT_MONEY].height = 2;
    work->texts[MENU_TEXT_MONEY].buffer = Video_AllocForFrame(7 * 2 * TILE_BYTES_16);
    work->texts[MENU_TEXT_MONEY].map = Video_AllocForFrame(7 * 2 * sizeof(u16));
    work->texts[MENU_TEXT_MONEY].flags = DRAW_SUB | DRAW_FIXED_WIDTH | DRAW_RIGHT;
    Text_Init(&work->texts[MENU_TEXT_MONEY]);
    Text_Draw(&work->texts[MENU_TEXT_MONEY], money, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(&work->texts[MENU_TEXT_MONEY], 4, 19, menu->partyWindow);

    Window_FillText(menu->partyWindow, 22, 21, 9, 2, 0);

    if (menu->work->texts[MENU_TEXT_PLACE].width != 0 && menu->work->texts[MENU_TEXT_PLACE].height != 0) {
        Text_Free(&menu->work->texts[MENU_TEXT_PLACE]);
        memset(&menu->work->texts[MENU_TEXT_PLACE], 0, sizeof(Text28));
    }

    place = Place_GetNameOfMap(gSaveData.map.map);

    text = &menu->work->texts[MENU_TEXT_PLACE];
    text->bg = 2;
    text->tile = 225;
    text->font = FONT_00;
    text->width = 9;
    text->height = 2;
    text->buffer = Video_AllocForFrame(text->width * text->height * TILE_BYTES_16);
    text->map = Video_AllocForFrame(text->width * text->height * 2);
    text->flags = DRAW_SUB;
    Text_Init(text);
    Text_Draw(text, place, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(text, 22, 21, menu->partyWindow);

    Text_EndWhite();
}

/* 0x0203AABC closes the six panels of the party */
void MainMenu_CloseParty(void)
{
    MainMenu_DeleteActiveSprites(0);
    MainMenu_CloseActive(0);
    MainMenu_DeleteActiveSprites(1);
    MainMenu_CloseActive(1);
    MainMenu_DeleteActiveSprites(2);
    MainMenu_CloseActive(2);
    MainMenu_DeleteReserveSprites(0);
    MainMenu_CloseReserve(0);
    MainMenu_DeleteReserveSprites(1);
    MainMenu_CloseReserve(1);
    MainMenu_DeleteReserveSprites(2);
    MainMenu_CloseReserve(2);
}

/* 0x0203AB24 loads the graphic of the party window into a slot of the sub screen */
void MainMenu_LoadWindowGraphic(s8 slot, s8 palette)
{
    char *const *files;

    gMainMenuGraphicSub = slot;
    files = Background_GetFiles(GRAPHIC_MENU_WINDOW);
    WindowGraphic_LoadFilesSub(files, slot, NEW_TILES, palette);
}

/* 0x0203AB58 releases it */
void MainMenu_ReleaseWindowGraphic(void)
{
    s8 slot = gMainMenuGraphicSub;

    if (slot == NO_GRAPHIC) {
        return;
    }
    WindowGraphic_Release(slot);
    gMainMenuGraphicSub = NO_GRAPHIC;
}

/* 0x0203AB88 opens a window with one of the two parts of the graphic (area). flags: WINDOW_...; NO_WINDOW if there is no graphic */
s32 MainMenu_OpenWindow(s32 area, s32 flags, s32 x, s32 y)
{
    MenuWindowDesc desc;
    s32 onSub = flags & WINDOW_SUB;

    if (onSub != 0) {
        if (gMainMenuGraphicSub == NO_GRAPHIC) {
            return NO_WINDOW;
        }
    } else if (gMainMenuGraphicMain == NO_GRAPHIC) {
        return NO_WINDOW;
    }
    desc.flags = flags;
    desc.x = x;
    desc.y = y;
    desc.graphic = (onSub != 0) ? (u8)gMainMenuGraphicSub : (u8)gMainMenuGraphicMain;
    desc.graphicX = gMainMenuWindowAreas[area * 4];
    desc.graphicY = gMainMenuWindowAreas[area * 4 + 1];
    desc.width = gMainMenuWindowAreas[area * 4 + 2];
    desc.height = gMainMenuWindowAreas[area * 4 + 3];
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    return Window_Open(&desc);
}

/* 0x0203AC78 opens the large panel of an active Digimon: makes its sprites and sets up both gauges. The code has two slips:
 * the face is always made on the sub screen, and what follows it sets priority and hidden flag of the family icon once more
 * instead of the face's */
void MainMenu_OpenActive(s32 place, ActiveSetup *setup)
{
    ActivePanel *panel = &gMainMenuActive[place];
    PanelWindow *window;
    PanelGauge *mpGauge;

    if ((panel->state & PANEL_OPEN) != 0) {
        return;
    }
    panel->window = setup->window;
    panel->state = PANEL_OPEN | PANEL_REDRAW;
    panel->x = setup->x;
    panel->y = setup->y;
    panel->digimon = setup->digimon;
    panel->hpLabelPalette = setup->hpLabelPalette;
    panel->familyIconPalette = setup->familyIconPalette;
    panel->facePalette = setup->facePalette;
    panel->gaugePalette = setup->gaugePalette;
    panel->priority = setup->priority;
    panel->bg = setup->bg;
    panel->tile = setup->tile;
    panel->flags = setup->flags;
    panel->tileCount = ACTIVE_PANEL_TILES;
    memset(&panel->unusedText, 0, sizeof(Text28));
    memset(&panel->text, 0, sizeof(Text28));
    memset(&panel->hpText, 0, sizeof(Text28));
    memset(&panel->mpText, 0, sizeof(Text28));
    window = Window_Get(panel->window);
    if ((panel->flags & PANEL_SUB) != 0) {
        panel->hpLabels = Sprite_CreateSub(IMAGE_HP_LABELS, (window->x + (panel->x + 4)) * 8,
                                           (window->y + (panel->y - 1)) * 8, panel->hpLabelPalette, 0);
        Sprite_SetPrioritySub(panel->hpLabels, panel->priority);
        Sprite_AddFlagsSub(panel->hpLabels, SPRITE_HIDDEN);
        panel->familyIcon = Family_CreateIconSub(0, (window->x + (panel->x + 13)) * 8,
                                                 (window->y + (panel->y + 2)) * 8, panel->familyIconPalette, NEW_SPRITE);
        Sprite_SetPrioritySub(panel->familyIcon, panel->priority);
        Sprite_AddFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
        panel->face = Sprite_CreateSub(Species_GetFace(panel->digimon->species), (window->x + panel->x) * 8,
                                       (window->y + panel->y) * 8, panel->facePalette, 0);
        Sprite_SetPrioritySub(panel->familyIcon, panel->priority);
        Sprite_AddFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
    } else {
        panel->hpLabels = Sprite_CreateMain(IMAGE_HP_LABELS, (window->x + (panel->x + 4)) * 8,
                                            (window->y + (panel->y - 1)) * 8, panel->hpLabelPalette, 0);
        Sprite_SetPriorityMain(panel->hpLabels, panel->priority);
        Sprite_AddFlagsMain(panel->hpLabels, SPRITE_HIDDEN);
        panel->familyIcon = Family_CreateIconMain(0, (window->x + (panel->x + 13)) * 8,
                                                  (window->y + (panel->y + 2)) * 8, panel->familyIconPalette, NEW_SPRITE);
        Sprite_SetPriorityMain(panel->familyIcon, panel->priority);
        Sprite_AddFlagsMain(panel->familyIcon, SPRITE_HIDDEN);
        panel->face = Sprite_CreateSub(Species_GetFace(panel->digimon->species), (window->x + panel->x) * 8,
                                       (window->y + panel->y) * 8, panel->facePalette, 0);
        Sprite_SetPrioritySub(panel->familyIcon, panel->priority);
        Sprite_AddFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
    }
    panel->hpGauge.kind = GAUGE_HP;
    panel->hpGauge.bg = panel->bg;
    panel->hpGauge.tile = panel->tile + 27;
    panel->hpGauge.palette = panel->gaugePalette;
    panel->hpGauge.backColor = 0;
    panel->hpGauge.width = 4;
    panel->hpGauge.value = (panel->digimon != 0) ? panel->digimon->hp : 0;
    panel->hpGauge.value2 = 0;
    panel->hpGauge.max = (panel->digimon != 0) ? panel->digimon->hpMax : 0;
    if ((panel->flags & PANEL_SUB) != 0) {
        Gauge_InitSub(&panel->hpGauge);
    } else {
        Gauge_InitMain(&panel->hpGauge);
    }
    panel->mpGauge.kind = GAUGE_MP;
    mpGauge = &panel->mpGauge;
    mpGauge->bg = panel->bg;
    mpGauge->tile = panel->tile + 38;
    mpGauge->palette = panel->gaugePalette;
    mpGauge->backColor = 0;
    mpGauge->width = 4;
    mpGauge->value = (panel->digimon != 0) ? panel->digimon->mp : 0;
    mpGauge->value2 = 0;
    mpGauge->max = (panel->digimon != 0) ? panel->digimon->mpMax : 0;
    if ((panel->flags & PANEL_SUB) != 0) {
        Gauge_InitSub(mpGauge);
    } else {
        Gauge_InitMain(mpGauge);
    }
}

/* 0x0203B054 closes a large panel: empties its place in the window, frees its texts and clears the record */
void MainMenu_CloseActive(s16 place)
{
    ActivePanel *panel = &gMainMenuActive[place];

    if ((panel->state & PANEL_OPEN) == 0) {
        return;
    }
    Window_FillText(panel->window, panel->x, panel->y, ACTIVE_PANEL_WIDTH, PANEL_HEIGHT, 0);
    Window_Redraw(panel->window);
    if (panel->unusedText.width != 0 && panel->unusedText.height != 0) {
        Text_Free(&panel->unusedText);
        memset(&panel->unusedText, 0, sizeof(Text28));
    }
    if (panel->text.width != 0 && panel->text.height != 0) {
        Text_Free(&panel->text);
        memset(&panel->text, 0, sizeof(Text28));
    }
    if (panel->hpText.width != 0 && panel->hpText.height != 0) {
        Text_Free(&panel->hpText);
        memset(&panel->hpText, 0, sizeof(Text28));
    }
    if (panel->mpText.width != 0 && panel->mpText.height != 0) {
        Text_Free(&panel->mpText);
        memset(&panel->mpText, 0, sizeof(Text28));
    }
    memset(panel, 0, sizeof(ActivePanel));
}

/* 0x0203B170 deletes the sprites of a large panel; has to come before MainMenu_CloseActive, which clears the record */
void MainMenu_DeleteActiveSprites(s16 place)
{
    ActivePanel *panel = &gMainMenuActive[place];

    if ((panel->state & PANEL_OPEN) == 0) {
        return;
    }
    if ((panel->flags & PANEL_SUB) != 0) {
        Sprite_DeleteSub(panel->hpLabels);
        Sprite_DeleteSub(panel->familyIcon);
        Sprite_DeleteSub(panel->face);
        return;
    }
    Sprite_DeleteMain(panel->hpLabels);
    Sprite_DeleteMain(panel->familyIcon);
    Sprite_DeleteMain(panel->face);
}

/* 0x0203B1D0 every frame: shows the sprites of the large panels and puts them where the window is; a panel with PANEL_REDRAW
 * gets its family, gauges, level, name, HP and MP drawn */
void MainMenu_UpdateActive(void)
{
    s32 i;
    PanelWindow *window;
    ActivePanel *panel;
    PanelSprite *sprite;
    u16 *letters;
    s16 *name;

    for (i = 0, panel = gMainMenuActive; i < PARTY_PANELS; panel++, i++) {
        if ((panel->state & PANEL_OPEN) != 0) {
            if (panel->digimon == 0) {
                if ((panel->flags & PANEL_SUB) != 0) {
                    Sprite_AddFlagsSub(panel->hpLabels, SPRITE_HIDDEN);
                    Sprite_AddFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
                    Sprite_AddFlagsSub(panel->face, SPRITE_HIDDEN);
                } else {
                    Sprite_AddFlagsMain(panel->hpLabels, SPRITE_HIDDEN);
                    Sprite_AddFlagsMain(panel->familyIcon, SPRITE_HIDDEN);
                    Sprite_AddFlagsMain(panel->face, SPRITE_HIDDEN);
                }
            } else {
                if ((panel->flags & PANEL_SUB) != 0) {
                    Sprite_ClearFlagsSub(panel->hpLabels, SPRITE_HIDDEN);
                    Sprite_ClearFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
                    Sprite_ClearFlagsSub(panel->face, SPRITE_HIDDEN);
                } else {
                    Sprite_ClearFlagsMain(panel->hpLabels, SPRITE_HIDDEN);
                    Sprite_ClearFlagsMain(panel->familyIcon, SPRITE_HIDDEN);
                    Sprite_ClearFlagsMain(panel->face, SPRITE_HIDDEN);
                }
            }

            window = Window_Get(panel->window);

            if ((panel->flags & PANEL_SUB) != 0) {
                sprite = Sprite_GetSub(panel->hpLabels);
            } else {
                sprite = Sprite_GetMain(panel->hpLabels);
            }
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + 4)) * 8;
                sprite->y = (window->y + (panel->y - 1)) * 8;
            }

            if ((panel->flags & PANEL_SUB) != 0) {
                sprite = Sprite_GetSub(panel->familyIcon);
            } else {
                sprite = Sprite_GetMain(panel->familyIcon);
            }
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + 13)) * 8;
                sprite->y = (window->y + (panel->y + 2)) * 8;
            }

            if ((panel->flags & PANEL_SUB) != 0) {
                sprite = Sprite_GetSub(panel->face);
            } else {
                sprite = Sprite_GetMain(panel->face);
            }
            if (sprite != 0) {
                sprite->x = (window->x + panel->x) * 8;
                sprite->y = (window->y + panel->y) * 8;
            }

            if ((panel->state & PANEL_REDRAW) != 0) {
                panel->state &= ~PANEL_REDRAW;
                Window_FillText(panel->window, panel->x, panel->y, ACTIVE_PANEL_WIDTH, PANEL_HEIGHT, 0);
                if (panel->digimon == 0) {
                    Window_Redraw(panel->window);
                    return;
                }

                if ((panel->flags & PANEL_SUB) != 0) {
                    Family_SetIconSub(panel->digimon->family, panel->familyIcon);
                } else {
                    Family_SetIconMain(panel->digimon->family, panel->familyIcon);
                }
                Gauge_ShowInWindow(&panel->hpGauge, panel->x + 6, panel->y + 2, panel->window);
                Gauge_ShowInWindow(&panel->mpGauge, panel->x + 13, panel->y + 2, panel->window);

                /* level */
                if (panel->text.width != 0 && panel->text.height != 0) {
                    Text_Free(&panel->text);
                    memset(&panel->text, 0, sizeof(Text28));
                }
                letters = Video_AllocForFrame(3 * sizeof(u16));
                Text_FromNumber(panel->digimon->level, 2, letters, 0);
                panel->text.bg = (u8)panel->bg;
                panel->text.tile = panel->tile + 1;
                panel->text.font = FONT_S2;
                panel->text.width = 3;
                panel->text.height = 1;
                panel->text.buffer = Video_AllocForFrame(3 * TILE_BYTES_16);
                panel->text.map = Video_AllocForFrame(3 * sizeof(u16));
                panel->text.flags = panel->flags;
                Text_Init(&panel->text);
                Text_Draw(&panel->text, letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text, panel->x + 16, panel->y + 1, panel->window);

                /* name */
                if (panel->text.width != 0 && panel->text.height != 0) {
                    Text_Free(&panel->text);
                    memset(&panel->text, 0, sizeof(Text28));
                }
                name = panel->digimon->name;
                panel->text.bg = (u8)panel->bg;
                panel->text.tile = panel->tile + 4;
                panel->text.font = FONT_DG;
                panel->text.width = 8;
                panel->text.height = 2;
                panel->text.buffer = Video_AllocForFrame(8 * 2 * TILE_BYTES_16);
                panel->text.map = Video_AllocForFrame(8 * 2 * sizeof(u16));
                panel->text.flags = panel->flags;
                Text_Init(&panel->text);
                Text_Draw(&panel->text, (u16 *)name, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text, panel->x + 4, panel->y, panel->window);

                /* HP / largest HP */
                if (panel->hpText.width != 0 && panel->hpText.height != 0) {
                    Text_Free(&panel->hpText);
                    memset(&panel->hpText, 0, sizeof(Text28));
                }
                letters = Video_AllocForFrame(7 * sizeof(u16));
                Text_FromNumber(panel->digimon->hp, 4, letters, 0);
                letters[4] = LETTER_SLASH;
                Text_FromNumber(panel->digimon->hpMax, 4, letters + 5, 0);
                panel->hpText.bg = (u8)panel->bg;
                panel->hpText.tile = panel->tile + 20;
                panel->hpText.font = FONT_S;
                panel->hpText.width = 7;
                panel->hpText.height = 1;
                panel->hpText.buffer = Video_AllocForFrame(7 * TILE_BYTES_16);
                panel->hpText.map = Video_AllocForFrame(7 * sizeof(u16));
                panel->hpText.flags = panel->flags;
                Text_Init(&panel->hpText);
                Text_Draw(&panel->hpText, letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->hpText, panel->x + 4, panel->y + 3, panel->window);

                /* MP / largest MP */
                if (panel->mpText.width != 0 && panel->mpText.height != 0) {
                    Text_Free(&panel->mpText);
                    memset(&panel->mpText, 0, sizeof(Text28));
                }
                letters = Video_AllocForFrame(7 * sizeof(u16));
                Text_FromNumber(panel->digimon->mp, 4, letters, 0);
                letters[4] = LETTER_SLASH;
                Text_FromNumber(panel->digimon->mpMax, 4, letters + 5, 0);
                panel->mpText.bg = (u8)panel->bg;
                panel->mpText.tile = panel->tile + 31;
                panel->mpText.font = FONT_S;
                panel->mpText.width = 7;
                panel->mpText.height = 1;
                panel->mpText.buffer = Video_AllocForFrame(7 * TILE_BYTES_16);
                panel->mpText.map = Video_AllocForFrame(7 * sizeof(u16));
                panel->mpText.flags = panel->flags;
                Text_Init(&panel->mpText);
                Text_Draw(&panel->mpText, letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->mpText, panel->x + 11, panel->y + 3, panel->window);
            }
        }
    }
}

/* 0x0203B7F0 opens the small panel of a Digimon of the reserve: one sprite and the HP gauge */
void MainMenu_OpenReserve(s32 place, ReserveSetup *setup)
{
    ReservePanel *panel = &gMainMenuReserve[place];
    PanelWindow *window;

    if ((panel->state & PANEL_OPEN) != 0) {
        return;
    }
    panel->window = setup->window;
    panel->state = PANEL_OPEN | PANEL_REDRAW;
    panel->x = setup->x;
    panel->y = setup->y;
    panel->digimon = setup->digimon;
    panel->hpLabelPalette = setup->hpLabelPalette;
    panel->gaugePalette = setup->gaugePalette;
    panel->priority = setup->priority;
    panel->bg = setup->bg;
    panel->tile = setup->tile;
    panel->flags = setup->flags;
    panel->tileCount = ACTIVE_PANEL_TILES;
    memset(&panel->unusedText, 0, sizeof(Text28));
    memset(&panel->text, 0, sizeof(Text28));
    window = Window_Get(panel->window);
    if ((panel->flags & PANEL_SUB) != 0) {
        panel->hpLabels = Sprite_CreateSub(IMAGE_HP_LABELS, (window->x + panel->x) * 8,
                                           (window->y + (panel->y + 1)) * 8, panel->hpLabelPalette, 0);
        Sprite_SetAnimSub(panel->hpLabels, ANIM_LABELS_SMALL, ANIM_FOREVER);
        Sprite_SetPrioritySub(panel->hpLabels, panel->priority);
        Sprite_AddFlagsSub(panel->hpLabels, SPRITE_HIDDEN);
    } else {
        panel->hpLabels = Sprite_CreateMain(IMAGE_HP_LABELS, (window->x + panel->x) * 8,
                                            (window->y + (panel->y + 1)) * 8, panel->hpLabelPalette, 0);
        Sprite_SetAnimMain(panel->hpLabels, ANIM_LABELS_SMALL, ANIM_FOREVER);
        Sprite_SetPriorityMain(panel->hpLabels, panel->priority);
        Sprite_AddFlagsMain(panel->hpLabels, SPRITE_HIDDEN);
    }
    panel->hpGauge.kind = GAUGE_HP;
    panel->hpGauge.bg = panel->bg;
    panel->hpGauge.tile = panel->tile + 20;
    panel->hpGauge.palette = panel->gaugePalette;
    panel->hpGauge.backColor = 0;
    panel->hpGauge.width = 4;
    panel->hpGauge.value = (panel->digimon != 0) ? panel->digimon->hp : 0;
    panel->hpGauge.value2 = 0;
    panel->hpGauge.max = (panel->digimon != 0) ? panel->digimon->hpMax : 0;
    if ((panel->flags & PANEL_SUB) != 0) {
        Gauge_InitSub(&panel->hpGauge);
    } else {
        Gauge_InitMain(&panel->hpGauge);
    }
}

/* 0x0203B9EC closes a small panel: empties its place in the window, frees its texts and clears the record */
void MainMenu_CloseReserve(s16 place)
{
    ReservePanel *panel = &gMainMenuReserve[place];

    if ((panel->state & PANEL_OPEN) == 0) {
        return;
    }
    Window_FillText(panel->window, panel->x, panel->y, RESERVE_PANEL_WIDTH, PANEL_HEIGHT, 0);
    Window_Redraw(panel->window);
    if (panel->unusedText.width != 0 && panel->unusedText.height != 0) {
        Text_Free(&panel->unusedText);
        memset(&panel->unusedText, 0, sizeof(Text28));
    }
    if (panel->text.width != 0 && panel->text.height != 0) {
        Text_Free(&panel->text);
        memset(&panel->text, 0, sizeof(Text28));
    }
    memset(panel, 0, sizeof(ReservePanel));
}

/* 0x0203BAB0 deletes the sprite of a small panel; has to come before MainMenu_CloseReserve */
void MainMenu_DeleteReserveSprites(s16 place)
{
    ReservePanel *panel = &gMainMenuReserve[place];

    if ((panel->state & PANEL_OPEN) == 0) {
        return;
    }
    if (panel->flags & PANEL_SUB) {
        Sprite_DeleteSub(panel->hpLabels);
    } else {
        Sprite_DeleteMain(panel->hpLabels);
    }
}

/* 0x0203BAF0 every frame: shows the sprites of the small panels and puts them where the window is; a panel with PANEL_REDRAW
 * gets its gauge, level and name drawn */
void MainMenu_UpdateReserve(void)
{
    void *level;
    s32 i;
    ReservePanel *panel;
    PanelSprite *sprite;
    PanelWindow *window;
    s16 *name;

    for (i = 0, panel = gMainMenuReserve; i < PARTY_PANELS; panel++, i++) {
        if ((panel->state & PANEL_OPEN) != 0) {
            if (panel->digimon == 0) {
                if ((panel->flags & PANEL_SUB) != 0) {
                    Sprite_AddFlagsSub(panel->hpLabels, SPRITE_HIDDEN);
                } else {
                    Sprite_AddFlagsMain(panel->hpLabels, SPRITE_HIDDEN);
                }
            } else {
                if ((panel->flags & PANEL_SUB) != 0) {
                    Sprite_ClearFlagsSub(panel->hpLabels, SPRITE_HIDDEN);
                } else {
                    Sprite_ClearFlagsMain(panel->hpLabels, SPRITE_HIDDEN);
                }
            }
            if (panel->window == NO_WINDOW) {
                if ((panel->flags & PANEL_SUB) != 0) {
                    sprite = Sprite_GetSub(panel->hpLabels);
                } else {
                    sprite = Sprite_GetMain(panel->hpLabels);
                }
                if (sprite != 0) {
                    sprite->x = panel->x * 8;
                    sprite->y = (panel->y - 1) * 8;
                }
            } else {
                window = Window_Get(panel->window);
                if ((panel->flags & PANEL_SUB) != 0) {
                    sprite = Sprite_GetSub(panel->hpLabels);
                } else {
                    sprite = Sprite_GetMain(panel->hpLabels);
                }
                if (sprite != 0) {
                    sprite->x = (window->x + panel->x) * 8;
                    sprite->y = (window->y + (panel->y - 1)) * 8;
                }
            }
            if ((panel->state & PANEL_REDRAW) != 0) {
                panel->state &= ~PANEL_REDRAW;
                Window_FillText(panel->window, panel->x, panel->y, RESERVE_PANEL_WIDTH, PANEL_HEIGHT, 0);
                if (panel->digimon == 0) {
                    Window_Redraw(panel->window);
                    return;
                }
                Gauge_ShowInWindow(&panel->hpGauge, panel->x + 2, panel->y + 2, panel->window);

                /* level */
                if (panel->text.width != 0 && panel->text.height != 0) {
                    Text_Free(&panel->text);
                    memset(&panel->text, 0, sizeof(Text28));
                }
                level = Video_AllocForFrame(3 * sizeof(u16));
                Text_FromNumber(panel->digimon->level, 2, level, 0);
                panel->text.bg = (u8)panel->bg;
                panel->text.tile = panel->tile + 1;
                panel->text.font = FONT_S2;
                panel->text.width = 3;
                panel->text.height = 1;
                panel->text.buffer = Video_AllocForFrame(3 * TILE_BYTES_16);
                panel->text.map = Video_AllocForFrame(3 * sizeof(u16));
                panel->text.flags = panel->flags;
                Text_Init(&panel->text);
                Text_Draw(&panel->text, level, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text, panel->x + 8, panel->y + 2, panel->window);

                /* name */
                if (panel->text.width != 0 && panel->text.height != 0) {
                    Text_Free(&panel->text);
                    memset(&panel->text, 0, sizeof(Text28));
                }
                name = panel->digimon->name;
                panel->text.bg = (u8)panel->bg;
                panel->text.tile = panel->tile + 4;
                panel->text.font = FONT_DG;
                panel->text.width = 8;
                panel->text.height = 2;
                panel->text.buffer = Video_AllocForFrame(8 * 2 * TILE_BYTES_16);
                panel->text.map = Video_AllocForFrame(8 * 2 * sizeof(u16));
                panel->text.flags = panel->flags;
                Text_Init(&panel->text);
                Text_Draw(&panel->text, (u16 *)name, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text, panel->x, panel->y, panel->window);
            }
        }
    }
}

/* 0x0203BE18 writes the help line of the chosen button at a place of a background (tiles), white. flags: DRAW_... */
void MainMenu_ShowHelp(MainMenu *menu, s16 x, s16 y, s16 bg, u16 tile, u16 flags)
{
    u16 helpTexts[BUTTON_COUNT] = { 0, 1, 2, 3, 4, 5 }; /* table at 0x02101E44 */
    HelpScreenCopy copy;
    MenuWork *work;
    u16 *text;

    work = menu->work;
    if (work->texts[MENU_TEXT_HELP].width != 0 && work->texts[MENU_TEXT_HELP].height != 0) {
        Text_Free(&work->texts[MENU_TEXT_HELP]);
        memset(&menu->work->texts[MENU_TEXT_HELP], 0, sizeof(Text28));
    }
    copy.bg = bg;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = x;
    copy.y = y;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 20;
    copy.height = 2;
    copy.src = 0;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    if ((flags & DRAW_SUB) != 0) {
        Background_CopyScreenSub(&copy);
    } else {
        Background_CopyScreenMain(&copy);
    }
    text = Help_GetText(helpTexts[menu->choice->button]);
    TextInsert_SetText(0, (u16 *)gSaveData.name);
    text = Text_Expand(text);
    work = menu->work;
    work->texts[MENU_TEXT_HELP].bg = bg;
    work->texts[MENU_TEXT_HELP].tile = tile + 1;
    work->texts[MENU_TEXT_HELP].font = FONT_00;
    work->texts[MENU_TEXT_HELP].width = 20;
    work->texts[MENU_TEXT_HELP].height = 2;
    work->texts[MENU_TEXT_HELP].buffer = (void *)-1;    /* -1 = Text_Init takes the memory itself */
    work->texts[MENU_TEXT_HELP].map = (u16 *)-1;
    work->texts[MENU_TEXT_HELP].flags = flags | (DRAW_WHITE | DRAW_CENTERED);
    Text_Init(&work->texts[MENU_TEXT_HELP]);
    Text_Draw(&work->texts[MENU_TEXT_HELP], text, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(x, y, &work->texts[MENU_TEXT_HELP]);
}

/* 0x02101E50 for MainMenu_OpenWindow: x, y, width and height of two parts of the window graphic, tiles. The first is the window
 * of the party, the second is not used */
const s16 gMainMenuWindowAreas[8] = {
    32, 24, 32, 24,
    32, 0, 32, 24
};
