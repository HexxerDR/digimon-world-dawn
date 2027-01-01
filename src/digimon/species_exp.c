/* arm9 0x0204D87C-0x0204E458, 6 functions; one variable at 0x021699E4.
 * The screen "Species EXP" of one Digimon ("Check experience gained"): the experience for each of the eight species, the sum, the
 * next level and the highest one. Two status screens open it (digimon_status.c, digimon_menu.c). */
#include "types.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* SpeciesExpTask.state */
enum {
    SPECIES_EXP_SET_UP = 0,
    SPECIES_EXP_OPEN_WINDOWS = 1,
    SPECIES_EXP_DRAW = 2,
    SPECIES_EXP_FADE_IN = 3,
    SPECIES_EXP_WAIT = 500,         /* until the player leaves */
    SPECIES_EXP_FADE_OUT = 10000,
    SPECIES_EXP_CLOSE = 10001
};

/* Numbers for Text_GetMenuText */
enum {
    MENU_TEXT_EXP_HELP = 6,         /* "Check experience gained" */
    MENU_TEXT_EXP_LIST = 7,         /* the eight species, each with its number */
    MENU_TEXT_EXP = 8,              /* "... EXP" */
    MENU_TEXT_UP_TO_LEVEL = 9,      /* "Up to LV..." */
    MENU_TEXT_SPECIES_EXP = 10      /* "Species EXP" */
};

enum {
    GRAPHIC_FRAMES = 0x62,          /* frames of many windows */
    GRAPHIC_TITLE_FRAME = 0x5e,
    SYSTEM_TEXT_NO_VALUE = 0x10,    /* number for Dialog_GetSystemText: "------" */
    SPECIES_FAMILIES = 8,
    EXP_VALUES = 9                  /* the sum has a ninth value that the list does not show */
};

/* ---- types ---- */

/* A window as Window_Get returns it, as far as this file uses it; the whole struct stands in windows.c. */
typedef struct WindowRecord {
    u8 pad0[2];
    s8 textBg;                      /* 0x02 */
    u8 pad3[5];
    u16 textTile;                   /* 0x08 */
    u8 pada[4];
    s16 x;                          /* 0x0e: tiles */
    s16 y;                          /* 0x10 */
    u8 pad12[0x1c];
    u8 titleSprite;                 /* 0x2e: the window deletes the sprites in these places when it closes */
    u8 pad2f[3];
    u8 familySprites[8];            /* 0x32 */
} WindowRecord;

/* The task of the screen */
typedef struct SpeciesExpTask {
    u8 pad0[0x1c];
    s32 state;                      /* 0x1c: SPECIES_EXP_... */
    DigimonData *digimon;           /* 0x20 */
    s8 mainFrame;                   /* 0x24: loaded frame graphics of the windows */
    s8 subFrame;                    /* 0x25 */
    s8 subTitleFrame;               /* 0x26 */
    u8 pad27;
    u16 mainBackground;             /* 0x28: first tile of the background picture */
    u16 subBackground;              /* 0x2a */
    u8 panelWindow;                 /* 0x2c: main screen, panel of the Digimon */
    u8 helpWindow;                  /* 0x2d: main screen */
    u8 listWindow;                  /* 0x2e: sub screen, the eight species */
    u8 titleWindow;                 /* 0x2f: sub screen */
    u8 levelWindow;                 /* 0x30: sub screen, sum and levels */
    s8 mainPaletteCycle;            /* 0x31 */
    s8 subPaletteCycle;             /* 0x32 */
} SpeciesExpTask;

/* For StatusPanel_Open, which makes the panel; the whole struct stands in menu_panels.c */
typedef struct {
    u8 window;                      /* 0x00 */
    u8 pad1;
    s16 x;                          /* 0x02: tiles */
    s16 y;                          /* 0x04 */
    s16 nameX;                      /* 0x06 */
    s16 nameY;                      /* 0x08 */
    u8 pada[2];
    DigimonData *digimon;           /* 0x0c */
    s16 framePalette;               /* 0x10 */
    s16 iconPalette;                /* 0x12 */
    s16 digimonPalette;             /* 0x14 */
    s16 gaugePalette;               /* 0x16 */
    u8 pad18[10];
    s16 priority;                   /* 0x22 */
    s16 bg;                         /* 0x24 */
    s16 tile;                       /* 0x26 */
    s16 font;                       /* 0x28: FONT_ number, 2 here; the panel keeps it at 0x38 */
    s16 flags;                      /* 0x2a: 1 = sub screen */
    u8 showStats;                   /* 0x2c */
} PanelSetup;

/* ---- the functions of this file ---- */

void SpeciesExp_Task(void);
void SpeciesExp_DrawMain(u8 panelWindow, u8 helpWindow, DigimonData *digimon);
void SpeciesExp_DrawSub(u8 listWindow, u8 titleWindow, u8 levelWindow, DigimonData *digimon);
void SpeciesExp_Close(void);

/* ---- variables ---- */

/* 0x021699E4 id of the task, 0 = none */
s32 gSpeciesExpTaskId;

/* ---- functions ---- */

/* 0x0204D87C Opens the screen for a Digimon; both screens have to be free. SpeciesExp_IsOpen tells when it is closed again */
void SpeciesExp_Open(void *digimon)
{
    SpeciesExpTask *task;

    task = Task_Create(SpeciesExp_Task, 0x109);
    gSpeciesExpTaskId = Task_GetId(task);
    task->state = SPECIES_EXP_SET_UP;
    task->digimon = digimon;
}

/* 0x0204D8BC Task: opens the five windows, fades in, waits for B or a tap on the button at the lower edge, fades out and closes */
void SpeciesExp_Task(void)
{
    SpeciesExpTask *task;
    u8 graphics[0x18];
    WindowDesc window;
    u32 keys;
    s32 state;

    task = Task_GetCurrent();
    keys = Keys_Pressed();
    state = task->state;

    switch (state) {
    case SPECIES_EXP_SET_UP:
        Screen_ClearMain();
        Screen_ClearSub();
        Palette_LockMain();
        Palette_LockSub();
        Screen_SetMode(11);
        Overlay_Load(OVERLAY_OV01);
        BattleSprite_Start(0x100, -1);
        MenuPanels_Start();
        Window_SetLayersMain(1, 2);
        Window_SetLayersSub(1, 2);
        Font_LoadMain(FONT_DG, -1, 14);
        Font_LoadMain(FONT_S, -1, 15);
        Font_LoadMain(FONT_S2, -1, 15);
        Font_LoadMain(FONT_00, -1, 15);
        Font_LoadSub(FONT_DG, -1, 14);
        Font_LoadSub(FONT_S, -1, 15);
        Font_LoadSub(FONT_00, -1, 15);
        Font_LoadSub(FONT_S2, -1, 15);
        task->mainFrame = WindowGraphic_LoadMain(GRAPHIC_FRAMES, NEW_TILES, 0);
        task->subFrame = (s8)WindowGraphic_LoadSub(GRAPHIC_FRAMES, NEW_TILES, 0);
        task->subTitleFrame = (s8)WindowGraphic_LoadSub(GRAPHIC_TITLE_FRAME, NEW_TILES, 3);
        task->state++;
        return;

    case SPECIES_EXP_OPEN_WINDOWS:
        Background_LoadForFrame(BACKGROUND_PATTERN, graphics);
        task->mainBackground =
            Background_ShowMain(graphics, 3, 0xffff, 3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
        task->subBackground =
            Background_ShowSub(graphics, 3, 0xffff, 4, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
        task->mainPaletteCycle = PaletteCycle_StartMain(0x32, 14, 6, 1, PALETTE_ENDLESS);
        task->subPaletteCycle = PaletteCycle_StartSub(0x42, 14, 6, 1, PALETTE_ENDLESS);

        window.flags = 0;
        window.x = 0;
        window.y = 8;
        window.graphic = task->mainFrame;
        window.graphicX = 0;
        window.graphicY = 0;
        window.width = 16;
        window.height = 18;
        window.textFill = 0;
        window.frameFill = 0;
        window.textTiles = window.width * window.height;
        window.frameTiles = NO_TILES;
        window.objTiles = NO_TILES;
        window.callback = 0;
        task->panelWindow = Window_Open(&window);

        window.flags = 0;
        window.x = 0;
        window.y = 0;
        window.graphic = task->mainFrame;
        window.graphicX = 0;
        window.graphicY = 52;
        window.width = 32;
        window.height = 7;
        window.textFill = 0;
        window.frameFill = 0;
        window.textTiles = 80;
        window.frameTiles = NO_TILES;
        window.objTiles = NO_TILES;
        window.callback = 0;
        task->helpWindow = Window_Open(&window);

        window.flags = WINDOW_SUB;
        window.x = 1;
        window.y = 2;
        window.graphic = task->subFrame;
        window.graphicX = 47;
        window.graphicY = 20;
        window.width = 17;
        window.height = 18;
        window.textFill = 0;
        window.frameFill = 0;
        window.textTiles = window.width * window.height;
        window.frameTiles = NO_TILES;
        window.objTiles = NO_TILES;
        window.callback = 0;
        task->listWindow = Window_Open(&window);

        window.flags = WINDOW_SUB;
        window.x = 0;
        window.y = 20;
        window.graphic = task->subTitleFrame;
        window.graphicX = 0;
        window.graphicY = 20;
        window.width = 32;
        window.height = 4;
        window.textFill = 0;
        window.frameFill = 0;
        window.textTiles = 24;
        window.frameTiles = NO_TILES;
        window.objTiles = NO_TILES;
        window.callback = 0;
        task->titleWindow = Window_Open(&window);

        window.flags = WINDOW_SUB | WINDOW_NO_FRAME;
        window.x = 19;
        window.y = 2;
        window.graphic = task->subFrame;
        window.graphicX = 0;
        window.graphicY = 0;
        window.width = 14;
        window.height = 17;
        window.textFill = 0;
        window.frameFill = 0;
        window.textTiles = 84;
        window.frameTiles = NO_TILES;
        window.objTiles = NO_TILES;
        window.callback = 0;
        task->levelWindow = Window_Open(&window);

        task->state++;
        return;

    case SPECIES_EXP_DRAW:
        SpeciesExp_DrawMain(task->panelWindow, task->helpWindow, task->digimon);
        SpeciesExp_DrawSub(task->listWindow, task->titleWindow, task->levelWindow, task->digimon);
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        task->state++;
        return;

    case SPECIES_EXP_FADE_IN:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 0) {
            return;
        }
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 0) {
            task->state = SPECIES_EXP_WAIT;
        }
        return;

    case SPECIES_EXP_WAIT:
        Window_Get(task->listWindow);
        Window_Get(task->titleWindow);
        Window_Get(task->levelWindow);
        if (!(keys & KEY_B) && !Touch_IsTapInside(16, 168, 48, 16)) {
            return;
        }
        Sound_PlayEffect(SOUND_CANCEL);
        task->state = SPECIES_EXP_FADE_OUT;
        return;

    case SPECIES_EXP_FADE_OUT:
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        task->state++;
        return;

    case SPECIES_EXP_CLOSE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 0) {
            return;
        }
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) != 0) {
            return;
        }
        SpeciesExp_Close();
        Screen_ClearMain();
        Screen_ClearSub();
        return;

    default:
        return;
    }
}

/* 0x0204DE68 Main screen: the help text, the Digimon's panel and its battle picture */
void SpeciesExp_DrawMain(u8 panelWindow, u8 helpWindow, DigimonData *digimon)
{
    PanelSetup setup;
    WindowRecord *panel;
    WindowRecord *help;
    PictureOffset *offset;
    u16 picture;

    panel = Window_Get(panelWindow);
    help = Window_Get(helpWindow);
    help->titleSprite = Sprite_CreateWithAnimMain(IMAGE_TITLE_DIGIMON, help->x * 8, help->y * 8, 0, 0, 0, 0, 0);
    Window_DrawText(helpWindow, 9, 2, 20, 4, Text_GetMenuText(MENU_TEXT_EXP_HELP), 0, FONT_00, DRAW_WHITE);

    setup.window = panelWindow;
    setup.x = 1;
    setup.y = 5;
    setup.nameX = 1;
    setup.nameY = 1;
    setup.digimon = digimon;
    setup.framePalette = 1;
    setup.iconPalette = 2;
    setup.digimonPalette = 3;
    setup.gaugePalette = 5;
    setup.priority = 1;
    setup.bg = panel->textBg;
    setup.tile = panel->textTile;
    setup.font = FONT_00;
    setup.flags = 0;
    setup.showStats = 1;
    StatusPanel_Open(0, &setup);

    picture = Species_GetBattleSprite(digimon->species);
    offset = BattlePicture_GetOffset(picture);
    BattleSprite_Create(picture, offset->x + 192, offset->y + offset->y / 2 + 160, 0, 0, 0, 0, 0, BATTLE_SPRITE_MAIN);
    BattleSprite_SetPriority(0, 3, BATTLE_SPRITE_MAIN);
    BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
}

/* 0x0204DFE0 Sub screen: the EXP of each species, the title, the sum, the EXP for the next level (dashes at the highest one) and the
 * highest level it can reach (DigimonData.aptitude; the game calls it "Growth Limit LV" elsewhere) */
void SpeciesExp_DrawSub(u8 listWindow, u8 titleWindow, u8 levelWindow, DigimonData *digimon)
{
    WindowRecord *list;
    WindowRecord *title;
    s32 i;
    s32 sum;

    list = Window_Get(listWindow);
    title = Window_Get(titleWindow);
    Window_Get(levelWindow);
    TextInsert_SetNumber(0, digimon->exp[0], 6);
    TextInsert_SetNumber(1, digimon->exp[1], 6);
    TextInsert_SetNumber(2, digimon->exp[2], 6);
    TextInsert_SetNumber(3, digimon->exp[3], 6);
    TextInsert_SetNumber(4, digimon->exp[4], 6);
    TextInsert_SetNumber(5, digimon->exp[5], 6);
    TextInsert_SetNumber(6, digimon->exp[6], 6);
    TextInsert_SetNumber(7, digimon->exp[7], 6);
    Window_DrawText(listWindow, 3, 1, 13, 16, Text_GetMenuText(MENU_TEXT_EXP_LIST), 0, FONT_00, DRAW_WHITE | DRAW_RIGHT);
    list->titleSprite =
        Sprite_CreateWithAnimSub(IMAGE_EXP_TITLES, list->x * 8 + 144, list->y * 8 + 16, 0, 0, 0x80, 2, 0);
    for (i = 0; i < SPECIES_FAMILIES; i++) {
        list->familySprites[i] =
            Sprite_CreateWithAnimSub(IMAGE_FAMILY_ICON, list->x + 16, list->y * 8 + 24 + i * 16, 2, 0, 0, 0, i);
    }

    Window_DrawText(titleWindow, 19, 2, 12, 2, Text_GetMenuText(MENU_TEXT_SPECIES_EXP), 0, FONT_00,
                    DRAW_WHITE | DRAW_CENTERED);
    title->titleSprite = Sprite_CreateWithAnimSub(IMAGE_BUTTON_HINTS, title->x + 16, title->y * 8 + 8, 1, 0, 0, 0, 2);

    sum = 0;
    for (i = 0; i < EXP_VALUES; i++) {
        sum += digimon->exp[i];
    }
    TextInsert_SetNumber(0, sum, 6);
    Window_DrawText(levelWindow, 3, 3, 9, 2, Text_GetMenuText(MENU_TEXT_EXP), 0, FONT_00, DRAW_WHITE | DRAW_RIGHT);
    if (digimon->level < digimon->aptitude) {
        TextInsert_SetNumber(0, digimon->expToNextLevel, 6);
        Window_DrawText(levelWindow, 3, 9, 9, 2, Text_GetMenuText(MENU_TEXT_EXP), 18, FONT_00, DRAW_WHITE | DRAW_RIGHT);
    } else {
        Window_DrawText(levelWindow, 6, 9, 6, 2, Dialog_GetSystemText(SYSTEM_TEXT_NO_VALUE), 18, FONT_00,
                        DRAW_WHITE | DRAW_RIGHT);
    }
    TextInsert_SetNumber(0, digimon->aptitude, 2);
    Window_DrawText(levelWindow, 3, 15, 9, 2, Text_GetMenuText(MENU_TEXT_UP_TO_LEVEL), 36, FONT_00,
                    DRAW_WHITE | DRAW_RIGHT);
}

/* 0x0204E354 1 until the screen has closed itself */
s32 SpeciesExp_IsOpen(void)
{
    return gSpeciesExpTaskId != 0;
}

/* 0x0204E370 Takes away everything that SpeciesExp_Task has made and ends it */
void SpeciesExp_Close(void)
{
    SpeciesExpTask *task = Task_GetById(gSpeciesExpTaskId);

    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_End();
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    MenuPanels_Stop();
    PaletteCycle_StopMain(task->mainPaletteCycle);
    PaletteCycle_StopSub(task->subPaletteCycle);
    Video_FreeTilesMain(3, task->mainBackground);
    Video_FreeTilesSub(3, task->subBackground);
    Window_Close(task->panelWindow);
    Window_Close(task->helpWindow);
    Window_Close(task->listWindow);
    Window_Close(task->titleWindow);
    Window_Close(task->levelWindow);
    WindowGraphic_Release(task->mainFrame);
    WindowGraphic_Release(task->subFrame);
    WindowGraphic_Release(task->subTitleFrame);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_S2);
    Task_End(task);
    gSpeciesExpTaskId = 0;
}
