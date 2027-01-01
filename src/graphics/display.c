/* arm9 0x020498A0-0x0204D87C, 171 functions, with the file's own variables.
 * The graphics base of the game, and the sound task:
 *   Game_           restart, sleep and lid: the flags that NitroMain asks
 *   VBlank_         the task behind the wait for the vertical blank, and the functions it calls once
 *   Video_          shown layers, the queue of copies to video memory, the tiles that are taken there
 *   Background_     the four backgrounds of each screen: priorities, scroll, tile maps, whole pictures
 *   ScreenData_     tile maps in main memory
 *   Sound_          music and effects for everybody; SoundPlayer_ = the task that plays them
 *   Palette_        colours: load, brighten, fade
 *   PaletteEffect_  what runs by itself on the colours: fades, PaletteCycle_, PaletteSwing_, PaletteBlink_
 * "Main" and "sub" are the two graphics engines, not the upper and the lower screen. Backgrounds count from 0 to 3.
 * (Digimon World DS: display.c, bg_layers.c, palette_*.c)
 *   .rodata 0x0211811C  .data 0x0211E0E8-0x0211E118  .bss 0x0214C320-0x021699E4
 * Needs -ipa file: the .bss is one list sorted by size, and the ROM reaches all of it from the address of its start. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/sound.h"

/* sizes of this file's tables */
enum {
    VBLANK_CALLS = 32,
    VRAM_COPIES = 5120,         /* 0xf000 bytes, shared with the memory of one frame */
    TILE_STACKS = 5,            /* four backgrounds and BG_SPRITES */
    TILE_STACK_LIMIT = 63,      /* a place that is taken when so many are already is not written down */
    LAST_TILE = 0x3ff,
    PALETTE_EFFECTS = 16,
    SCREEN_COLORS = 0x1200,     /* 0x100 background, 0x800 extended, 0x100 sprites, 0x800 extended */
    PALETTE_16_BYTES = 32,      /* one palette of 16 colours */
    PALETTE_BYTES = 0x200,      /* the 16 standard palettes of backgrounds or sprites */
    EXT_PALETTE_BYTES = 0x1000, /* the extended ones of one slot */
    EXT_PALETTE_SLOT = 0x2000,  /* from one slot of the hardware to the next */
    BLOCK_TILES = 32,           /* rows and columns of one block of a tile map */
    SPRITE_TILE_STEP = 0x80     /* sprites count in steps of four tiles */
};

/* priorities of the tasks */
enum {
    TOUCH_TASK = 2,
    SOUND_TASK = 0xf000,
    PALETTE_TASK = 0xf002,
    VBLANK_TASK = 0xf00d        /* right after the wait for the vertical blank */
};

/* Palette_Load: the number of the first colour without the two bits that can be added to it */
enum {
    COLOR_NUMBER = 0x3fff
};

/* registers */
enum {
    DISPCNT_LAYERS = 0x1f00,    /* shown layers in the display control register */
    SCROLL_MASK = 0x1ff
};

/* CharacterData.format */
enum {
    CHARS_16_COLORS = 3,
    CHARS_256_COLORS = 4
};

/* SoundTask.state */
enum {
    PLAYER_PLAY = 0,
    PLAYER_FADE = 1,            /* the music fades out */
    PLAYER_PAUSE = 2            /* the next step stops all sounds or lets them go on */
};

/* numbers of music and effects with a meaning of their own */
enum {
    PLAYER_NONE = -1,
    PLAYER_STOP = -2,           /* only in nextMusic and nextEffect */
    MUSIC_FIRST_BANK = 0x56     /* + number of the music; the banks before it belong to the effects */
};

/* PaletteSet.changed */
enum {
    PALETTE_STANDARD = 1,       /* standard palettes wait for Palette_Apply */
    PALETTE_EXTENDED = 2,       /* extended ones */
    PALETTE_LOCKED = 4          /* Palette_Apply does nothing for this screen */
};

/* PaletteEffect.kind. An effect without ..._ENDLESS ends by itself. */
enum {
    EFFECT_FREE = 0,
    EFFECT_FADE = 1,
    EFFECT_CYCLE_UP = 2,
    EFFECT_CYCLE_UP_ENDLESS = 3,
    EFFECT_CYCLE_DOWN = 4,
    EFFECT_CYCLE_DOWN_ENDLESS = 5,
    EFFECT_SWING_UP = 8,        /* a swing changes between up and down */
    EFFECT_SWING_UP_ENDLESS = 9,
    EFFECT_SWING_DOWN = 10,
    EFFECT_SWING_DOWN_ENDLESS = 11,
    EFFECT_BLINK = 12,
    EFFECT_BLINK_ENDLESS = 13,

    EFFECT_PAUSED = 0x80,       /* added to one of them */
    EFFECT_PAUSE_ALL = 0xff     /* for PaletteEffect_Pause only; nobody uses it, see there */
};

/* a colour: 5 bits each for red, green and blue */
enum {
    COLOR_RED = 0x1f,
    COLOR_GREEN = 0x3e0,
    COLOR_BLUE = 0x7c00,
    COLOR_ALL = 0x7fff,
    COLOR_MAX = 0x1f            /* the brightest value of one of the three */
};

/* A copy to video memory that waits for the next vertical blank. */
typedef struct VramTransfer {
    const void *src;
    void *dst;
    u16 size;
    u16 unitBits;               /* 32 or 16: whether both addresses and the size are whole words; both are copied alike */
} VramTransfer;

/* The parameter of Video_QueueCopy: one copy, or several rows of a tile map. */
typedef struct VramRequest {
    u16 flags;                  /* 0x00: VRAM_COPY_... */
    const void *src;            /* 0x04 */
    void *dst;                  /* 0x08 */
    s16 dstTile;                /* 0x0c: VRAM_COPY_ROWS: first tile in dst */
    u16 unusedE;                /* read by nothing */
    u16 rowSize;                /* 0x10: VRAM_COPY_ROWS: bytes per row */
    u16 rows;                   /* 0x12 */
    u16 size;                   /* 0x14: bytes, without VRAM_COPY_ROWS */
} VramRequest;

/* Scroll values of a background; also the size of a tile map (width, height). */
typedef struct BgOffset {
    s16 x;
    s16 y;
} BgOffset;

/* A stack of places in the video memory of one background. [0]: how many were taken; [1]: the start; from [2]: the
 * place behind each one taken. The ROM counts from [0] (0x0204B84C), so it is one array. */
typedef struct VramStack {
    s16 places[0x41];
} VramStack;

/* The parts of the graphics files that this file reads. */
typedef struct PaletteData {
    u8 pad0[0xc];
    void *data;                 /* 0x0c */
} PaletteData;

typedef struct CharacterData {
    u8 pad0[4];
    s32 format;                 /* 0x04: CHARS_... */
    u8 pad8[8];
    u32 size;                   /* 0x10 */
    void *data;                 /* 0x14 */
} CharacterData;

typedef struct ScreenData {
    u16 width;                  /* pixels */
    u16 height;
    u8 pad4[8];
    u16 data[2];                /* 0x0c: the tiles start here */
} ScreenData;

/* The files of one background and what was unpacked from them. */
typedef struct BgGraphics {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    PaletteData *palette;       /* 0x0c */
    CharacterData *chars;       /* 0x10 */
    ScreenData *screen;         /* 0x14 */
} BgGraphics;

/* A part of a tile map that is copied to a background. All in tiles. */
typedef struct ScreenCopy {
    u8 bg;                      /* 0x00 */
    s16 firstTile;              /* 0x02: is added to every tile number */
    u16 palette;                /* 0x04: the same for the palette numbers */
    s16 x;                      /* 0x06 */
    s16 y;                      /* 0x08 */
    s16 srcX;                   /* 0x0a */
    s16 srcY;                   /* 0x0c */
    s16 width;                  /* 0x0e */
    s16 height;                 /* 0x10 */
    u16 *src;                   /* 0x14: 0 = firstTile everywhere */
    s16 srcWidth;               /* 0x18 */
    s16 srcHeight;              /* 0x1a */
} ScreenCopy;

/* The whole background: palette, characters and tile map; each part may be 0. */
typedef struct BgLoad {
    u8 bg;                      /* 0x00 */
    s16 firstTile;              /* 0x02: NEW_TILES = take new ones, their number then stands here */
    s8 palette;                 /* 0x04 */
    s8 paletteCount;            /* 0x05: palettes of 16 colours */
    s16 x;                      /* 0x06: tiles, as all that follow */
    s16 y;                      /* 0x08 */
    s16 width;                  /* 0x0a */
    s16 height;                 /* 0x0c */
    s16 srcX;                   /* 0x0e */
    s16 srcY;                   /* 0x10 */
    PaletteData *colors;        /* 0x14 */
    CharacterData *chars;       /* 0x18 */
    ScreenData *screen;         /* 0x1c */
} BgLoad;

/* The sound task: music and one effect beside it. */
typedef struct SoundTask {
    u8 pad0[0x14];
    s32 id;                     /* 0x14 */
    u8 pad18[4];
    s16 state;                  /* 0x1c: PLAYER_PLAY, PLAYER_FADE, PLAYER_PAUSE */
    s16 music;                  /* 0x1e: what plays, PLAYER_NONE = nothing */
    s16 nextMusic;              /* 0x20: what is asked for, PLAYER_NONE, PLAYER_STOP */
    s16 effect;                 /* 0x22 */
    s16 nextEffect;             /* 0x24 */
    s16 effectBank;             /* 0x26: loaded bank, PLAYER_NONE = none */
    s16 fadeTimer;              /* 0x28 */
    s16 fadeFrames;             /* 0x2a */
    s32 baseLevel;              /* 0x2c: levels of the sound heap, to free what was loaded after them */
    s32 effectLevel;            /* 0x30 */
    s32 musicLevel;             /* 0x34 */
    s32 pause;                  /* 0x38: for NNS_SndPlayerPauseAll: 1 = stop, 0 = go on */
    s32 musicHandle;            /* 0x3c */
    s32 effectHandle;           /* 0x40: effects of the bank that is always loaded */
    s32 bankEffectHandle;       /* 0x44: effects with a bank of their own */
} SoundTask;

/* The task of the vertical blank */
typedef struct VBlankTask {
    u8 pad0[0x1c];
    s32 state;                  /* 0x1c: always 0 */
} VBlankTask;

/* The task that runs the effects of the palettes */
typedef struct PaletteTask {
    u8 pad0[0x1c];
    s32 state;                  /* 0x1c: always 1 */
    s16 unused20;               /* 0x20: is only set to 0 */
} PaletteTask;

/* All colours of one screen: 0x100 background, 0x800 extended, 0x100 sprites, 0x800 extended. */
typedef struct PaletteSet {
    u16 shown[SCREEN_COLORS];   /* 0x0000: goes to the hardware */
    u16 goal[SCREEN_COLORS];    /* 0x2400: where a fade out or a blink goes to */
    u16 loaded[SCREEN_COLORS];  /* 0x4800: as loaded */
    u16 changed;                /* 0x6c00: PALETTE_... */
} PaletteSet;

typedef struct PaletteEffect {
    u8 kind;                    /* 0x00: EFFECT_... */
    s8 interval;                /* 0x01: frames between two steps */
    s8 wait;                    /* 0x02: until the next one */
    s32 times;                  /* 0x04: cycle: steps left; swing, blink: ways left */
    s16 start;                  /* 0x08: number of the first colour */
    s16 count;                  /* 0x0a */
    u16 *colors;                /* 0x0c: fade, blink: the goal */
    s16 stepR;                  /* 0x10: fade, blink: change of red; cycle, swing: places per step */
    s16 stepG;                  /* 0x12: change of green; swing: steps done on this way */
    s16 stepB;                  /* 0x14: change of blue; swing: steps of one way */
} PaletteEffect;

/* The control register of a background. */
typedef struct {
    u16 low : 7;
    u16 is256Colors : 1;
    u16 high : 8;
} BgColorMode;

typedef struct {
    u16 low : 14;
    u16 size : 2;               /* row of sBackgroundSizes */
} BgSizeMode;

/* 0x0211811C bank per effect, 0 = the bank that is always loaded */
const u8 sEffectBanks[0xb8] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 27, 28, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 36, 37, 37, 37, 37, 53, 29, 37, 54, 37, 37, 37,
    37, 37, 37, 37, 36, 37, 37, 35, 55, 40, 36, 45, 37, 56, 57, 36,
    36, 36, 31, 43, 37, 31, 37, 58, 40, 59, 50, 60, 50, 36, 37, 44,
    48, 36, 47, 47, 46, 42, 35, 35, 32, 36, 36, 49, 35, 35, 43, 39,
    35, 30, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
    14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 0, 25, 26, 0, 0,
    0, 0, 0, 0, 0, 0, 51, 0, 0, 0, 0, 0, 52, 0, 61, 62,
    63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78,
    79, 80, 81, 82, 83, 84, 85, 0,
};

/* 0x0211E0E8 tiles per size of a tile map */
BgOffset sBackgroundSizes[4] = { { 32, 32 }, { 64, 32 }, { 32, 64 }, { 64, 64 } };
/* 0x0211E0F8 per size: where the blocks of 32 x 32 tiles start, in bytes: first, right, below, both */
s16 sBackgroundBlocks[4][4] = {
    { 0, 0, 0, 0 },
    { 0, 0x800, 0, 0x800 },
    { 0, 0, 0x800, 0x800 },
    { 0, 0x800, 0x1000, 0x1800 },
};

/* The compiler sorts these by size (-ipa file); the order inside one size follows from the order here. */
/* 0x0214C322 shown layers of the main screen: bit 0 to 3 = background, bit 4 = sprites */
u8 sLayersMain;
/* 0x0214C320 the same for the sub screen */
u8 sLayersSub;
/* 0x0214C321 guess: 1 = the display is set up; nothing reads it */
u8 sVideoReady;
/* 0x0214C324 GAME_FLAG_...; other files also use 8 (paused because the lid is closed), 0x10 (NitroMain saw it closed) and 0x40 */
u16 gGameFlags;
/* 0x0214C330 lowest used byte of the memory of one frame, which grows down from the end of sVramCopies */
u8 *sFrameMemory;
/* 0x0214C328 behind the last waiting copy */
VramTransfer *gVramCopiesEnd;
/* 0x0214C32C */
s32 sVBlankCallCount;
/* 0x0214C334 task id */
s32 sSoundPlayerId;
/* 0x0214C358 */
BgOffset sScrollMain[4];
/* 0x0214C348 */
s32 sPrioritiesMain[4];
/* 0x0214C338 */
s32 sPrioritiesSub[4];
/* 0x0214C368 */
BgOffset sScrollSub[4];
/* 0x0214C3F8 called once at the next vertical blank, the last one first */
void (*sVBlankCalls[VBLANK_CALLS])(s32);
/* 0x0214C378 their arguments */
s32 sVBlankArgs[VBLANK_CALLS];
/* 0x0214C480 */
PaletteEffect sPaletteEffectsSub[PALETTE_EFFECTS] __attribute__((aligned(32)));
/* 0x0214C600 */
PaletteEffect sPaletteEffectsMain[PALETTE_EFFECTS] __attribute__((aligned(32)));
/* 0x0214CF1E taken tiles, from the start of the video memory */
VramStack sTilesMain[TILE_STACKS];
/* 0x0214CC94 */
VramStack sTilesSub[TILE_STACKS];
/* 0x0214CA0A taken tiles, from tile 0x3ff downwards */
VramStack sEndTilesMain[TILE_STACKS];
/* 0x0214C780 */
VramStack sEndTilesSub[TILE_STACKS];
/* 0x02153DE0 */
PaletteSet sPaletteSub __attribute__((aligned(32)));
/* 0x0214D1C0 */
PaletteSet sPaletteMain __attribute__((aligned(32)));
/* 0x0215A9E4 the queue of copies from the front, the memory of one frame from the end */
VramTransfer sVramCopies[VRAM_COPIES];

void VBlank_Task(void);
void Background_ResetPriorities(void);
void VBlank_CallWith(void (*function)(s32), s32 argument);
void Video_ApplySetLayersMain(void);
void Video_ApplySetLayersSub(void);
void Video_ApplyShowLayersMain(void);
void Video_ApplyShowLayersSub(void);
void Video_ApplyHideLayersMain(void);
void Video_ApplyHideLayersSub(void);
void Background_ApplyPrioritiesMain(void);
void Background_ApplyPrioritiesSub(void);
void Video_ClearCopies(void);
void Video_RunCopies(void);
u16 *Background_QueueScreenMain(ScreenCopy *copy);
u16 *Background_QueueScreenSub(ScreenCopy *copy);
void *Background_GetMapMain(u8 bg);
void *Background_GetMapSub(u8 bg);
s16 Background_GetSizeMain(u8 bg);
s16 Background_GetSizeSub(u8 bg);
u16 *Background_QueueScreen(ScreenCopy *copy, u8 *map, s16 size);
void Background_ClipRect(Rect16 *rect, s16 size);
void Background_CopyMap(s16 x, s16 y, s16 width, s16 height, u16 *tiles, u8 *map, s16 size);
u16 *ScreenData_MakePart(s16 srcX, s16 srcY, s16 width, s16 height, ScreenCopy *copy);
s32 Background_GetTileOffset(s16 size, s16 x, s16 y);
s32 ScreenData_GetTileOffset(s16 size, s16 x, s16 y, s32 rowTiles);
u16 *Background_QueuePictureMain(BgLoad *load);
u16 *Background_QueuePictureSub(BgLoad *load);
void Background_ApplyScroll(void);
void Video_ResetEndTilesMain(s16 bg0, s16 bg1, s16 bg2, s16 bg3, s16 sprites);
void Video_ResetEndTilesSub(s16 bg0, s16 bg1, s16 bg2, s16 bg3, s16 sprites);
void SoundPlayer_Task(void);
void SoundPlayer_UpdateMusic(SoundTask *task);
void SoundPlayer_UpdateEffect(SoundTask *task);
void Sound_LoadEffectBank(s32 bank);
void Sound_FreeEffectBank(void);
void Palette_Init(void);
void PaletteEffect_Task(void);
void PaletteEffect_Update(PaletteSet *set, PaletteEffect *effect);
s32 PaletteEffect_StepFade(u16 *shown, PaletteEffect *effect);
void Palette_Apply(void);
void Palette_Load(s32 first, s32 count, const void *colors, PaletteSet *set);
void Palette_MarkChanged(s16 color, PaletteSet *set);
s32 Palette_FadeToMain(s32 first, s32 count, u16 *colors, s32 interval, s16 step);
s32 Palette_FadeToSub(s32 first, s32 count, u16 *colors, s32 interval, s16 step);
s32 PaletteEffect_StartFade(s16 first, s16 count, u16 *colors, s32 interval, s16 step, PaletteEffect *effects);
s32 PaletteEffect_IsRunning(s32 effect, PaletteEffect *effects);
void PaletteEffect_End(s32 effect, PaletteEffect *effects);
void PaletteEffect_Pause(s32 effect, PaletteEffect *effects);
void PaletteEffect_Resume(s32 effect, PaletteEffect *effects);
s32 PaletteCycle_Start(s32 first, s32 count, s8 interval, s32 places, s32 turns, PaletteEffect *effects);
void PaletteCycle_StepUp(PaletteSet *set, PaletteEffect *effect);
void PaletteCycle_StepDown(PaletteSet *set, PaletteEffect *effect);
void PaletteCycle_Stop(s32 effect, PaletteEffect *effects);
s32 PaletteSwing_Start(s32 first, s32 count, s8 interval, s32 places, s16 turns, PaletteEffect *effects);
s32 PaletteBlink_Start(s16 first, s16 count, s32 color, s32 percent, s16 interval, s16 step, s16 times, PaletteSet *set,
        PaletteEffect *effects);
void PaletteBlink_Turn(PaletteSet *set, PaletteEffect *effect);
s32 PaletteEffect_FindFree(PaletteEffect *effect);
s32 PaletteEffect_FindFreeFromEnd(PaletteEffect *effects);
u16 *Palette_GetGoalMain(s32 color);
u16 *Palette_GetGoalSub(s32 color);

/* 0x020498A0 Empties everything this file keeps and starts its tasks and the touch screen's; NitroMain calls it once */
void Video_StartTasks(void)
{
    VBlankTask *task;

    gGameFlags = 0;
    Game_ForbidReset();
    Game_AllowSleep();
    Background_ResetPriorities();
    Touch_Reset();
    Task_Create(Touch_Task, TOUCH_TASK);
    task = Task_Create(VBlank_Task, VBLANK_TASK);
    task->state = 0;
    Video_ClearCopies();
    Background_ResetScroll();
    Palette_Init();
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);
    sVBlankCallCount = 0;
    Video_SetReady();
}

/* 0x02049938 Task, runs right after the wait for the vertical blank: everything that may only be written then, and one random
 * number so that the row goes on every frame */
void VBlank_Task(void)
{
    if (((VBlankTask *)Task_GetCurrent())->state == 0) {
        Palette_Apply();
        Video_RunCopies();
        Background_ApplyScroll();
        while (sVBlankCallCount > 0) {
            sVBlankCallCount--;
            sVBlankCalls[sVBlankCallCount](sVBlankArgs[sVBlankCallCount]);
        }
    }
    Random_Below(0xffff);
}

/* 0x020499B0 Every background gets its own number as priority, on both screens, at once */
void Background_ResetPriorities(void)
{
    volatile u16 *mainControl = (volatile u16 *)REG_BG0CNT_ADDR;
    volatile u16 *subControl = (volatile u16 *)REG_DB_BG1CNT_ADDR;  /* begins with background 1 */

    mainControl[0] = mainControl[0] & ~BG_CONTROL_PRIORITY;
    mainControl[1] = (mainControl[1] & ~BG_CONTROL_PRIORITY) | 1;
    mainControl[2] = (mainControl[2] & ~BG_CONTROL_PRIORITY) | 2;
    mainControl[3] = (mainControl[3] & ~BG_CONTROL_PRIORITY) | 3;
    reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~BG_CONTROL_PRIORITY;
    subControl[0] = (subControl[0] & ~BG_CONTROL_PRIORITY) | 1;
    subControl[1] = (subControl[1] & ~BG_CONTROL_PRIORITY) | 2;
    subControl[2] = (subControl[2] & ~BG_CONTROL_PRIORITY) | 3;
}

/* 0x02049A40 From now on L + R + START + SELECT can restart the game; a script command calls it */
void Game_UnlockResetKeys(void)
{
    gGameFlags |= GAME_FLAG_RESET_KEYS;
}

/* 0x02049A58 The four keys work, if they are unlocked */
void Game_AllowReset(void)
{
    gGameFlags |= GAME_FLAG_RESET_ALLOWED;
}

/* 0x02049A70 The four keys do nothing, for example while the game saves */
void Game_ForbidReset(void)
{
    gGameFlags &= ~GAME_FLAG_RESET_ALLOWED;
}

/* 0x02049A88 What the four keys do */
void Game_Restart(void)
{
    Game_Reset(2);
}

/* 0x02049A98 Starts the console's program again; Game_GetResetParameter then gives the parameter */
void Game_Reset(s32 parameter)
{
    OS_ResetSystem(parameter);
}

/* 0x02049AA4 0 after switching on, else the parameter of Game_Reset */
u32 Game_GetResetParameter(void)
{
    return *(u32 *)0x027FFC20;
}

/* 0x02049AB4 A closed lid puts the console to sleep */
void Game_AllowSleep(void)
{
    gGameFlags |= GAME_FLAG_SLEEP_ALLOWED;
}

/* 0x02049ACC A closed lid only pauses the game (0x020EE444), for wireless */
void Game_ForbidSleep(void)
{
    gGameFlags &= ~GAME_FLAG_SLEEP_ALLOWED;
}

/* 0x02049AE4 A closed lid does nothing, while the game saves or loads */
void Game_IgnoreLid(void)
{
    gGameFlags |= GAME_FLAG_LID_IGNORED;
}

/* 0x02049AFC Ends Game_IgnoreLid */
void Game_WatchLid(void)
{
    gGameFlags &= ~GAME_FLAG_LID_IGNORED;
}

/* 0x02049B14 Guess: tells that the display is set up; nothing asks */
void Video_SetReady(void)
{
    sVideoReady = 1;
}

/* 0x02049B28 Has a function without argument called at the next vertical blank */
void VBlank_Call(void *function)
{
    VBlank_CallWith(function, 0);
}

/* 0x02049B38 Has a function called at the next vertical blank, once: when it waits already it only gets the new argument */
void VBlank_CallWith(void (*function)(s32), s32 argument)
{
    s32 i;

    if (sVBlankCallCount >= VBLANK_CALLS) {
        OS_Terminate();
    }
    for (i = 0; i < sVBlankCallCount; i++) {
        if (sVBlankCalls[i] == function) {
            sVBlankCalls[i] = function;
            sVBlankArgs[i] = argument;
            return;
        }
    }
    sVBlankCalls[sVBlankCallCount] = function;
    sVBlankArgs[sVBlankCallCount] = argument;
    sVBlankCallCount++;
}

/* 0x02049BC8 Shows exactly these layers of the main screen from the next blank on: bit 0 to 3 = background, bit 4 = sprites */
void Video_SetLayersMain(u8 layers)
{
    sLayersMain = layers;
    VBlank_Call(Video_ApplySetLayersMain);
}

/* 0x02049BE8 Called at the blank; the five functions like it do the same */
void Video_ApplySetLayersMain(void)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPCNT_LAYERS) | (sLayersMain << 8);
}

/* 0x02049C0C Shows exactly these layers of the sub screen */
void Video_SetLayersSub(u8 layers)
{
    sLayersSub = layers;
    VBlank_Call(Video_ApplySetLayersSub);
}

/* 0x02049C2C Called at the blank */
void Video_ApplySetLayersSub(void)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPCNT_LAYERS) | (sLayersSub << 8);
}

/* 0x02049C54 Shows these layers of the main screen, the others stay as they are */
void Video_ShowLayersMain(u8 layers)
{
    sLayersMain |= layers;
    VBlank_Call(Video_ApplyShowLayersMain);
}

/* 0x02049C7C Called at the blank */
void Video_ApplyShowLayersMain(void)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPCNT_LAYERS) | (sLayersMain << 8);
}

/* 0x02049CA0 Shows these layers of the sub screen */
void Video_ShowLayersSub(u8 layers)
{
    sLayersSub |= layers;
    VBlank_Call(Video_ApplyShowLayersSub);
}

/* 0x02049CC8 Called at the blank */
void Video_ApplyShowLayersSub(void)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPCNT_LAYERS) | (sLayersSub << 8);
}

/* 0x02049CF0 Hides these layers of the main screen */
void Video_HideLayersMain(u8 layers)
{
    sLayersMain &= ~layers;
    VBlank_Call(Video_ApplyHideLayersMain);
}

/* 0x02049D1C Called at the blank */
void Video_ApplyHideLayersMain(void)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPCNT_LAYERS) | (sLayersMain << 8);
}

/* 0x02049D40 Hides these layers of the sub screen */
void Video_HideLayersSub(u8 layers)
{
    sLayersSub &= ~layers;
    VBlank_Call(Video_ApplyHideLayersSub);
}

/* 0x02049D6C Called at the blank */
void Video_ApplyHideLayersSub(void)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPCNT_LAYERS) | (sLayersSub << 8);
}

/* 0x02049D94 Sets the priorities of the main screen's backgrounds at the next blank; 0 = in front */
void Background_SetPrioritiesMain(s32 bg0, s32 bg1, s32 bg2, s32 bg3)
{
    sPrioritiesMain[0] = bg0;
    sPrioritiesMain[1] = bg1;
    sPrioritiesMain[2] = bg2;
    sPrioritiesMain[3] = bg3;
    VBlank_Call(Background_ApplyPrioritiesMain);
}

/* 0x02049DC0 Called at the blank */
void Background_ApplyPrioritiesMain(void)
{
    volatile u16 *control = (volatile u16 *)REG_BG0CNT_ADDR;

    control[0] = (control[0] & ~BG_CONTROL_PRIORITY) | sPrioritiesMain[0];
    control[1] = (control[1] & ~BG_CONTROL_PRIORITY) | sPrioritiesMain[1];
    control[2] = (control[2] & ~BG_CONTROL_PRIORITY) | sPrioritiesMain[2];
    control[3] = (control[3] & ~BG_CONTROL_PRIORITY) | sPrioritiesMain[3];
}

/* 0x02049E24 The same for the sub screen */
void Background_SetPrioritiesSub(s32 bg0, s32 bg1, s32 bg2, s32 bg3)
{
    sPrioritiesSub[0] = bg0;
    sPrioritiesSub[1] = bg1;
    sPrioritiesSub[2] = bg2;
    sPrioritiesSub[3] = bg3;
    VBlank_Call(Background_ApplyPrioritiesSub);
}

/* 0x02049E50 Called at the blank */
void Background_ApplyPrioritiesSub(void)
{
    volatile u16 *control = (volatile u16 *)REG_DB_BG0CNT_ADDR;

    control[0] = (control[0] & ~BG_CONTROL_PRIORITY) | sPrioritiesSub[0];
    control[1] = (control[1] & ~BG_CONTROL_PRIORITY) | sPrioritiesSub[1];
    control[2] = (control[2] & ~BG_CONTROL_PRIORITY) | sPrioritiesSub[2];
    control[3] = (control[3] & ~BG_CONTROL_PRIORITY) | sPrioritiesSub[3];
}

/* 0x02049EB4 Forgets all waiting copies and the memory of the frame */
void Video_ClearCopies(void)
{
    gVramCopiesEnd = sVramCopies;
    sFrameMemory = (u8 *)&sVramCopies[VRAM_COPIES];
}

/* 0x02049ED8 Does all waiting copies. The memory of the frame is given back too, but only if there was a copy */
void Video_RunCopies(void)
{
    VramTransfer *transfer = sVramCopies;

    if (gVramCopiesEnd == transfer) {
        return;
    }
    for (; transfer < gVramCopiesEnd; transfer++) {
        if (transfer->unitBits == 32) {
            MI_CpuCopy8(transfer->src, transfer->dst, transfer->size);
        } else if (transfer->unitBits == 16) {
            MI_CpuCopy8(transfer->src, transfer->dst, transfer->size);
        }
    }
    gVramCopiesEnd = sVramCopies;
    sFrameMemory = (u8 *)&sVramCopies[VRAM_COPIES];
}

/* 0x02049F5C Has a VramRequest copied to video memory at the next blank; the source has to stay until then. With
 * VRAM_COPY_ROWS the source is a tile map of 32 tiles per row and dst another one */
void Video_QueueCopy(void *request)
{
    VramRequest *copy = request;
    VramTransfer *transfer = gVramCopiesEnd;
    u32 total;

    if (copy->flags & VRAM_COPY_ROWS) {
        const u8 *src = copy->src;
        u8 *dst = copy->dst;
        u16 row;

        total = copy->rowSize * copy->rows;
        for (row = 0; row < copy->rows; row++) {
            u16 size;

            transfer->src = src + row * (BLOCK_TILES * 2);
            transfer->dst = dst + (copy->dstTile + row * BLOCK_TILES) * 2;
            size = copy->rowSize;
            transfer->size = size;
            if ((size | ((u32)transfer->src | (u32)transfer->dst)) & 3) {
                transfer->unitBits = 16;
            } else {
                transfer->unitBits = 32;
            }
            transfer++;
        }
        gVramCopiesEnd = transfer;
    } else {
        u16 size = copy->size;

        total = size;
        transfer->src = copy->src;
        transfer->dst = copy->dst;
        transfer->size = size;
        if ((size | ((u32)transfer->src | (u32)transfer->dst)) & 3) {
            transfer->unitBits = 16;
        } else {
            transfer->unitBits = 32;
        }
        gVramCopiesEnd = transfer + 1;
    }
    if ((copy->flags & VRAM_COPY_NO_FLUSH) == 0) {
        DC_FlushRange(copy->src, total);
    }
}

/* 0x0204A05C Memory that is good until Video_RunCopies has run, for buffers that are copied to video memory and for short
 * texts. Nobody frees it, and nothing checks that it does not reach the queue */
void *Video_AllocForFrame(s32 size)
{
    sFrameMemory = sFrameMemory - (size / 4 + 1) * 4;
    return sFrameMemory;
}

/* 0x0204A084 Has count tiles of characters copied to a background of the main screen (0 to 3) or to its sprites (BG_SPRITES), from
 * firstTile on; NEW_TILES takes free ones. Returns the number of the first */
s32 Video_CopyCharsMain(s32 bg, s32 firstTile, s32 count, const void *chars)
{
    BgColorMode mode0, mode2, mode1, mode3;
    VramRequest copy;
    u8 *base;
    s32 tileSize;
    s32 stepSize;
    s32 tile;

    if (firstTile != NEW_TILES) {
        tile = (s16)firstTile;
    } else {
        tile = Video_AllocTilesMain(bg, count);
    }
    switch (bg) {
    case 0:
        base = G2_GetBG0CharPtr();
        mode0 = *(BgColorMode *)REG_BG0CNT_ADDR;
        if (mode0.is256Colors) {
            tileSize = TILE_BYTES_256;
        } else {
            tileSize = TILE_BYTES_16;
        }
        stepSize = tileSize;
        break;
    case 1:
        base = G2_GetBG1CharPtr();
        mode1 = *(BgColorMode *)REG_BG1CNT_ADDR;
        if (mode1.is256Colors) {
            tileSize = TILE_BYTES_256;
        } else {
            tileSize = TILE_BYTES_16;
        }
        stepSize = tileSize;
        break;
    case 2:
        base = G2_GetBG2CharPtr();
        mode2 = *(BgColorMode *)REG_BG2CNT_ADDR;
        if (mode2.is256Colors) {
            tileSize = TILE_BYTES_256;
        } else {
            tileSize = TILE_BYTES_16;
        }
        stepSize = tileSize;
        break;
    case 3:
        base = G2_GetBG3CharPtr();
        mode3 = *(BgColorMode *)REG_BG3CNT_ADDR;
        if (mode3.is256Colors) {
            tileSize = TILE_BYTES_256;
        } else {
            tileSize = TILE_BYTES_16;
        }
        stepSize = tileSize;
        break;
    case BG_SPRITES:
        base = (u8 *)HW_OBJ_VRAM;
        tileSize = TILE_BYTES_16;
        stepSize = SPRITE_TILE_STEP;
        break;
    }
    copy.flags = 0;
    copy.src = chars;
    copy.dst = tile * stepSize + base;
    copy.size = count * tileSize;
    Video_QueueCopy(&copy);
    return tile;
}

/* 0x0204A1D8 The same for the sub screen */
s32 Video_CopyCharsSub(s32 bg, s32 firstTile, s32 count, const void *chars)
{
    BgColorMode mode0, mode2, mode1, mode3;
    VramRequest copy;
    u8 *base;
    s32 tileSize;
    s32 stepSize;
    s32 tile;

    if (firstTile != NEW_TILES) {
        tile = (s16)firstTile;
    } else {
        tile = Video_AllocTilesSub(bg, count);
    }
    switch (bg) {
    case 0:
        base = G2S_GetBG0CharPtr();
        mode0 = *(BgColorMode *)REG_DB_BG0CNT_ADDR;
        if (mode0.is256Colors) {
            tileSize = TILE_BYTES_256;
        } else {
            tileSize = TILE_BYTES_16;
        }
        stepSize = tileSize;
        break;
    case 1:
        base = G2S_GetBG1CharPtr();
        mode1 = *(BgColorMode *)REG_DB_BG1CNT_ADDR;
        if (mode1.is256Colors) {
            tileSize = TILE_BYTES_256;
        } else {
            tileSize = TILE_BYTES_16;
        }
        stepSize = tileSize;
        break;
    case 2:
        base = G2S_GetBG2CharPtr();
        mode2 = *(BgColorMode *)REG_DB_BG2CNT_ADDR;
        if (mode2.is256Colors) {
            tileSize = TILE_BYTES_256;
        } else {
            tileSize = TILE_BYTES_16;
        }
        stepSize = tileSize;
        break;
    case 3:
        base = G2S_GetBG3CharPtr();
        mode3 = *(BgColorMode *)REG_DB_BG3CNT_ADDR;
        if (mode3.is256Colors) {
            tileSize = TILE_BYTES_256;
        } else {
            tileSize = TILE_BYTES_16;
        }
        stepSize = tileSize;
        break;
    case BG_SPRITES:
        base = (u8 *)HW_DB_OBJ_VRAM;
        tileSize = TILE_BYTES_16;
        stepSize = SPRITE_TILE_STEP;
        break;
    }
    copy.flags = 0;
    copy.src = chars;
    copy.dst = tile * stepSize + base;
    copy.size = count * tileSize;
    Video_QueueCopy(&copy);
    return tile;
}

/* 0x0204A32C Video_CopyCharsMain with all characters of a loaded file (CharacterData) */
s32 Video_LoadCharsMain(s32 bg, s32 firstTile, void *chars)
{
    CharacterData *charData = chars;
    u32 count;

    switch (charData->format) {
    case CHARS_16_COLORS:
        count = charData->size / TILE_BYTES_16;
        break;
    case CHARS_256_COLORS:
        count = charData->size / TILE_BYTES_256;
        break;
    }
    return Video_CopyCharsMain(bg, firstTile, (s16)count, charData->data);
}

/* 0x0204A368 The same for the sub screen */
s32 Video_LoadCharsSub(long bg, s32 firstTile, void *chars)
{
    CharacterData *charData = chars;
    u32 count;

    switch (charData->format) {
    case CHARS_16_COLORS:
        count = charData->size / TILE_BYTES_16;
        break;
    case CHARS_256_COLORS:
        count = charData->size / TILE_BYTES_256;
        break;
    }
    return Video_CopyCharsSub(bg, firstTile, (s16)count, charData->data);
}

/* 0x0204A3A4 Puts a part of a tile map (ScreenCopy) on a background of the main screen at the next blank. Returns the buffer with
 * width, height and tiles, 0 when nothing of it is visible. The flush here and in the three functions like it covers only half of
 * the buffer: it takes the number of tiles, a tile has two bytes */
u16 *Background_CopyScreenMain(void *copy)
{
    u16 *buffer = Background_QueueScreenMain(copy);

    if (buffer != 0) {
        DC_FlushRange(buffer + 2, (u32)buffer[0] * buffer[1]);
    }
    return buffer;
}

/* 0x0204A3D0 The same for the sub screen */
u16 *Background_CopyScreenSub(void *copy)
{
    u16 *buffer = Background_QueueScreenSub(copy);

    if (buffer != 0) {
        DC_FlushRange(buffer + 2, (u32)buffer[0] * buffer[1]);
    }
    return buffer;
}

/* 0x0204A3FC Loads the three files of a background picture (number for 0x0205ADF0) into the memory of one frame: Background_ShowMain
 * or Background_ShowSub has to follow at once, and nothing is freed */
void Background_LoadForFrame(s32 graphic, void *graphics)
{
    BgGraphics *bgGraphics = graphics;
    char *const *paths = Background_GetFiles(graphic);

    bgGraphics->paletteFile = File_LoadPaletteForFrame(&bgGraphics->palette, paths[0]);
    bgGraphics->charFile = File_LoadCharsForFrame(&bgGraphics->chars, paths[1]);
    bgGraphics->screenFile = File_LoadScreenForFrame(&bgGraphics->screen, paths[2]);
}

/* 0x0204A440 Background_QueueScreen for the main screen */
u16 *Background_QueueScreenMain(ScreenCopy *copy)
{
    u8 *map = Background_GetMapMain(copy->bg);
    s16 size = Background_GetSizeMain(copy->bg);
    return Background_QueueScreen(copy, map, size);
}

/* 0x0204A470 and for the sub screen */
u16 *Background_QueueScreenSub(ScreenCopy *copy)
{
    u8 *map = Background_GetMapSub(copy->bg);
    s16 size = Background_GetSizeSub(copy->bg);
    return Background_QueueScreen(copy, map, size);
}

/* 0x0204A4A0 Address of a background's tile map in video memory */
void *Background_GetMapMain(u8 bg)
{
    if (bg == 0) {
        return G2_GetBG0ScrPtr();
    }
    if (bg == 1) {
        return G2_GetBG1ScrPtr();
    }
    if (bg == 2) {
        return G2_GetBG2ScrPtr();
    }
    if (bg == 3) {
        return G2_GetBG3ScrPtr();
    }
}

/* 0x0204A4E4 The same for the sub screen */
void *Background_GetMapSub(u8 bg)
{
    if (bg == 0) {
        return G2S_GetBG0ScrPtr();
    }
    if (bg == 1) {
        return G2S_GetBG1ScrPtr();
    }
    if (bg == 2) {
        return G2S_GetBG2ScrPtr();
    }
    if (bg == 3) {
        return G2S_GetBG3ScrPtr();
    }
}

/* 0x0204A528 Size of a background's tile map: row of sBackgroundSizes */
s16 Background_GetSizeMain(u8 bg)
{
    BgSizeMode mode0, mode1, mode2, mode3;

    if (bg == 0) {
        mode0 = *(BgSizeMode *)REG_BG0CNT_ADDR;
        return mode0.size;
    }
    if (bg == 1) {
        mode1 = *(BgSizeMode *)REG_BG1CNT_ADDR;
        return mode1.size;
    }
    if (bg == 2) {
        mode2 = *(BgSizeMode *)REG_BG2CNT_ADDR;
        return mode2.size;
    }
    if (bg == 3) {
        mode3 = *(BgSizeMode *)REG_BG3CNT_ADDR;
        return mode3.size;
    }
}

/* 0x0204A5D0 The same for the sub screen */
s16 Background_GetSizeSub(u8 bg)
{
    BgSizeMode mode0, mode1, mode2, mode3;

    if (bg == 0) {
        mode0 = *(BgSizeMode *)REG_DB_BG0CNT_ADDR;
        return mode0.size;
    }
    if (bg == 1) {
        mode1 = *(BgSizeMode *)REG_DB_BG1CNT_ADDR;
        return mode1.size;
    }
    if (bg == 2) {
        mode2 = *(BgSizeMode *)REG_DB_BG2CNT_ADDR;
        return mode2.size;
    }
    if (bg == 3) {
        mode3 = *(BgSizeMode *)REG_DB_BG3CNT_ADDR;
        return mode3.size;
    }
}

/* 0x0204A678 Has the visible part of a ScreenCopy copied to a tile map, row by row. Returns the buffer it is copied from: two
 * halfwords with width and height, then the tiles; 0 when nothing is visible */
u16 *Background_QueueScreen(ScreenCopy *copy, u8 *map, s16 size)
{
    VramRequest request;
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s16 mapWidth;
    s16 mapHeight;
    u16 *buffer;
    s16 leftWidth;              /* a row that passes tile 32 goes on in another block */
    s16 rightWidth;
    s32 i;

    mapWidth = sBackgroundSizes[size].x;
    mapHeight = sBackgroundSizes[size].y;
    if (copy->x < 0) {
        x = 0;
        width = copy->width + copy->x;
    } else {
        x = copy->x;
        width = copy->width;
    }
    if (copy->y < 0) {
        y = 0;
        height = copy->height + copy->y;
    } else {
        y = copy->y;
        height = copy->height;
    }
    if (x + width > mapWidth) {
        width = mapWidth - x;
    }
    if (y + height > mapHeight) {
        height = mapHeight - y;
    }
    if (x >= mapWidth || y >= mapHeight) {
        return 0;
    }
    if (x + width < 0 || y + height < 0) {
        return 0;
    }
    if (width < 1 || height < 1) {
        return 0;
    }
    buffer = ScreenData_MakePart(copy->srcX + (x - copy->x), copy->srcY + (y - copy->y), width, height, copy);
    if (x < BLOCK_TILES && x + width > BLOCK_TILES) {
        leftWidth = BLOCK_TILES - x;
        rightWidth = width - leftWidth;
    } else {
        leftWidth = width;
        rightWidth = 0;
    }
    for (i = 0; i < height; i++) {
        request.flags = VRAM_COPY_NO_FLUSH;
        request.src = buffer + i * width + 2;
        request.dst = map + Background_GetTileOffset(size, x, y + i);
        request.size = leftWidth * 2;
        Video_QueueCopy(&request);
        if (rightWidth != 0) {
            request.flags = VRAM_COPY_NO_FLUSH;
            request.src = buffer + i * width + leftWidth + 2;
            request.dst = map + Background_GetTileOffset(size, x + leftWidth, y + i);
            request.size = rightWidth * 2;
            Video_QueueCopy(&request);
        }
    }
    return buffer;
}

/* 0x0204A8E0 Fills a rectangle of a background of the main screen with one tile (number and palette), mostly 0 to wipe it */
void Background_FillMain(s32 bg, s32 x, s32 y, s32 width, s16 height, u16 tile)
{
    Rect16 rect;
    u16 *buffer;
    s16 size = Background_GetSizeMain(bg);

    rect.x = x;
    rect.y = y;
    rect.w = width;
    rect.h = height;
    Background_ClipRect(&rect, size);
    if (rect.w <= 0) {
        return;
    }
    buffer = Video_AllocForFrame(rect.w * rect.h * 2);
    MI_CpuFill8(buffer, tile, rect.w * rect.h * 2);
    Background_CopyMapMain(bg, rect.x, rect.y, rect.w, rect.h, buffer);
}

/* 0x0204A984 The same for the sub screen */
void Background_FillSub(long bg, s32 x, s32 y, s32 width, s16 height, u16 tile)
{
    Rect16 rect;
    u16 *buffer;
    s16 size = Background_GetSizeSub(bg);

    rect.x = x;
    rect.y = y;
    rect.w = width;
    rect.h = height;
    Background_ClipRect(&rect, size);
    if (rect.w <= 0) {
        return;
    }
    buffer = Video_AllocForFrame(rect.w * rect.h * 2);
    MI_CpuFill8(buffer, tile, rect.w * rect.h * 2);
    Background_CopyMapSub(bg, rect.x, rect.y, rect.w, rect.h, buffer);
}

/* 0x0204AA28 Cuts a rectangle to the size of a tile map; all four values are 0 when nothing is left */
void Background_ClipRect(Rect16 *rect, s16 size)
{
    s16 mapWidth = sBackgroundSizes[size].x;
    s16 mapHeight = sBackgroundSizes[size].y;

    if (rect->x < 0) {
        rect->w = rect->w + rect->x;
        rect->x = 0;
    }
    if (rect->y < 0) {
        rect->h = rect->h + rect->y;
        rect->y = 0;
    }
    if (rect->x + rect->w > mapWidth) {
        rect->w = mapWidth - rect->x;
    }
    if (rect->y + rect->h > mapHeight) {
        rect->h = mapHeight - rect->y;
    }
    if (rect->x < mapWidth && rect->y < mapHeight && rect->w > 0 && rect->h > 0 && rect->x + rect->w >= 1
            && rect->y + rect->h >= 1) {
        return;
    }
    rect->y = 0;
    rect->x = 0;
    rect->h = 0;
    rect->w = 0;
}

/* 0x0204AB0C Has a rectangle of ready tiles copied to a background of the main screen; it has to lie inside */
void Background_CopyMapMain(u8 bg, s16 x, s16 y, s16 width, s16 height, u16 *tiles)
{
    u8 *map = Background_GetMapMain(bg);
    s16 size = Background_GetSizeMain(bg);
    Background_CopyMap(x, y, width, height, tiles, map, size);
}

/* 0x0204AB60 The same for the sub screen */
void Background_CopyMapSub(u8 bg, s16 x, s16 y, s16 width, s16 height, u16 *tiles)
{
    u8 *map = Background_GetMapSub(bg);
    s16 size = Background_GetSizeSub(bg);
    Background_CopyMap(x, y, width, height, tiles, map, size);
}

/* 0x0204ABB4 One copy per row, two where the row passes tile 32. The flush covers half of the tiles, as in Background_CopyScreenMain */
void Background_CopyMap(s16 x, s16 y, s16 width, s16 height, u16 *tiles, u8 *map, s16 size)
{
    VramRequest request;
    s16 leftWidth;
    s16 rightWidth;
    s32 i;

    if (x < BLOCK_TILES && x + width > BLOCK_TILES) {
        leftWidth = BLOCK_TILES - x;
        rightWidth = width - leftWidth;
    } else {
        leftWidth = width;
        rightWidth = 0;
    }
    for (i = 0; i < height; i++) {
        request.flags = VRAM_COPY_NO_FLUSH;
        request.src = tiles + i * width;
        request.dst = map + Background_GetTileOffset(size, x, y + i);
        request.size = leftWidth * 2;
        Video_QueueCopy(&request);
        if (rightWidth != 0) {
            request.flags = VRAM_COPY_NO_FLUSH;
            request.src = tiles + i * width + leftWidth;
            request.dst = map + Background_GetTileOffset(size, x + leftWidth, y + i);
            request.size = rightWidth * 2;
            Video_QueueCopy(&request);
        }
    }
    DC_FlushRange(tiles, width * height);
}

/* 0x0204AD28 Copies a rectangle of a ScreenCopy's tile map into a new buffer of one frame: width, height, tiles. First tile and palette of
 * the ScreenCopy are added to every tile */
u16 *ScreenData_MakePart(s16 srcX, s16 srcY, s16 width, s16 height, ScreenCopy *copy)
{
    u16 *buffer = Video_AllocForFrame(width * height * 2 + 4);
    u16 tile = copy->firstTile + (copy->palette << 12);
    s16 size = 0;

    buffer[0] = width;
    buffer[1] = height;
    if (copy->srcWidth > BLOCK_TILES) {
        size = 1;
    }
    if (copy->srcHeight > BLOCK_TILES) {
        size += 2;
    }
    ScreenData_CopyPart(srcX, srcY, width, height, copy->srcWidth, copy->src, buffer + 2, size, tile);
    return buffer;
}

/* 0x0204ADD4 Copies a rectangle of a tile map into a buffer that is just as large */
void ScreenData_CopyPart(s16 srcX, s16 srcY, s16 width, s16 height, s16 srcWidth, void *src, void *dst, s16 size, u16 tile)
{
    Rect16 rect;

    rect.x = srcX;
    rect.y = srcY;
    rect.w = width;
    rect.h = height;
    ScreenData_CopyPartTo(rect, srcWidth, src, 0, 0, width, dst, size, tile);
}

/* 0x0204AE50 Copies the rectangle rect of the tile map src (srcWidth tiles wide, size = row of sBackgroundSizes) to x, y of the map dst,
 * which is dstWidth tiles wide. tile (number and palette) is added to every tile; without src it is all there is.
 * The original has y instead of x in the part behind tile 32: right only as long as both are equal */
void ScreenData_CopyPartTo(Rect16 rect, s16 srcWidth, void *src, s16 x, s16 y, s16 dstWidth, u16 *dst, s16 size, u16 tile)
{
    u8 *srcMap = src;
    s16 leftWidth;
    s16 rightWidth;
    s32 row;
    s32 column;
    u16 *srcRow;

    if (rect.x < BLOCK_TILES && rect.x + rect.w > BLOCK_TILES) {
        leftWidth = BLOCK_TILES - rect.x;
        rightWidth = rect.w - leftWidth;
    } else {
        leftWidth = rect.w;
        rightWidth = 0;
    }
    if (srcWidth > BLOCK_TILES) {
        srcWidth = BLOCK_TILES;
    }
    if (srcMap == 0) {
        for (row = 0; row < rect.h; row++) {
            for (column = 0; column < rect.w; column++) {
                (dst + x + dstWidth * (y + row))[column] = tile;
            }
        }
        return;
    }
    for (row = 0; row < rect.h; row++) {
        srcRow = (u16 *)(srcMap + ScreenData_GetTileOffset(size, rect.x, rect.y + row, srcWidth));
        for (column = 0; column < leftWidth; column++) {
            (dst + x + dstWidth * (y + row))[column] = tile + srcRow[column];
        }
        if (rightWidth != 0) {
            srcRow = (u16 *)(srcMap + ScreenData_GetTileOffset(size, rect.x + leftWidth, rect.y + row, srcWidth));
            for (column = 0; column < rightWidth; column++) {
                (dst + y + leftWidth + dstWidth * (y + row))[column] = tile + srcRow[column];
            }
        }
    }
}

/* 0x0204B078 Where tile x, y stands in a background's tile map, in bytes. Larger maps are made of blocks of 32 x 32 tiles */
s32 Background_GetTileOffset(s16 size, s16 x, s16 y)
{
    s32 offset = ((x & (BLOCK_TILES - 1)) + (y & (BLOCK_TILES - 1)) * BLOCK_TILES) * 2;

    if ((x & (2 * BLOCK_TILES - 1)) > BLOCK_TILES - 1) {
        offset += sBackgroundBlocks[size][1];
    }
    if ((y & (2 * BLOCK_TILES - 1)) > BLOCK_TILES - 1) {
        offset += sBackgroundBlocks[size][2];
    }
    return offset;
}

/* 0x0204B0D0 The same for a tile map in main memory, whose blocks have rowTiles tiles per row */
s32 ScreenData_GetTileOffset(s16 size, s16 x, s16 y, s32 rowTiles)
{
    s32 offset = ((x & (BLOCK_TILES - 1)) + (y & (BLOCK_TILES - 1)) * rowTiles) * 2;

    if ((x & (2 * BLOCK_TILES - 1)) > BLOCK_TILES - 1) {
        offset += sBackgroundBlocks[size][1];
    }
    if ((y & (2 * BLOCK_TILES - 1)) > BLOCK_TILES - 1) {
        offset += sBackgroundBlocks[size][2];
    }
    return offset;
}

/* 0x0204B12C Puts a whole picture (BgLoad) on a background of the main screen: characters, tile map, colours. Returns the buffer of the
 * tile map as Background_CopyScreenMain */
u16 *Background_LoadPictureMain(BgLoad *load)
{
    u16 *buffer = Background_QueuePictureMain(load);

    if (buffer != 0) {
        DC_FlushRange(buffer + 2, (u32)buffer[0] * buffer[1]);
    }
    return buffer;
}

/* 0x0204B158 The same for the sub screen */
u16 *Background_LoadPictureSub(BgLoad *load)
{
    u16 *buffer = Background_QueuePictureSub(load);

    if (buffer != 0) {
        DC_FlushRange(buffer + 2, (u32)buffer[0] * buffer[1]);
    }
    return buffer;
}

/* 0x0204B184 Shows loaded graphics (BgGraphics) on a background of the main screen: width x height tiles from srcX, srcY of the picture
 * at x, y. firstTile NEW_TILES takes new ones; the answer is the first tile, for Video_FreeTilesMain */
u16 Background_ShowMain(void *graphics, s8 bg, u16 firstTile, s8 palette, s16 x, s16 y, s16 width, s16 height, s16 srcX, s16 srcY)
{
    BgGraphics *bgGraphics = graphics;
    BgLoad load;

    load.bg = bg;
    load.firstTile = firstTile;
    load.palette = palette;
    load.paletteCount = Palette_GetSize(bgGraphics->paletteFile, bgGraphics->palette) / PALETTE_16_BYTES;
    load.x = x;
    load.y = y;
    load.width = width;
    load.height = height;
    load.srcX = srcX;
    load.srcY = srcY;
    load.colors = bgGraphics->palette;
    load.chars = bgGraphics->chars;
    load.screen = bgGraphics->screen;
    Background_LoadPictureMain(&load);
    return load.firstTile;
}

/* 0x0204B20C The same for the sub screen */
u16 Background_ShowSub(void *graphics, s8 bg, u16 firstTile, s8 palette, s16 x, s16 y, s16 width, s16 height, s16 srcX, s16 srcY)
{
    BgGraphics *bgGraphics = graphics;
    BgLoad load;

    load.bg = bg;
    load.firstTile = firstTile;
    load.palette = palette;
    load.paletteCount = Palette_GetSize(bgGraphics->paletteFile, bgGraphics->palette) / PALETTE_16_BYTES;
    load.x = x;
    load.y = y;
    load.width = width;
    load.height = height;
    load.srcX = srcX;
    load.srcY = srcY;
    load.colors = bgGraphics->palette;
    load.chars = bgGraphics->chars;
    load.screen = bgGraphics->screen;
    Background_LoadPictureSub(&load);
    return load.firstTile;
}

/* 0x0204B294 The work of Background_LoadPictureMain. In the original the colours go to a palette number that is not set when there is
 * no tile map (copy.palette) */
u16 *Background_QueuePictureMain(BgLoad *load)
{
    ScreenCopy copy;
    u16 *buffer = 0;

    if (load->chars != 0) {
        load->firstTile = Video_LoadCharsMain(load->bg, load->firstTile, load->chars);
    }
    if (load->screen != 0) {
        copy.bg = load->bg;
        copy.firstTile = load->firstTile;
        copy.palette = load->palette;
        copy.x = load->x;
        copy.y = load->y;
        copy.srcX = load->srcX;
        copy.srcY = load->srcY;
        copy.width = load->width;
        copy.height = load->height;
        copy.src = load->screen->data;
        copy.srcWidth = (u32)load->screen->width / 8;
        copy.srcHeight = (u32)load->screen->height / 8;
        buffer = Background_QueueScreenMain(&copy);
    }
    if (load->colors != 0) {
        Palette_LoadMain(copy.palette * 16, load->paletteCount * 16, load->colors->data);
    }
    return buffer;
}

/* 0x0204B37C The same for the sub screen */
u16 *Background_QueuePictureSub(BgLoad *load)
{
    ScreenCopy copy;
    u16 *buffer = 0;

    if (load->chars != 0) {
        load->firstTile = Video_LoadCharsSub(load->bg, load->firstTile, load->chars);
    }
    if (load->screen != 0) {
        copy.bg = load->bg;
        copy.firstTile = load->firstTile;
        copy.palette = load->palette;
        copy.x = load->x;
        copy.y = load->y;
        copy.srcX = load->srcX;
        copy.srcY = load->srcY;
        copy.width = load->width;
        copy.height = load->height;
        copy.src = load->screen->data;
        copy.srcWidth = (u32)load->screen->width / 8;
        copy.srcHeight = (u32)load->screen->height / 8;
        buffer = Background_QueueScreenSub(&copy);
    }
    if (load->colors != 0) {
        Palette_LoadSub(copy.palette * 16, load->paletteCount * 16, load->colors->data);
    }
    return buffer;
}

/* 0x0204B464 All eight backgrounds back to 0, 0 */
void Background_ResetScroll(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        sScrollMain[i].x = 0;
        sScrollMain[i].y = 0;
        sScrollSub[i].x = 0;
        sScrollSub[i].y = 0;
    }
}

/* x and y as a scroll register takes them: 9 bits each */
#define SCROLL_REGISTER(scroll) ((s32)(scroll).x & SCROLL_MASK | (((s32)(scroll).y << 16) & (SCROLL_MASK << 16)))

/* 0x0204B4AC Writes the scroll values to the hardware, at every blank. Backgrounds 2 and 3 are left out while they are rotated and scaled
 * ones (0x0205AE10 and the three like it), which backgrounds.c serves */
void Background_ApplyScroll(void)
{
    reg_G2_BG0OFS = SCROLL_REGISTER(sScrollMain[0]);
    reg_G2_BG1OFS = SCROLL_REGISTER(sScrollMain[1]);
    if (Background_IsAffineMain2() == 0) {
        reg_G2_BG2OFS = SCROLL_REGISTER(sScrollMain[2]);
    }
    if (Background_IsAffineMain3() == 0) {
        reg_G2_BG3OFS = SCROLL_REGISTER(sScrollMain[3]);
    }
    reg_G2S_DB_BG0OFS = SCROLL_REGISTER(sScrollSub[0]);
    reg_G2S_DB_BG1OFS = SCROLL_REGISTER(sScrollSub[1]);
    if (Background_IsAffineSub2() == 0) {
        reg_G2S_DB_BG2OFS = SCROLL_REGISTER(sScrollSub[2]);
    }
    if (Background_IsAffineSub3() == 0) {
        reg_G2S_DB_BG3OFS = SCROLL_REGISTER(sScrollSub[3]);
    }
}

/* 0x0204B62C Scrolls a background of the main screen to x, y (pixels) at the next blank */
void Background_SetScrollMain(s32 bg, s16 x, s16 y)
{
    sScrollMain[bg].x = x;
    sScrollMain[bg].y = y;
}

/* 0x0204B64C The same for the sub screen */
void Background_SetScrollSub(s32 bg, s16 x, s16 y)
{
    sScrollSub[bg].x = x;
    sScrollSub[bg].y = y;
}

/* 0x0204B66C Reads the values of Background_SetScrollMain */
void Background_GetScrollMain(s32 bg, s16 *x, s16 *y)
{
    *x = sScrollMain[bg].x;
    *y = sScrollMain[bg].y;
}

/* 0x0204B694 The same for the sub screen */
void Background_GetScrollSub(s32 bg, s16 *x, s16 *y)
{
    *x = sScrollSub[bg].x;
    *y = sScrollSub[bg].y;
}

/* 0x0204B6BC Gives back all tiles of the main screen. The numbers are the first free tile of each background and of the sprites (DWDS
 * initMainVramStacks) */
void Video_ResetTilesMain(s16 bg0, s16 bg1, s16 bg2, s16 bg3, s16 sprites)
{
    sTilesMain[0].places[0] = 0;
    sTilesMain[0].places[1] = bg0;
    sTilesMain[1].places[0] = 0;
    sTilesMain[1].places[1] = bg1;
    sTilesMain[2].places[0] = 0;
    sTilesMain[2].places[1] = bg2;
    sTilesMain[3].places[0] = 0;
    sTilesMain[3].places[1] = bg3;
    sTilesMain[BG_SPRITES].places[0] = 0;
    sTilesMain[BG_SPRITES].places[1] = sprites;
    Video_ResetEndTilesMain(LAST_TILE, LAST_TILE, LAST_TILE, LAST_TILE, LAST_TILE);
}

/* 0x0204B738 The same for the sub screen (DWDS initSubVramStacks) */
void Video_ResetTilesSub(s16 bg0, s16 bg1, s16 bg2, s16 bg3, s16 sprites)
{
    sTilesSub[0].places[0] = 0;
    sTilesSub[0].places[1] = bg0;
    sTilesSub[1].places[0] = 0;
    sTilesSub[1].places[1] = bg1;
    sTilesSub[2].places[0] = 0;
    sTilesSub[2].places[1] = bg2;
    sTilesSub[3].places[0] = 0;
    sTilesSub[3].places[1] = bg3;
    sTilesSub[BG_SPRITES].places[0] = 0;
    sTilesSub[BG_SPRITES].places[1] = sprites;
    Video_ResetEndTilesSub(LAST_TILE, LAST_TILE, LAST_TILE, LAST_TILE, LAST_TILE);
}

/* 0x0204B7AC The part of Video_ResetTilesMain for the tiles that are taken from the end; the numbers are the ends (DWDS
 * initMainVramTopStacks) */
void Video_ResetEndTilesMain(s16 bg0, s16 bg1, s16 bg2, s16 bg3, s16 sprites)
{
    sEndTilesMain[0].places[0] = 0;
    sEndTilesMain[0].places[1] = bg0;
    sEndTilesMain[1].places[0] = 0;
    sEndTilesMain[1].places[1] = bg1;
    sEndTilesMain[2].places[0] = 0;
    sEndTilesMain[2].places[1] = bg2;
    sEndTilesMain[3].places[0] = 0;
    sEndTilesMain[3].places[1] = bg3;
    sEndTilesMain[BG_SPRITES].places[0] = 0;
    sEndTilesMain[BG_SPRITES].places[1] = sprites;
}

/* 0x0204B7FC The same for the sub screen (DWDS initSubVramTopStacks) */
void Video_ResetEndTilesSub(s16 bg0, s16 bg1, s16 bg2, s16 bg3, s16 sprites)
{
    sEndTilesSub[0].places[0] = 0;
    sEndTilesSub[0].places[1] = bg0;
    sEndTilesSub[1].places[0] = 0;
    sEndTilesSub[1].places[1] = bg1;
    sEndTilesSub[2].places[0] = 0;
    sEndTilesSub[2].places[1] = bg2;
    sEndTilesSub[3].places[0] = 0;
    sEndTilesSub[3].places[1] = bg3;
    sEndTilesSub[BG_SPRITES].places[0] = 0;
    sEndTilesSub[BG_SPRITES].places[1] = sprites;
}

/* 0x0204B84C Takes count tiles from a stack of the main screen; returns how many blocks are taken now, which is the place of the new
 * block's first tile in the stack */
u8 Video_PushTilesMain(s32 bg, s32 count)
{
    s32 taken;

    sTilesMain[bg].places[0] = sTilesMain[bg].places[0] + 1;
    taken = sTilesMain[bg].places[0];
    if (taken < TILE_STACK_LIMIT) {
        sTilesMain[bg].places[taken + 1] = count + sTilesMain[bg].places[taken];
    }
    return taken;
}

/* 0x0204B898 The same for the sub screen */
u8 Video_PushTilesSub(s32 bg, s32 count)
{
    s32 taken;

    sTilesSub[bg].places[0] = sTilesSub[bg].places[0] + 1;
    taken = sTilesSub[bg].places[0];
    if (taken < TILE_STACK_LIMIT) {
        sTilesSub[bg].places[taken + 1] = count + sTilesSub[bg].places[taken];
    }
    return taken;
}

/* 0x0204B8E4 Takes count tiles in the video memory of a background (0 to 3) or of the sprites (BG_SPRITES) and returns the first */
s16 Video_AllocTilesMain(u8 bg, s32 count)
{
    s32 place = Video_PushTilesMain(bg, count);

    return sTilesMain[bg].places[place];
}

/* 0x0204B90C The same for the sub screen */
s16 Video_AllocTilesSub(u8 bg, s32 count)
{
    s32 place = Video_PushTilesSub(bg, count);

    return sTilesSub[bg].places[place];
}

/* 0x0204B934 Gives back the tiles that begin at firstTile, and with them all that were taken later: free in the opposite order */
void Video_FreeTilesMain(u8 bg, u16 firstTile)
{
    s32 place;

    if (sTilesMain[bg].places[0] == 0) {
        return;
    }
    for (place = 1; place <= sTilesMain[bg].places[0]; place++) {
        if ((u16)(firstTile & LAST_TILE) == sTilesMain[bg].places[place]) {
            sTilesMain[bg].places[0] = place - 1;
            return;
        }
    }
}

/* 0x0204B99C The same for the sub screen */
void Video_FreeTilesSub(u8 bg, u16 firstTile)
{
    s32 place;

    if (sTilesSub[bg].places[0] == 0) {
        return;
    }
    for (place = 1; place <= sTilesSub[bg].places[0]; place++) {
        if ((u16)(firstTile & LAST_TILE) == sTilesSub[bg].places[place]) {
            sTilesSub[bg].places[0] = place - 1;
            return;
        }
    }
}

/* 0x0204BA04 Gives back the tiles of the main screen that were taken last */
void Video_PopTilesMain(s32 bg)
{
    VramStack *stack = &sTilesMain[bg];
    s16 taken = stack->places[0];

    if (taken != 0) {
        stack->places[0] = taken - 1;
    }
}

/* 0x0204BA28 Takes count tiles from the end of the video memory downwards and returns the first; stops the console when there is no room */
s32 Video_AllocEndTilesMain(u8 bg, s32 count)
{
    s32 taken;

    sEndTilesMain[bg].places[0] = sEndTilesMain[bg].places[0] + 1;
    taken = sEndTilesMain[bg].places[0];
    if (taken > 64) {
        OS_Terminate();
    }
    if (taken < TILE_STACK_LIMIT) {
        sEndTilesMain[bg].places[taken + 1] = sEndTilesMain[bg].places[taken] - count;
        if (sEndTilesMain[bg].places[taken + 1] < 0) {
            OS_Terminate();
        }
    }
    return sEndTilesMain[bg].places[taken + 1];
}

/* 0x0204BAA0 The same for the sub screen */
s32 Video_AllocEndTilesSub(u8 bg, s32 count)
{
    s32 taken;

    sEndTilesSub[bg].places[0] = sEndTilesSub[bg].places[0] + 1;
    taken = sEndTilesSub[bg].places[0];
    if (taken > 64) {
        OS_Terminate();
    }
    if (taken < TILE_STACK_LIMIT) {
        sEndTilesSub[bg].places[taken + 1] = sEndTilesSub[bg].places[taken] - count;
        if (sEndTilesSub[bg].places[taken + 1] < 0) {
            OS_Terminate();
        }
    }
    return sEndTilesSub[bg].places[taken + 1];
}

/* 0x0204BB18 Gives back tiles of Video_AllocEndTilesMain, and with them all that were taken later */
void Video_FreeEndTilesMain(s32 bg, u32 firstTile)
{
    s32 i;

    if (sEndTilesMain[bg].places[0] == 0) {
        return;
    }
    for (i = 0; i < sEndTilesMain[bg].places[0]; i++) {
        if ((u16)(firstTile & LAST_TILE) == sEndTilesMain[bg].places[i + 2]) {
            sEndTilesMain[bg].places[0] = i;
            return;
        }
    }
}

/* 0x0204BB80 The same for the sub screen */
void Video_FreeEndTilesSub(s32 bg, u32 firstTile)
{
    s32 i;

    if (sEndTilesSub[bg].places[0] == 0) {
        return;
    }
    for (i = 0; i < sEndTilesSub[bg].places[0]; i++) {
        if ((u16)(firstTile & LAST_TILE) == sEndTilesSub[bg].places[i + 2]) {
            sEndTilesSub[bg].places[0] = i;
            return;
        }
    }
}

/* 0x0204BBE8 Creates the task that plays music and effects and loads what is always needed: sequence archive 0 and bank 0 */
void SoundPlayer_Start(void)
{
    SoundTask *task = Task_Create(SoundPlayer_Task, SOUND_TASK);

    NNS_SndHandleInit(&task->musicHandle);
    NNS_SndHandleInit(&task->effectHandle);
    NNS_SndHandleInit(&task->bankEffectHandle);
    sSoundPlayerId = task->id;
    task->state = PLAYER_PLAY;
    task->music = PLAYER_NONE;
    task->nextMusic = PLAYER_NONE;
    task->effect = PLAYER_NONE;
    task->nextEffect = PLAYER_NONE;
    task->effectBank = PLAYER_NONE;
    task->pause = 1;
    task->fadeTimer = 0;
    task->fadeFrames = 16;
    task->baseLevel = -1;
    task->musicLevel = -1;
    task->effectLevel = -1;
    NNS_SndArcLoadSeqArc(0, gSoundHeap);
    NNS_SndArcLoadBank(0, gSoundHeap);
    task->baseLevel = NNS_SndHeapSaveState(gSoundHeap);
}

/* 0x0204BC9C Task: starts what was asked for. While the music fades out and while a pause begins or ends, nothing new starts */
void SoundPlayer_Task(void)
{
    SoundTask *task = Task_GetCurrent();

    switch (task->state) {
    case PLAYER_PLAY:
        SoundPlayer_UpdateEffect(task);
        SoundPlayer_UpdateMusic(task);
        break;
    case PLAYER_FADE:
        if (task->fadeTimer-- != 0) {
            return;
        }
        task->music = PLAYER_NONE;
        task->state = PLAYER_PLAY;
        NNS_SndHeapLoadState(gSoundHeap, task->musicLevel - 1);
        break;
    case PLAYER_PAUSE:
        NNS_SndPlayerPauseAll(task->pause);
        if (task->pause == 1) {
            task->pause = 0;
        } else {
            task->pause = 1;
        }
        task->state = PLAYER_PLAY;
        break;
    }
}

/* 0x0204BD40 Starts the music that was asked for; when other music plays it fades out first */
void SoundPlayer_UpdateMusic(SoundTask *task)
{
    s32 music = task->nextMusic;

    switch (music) {
    case PLAYER_STOP:
        NNS_SndPlayerStopSeq(&task->musicHandle, task->fadeFrames);
        task->fadeTimer = task->fadeFrames;
        task->state = PLAYER_FADE;
        task->nextMusic = PLAYER_NONE;
        return;
    case PLAYER_NONE:
        return;
    }
    if (task->music == PLAYER_NONE) {
        NNS_SndArcLoadBank(music + MUSIC_FIRST_BANK, gSoundHeap);
        NNS_SndArcLoadSeq(music, gSoundHeap);
        NNS_SndArcPlayerStartSeq(&task->musicHandle, music);
        task->musicLevel = NNS_SndHeapSaveState(gSoundHeap);
        task->music = task->nextMusic;
        task->nextMusic = PLAYER_NONE;
    } else {
        NNS_SndPlayerStopSeq(&task->musicHandle, task->fadeFrames);
        task->fadeTimer = task->fadeFrames;
        task->state = PLAYER_FADE;
    }
}

/* 0x0204BE10 Starts or stops the effect that was asked for; it waits while new music is on its way */
void SoundPlayer_UpdateEffect(SoundTask *task)
{
    s32 effect;

    if (task->nextMusic != PLAYER_NONE) {
        return;
    }
    effect = task->nextEffect;
    switch (effect) {
    case PLAYER_STOP:
        if (sEffectBanks[task->effect] == 0) {
            NNS_SndPlayerStopSeq(&task->effectHandle, 1);
        } else {
            NNS_SndPlayerStopSeq(&task->bankEffectHandle, 1);
        }
        task->effect = PLAYER_NONE;
        task->nextEffect = PLAYER_NONE;
        break;
    case PLAYER_NONE:
        break;
    default:
        if (sEffectBanks[effect] == 0) {
            NNS_SndArcPlayerStartSeqArc(&task->effectHandle, 0, effect);
        } else {
            Sound_LoadEffectBank(sEffectBanks[effect]);
            NNS_SndArcPlayerStartSeqArc(&task->bankEffectHandle, 0, task->nextEffect);
        }
        task->effect = task->nextEffect;
        task->nextEffect = PLAYER_NONE;
        break;
    }
}

/* 0x0204BECC Plays this music; nothing happens when it plays already. Effects stop */
void Sound_PlayMusic(s32 music)
{
    SoundTask *task = Task_GetById(sSoundPlayerId);

    if (task->music == music) {
        return;
    }
    task->nextMusic = music;
    Sound_StopEffect();
    Sound_FreeEffectBank();
}

/* 0x0204BF00 Fades the music out. Effects stop */
void Sound_StopMusic(void)
{
    SoundTask *task = Task_GetById(sSoundPlayerId);

    if (task->music == PLAYER_NONE) {
        return;
    }
    task->nextMusic = PLAYER_STOP;
    Sound_StopEffect();
    Sound_FreeEffectBank();
}

/* 0x0204BF38 Pauses music and effects, while the lid is closed */
void Sound_PauseAll(void)
{
    SoundTask *task = Task_GetById(sSoundPlayerId);

    task->state = PLAYER_PAUSE;
    task->pause = 1;
}

/* 0x0204BF60 Lets them go on */
void Sound_ResumeAll(void)
{
    SoundTask *task = Task_GetById(sSoundPlayerId);

    task->state = PLAYER_PAUSE;
    task->pause = 0;
}

/* 0x0204BF88 Number of the music that plays, -1 = none */
s32 Sound_GetMusic(void)
{
    SoundTask *task = Task_GetById(sSoundPlayerId);

    return task->music;
}

/* 0x0204BFA4 Plays an effect; of several in one frame only the last one is heard */
void Sound_PlayEffect(s32 effect)
{
    SoundTask *task = Task_GetById(sSoundPlayerId);

    task->nextEffect = effect;
}

/* 0x0204BFC4 Stops the effect.
 * Without a parameter list: 0203EF9C hands over a number that nobody reads */
void Sound_StopEffect()
{
    SoundTask *task = Task_GetById(sSoundPlayerId);

    task->nextEffect = PLAYER_STOP;
}

/* 0x0204BFE4 Loads the bank of an effect in place of the one before */
void Sound_LoadEffectBank(s32 bank)
{
    SoundTask *task = Task_GetById(sSoundPlayerId);

    if (bank == task->effectBank) {
        return;
    }
    if (task->effectBank != PLAYER_NONE) {
        Sound_FreeEffectBank();
    }
    NNS_SndArcLoadSeqArc(0, gSoundHeap);
    NNS_SndArcLoadBank(bank, gSoundHeap);
    task->effectLevel = NNS_SndHeapSaveState(gSoundHeap);
    task->effectBank = bank;
}

/* 0x0204C058 Takes the bank of the last effect out of the sound heap */
void Sound_FreeEffectBank(void)
{
    SoundTask *task = Task_GetById(sSoundPlayerId);

    if (task->effectBank == PLAYER_NONE) {
        return;
    }
    NNS_SndHeapLoadState(gSoundHeap, task->effectLevel - 1);
    task->effectBank = PLAYER_NONE;
    task->effectLevel = -1;
}

/* 0x0204C0A8 Makes all colours black, ends all effects and creates the task that runs them */
void Palette_Init(void)
{
    PaletteTask *task;
    s32 i;

    task = Task_Create(PaletteEffect_Task, PALETTE_TASK);
    Palette_ClearMain();
    Palette_ClearSub();
    task->state = 1;
    task->unused20 = 0;
    for (i = 0; i < PALETTE_EFFECTS; i++) {
        sPaletteEffectsMain[i].kind = EFFECT_FREE;
        sPaletteEffectsSub[i].kind = EFFECT_FREE;
    }
}

/* 0x0204C114 Makes all colours of the main screen black; they are shown only after Palette_MarkChangedMain or another change */
void Palette_ClearMain(void)
{
    MI_CpuFill8(sPaletteMain.shown, 0, SCREEN_COLORS * 2);
    MI_CpuFill8(sPaletteMain.goal, 0, SCREEN_COLORS * 2);
    MI_CpuFill8(sPaletteMain.loaded, 0, SCREEN_COLORS * 2);
}

/* 0x0204C158 The same for the sub screen */
void Palette_ClearSub(void)
{
    MI_CpuFill8(sPaletteSub.shown, 0, SCREEN_COLORS * 2);
    MI_CpuFill8(sPaletteSub.goal, 0, SCREEN_COLORS * 2);
    MI_CpuFill8(sPaletteSub.loaded, 0, SCREEN_COLORS * 2);
}

/* 0x0204C19C Colours of the main screen are loaded but not shown until Palette_UnlockMain; every fade unlocks too */
void Palette_LockMain(void)
{
    sPaletteMain.changed |= PALETTE_LOCKED;
}

/* 0x0204C1B4 The same for the sub screen */
void Palette_LockSub(void)
{
    sPaletteSub.changed |= PALETTE_LOCKED;
}

/* 0x0204C1CC Ends Palette_LockMain */
void Palette_UnlockMain(void)
{
    sPaletteMain.changed &= ~PALETTE_LOCKED;
}

/* 0x0204C1E4 Ends Palette_LockSub */
void Palette_UnlockSub(void)
{
    sPaletteSub.changed &= ~PALETTE_LOCKED;
}

/* 0x0204C1FC Has all colours of the main screen copied to the hardware at the next blank, after Palette_GetShownMain was written to */
void Palette_MarkChangedMain(void)
{
    sPaletteMain.changed |= PALETTE_STANDARD | PALETTE_EXTENDED;
}

/* 0x0204C214 The same for the sub screen */
void Palette_MarkChangedSub(void)
{
    sPaletteSub.changed |= PALETTE_STANDARD | PALETTE_EXTENDED;
}

/* 0x0204C22C Changed colours of the main screen are not copied to the hardware after all */
void Palette_UnmarkChangedMain(void)
{
    sPaletteMain.changed &= ~(PALETTE_STANDARD | PALETTE_EXTENDED);
}

/* 0x0204C244 The same for the sub screen */
void Palette_UnmarkChangedSub(void)
{
    sPaletteSub.changed &= ~(PALETTE_STANDARD | PALETTE_EXTENDED);
}

/* 0x0204C25C As Palette_MarkChangedSub, without the extended palettes */
void Palette_MarkStandardChangedSub(void)
{
    sPaletteSub.changed |= PALETTE_STANDARD;
}

/* 0x0204C274 Task: one step for the effects of both screens */
void PaletteEffect_Task(void)
{
    PaletteTask *task = Task_GetCurrent();

    if (task->state == 0) {
        return;
    }
    if (task->state != 1) {
        return;
    }
    PaletteEffect_Update(&sPaletteMain, sPaletteEffectsMain);
    PaletteEffect_Update(&sPaletteSub, sPaletteEffectsSub);
}

/* 0x0204C2BC One step for the 16 effects of a screen. A paused effect has no case here, so it stands still.
 * Cycles and swings turn the colours around by stepR places; swings count their steps in stepG up to stepB. */
void PaletteEffect_Update(PaletteSet *set, PaletteEffect *effect)
{
    s32 i;

    for (i = 0; i < PALETTE_EFFECTS; effect++, i++) {
        if (effect->kind == EFFECT_FREE) {
            continue;
        }
        effect->wait--;
        if (effect->wait >= 0) {
            continue;
        }
        effect->wait = effect->interval;
        switch (effect->kind) {
        case EFFECT_FADE:
            if (PaletteEffect_StepFade(set->shown, effect) == 0) {
                effect->kind = EFFECT_FREE;
            } else {
                Palette_MarkChanged(effect->start, set);
            }
            break;
        case EFFECT_BLINK:
            if (PaletteEffect_StepFade(set->shown, effect) != 0) {
                Palette_MarkChanged(effect->start, set);
            } else {
                PaletteBlink_Turn(set, effect);
                effect->times--;
                if (effect->times < 1) {
                    effect->kind = EFFECT_FREE;
                }
            }
            break;
        case EFFECT_BLINK_ENDLESS:
            if (PaletteEffect_StepFade(set->shown, effect) != 0) {
                Palette_MarkChanged(effect->start, set);
            } else {
                PaletteBlink_Turn(set, effect);
            }
            break;
        case EFFECT_CYCLE_UP:
            PaletteCycle_StepUp(set, effect);
            effect->times--;
            if (effect->times < 1) {
                effect->kind = EFFECT_FREE;
            }
            break;
        case EFFECT_CYCLE_DOWN:
            PaletteCycle_StepDown(set, effect);
            effect->times--;
            if (effect->times < 1) {
                effect->kind = EFFECT_FREE;
            }
            break;
        case EFFECT_CYCLE_UP_ENDLESS:
            PaletteCycle_StepUp(set, effect);
            break;
        case EFFECT_CYCLE_DOWN_ENDLESS:
            PaletteCycle_StepDown(set, effect);
            break;
        case EFFECT_SWING_UP:
            PaletteCycle_StepUp(set, effect);
            effect->stepG++;
            if (effect->stepG >= effect->stepB) {
                effect->kind = EFFECT_SWING_DOWN;
                effect->stepG = 0;
                effect->times--;
                if (effect->times < 1) {
                    effect->kind = EFFECT_FREE;
                }
            }
            break;
        case EFFECT_SWING_DOWN:
            PaletteCycle_StepDown(set, effect);
            effect->stepG++;
            if (effect->stepG >= effect->stepB) {
                effect->kind = EFFECT_SWING_UP;
                effect->stepG = 0;
                effect->times--;
                if (effect->times < 1) {
                    effect->kind = EFFECT_FREE;
                }
            }
            break;
        case EFFECT_SWING_UP_ENDLESS:
            PaletteCycle_StepUp(set, effect);
            effect->stepG++;
            if (effect->stepG >= effect->stepB) {
                effect->kind = EFFECT_SWING_DOWN_ENDLESS;
                effect->stepG = 0;
            }
            break;
        case EFFECT_SWING_DOWN_ENDLESS:
            PaletteCycle_StepDown(set, effect);
            effect->stepG++;
            if (effect->stepG >= effect->stepB) {
                effect->kind = EFFECT_SWING_UP_ENDLESS;
                effect->stepG = 0;
            }
            break;
        }
    }
}

/* 0x0204C584 Moves the shown colours one step towards the effect's goal. Returns how many colours were not there yet: 0 = finished */
s32 PaletteEffect_StepFade(u16 *shown, PaletteEffect *effect)
{
    s32 i;
    s32 movedCount = 0;
    s32 color;

    for (i = 0, color = effect->start; i < effect->count; i++, color++) {
        s32 goal = effect->colors[i];
        s32 now = shown[color];

        if ((now & COLOR_ALL) != (goal & COLOR_ALL)) {
            s32 red = now & COLOR_RED;
            s32 goalRed = goal & COLOR_RED;
            s32 green = now & COLOR_GREEN;
            s32 blue = now & COLOR_BLUE;
            s32 goalGreen = goal & COLOR_GREEN;
            s32 goalBlue = goal & COLOR_BLUE;

            if (red < goalRed) {
                red += effect->stepR;
                if (red > goalRed) {
                    red = goalRed;
                }
            } else if (red > goalRed) {
                red -= effect->stepR;
                if (red < goalRed) {
                    red = goalRed;
                }
            }
            if (green < goalGreen) {
                green += effect->stepG;
                if (green > goalGreen) {
                    green = goalGreen;
                }
            } else if (green > goalGreen) {
                green -= effect->stepG;
                if (green < goalGreen) {
                    green = goalGreen;
                }
            }
            if (blue < goalBlue) {
                blue += effect->stepB;
                if (blue > goalBlue) {
                    blue = goalBlue;
                }
            } else if (blue > goalBlue) {
                blue -= effect->stepB;
                if (blue < goalBlue) {
                    blue = goalBlue;
                }
            }
            shown[color] = red | (blue | green);
            movedCount++;
        }
    }
    return movedCount;
}

/* 0x0204C6AC Copies the changed colours of both screens to the hardware, at every blank. All four slots of the backgrounds get the
 * same extended palettes */
void Palette_Apply(void)
{
    if ((sPaletteMain.changed & PALETTE_LOCKED) == 0) {
        if ((sPaletteMain.changed & PALETTE_STANDARD) != 0) {
            DC_FlushRange(sPaletteMain.shown, PALETTE_BYTES);
            GX_LoadBGPltt(sPaletteMain.shown, 0, PALETTE_BYTES);
            DC_FlushRange(&sPaletteMain.shown[COLORS_OBJ], PALETTE_BYTES);
            GX_LoadOBJPltt(&sPaletteMain.shown[COLORS_OBJ], 0, PALETTE_BYTES);
        }
        if ((sPaletteMain.changed & PALETTE_EXTENDED) != 0) {
            if (GX_GetBankForBGExtPltt() != 0) {
                GX_BeginLoadBGExtPltt();
                GX_LoadBGExtPltt(&sPaletteMain.shown[COLORS_BG_EXT], 0, EXT_PALETTE_BYTES);
                GX_LoadBGExtPltt(&sPaletteMain.shown[COLORS_BG_EXT], EXT_PALETTE_SLOT, EXT_PALETTE_BYTES);
                GX_LoadBGExtPltt(&sPaletteMain.shown[COLORS_BG_EXT], 2 * EXT_PALETTE_SLOT, EXT_PALETTE_BYTES);
                GX_LoadBGExtPltt(&sPaletteMain.shown[COLORS_BG_EXT], 3 * EXT_PALETTE_SLOT, EXT_PALETTE_BYTES);
                GX_EndLoadBGExtPltt();
            }
            if (GX_GetBankForOBJExtPltt() != 0) {
                GX_BeginLoadOBJExtPltt();
                GX_LoadOBJExtPltt(&sPaletteMain.shown[COLORS_OBJ_EXT], 0, EXT_PALETTE_BYTES);
                GX_EndLoadOBJExtPltt();
            }
        }
        sPaletteMain.changed = sPaletteMain.changed & ~(PALETTE_STANDARD | PALETTE_EXTENDED);
    }
    if ((sPaletteSub.changed & PALETTE_LOCKED) != 0) {
        return;
    }
    if ((sPaletteSub.changed & PALETTE_STANDARD) != 0) {
        DC_FlushRange(sPaletteSub.shown, PALETTE_BYTES);
        GXS_LoadBGPltt(sPaletteSub.shown, 0, PALETTE_BYTES);
        DC_FlushRange(&sPaletteSub.shown[COLORS_OBJ], PALETTE_BYTES);
        GXS_LoadOBJPltt(&sPaletteSub.shown[COLORS_OBJ], 0, PALETTE_BYTES);
    }
    if ((sPaletteSub.changed & PALETTE_EXTENDED) != 0) {
        if (GX_GetBankForSubBGExtPltt() != 0) {
            GXS_BeginLoadBGExtPltt();
            GXS_LoadBGExtPltt(&sPaletteSub.shown[COLORS_BG_EXT], 0, EXT_PALETTE_BYTES);
            GXS_LoadBGExtPltt(&sPaletteSub.shown[COLORS_BG_EXT], EXT_PALETTE_SLOT, EXT_PALETTE_BYTES);
            GXS_LoadBGExtPltt(&sPaletteSub.shown[COLORS_BG_EXT], 2 * EXT_PALETTE_SLOT, EXT_PALETTE_BYTES);
            GXS_LoadBGExtPltt(&sPaletteSub.shown[COLORS_BG_EXT], 3 * EXT_PALETTE_SLOT, EXT_PALETTE_BYTES);
            GXS_EndLoadBGExtPltt();
        }
        if (GX_GetBankForSubOBJExtPltt() != 0) {
            GXS_BeginLoadOBJExtPltt();
            GXS_LoadOBJExtPltt(&sPaletteSub.shown[COLORS_OBJ_EXT], 0, EXT_PALETTE_BYTES);
            GXS_EndLoadOBJExtPltt();
        }
    }
    sPaletteSub.changed = sPaletteSub.changed & ~(PALETTE_STANDARD | PALETTE_EXTENDED);
}

/* 0x0204C8AC Shows count colours of the main screen brighter (amount above 0) or darker than they were loaded: -31 = black, 0 = as loaded,
 * 31 = white. Palette_MarkChangedMain has to follow */
void Palette_SetBrightnessMain(s32 first, s32 count, s16 amount)
{
    u16 *loaded = Palette_GetLoadedMain(first);
    u16 *shown = Palette_GetShownMain(first);
    s16 i;

    for (i = 0; i < count; i++) {
        u32 color = loaded[i];
        s16 red = color & COLOR_RED;
        s16 green = (color & COLOR_GREEN) >> 5;
        s16 blue = (color & COLOR_BLUE) >> 10;

        red += amount;
        green += amount;
        blue += amount;
        if (red < 0) {
            red = 0;
        }
        if (red > COLOR_MAX) {
            red = COLOR_MAX;
        }
        if (green < 0) {
            green = 0;
        }
        if (green > COLOR_MAX) {
            green = COLOR_MAX;
        }
        if (blue < 0) {
            blue = 0;
        }
        if (blue > COLOR_MAX) {
            blue = COLOR_MAX;
        }
        shown[i] = red | ((blue << 10) | (green << 5));
    }
}

/* 0x0204C98C The same for the sub screen */
void Palette_SetBrightnessSub(s32 first, s32 count, s16 amount)
{
    u16 *loaded = Palette_GetLoadedSub(first);
    u16 *shown = Palette_GetShownSub(first);
    s16 i;

    for (i = 0; i < count; i++) {
        u32 color = loaded[i];
        s16 red = color & COLOR_RED;
        s16 green = (color & COLOR_GREEN) >> 5;
        s16 blue = (color & COLOR_BLUE) >> 10;

        red += amount;
        green += amount;
        blue += amount;
        if (red < 0) {
            red = 0;
        }
        if (red > COLOR_MAX) {
            red = COLOR_MAX;
        }
        if (green < 0) {
            green = 0;
        }
        if (green > COLOR_MAX) {
            green = COLOR_MAX;
        }
        if (blue < 0) {
            blue = 0;
        }
        if (blue > COLOR_MAX) {
            blue = COLOR_MAX;
        }
        shown[i] = red | ((blue << 10) | (green << 5));
    }
}

/* 0x0204CA6C Moves count colours towards one colour: red, green and blue by step each, no further than that colour. Step 0x20 makes them
 * equal to it */
void Palette_MoveToColor(u32 goal, s32 count, s16 step, u16 *colors)
{
    s16 i;
    s16 goalRed = goal & COLOR_RED;
    s16 goalGreen = (goal & COLOR_GREEN) >> 5;
    s16 goalBlue = (goal & COLOR_BLUE) >> 10;

    for (i = 0; i < count; i++) {
        u32 color = colors[i];
        s16 red = color & COLOR_RED;
        s16 green = (color & COLOR_GREEN) >> 5;
        s16 blue = (color & COLOR_BLUE) >> 10;

        if (red != goalRed) {
            if (red > goalRed) {
                red -= step;
                if (red < goalRed) {
                    red = goalRed;
                }
            } else if (red < goalRed) {
                red += step;
                if (red > goalRed) {
                    red = goalRed;
                }
            }
        }
        if (green != goalGreen) {
            if (green > goalGreen) {
                green -= step;
                if (green < goalGreen) {
                    green = goalGreen;
                }
            } else if (green < goalGreen) {
                green += step;
                if (green > goalGreen) {
                    green = goalGreen;
                }
            }
        }
        if (blue != goalBlue) {
            if (blue > goalBlue) {
                blue -= step;
                if (blue < goalBlue) {
                    blue = goalBlue;
                }
            } else if (blue < goalBlue) {
                blue += step;
                if (blue > goalBlue) {
                    blue = goalBlue;
                }
            }
        }
        colors[i] = red | ((blue << 10) | (green << 5));
    }
}

/* 0x0204CBA0 Loads count colours to the place first of the main screen's colours (see Palette_Load) */
void Palette_LoadMain(s32 first, s32 count, const void *colors)
{
    Palette_Load(first, count, colors, &sPaletteMain);
}

/* 0x0204CBB4 The same for the sub screen */
void Palette_LoadSub(s32 first, s32 count, const void *colors)
{
    Palette_Load(first, count, colors, &sPaletteSub);
}

/* 0x0204CBC8 Loads colours; they are shown at the next blank. The first colour of the first palette becomes black: it is the transparent
 * one, or behind everything. Bits that can be added to first: PALETTE_KEEP_FIRST_COLOR, PALETTE_LOAD_HIDDEN */
void Palette_Load(s32 first, s32 count, const void *colors, PaletteSet *set)
{
    s32 size = count * 2;
    s32 color = (u16)(first & COLOR_NUMBER);

    MI_CpuCopy8(colors, set->shown + color, size);
    MI_CpuCopy8(colors, set->loaded + color, size);
    if (!(first & PALETTE_KEEP_FIRST_COLOR)) {
        s32 firstColor = color & 0xfff0;    /* of its palette of 16 colours */

        set->shown[firstColor] = 0;
        set->loaded[firstColor] = 0;
    }
    if (first & PALETTE_LOAD_HIDDEN) {
        return;
    }
    Palette_MarkChanged(first, set);
}

/* 0x0204CC5C Has the half of the colours that this one belongs to copied at the next blank: extended palettes or standard ones */
void Palette_MarkChanged(s16 color, PaletteSet *set)
{
    if ((color >= COLORS_BG_EXT && color < COLORS_OBJ) || (color >= COLORS_OBJ_EXT && color < SCREEN_COLORS)) {
        set->changed |= PALETTE_EXTENDED;
    } else {
        set->changed |= PALETTE_STANDARD;
    }
}

/* 0x0204CCA4 Fades count colours of the main screen in: from one colour to the loaded ones, by step (1 to 31) every interval + 1 frames.
 * Returns the number of the effect. Palette_IsFadingMain tells when it is over */
s32 Palette_FadeInMain(s32 first, s32 count, u16 color, s16 interval, s16 step)
{
    MI_CpuFill8(Palette_GetShownMain(first), color, count * 2);
    return Palette_FadeToMain(first, count, Palette_GetLoadedMain(first), interval, step | (step << 5) | (step << 10));
}

/* 0x0204CD00 The same for the sub screen */
s32 Palette_FadeInSub(s32 first, s32 count, u16 color, s16 interval, s16 step)
{
    MI_CpuFill8(Palette_GetShownSub(first), color, count * 2);
    return Palette_FadeToSub(first, count, Palette_GetLoadedSub(first), interval, step | (step << 5) | (step << 10));
}

/* 0x0204CD5C Fades count colours of the main screen out: from what is shown to one colour, mostly 0 = black */
s32 Palette_FadeOutMain(s32 first, s32 count, u16 color, s16 interval, s16 step)
{
    u16 *goal = Palette_GetGoalMain(first);

    MI_CpuFill8(goal, color, count * 2);
    return Palette_FadeToMain(first, count, goal, interval, (s16)(step | (step << 5) | (step << 10)));
}

/* 0x0204CDB4 The same for the sub screen */
s32 Palette_FadeOutSub(s32 first, s32 count, u16 color, s16 interval, s16 step)
{
    u16 *goal = Palette_GetGoalSub(first);

    MI_CpuFill8(goal, color, count * 2);
    return Palette_FadeToSub(first, count, goal, interval, (s16)(step | (step << 5) | (step << 10)));
}

/* 0x0204CE0C Fades count colours of the main screen from what is shown to a table of colours, which has to stay. step holds the change of
 * red, green and blue as a colour does */
s32 Palette_FadeToMain(s32 first, s32 count, u16 *colors, s32 interval, s16 step)
{
    Palette_UnlockMain();
    return PaletteEffect_StartFade(first, count, colors, interval, step, sPaletteEffectsMain);
}

/* 0x0204CE60 The same for the sub screen */
s32 Palette_FadeToSub(s32 first, s32 count, u16 *colors, s32 interval, s16 step)
{
    Palette_UnlockSub();
    return PaletteEffect_StartFade(first, count, colors, interval, step, sPaletteEffectsSub);
}

/* 0x0204CEB4 Starts a fade in the last free place and returns its number. Without a free place the original writes in front of the list */
s32 PaletteEffect_StartFade(s16 first, s16 count, u16 *colors, s32 interval, s16 step, PaletteEffect *effects)
{
    s32 place = PaletteEffect_FindFreeFromEnd(effects);

    effects[place].kind = EFFECT_FADE;
    effects = effects + place;
    effects->interval = interval;
    effects->wait = 0;
    effects->times = 0;
    effects->start = first;
    effects->count = count;
    effects->colors = colors;
    effects->stepR = step & COLOR_RED;
    effects->stepG = step & COLOR_GREEN;
    effects->stepB = step & COLOR_BLUE;
    return place;
}

/* 0x0204CF24 Is a fade running on the main screen */
s32 Palette_IsAnyFadingMain(void)
{
    return Palette_IsFadingMain(PALETTE_EFFECT_ALL);
}

/* 0x0204CF34 on the sub screen */
s32 Palette_IsAnyFadingSub(void)
{
    return Palette_IsFadingSub(PALETTE_EFFECT_ALL);
}

/* 0x0204CF44 on one of the two */
s32 Palette_IsAnyFading(void)
{
    if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 0 || Palette_IsFadingSub(PALETTE_EFFECT_ALL) != 0) {
        return 1;
    }
    return 0;
}

/* 0x0204CF78 PALETTE_EFFECT_ALL: is any fade running on the main screen. With the number of an effect: is it still running (never true for
 * endless ones) */
s32 Palette_IsFadingMain(s32 effect)
{
    return PaletteEffect_IsRunning(effect, sPaletteEffectsMain);
}

/* 0x0204CF8C The same for the sub screen */
s32 Palette_IsFadingSub(s32 effect)
{
    return PaletteEffect_IsRunning(effect, sPaletteEffectsSub);
}

/* 0x0204CFA0 The work of both. PALETTE_EFFECT_ALL looks at fades only; a single number at everything that ends by itself. A paused
 * effect counts as running */
s32 PaletteEffect_IsRunning(s32 effect, PaletteEffect *effects)
{
    s32 i;

    if (effect == PALETTE_EFFECT_ALL) {
        for (i = 0; i < PALETTE_EFFECTS; i++) {
            if (effects->kind == EFFECT_FADE) {
                return 1;
            }
            effects++;
        }
        return 0;
    }
    switch (effects[effect].kind) {
    case EFFECT_FREE:
    case EFFECT_CYCLE_UP_ENDLESS:
    case EFFECT_CYCLE_DOWN_ENDLESS:
    case EFFECT_SWING_UP_ENDLESS:
    case EFFECT_SWING_DOWN_ENDLESS:
        return 0;
    default:
        return 1;
    }
}

/* 0x0204D030 Ends one effect of the main screen or PALETTE_EFFECT_ALL, fades too; the colours stay as they are */
void PaletteEffect_EndMain(s32 effect)
{
    PaletteEffect_End(effect, sPaletteEffectsMain);
}

/* 0x0204D044 The same for the sub screen */
void PaletteEffect_EndSub(s32 effect)
{
    PaletteEffect_End(effect, sPaletteEffectsSub);
}

/* 0x0204D058 The work of both */
void PaletteEffect_End(s32 effect, PaletteEffect *effects)
{
    if (effect == PALETTE_EFFECT_ALL) {
        s32 i;

        for (i = 0; i < PALETTE_EFFECTS; i++) {
            effects->kind = EFFECT_FREE;
            effects++;
        }
    } else {
        effects[effect].kind = EFFECT_FREE;
    }
}

/* 0x0204D094 Stops one effect of the main screen until PaletteEffect_ResumeMain */
void PaletteEffect_PauseMain(s32 effect)
{
    PaletteEffect_Pause(effect, sPaletteEffectsMain);
}

/* 0x0204D0A8 The same for the sub screen */
void PaletteEffect_PauseSub(s32 effect)
{
    PaletteEffect_Pause(effect, sPaletteEffectsSub);
}

/* 0x0204D0BC The work of both. Bug of the original: here "all" is 0xff, but the callers (0x02043F0C, 0x02043F1C) give -1 as for the other
 * functions. That is the place in front of the list: for the main screen the last effect of the sub screen, for the sub screen a word
 * of sVBlankCalls */
void PaletteEffect_Pause(s32 effect, PaletteEffect *effects)
{
    if (effect == EFFECT_PAUSE_ALL) {
        s32 i;

        for (i = 0; i < PALETTE_EFFECTS; i++) {
            if (effects->kind != EFFECT_FREE) {
                effects->kind |= EFFECT_PAUSED;
            }
            effects++;
        }
    } else {
        if (effects[effect].kind != EFFECT_FREE) {
            effects[effect].kind |= EFFECT_PAUSED;
        }
    }
}

/* 0x0204D108 Lets one effect of the main screen or PALETTE_EFFECT_ALL go on */
void PaletteEffect_ResumeMain(s32 effect)
{
    PaletteEffect_Resume(effect, sPaletteEffectsMain);
}

/* 0x0204D11C The same for the sub screen */
void PaletteEffect_ResumeSub(s32 effect)
{
    PaletteEffect_Resume(effect, sPaletteEffectsSub);
}

/* 0x0204D130 The work of both */
void PaletteEffect_Resume(s32 effect, PaletteEffect *effects)
{
    if (effect == PALETTE_EFFECT_ALL) {
        s32 i;

        for (i = 0; i < PALETTE_EFFECTS; i++, effects++) {
            if (effects->kind != EFFECT_FREE) {
                effects->kind &= ~EFFECT_PAUSED;
            }
        }
    } else {
        PaletteEffect *paused = effects + effect;

        if (paused->kind != EFFECT_FREE) {
            paused->kind &= ~EFFECT_PAUSED;
        }
    }
}

/* 0x0204D180 Lets count colours of the main screen (16 at most) go round: every interval + 1 frames each one moves up by places.
 * turns is how often they go round, below 0 = downwards, PALETTE_ENDLESS or -PALETTE_ENDLESS = without end. Returns the number of the
 * effect, for PaletteCycle_StopMain */
s32 PaletteCycle_StartMain(s16 first, s16 count, s16 interval, s32 places, s16 turns)
{
    return PaletteCycle_Start(first, count, interval, places, turns, sPaletteEffectsMain);
}

/* 0x0204D1B0 The same for the sub screen */
s32 PaletteCycle_StartSub(s16 first, s16 count, s16 interval, s32 places, s16 turns)
{
    return PaletteCycle_Start(first, count, interval, places, turns, sPaletteEffectsSub);
}

/* 0x0204D1E0 The work of both. Nothing checks that there is a free place */
s32 PaletteCycle_Start(s32 first, s32 count, s8 interval, s32 places, s32 turns, PaletteEffect *effects)
{
    s32 place = PaletteEffect_FindFree(effects);

    if (turns > 0) {
        effects[place].kind = EFFECT_CYCLE_UP;
    } else {
        effects[place].kind = EFFECT_CYCLE_DOWN;
    }
    if (turns == PALETTE_ENDLESS) {
        effects[place].kind = EFFECT_CYCLE_UP_ENDLESS;
    } else if (turns == -PALETTE_ENDLESS) {
        effects[place].kind = EFFECT_CYCLE_DOWN_ENDLESS;
    }
    effects[place].interval = interval;
    effects[place].wait = 0;
    effects[place].stepR = places;
    effects[place].stepG = 0;
    effects[place].stepB = 0;
    effects[place].start = first;
    effects[place].count = count;
    if (turns < 0) {
        turns = -turns;
    }
    if (places == 0) {
        places = 1;
    }
    effects[place].times = turns * count / places;
    return place;
}

/* 0x0204D2A0 Moves the colours of an effect up by stepR places, the last ones come in front; in all three tables, so that brightness and
 * fades see the same order */
void PaletteCycle_StepUp(PaletteSet *set, PaletteEffect *effect)
{
    u16 newShown[16];
    u16 newGoal[16];
    u16 newLoaded[16];
    s32 i;
    u16 *shown = set->shown + effect->start;
    u16 *goal = set->goal + effect->start;
    u16 *loaded = set->loaded + effect->start;

    for (i = 0; i < effect->count; i++) {
        s32 to = i + effect->stepR;
        if (to >= effect->count) {
            to -= effect->count;
        }
        newShown[to] = shown[i];
        newGoal[to] = goal[i];
        newLoaded[to] = loaded[i];
    }
    MI_CpuCopy8(newShown, shown, effect->count * 2);
    MI_CpuCopy8(newGoal, goal, effect->count * 2);
    MI_CpuCopy8(newLoaded, loaded, effect->count * 2);
    Palette_MarkChanged(effect->start, set);
}

/* 0x0204D36C The same downwards */
void PaletteCycle_StepDown(PaletteSet *set, PaletteEffect *effect)
{
    u16 newShown[16];
    u16 newGoal[16];
    u16 newLoaded[16];
    u16 *shown;
    u16 *goal;
    u16 *loaded;
    s32 i;
    s32 to;

    shown = set->shown + effect->start;
    goal = set->goal + effect->start;
    loaded = set->loaded + effect->start;
    for (i = effect->count - 1; i >= 0; i--) {
        to = i - effect->stepR;
        if (to < 0) {
            to += effect->count;
        }
        newShown[to] = shown[i];
        newGoal[to] = goal[i];
        newLoaded[to] = loaded[i];
    }
    MI_CpuCopy8(newShown, shown, effect->count * 2);
    MI_CpuCopy8(newGoal, goal, effect->count * 2);
    MI_CpuCopy8(newLoaded, loaded, effect->count * 2);
    Palette_MarkChanged(effect->start, set);
}

/* 0x0204D430 Ends one cycle, swing or blink of the main screen; PALETTE_EFFECT_ALL ends all of them and leaves the fades running */
void PaletteCycle_StopMain(s32 effect)
{
    PaletteCycle_Stop(effect, sPaletteEffectsMain);
}

/* 0x0204D444 The same for the sub screen */
void PaletteCycle_StopSub(s32 effect)
{
    PaletteCycle_Stop(effect, sPaletteEffectsSub);
}

/* 0x0204D458 The work of both */
void PaletteCycle_Stop(s32 effect, PaletteEffect *effects)
{
    s32 i;

    if (effect == PALETTE_EFFECT_ALL) {
        for (i = 0; i < PALETTE_EFFECTS; i++) {
            if (effects->kind > EFFECT_FADE) {
                effects->kind = EFFECT_FREE;
            }
            effects++;
        }
    } else {
        effects[effect].kind = EFFECT_FREE;
    }
}

/* 0x0204D4A0 As PaletteCycle_StartMain, but the colours go up until the last place and then back down; turns = there and back */
s32 PaletteSwing_StartMain(s16 first, s16 count, s16 interval, s32 places, s16 turns)
{
    return PaletteSwing_Start(first, count, interval, places, turns, sPaletteEffectsMain);
}

/* 0x0204D4D0 The same for the sub screen */
s32 PaletteSwing_StartSub(s16 first, s16 count, s16 interval, s32 places, s16 turns)
{
    return PaletteSwing_Start(first, count, interval, places, turns, sPaletteEffectsSub);
}

/* 0x0204D500 The work of both */
s32 PaletteSwing_Start(s32 first, s32 count, s8 interval, s32 places, s16 turns, PaletteEffect *effects)
{
    s32 place;
    s32 turnCount;

    place = PaletteEffect_FindFree(effects);
    if (places < 1) {
        places = 1;
    }
    if (turns < 0) {
        turnCount = -turns;
    } else {
        turnCount = turns;
    }
    if (turns > 0) {
        effects[place].kind = EFFECT_SWING_UP;
    } else {
        effects[place].kind = EFFECT_SWING_DOWN;
    }
    if (turns == PALETTE_ENDLESS) {
        effects[place].kind = EFFECT_SWING_UP_ENDLESS;
    } else if (turns == -PALETTE_ENDLESS) {
        effects[place].kind = EFFECT_SWING_DOWN_ENDLESS;
    }
    effects[place].interval = interval;
    effects[place].wait = 0;
    effects[place].stepR = places;
    effects[place].stepG = 0;
    effects[place].stepB = count / places - 1;
    effects[place].start = first;
    effects[place].count = count;
    effects[place].times = turnCount * 2;
    return place;
}

/* 0x0204D5D0 Lets count colours of the main screen fade to a mix with another colour and back, times times or PALETTE_ENDLESS.
 * percent says how far they go to that colour (100 = all the way), step (1 to 31) and interval how fast. Returns the number of the
 * effect */
s32 PaletteBlink_StartMain(s32 first, s32 count, s32 color, s32 percent, s16 interval, s16 step, s16 times)
{
    return PaletteBlink_Start(first, count, color, percent, interval, step, times, &sPaletteMain, sPaletteEffectsMain);
}

/* 0x0204D620 The same for the sub screen */
s32 PaletteBlink_StartSub(s32 first, s32 count, s32 color, s32 percent, s16 interval, s16 step, s16 times)
{
    return PaletteBlink_Start(first, count, color, percent, interval, step, times, &sPaletteSub, sPaletteEffectsSub);
}

/* 0x0204D670 The work of both */
s32 PaletteBlink_Start(s16 first, s16 count, s32 color, s32 percent, s16 interval, s16 step, s16 times, PaletteSet *set,
        PaletteEffect *effects)
{
    s32 place;
    u16 *goal;
    u16 *loaded;
    s32 change;

    place = PaletteEffect_FindFree(effects);
    goal = set->goal + first;
    loaded = set->loaded + first;
    change = step;
    if (change < 1) {
        change = 1;
    }
    MI_CpuCopy8(loaded, goal, count * 2);
    Palette_MoveToColor(color, count, percent * 31 / 100, goal);
    if (times == PALETTE_ENDLESS) {
        effects[place].kind = EFFECT_BLINK_ENDLESS;
    } else {
        effects[place].kind = EFFECT_BLINK;
    }
    effects[place].interval = interval;
    effects[place].wait = 0;
    effects[place].start = first;
    effects[place].count = count;
    effects[place].colors = goal;
    effects[place].stepR = change;
    effects[place].stepG = change << 5;
    effects[place].stepB = change << 10;
    effects[place].times = times * 2;
    return place;
}

/* 0x0204D760 Turns a blink round: from the mixed colours back to the loaded ones, or there again */
void PaletteBlink_Turn(PaletteSet *set, PaletteEffect *effect)
{
    u16 *goal;
    u16 *loaded;
    s16 first = effect->start;

    goal = set->goal + first;
    loaded = set->loaded + first;
    if (effect->colors == goal) {
        effect->colors = loaded;
    } else {
        effect->colors = goal;
    }
}

/* 0x0204D788 First free place in a list of effects; 16 = none, which no caller checks */
s32 PaletteEffect_FindFree(PaletteEffect *effect)
{
    s32 place;

    for (place = 0; place < PALETTE_EFFECTS; place++) {
        if (effect->kind == EFFECT_FREE) {
            break;
        }
        effect++;
    }
    return place;
}

/* 0x0204D7B0 Last free place, -1 = none; for fades, which so stay away from the other effects */
s32 PaletteEffect_FindFreeFromEnd(PaletteEffect *effects)
{
    s32 place;

    for (place = PALETTE_EFFECTS - 1; place >= 0; place--) {
        if (effects[place].kind == EFFECT_FREE) {
            return place;
        }
    }
    return place;
}

/* 0x0204D7D4 Shows count colours of the main screen again as they were loaded */
void Palette_RestoreMain(s32 first, s32 count)
{
    u16 *loaded = Palette_GetLoadedMain(first);

    Palette_LoadMain(first, count, loaded);
}

/* 0x0204D7F8 The same for the sub screen */
void Palette_RestoreSub(s32 first, s32 count)
{
    u16 *loaded = Palette_GetLoadedSub(first);

    Palette_LoadSub(first, count, loaded);
}

/* 0x0204D81C Address of a colour of the main screen in the table that is shown; after a change Palette_MarkChangedMain has to follow */
u16 *Palette_GetShownMain(s32 color)
{
    return sPaletteMain.shown + color;
}

/* 0x0204D82C The same for the sub screen */
u16 *Palette_GetShownSub(s32 color)
{
    return sPaletteSub.shown + color;
}

/* 0x0204D83C Address of a colour in the table that fades out and blinks take as their goal */
u16 *Palette_GetGoalMain(s32 color)
{
    return sPaletteMain.goal + color;
}

/* 0x0204D84C The same for the sub screen */
u16 *Palette_GetGoalSub(s32 color)
{
    return sPaletteSub.goal + color;
}

/* 0x0204D85C Address of a colour in the table that keeps the colours as they were loaded */
u16 *Palette_GetLoadedMain(s32 color)
{
    return sPaletteMain.loaded + color;
}

/* 0x0204D86C The same for the sub screen */
u16 *Palette_GetLoadedSub(s32 color)
{
    return sPaletteSub.loaded + color;
}
