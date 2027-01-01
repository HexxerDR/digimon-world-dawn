/* arm9 0x0207D54C-0x02080548, 75 functions. Compiler flag: -ipa file.
 * The game's box of tools: lists of callbacks, start of the parts of the game, loading of files and backgrounds, colours, the
 * round dial, map tiles, the task that renames a Digimon, pack files. It also owns the variables of the maps.
 * The names are read from the code; one that is not proven has "guess" in its comment. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/characters.h"
#include "shared/digilab.h"
#include "shared/digimon.h"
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
#include "shared/save_data.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* CallbackEntry.update and flags */
enum {
    CALLBACK_END = 0,       /* update behind the last entry */
    CALLBACK_FREE = -1,     /* update in an entry that is not used */

    CALLBACK_PAUSED = 1     /* flags: update is not called */
};

/* Alignment for NNS_FndAllocFromExpHeapEx; with a negative number the block comes from the end of the heap, for data that is freed
 * again soon */
enum {
    HEAP_ALIGN = 4,
    HEAP_ALIGN_16 = 16,
    HEAP_FROM_END = -8,
    HEAP_FROM_END_16 = -16
};

/* First byte of a compressed file, upper half: names of the SDK. The size when unpacked stands in the other three bytes */
enum {
    MI_COMPRESSION_TYPE_MASK = 0xf0,
    MI_COMPRESSION_LZ = 0x10,
    MI_COMPRESSION_HUFFMAN = 0x20,
    MI_COMPRESSION_RL = 0x30
};

/* The three parts of a colour, five bits each */
enum {
    COLOR_RED = 0x1f,
    COLOR_GREEN = 0x3e0,
    COLOR_BLUE = 0x7c00,
    COLOR_PART_MAX = 0x1f
};

/* The hardware keeps a tile map in blocks of 32 x 32 tiles */
enum {
    BLOCK_SIDE = 32,
    BLOCK_TILES = 32 * 32,
    TILE_SIZE = 32,                 /* bytes of a tile of 16 colours */
    MAP_ENTRY_SIZE = 2              /* bytes of a tile's entry in the map */
};

/* The round dial */
enum {
    MAX_DIALS = 4,
    DIAL_TURN = 256,                /* the angle of a full turn */
    DIAL_ROLL_SPEED = 4,            /* angle per frame */
    DIAL_SHAKE_FRAMES = 12
};

enum {
    NO_FILE_LOADED = 0xffff,        /* gSpeciesFileId and the like */
    FADED_EXT_COLORS = 0x7fd,       /* the renaming fades all but the last three of the sprites' EXT_PALETTE_COLORS */
    RENAME_LENGTH = 8,              /* letters of a Digimon's name */
    PAK_FLAGS = 0xc0000000,         /* the two flags above the size of a part of a pack file */
    GX_TEXFMT_PLTT256 = 4           /* PaletteData.format, name of the SDK: palettes of 256 colours, else of 16 */
};

/* one entry of a callback list */
typedef struct CallbackEntry {
    s32 update;                                 /* address of a CallbackFn; CALLBACK_END or CALLBACK_FREE */
    void (*destroy)(void *, void *);            /* entry and buffer, as update */
    void *buffer;                               /* the entry's own memory, or 0 */
    u32 flags;                                  /* CALLBACK_PAUSED */
} CallbackEntry;
typedef void (*CallbackFn)(void *, void *);

/* the SDK's file object, as far as it is used here */
typedef struct {
    u8 pad0[0x24];
    s32 top;            /* 0x24: where the file starts and ends in the ROM */
    s32 bottom;         /* 0x28 */
    u8 pad2c[0x1c];
} FileObj;

/* one part of a pack file; the entries begin 4 bytes behind the start of the file */
typedef struct {
    u32 start;
    u32 size;           /* with PAK_FLAGS */
} PakEntry;

/* NitroSystem's NNSG2dPaletteData layout (fmt, bExtendedPlt, szByte, pRawData). */
typedef struct {
    u32 format;         /* GX_TEXFMT_... */
    s32 isExtended;
    u32 size;           /* bytes */
    void *data;
} PaletteData;

/* NNSG2dCharacterData, as far as it is used here */
typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} CharacterData;

/* NitroSystem's NNSG2dScreenData layout */
typedef struct {
    u16 width;
    u16 height;
    u16 colorMode;
    u16 format;
    u32 size;
    u16 data[1];
} ScreenData;

/* one background's three files and their unpacked data */
typedef struct BgGraphics {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    PaletteData *palette;
    CharacterData *chars;
    ScreenData *screen;
} BgGraphics;

/* request of 02049F5C (copy to video memory); the same struct stands in display.c */
typedef struct {
    u16 flags;
    void *src;
    u8 *dst;
    s16 dstTile;
    u16 unusedE;        /* nobody reads it */
    u16 rowSize;
    u16 rows;
    u16 size;
} VramRequest;

/* request of 0204A3A4 / 0204A3D0 (part of a tile map to a background of the main / sub screen); the same */
typedef struct {
    u8 bg;
    s16 firstTile;      /* is added to every tile number */
    s16 palette;        /* the same for palette numbers */
    s16 x;
    s16 y;
    s16 srcX;
    s16 srcY;
    s16 width;
    s16 height;
    u16 *src;           /* 0 = empty tiles */
    s16 srcWidth;
    s16 srcHeight;
} ScreenCopy;

/* A text and the tiles it is drawn into, for the functions of windows.c; the whole struct stands there */
typedef struct {
    u32 flags;     /* 0x00: DRAW_... */
    u16 bg;        /* 0x04 */
    u8 pad6[4];
    u16 tile;      /* 0x0a */
    u16 font;      /* 0x0c */
    u8 padE[4];
    s16 width;     /* 0x12: tiles */
    s16 height;    /* 0x14 */
    u8 pad16[6];
    void *buffer;  /* 0x1c: the pixels */
    void *map;     /* 0x20: the tile map */
    u8 pad24[4];
} TextWindow;

/* Round dial: turns with the stylus, then rolls on to the nearest notch. Angles are 0..255. */
typedef struct Dial {
    u8 task[0x1C];
    u16 stopped;     /* 0x1C: 1 = does not move; nothing in this file sets it */
    u8 dragging;     /* 0x1E: the stylus holds it */
    u8 rolling;      /* 0x1F */
    s16 startX;      /* 0x20: where the stylus came down */
    s16 startY;      /* 0x22 */
    s16 startDist;   /* 0x24: from the centre, * 256 */
    s16 startAngle;  /* 0x26: angle of that place */
    s16 oldAngle;    /* 0x28: the dial's angle at that time */
    s16 centerX;     /* 0x2A */
    s16 centerY;     /* 0x2C */
    s16 outer;       /* 0x2E: radius up to which the stylus holds it */
    s16 inner;       /* 0x30: and from which on */
    s16 angle;       /* 0x32 */
    s16 count;       /* 0x34: notches */
    s16 step;        /* 0x36: angle from one notch to the next */
    s16 notchWidth;  /* 0x38: a notch is selected this far around it */
    s16 selected;    /* 0x3A: notch, -1 = between two */
    s16 shake;       /* 0x3C */
    u8 shakeTime;    /* 0x3E: frames, 0 = does not shake */
    u8 pressed;      /* 0x3F: the touch began beside the dial and does not count */
} Dial;

/* the task of 0207EDF4: frees the block it was given */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    void *block;    /* 0x1c */
} FreeTask;

/* the start of a DigimonData */
typedef struct {
    u32 id;
    u32 species;
    u8 name[1];
} DigimonHead;

/* the task of 0207FD7C */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    BgGraphics *backgrounds; /* 0x1c: two, sub and main screen */
    u16 state;               /* 0x20: RENAME_... */
    u8 pad22[2];
    DigimonHead *digimon;    /* 0x24 */
    s32 subPaletteCycle;     /* running palette effects of the backgrounds */
    s32 mainPaletteCycle;
} RenameTask;

/* RenameTask.state */
enum {
    RENAME_LOAD = 0,
    RENAME_FADE_IN = 1,
    RENAME_SET_UP_ENTRY = 2,
    RENAME_START_ENTRY = 3,
    RENAME_ENTRY_STARTED = 4,
    RENAME_WAIT = 10,
    RENAME_ENTERED = 11,
    RENAME_FADE_OUT = 0x384,
    RENAME_FREE = 0x385,
    RENAME_END = 0x386
};

typedef struct { u32 values[32]; } FrameListValues;

void ScreenData_CopyBlocksToRows(u16 *src, u16 *dst, u16 *width, u16 *height);
void FrameLists_Start(void);
void FrameLists_Clear(void);
void Dial_Task(void);
void Dial_Update(Dial *dial);
s32 Dial_FindSelected(Dial *dial);
void Dial_Select(s32 id, s16 notch);
s32 Dial_AngleFromSinCos(s16 sine, s16 cosine);
Dial *Dial_Find(s32 id);
void Dial_EndById(s32 id);
void Heap_FreeLaterTask(void);
s8 Window_GetTextLayerMain(void);
s8 Window_GetTextLayerSub(void);
void Game_InitNothing(void);
void DigimonRename_InitScreens(void);
void DigimonRename_OnEnd(void);
void DigimonRename_FreeGraphics(RenameTask *task);
void DigimonRename_Task(void);
void Video_ClearScreens(void);
u32 *Pak_LoadFileTemp(const char *path, s32 index);
u16 Text_GetWidthInTiles(u16 font, u16 *text);

/* NitroSDK mi_uncompress.h: LZ, Huffman or run length by the first byte */
static inline void Uncompress(u32 *packed, void *dst)
{
    switch (*packed & MI_COMPRESSION_TYPE_MASK) {
    case MI_COMPRESSION_LZ:
        MI_UncompressLZ16(packed, dst);
        break;
    case MI_COMPRESSION_HUFFMAN:
        MI_UncompressHuffman(packed, dst);
        break;
    case MI_COMPRESSION_RL:
        MI_UncompressRL16(packed, dst);
        break;
    }
}

/* NitroSDK os_system.h */
static inline u16 OS_EnableIrq(void)
{
    u16 ime = reg_OS_IME;

    reg_OS_IME = 1;
    return ime;
}

/* The variables of the maps, 0x0218A478 to 0x0218EA0B. The sister game has the same variables in one run, sorted by size
 * (0x021AB79C to 0x021B3D67), so they are one file's. With -ipa file the compiler sorts by size too, but puts only the words
 * this file uses itself into one section (0x0218A480 to 0x0218A867); a byte array, and a variable that only other files use, gets a
 * section of its own. That gives the two runs of the ROM.
 * Do not change the order: that of the definitions of equal size is one of several that give the ROM's places. Which one the
 * original had cannot be decided. */

/* 0x0218A8AC running palette effects of the map, -1 = none; main screen, used by maps.c only */
s32 gMapPaletteEffectsMain[8];
/* 0x0218A8EC sub screen, the same */
s32 gMapPaletteEffectsSub[8];
/* 0x0218A47C bit array: which parts of the game are set up, MODULE_... */
u8 gReadyModules[2];
/* 0x0218A8CC guess: only cleared, 0207E194 */
u8 gFrameListSubMarks[0x20];
/* 0x0218A88C guess: only cleared, 0207E194 */
u8 gFrameListMainMarks[0x20];
/* 0x0218A868 scroll settings of the map on the main screen */
MapConfig *gMapConfigMain;
/* 0x0218A86C sub screen */
MapConfig *gMapConfigSub;
/* 0x0218A490 task ids of the dials, -1 = none */
s32 gDialIds[MAX_DIALS];
/* The tile animations of the battle background's two layers, eight each. battle_background.c uses them as eight entries of 0x10
 * bytes, battle_sprites.c the first word as a pointer; which type the original gave them cannot be decided. */
/* 0x0218A98C */
u32 gBattleBgTileAnims1[0x20];
/* 0x0218A90C */
u32 gBattleBgTileAnims2[0x20];
/* 0x0218A478 1 = the stylus moves the battle background; used by battle_background.c only */
u8 gBattleBgTouchScroll;
/* 0x0218A48C guess: only cleared, 0207E194 */
s32 gFrameListMainCount;
/* 0x0218A488 id of the task in 0218A484, -1 = none */
s32 gDigimonRenameTaskId;
/* 0x0218A484 the running rename task, 0 = none */
RenameTask *gDigimonRenameTask;
/* 0x0218A480 guess: only cleared, 0207E194 */
s32 gFrameListSubCount;
/* 0x0218CA0C the visible tiles of two map layers before they go to video memory; main screen */
u8 gMapTilesMain[2][0x1000];
/* 0x0218AA0C sub screen */
u8 gMapTilesSub[2][0x1000];
/* 0x0218A870 scroll state of the battle background; used by ov01 and ov02 only */
BgScroll gBattleBgScroll;
/* 0x0218A7E8 guess: this one and the next five are only cleared, 0207E194 */
FrameListValues gFrameListMainValues1;
/* 0x0218A768 */
FrameListValues gFrameListMainValues2;
/* 0x0218A6E8 */
FrameListValues gFrameListMainValues3;
/* 0x0218A668 */
FrameListValues gFrameListSubValues1;
/* 0x0218A5E8 */
FrameListValues gFrameListSubValues2;
/* 0x0218A568 */
FrameListValues gFrameListSubValues3;
/* 0x0218A504 scroll state of the map on the sub screen */
MapScroll gMapScrollSub;
/* 0x0218A4A0 main screen */
MapScroll gMapScrollMain;

/* gives the address of one background's characters in video memory */
typedef void *(*const CharAddressFn)(void);

/* 0x02126D38 how many pixels right and down some battle pictures are moved; 0208020C searches it. The last row is for all others */
PictureOffset gBattlePictureOffsets[96] = {
    { 0x55, 8, 0 }, { 0x58, 0, 8 }, { 0x59, 0, 12 }, { 0x5e, 0, 8 },
    { 0x6d, 0, 16 }, { 0x81, 0, 16 }, { 0x9a, 0, 16 }, { 0xa3, 0, 8 },
    { 0xa8, 0, 16 }, { 0xb0, 8, 0 }, { 0xc1, 0, 8 }, { 0xc2, 0, 8 },
    { 0xc3, -8, 8 }, { 0xc4, 0, 16 }, { 0xc9, 0, 16 }, { 0xcc, 10, 0 },
    { 0xcf, 0, 8 }, { 0xd0, 0, 8 }, { 0xd7, 0, 8 }, { 0xd8, 0, 8 },
    { 0xe2, 0, 12 }, { 0xe6, 0, 8 }, { 0xea, 0, 8 }, { 0xed, 0, 16 },
    { 0xef, -16, 0 }, { 0xf3, 0, 12 }, { 0xfa, 16, 24 }, { 0xff, 0, 16 },
    { 0x100, 0, 8 }, { 0x101, 0, 8 }, { 0x103, 0, 8 }, { 0x104, 0, 16 },
    { 0x106, 0, 16 }, { 0x10a, 0, 8 }, { 0x110, 0, 8 }, { 0x114, 0, 20 },
    { 0x117, 0, 8 }, { 0x118, 0, 48 }, { 0x11b, -8, 0 }, { 0x11d, 0, 12 },
    { 0x11e, 0, 20 }, { 0x11f, -8, 8 }, { 0x129, 0, 8 }, { 0x12a, 0, 32 },
    { 0x12b, 0, 16 }, { 0x130, 8, 0 }, { 0x131, 0, 8 }, { 0x133, 0, 8 },
    { 0x138, 8, 8 }, { 0x139, 0, 16 }, { 0x13a, 0, 16 }, { 0x13c, -8, 16 },
    { 0x13d, -8, 16 }, { 0x13f, 0, 8 }, { 0x140, 0, 8 }, { 0x142, 0, 24 },
    { 0x143, 0, 24 }, { 0x146, 0, 40 }, { 0x147, 0, 16 }, { 0x149, 0, 8 },
    { 0x14c, 8, 0 }, { 0x14d, 16, 0 }, { 0x14e, 0, 16 }, { 0x150, 0, 8 },
    { 0x152, 0, 8 }, { 0x154, 0, 40 }, { 0x157, 0, 16 }, { 0x159, 8, 8 },
    { 0x15d, 0, 16 }, { 0x15e, 0, 16 }, { 0x160, 0, 24 }, { 0x163, 0, 24 },
    { 0x164, 0, 16 }, { 0x166, 0, 16 }, { 0x168, 0, 40 }, { 0x16b, 4, 4 },
    { 0x16f, 0, 12 }, { 0x170, 0, 24 }, { 0x171, 0, 16 }, { 0x172, 0, 24 },
    { 0x175, 0, 16 }, { 0x176, 0, 4 }, { 0x177, -8, 4 }, { 0x178, 0, 16 },
    { 0x179, 0, 32 }, { 0x17d, 0, 8 }, { 0x17e, 0, 12 }, { 0x17f, 0, 16 },
    { 0x180, 0, 16 }, { 0x181, 0, 16 }, { 0x182, 0, 8 }, { 0x183, 0, 8 },
    { 0x184, 0, 16 }, { 0x189, 0, 16 }, { 0x18e, 0, 24 }, { 0x0, 0, 0 },
};

/* NitroSDK gx.h */
static inline void GX_SetDispSelect(s32 sel)
{
    reg_GX_POWCNT = (reg_GX_POWCNT & ~POWCNT_MAIN_ON_TOP) | (sel << 15);
}

static inline void GX_SetOBJVRamModeChar(s32 mode)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x00300010) | mode;
}

static inline void GXS_SetOBJVRamModeChar(s32 mode)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x00300010) | mode;
}

static inline void GX_SetBGScrOffset(s32 offset)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x38000000) | (offset << 27);
}

static inline void GX_SetBGCharOffset(s32 offset)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x07000000) | (offset << 24);
}

/* 0x0207D54C Makes a list of count free entries; the memory needs one more for the end */
void CallbackList_Init(void *list, u32 count)
{
    CallbackEntry *entry = list;
    u32 i;

    if (entry == 0) {
        return;
    }
    for (i = 0; i < count; i++, entry++) {
        entry->destroy = 0;
        entry->buffer = 0;
        entry->update = CALLBACK_FREE;
        entry->flags = 0;
    }
    entry->update = CALLBACK_END;
    entry->destroy = 0;
    entry->buffer = 0;
    entry->flags = 0;
}

/* 0x0207D5A4 Puts a callback into the first free entry and allocates its buffer; 0 when the list is full or the memory is */
s32 CallbackList_Add(void *list, void *update, void *entryOut, void *bufferOut, s32 bufferSize, CallbackFn destroy)
{
    CallbackEntry *entry = list;
    CallbackEntry **outEntry = entryOut;
    void **outBuffer = bufferOut;
    void *buffer;
    u32 used;

    if (entry != 0) {
        for (; entry->update != CALLBACK_FREE; entry++) {
            if (entry->update == CALLBACK_END) {
                return 0;
            }
        }
        if (outBuffer != 0 && bufferSize != 0) {
            buffer = NNS_FndAllocFromExpHeapEx(gHeap, bufferSize, HEAP_ALIGN);
            if (buffer != 0) {
                Heap_CountAlloc();
            }
            if (Overlay_IsMapLoaded() != 0) {
                used = Heap_GetUsedSize();
                if (used <= gHeapPeak) {
                    used = gHeapPeak;
                }
                gHeapPeak = used;
            }
            if (buffer == 0) {
                return 0;
            }
            entry->buffer = buffer;
            *outBuffer = buffer;
        } else {
            entry->buffer = 0;
        }
        entry->update = (s32)update;
        entry->destroy = destroy;
        if (outEntry != 0) {
            *outEntry = entry;
        }
    }
    return 1;
}

/* 0x0207D67C Ends all callbacks of a list */
s32 CallbackList_RemoveAll(void *list)
{
    CallbackEntry *entry = list;
    void *buffer;

    if (entry != 0) {
        for (; entry->update != CALLBACK_END; entry++) {
            if (entry->update != CALLBACK_FREE) {
                if (entry->destroy != 0) {
                    entry->destroy(entry, entry->buffer);
                    entry->destroy = 0;
                }
                buffer = entry->buffer;
                if (buffer != 0) {
                    HeapFree(buffer);
                }
                entry->buffer = 0;
                entry->update = CALLBACK_FREE;
            }
        }
    }
    return 1;
}

/* 0x0207D704 Calls every callback of a list once */
s32 CallbackList_Run(void *list)
{
    CallbackEntry *entry = list;

    if (entry != 0) {
        for (; entry->update != CALLBACK_END; entry++) {
            if (entry->update != CALLBACK_FREE && (entry->flags & CALLBACK_PAUSED) == 0) {
                ((CallbackFn)entry->update)(entry, entry->buffer);
            }
        }
    }
    return 1;
}

/* 0x0207D750 Ends one callback: calls its destroy, frees its buffer and its entry */
void CallbackList_Remove(void *entry)
{
    CallbackEntry *callback = entry;
    void *buffer;

    if (callback == 0) {
        return;
    }
    if (callback->destroy != 0) {
        callback->destroy(callback, callback->buffer);
        callback->destroy = 0;
    }
    buffer = callback->buffer;
    if (buffer != 0) {
        HeapFree(buffer);
    }
    callback->buffer = 0;
    callback->update = CALLBACK_FREE;
}

/* 0x0207D7B4 Runs the Wi-Fi settings of the console's library (session mode 2, command 6 = DWC_StartUtility), then starts the
 * game again */
void WifiSettings_Open(void)
{
    Game_ForbidSleep();
    Game_ForbidReset();
    Overlay_Load(OVERLAY_WIRELESS);
    Session_SetMode(2, 4);
    Session_Command(6, 0);
    Session_SetMode(0, 0);
    OS_EnableIrqMask(OS_IE_V_BLANK);
    GX_VBlankIntr(1);
    OS_EnableIrq();
    OS_EnableInterrupts();
    Game_AllowReset();
    Game_Restart();
}

/* 0x0207D820 Loads overlays 1 and 11 and starts the screen of overlay 11 that lists all species */
void DigiconvertList_Open(void)
{
    Overlay_Load(OVERLAY_OV01);
    Overlay_Load(OVERLAY_OV11);
    DigiconvertList_Start();
}

/* 0x0207D83C Remembers that a part of the game is set up; its init function then does nothing when it is called again */
void Module_SetReady(s32 module)
{
    Bits_Set(module, gReadyModules);
}

/* 0x0207D850 The part of the game was cleaned up */
void Module_ClearReady(s32 module)
{
    Bits_Clear(module, gReadyModules);
}

/* 0x0207D864 Is the part of the game set up? */
u8 Module_IsReady(s32 module)
{
    return Bits_Test(module, gReadyModules);
}

/* 0x0207D87C Sets up the parts of the game that always stay in memory; NitroMain calls it once */
void Game_InitModules(void)
{
    gEncounterFileId = NO_FILE_LOADED;
    gSpeciesFileId = NO_FILE_LOADED;
    gEnemyFileId = NO_FILE_LOADED;
    gEquipFileId = NO_FILE_LOADED;
    gEvolutionFileId = NO_FILE_LOADED;
    gMapScrollMain.task = NO_TASK;
    gMapScrollSub.task = NO_TASK;
    Game_InitNothing();
    FrameLists_Start();
    Oam_Init();
    Background_InitAffine();
    Sprite_InitAll();
    MenuPanels_Init();
    FriendMenu_InitNothing();
    __clear(gReadyModules, sizeof(gReadyModules));
    Character_InitAll();
    ScrollBar_InitAll();
    TextList_InitAll();
    SaveRequest_Init();
}

/* 0x0207D91C Copies a palette to the extended palettes of the screen that the layer belongs to */
void Background_LoadPalette(s32 layer, void *palette)
{
    PaletteData *paletteData = palette;

    if (layer <= LAYER_MAIN_BG3) {
        Palette_LoadMain(COLORS_BG_EXT, (u16)(paletteData->size / 2), paletteData->data);
    } else {
        Palette_LoadSub(COLORS_BG_EXT, (u16)(paletteData->size / 2), paletteData->data);
    }
}

/* 0x0207D958 Copies size bytes of characters to one of the eight layers, offset bytes behind their start */
void Background_LoadChars(s32 layer, void *chars, s32 offset, s32 size)
{
    CharacterData *charData = chars;
    static CharAddressFn sCharAddresses[8] = {
        G2_GetBG0CharPtr, G2_GetBG1CharPtr, G2_GetBG2CharPtr, G2_GetBG3CharPtr,
        G2S_GetBG0CharPtr, G2S_GetBG1CharPtr, G2S_GetBG2CharPtr, G2S_GetBG3CharPtr
    };
    VramRequest copy = {0};

    copy.src = charData->data;
    copy.dst = sCharAddresses[layer]();
    copy.dst = copy.dst + offset;
    copy.size = size;
    Video_QueueCopy(&copy);
}

/* 0x0207D9BC Turns a loaded tile map of two or four blocks into one with rows over the whole width. It reads only screen, width and
 * height; the names of the other parameters are guesses */
void ScreenData_JoinBlocks(s32 layer, void *screen, s32 x, s32 y, void *buffer, s32 srcX, s32 srcY, u16 width, u16 height)
{
    ScreenData *screenData = screen;
    void *rows;
    u32 used;

    rows = NNS_FndAllocFromExpHeapEx(gHeap, screenData->size, HEAP_FROM_END);
    if (rows != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    ScreenData_CopyBlocksToRows(screenData->data, rows, &width, &height);
    screenData->width = width;
    MIi_CpuCopy16(rows, screenData->data, screenData->size);
    HeapFree(rows);
}

/* 0x0207DA60 The hardware keeps a wide tile map as blocks of 32 x 32 tiles, one behind the other. This copies the two blocks (four
 * when *height is more than 32) side by side; columns behind the first empty tile of a block's first row are left out.
 * *width gets the columns that are left. *height, which the caller fills with a height, only chooses between two and four blocks */
void ScreenData_CopyBlocksToRows(u16 *src, u16 *dst, u16 *width, u16 *height)
{
    u16 width3;
    u16 width4;
    u16 width2;
    u16 *block2;
    u16 *block3;
    u16 *block4;
    s32 i;
    s32 column;
    s32 row;

    width3 = 0;
    block3 = 0;
    block4 = 0;
    width2 = 0;
    width4 = 0;
    block2 = src + BLOCK_TILES;
    if (*height > BLOCK_SIDE) {
        block3 = block2 + BLOCK_TILES;
        block4 = block3 + BLOCK_TILES;
        width2 = BLOCK_SIDE;
        for (i = 0; i < BLOCK_SIDE; i++) {
            if (block3[i] == 0) {
                width3 = i;
                break;
            }
        }
        if (i == BLOCK_SIDE) {
            width3 = BLOCK_SIDE;
        }
        for (i = 0; i < BLOCK_SIDE; i++) {
            if (block4[i] == 0) {
                width4 = i;
                break;
            }
        }
        if (i == BLOCK_SIDE) {
            width4 = BLOCK_SIDE;
        }
    } else {
        for (i = 0; i < BLOCK_SIDE; i++) {
            if (block2[i] == 0) {
                width2 = i;
                break;
            }
        }
        if (i == BLOCK_SIDE) {
            width2 = BLOCK_SIDE;
        }
    }

    for (row = 0; row < BLOCK_SIDE; row++) {
        for (column = 0; column < BLOCK_SIDE; column++) {
            *dst++ = *src++;
        }
        if (block2 != 0) {
            for (column = 0; column < width2; column++) {
                *dst++ = *block2++;
            }
            block2 += BLOCK_SIDE - width2;
        }
        if (block3 != 0) {
            for (column = 0; column < width3; column++) {
                *dst++ = *block3++;
            }
            block3 += BLOCK_SIDE - width3;
        }
        if (block4 != 0) {
            for (column = 0; column < width4; column++) {
                *dst++ = *block4++;
            }
            block4 += BLOCK_SIDE - width4;
        }
    }
    *width = width2 + width3 + width4 + BLOCK_SIDE;
}

/* 0x0207DBFC Loads a file into a block at the end of the main heap, for data that is freed again soon; 0 if it cannot */
void *File_LoadTemp(const char *path)
{
    FileObj file;
    void *block = 0;
    s32 size;
    u32 used;

    FS_InitFile(&file);
    if (FS_OpenFile(&file, path) != 0) {
        size = file.bottom - file.top;
        block = NNS_FndAllocFromExpHeapEx(gHeap, size, HEAP_FROM_END);
        if (block != 0) {
            Heap_CountAlloc();
        }
        if (Overlay_IsMapLoaded() != 0) {
            used = Heap_GetUsedSize();
            if (used <= gHeapPeak) {
                used = gHeapPeak;
            }
            gHeapPeak = used;
        }
        if (size != FS_ReadFile(&file, block, size)) {
            HeapFree(block);
            block = 0;
        }
        FS_CloseFile(&file);
    }
    return block;
}

/* 0x0207DCD0 Reads a whole file into memory that the caller has; returns its size, 0 without a file */
s32 File_Read(const char *path, void *out)
{
    FileObj file;
    s32 size;

    FS_InitFile(&file);
    size = 0;
    if (FS_OpenFile(&file, path) != 0) {
        size = file.bottom - file.top;
        FS_ReadFile(&file, out, size);
        FS_CloseFile(&file);
    }
    return size;
}

/* 0x0207DD30 Loads a compressed file and unpacks it into a new block, *out. Returns the unpacked size, 0 if it cannot */
u32 File_LoadCompressed(void *out, const char *path)
{
    void **outBlock = out;
    u32 *packed;
    u32 size;
    void *block;
    u32 used;

    packed = File_LoadTemp(path);
    if (packed == 0) {
        return 0;
    }
    size = ((*packed >> 8) + 0xf) & ~0xf;
    block = NNS_FndAllocFromExpHeapEx(gHeap, size, HEAP_ALIGN_16);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    *outBlock = block;
    if (*outBlock == 0) {
        HeapFree(packed);
        return 0;
    }
    Uncompress(packed, *outBlock);
    HeapFree(packed);
    return size;
}

/* 0x0207DE44 The same with a block at the end of the heap, for data that is freed again soon */
u32 File_LoadCompressedTemp(void *out, const char *path)
{
    void **outBlock = out;
    u32 *packed;
    u32 size;
    void *block;
    u32 used;

    packed = File_LoadTemp(path);
    if (packed == 0) {
        return 0;
    }
    size = ((*packed >> 8) + 0xf) & ~0xf;
    block = NNS_FndAllocFromExpHeapEx(gHeap, size, HEAP_FROM_END_16);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    *outBlock = block;
    if (*outBlock == 0) {
        HeapFree(packed);
        return 0;
    }
    Uncompress(packed, *outBlock);
    HeapFree(packed);
    return size;
}

/* 0x0207DF58 Writes two strings one behind the other; the game makes its paths from folder and file name with it */
void String_Join(void *out, const void *first, const void *second)
{
    s8 *dst = out;
    const s8 *a = first;
    const s8 *b = second;
    s32 i;
    s32 character;

    /* The ROM tests at the top of both loops and jumps back to it; a while would be tested at the bottom */
    i = 0;
    for (;;) {
        character = *a;
        if (character == 0) {
            break;
        }
        dst[i] = character;
        a++;
        i++;
    }
    for (;;) {
        character = *b;
        if (character == 0) {
            break;
        }
        dst[i] = character;
        b++;
        i++;
    }
    dst[i] = 0;
}

/* 0x0207DF98 Makes the colours first..last brighter by a colour */
void Palette_AddColor(u16 *colors, s32 first, s32 last, u16 color)
{
    u16 addRed = color & COLOR_RED;
    u16 addGreen = (color & COLOR_GREEN) >> 5;
    u16 addBlue = (color & COLOR_BLUE) >> 10;
    s32 i;

    for (i = first; i <= last; i++) {
        u16 old = colors[i];
        u16 red = old & COLOR_RED;
        u16 green = (old & COLOR_GREEN) >> 5;
        u16 blue = (old & COLOR_BLUE) >> 10;

        red += addRed;
        green += addGreen;
        blue += addBlue;
        if (red >= COLOR_PART_MAX) {
            red = COLOR_PART_MAX;
        }
        if (green >= COLOR_PART_MAX) {
            green = COLOR_PART_MAX;
        }
        if (blue >= COLOR_PART_MAX) {
            blue = COLOR_PART_MAX;
        }
        colors[i] = red | (green << 5) | (blue << 10);
    }
}

/* 0x0207E050 Makes the colours first..last darker by a colour. A mistake of the original: the tests for less than 0 never hold,
 * because the parts are unsigned */
void Palette_SubtractColor(u16 *colors, s32 first, s32 last, u16 color)
{
    s16 subRed = color & COLOR_RED;
    s16 subGreen = (color & COLOR_GREEN) >> 5;
    s16 subBlue = (color & COLOR_BLUE) >> 10;
    s32 i;

    for (i = first; i <= last; i++) {
        u16 old = colors[i];
        u16 red = old & COLOR_RED;
        u16 green = (old & COLOR_GREEN) >> 5;
        u16 blue = (old & COLOR_BLUE) >> 10;

        red -= subRed;
        green -= subGreen;
        blue -= subBlue;
        if (red < -1) {
            red = 0;
        }
        if (green < -1) {
            green = 0;
        }
        if (blue < -1) {
            blue = 0;
        }
        colors[i] = red | (green << 5) | (blue << 10);
    }
}

/* 0x0207E10C Turns pixels of 4 bits into pixels of 8 bits; paletteOffset is added to every pixel that is not transparent (0) */
void Pixels_Expand4To8(const void *packed, void *out, u8 paletteOffset, u32 size)
{
    const u8 *src = packed;
    u8 *dst = out;
    u32 i;

    for (i = 0; i < size; i++) {
        u8 pair = *src;
        u8 left = pair & 0xf;
        u8 right = pair >> 4;

        dst[0] = left;
        if (left != 0) {
            dst[0] += paletteOffset;
        }
        dst[1] = right;
        if (right != 0) {
            dst[1] += paletteOffset;
        }
        dst += 2;
        src++;
    }
}

/* 0x0207E16C Starts the task that clears the frame lists. Guess: nothing in the ROM fills or reads them, so what they were for is
 * not known */
void FrameLists_Start(void)
{
    FreeTask *task;

    task = Task_Create(FrameLists_Clear, 0x101);
    task->onEnd = 0;
    FrameLists_Clear();
}

/* 0x0207E194 The task that clears the frame lists, once per frame. Guess, see above */
void FrameLists_Clear(void)
{
    memset(gFrameListMainMarks, 0, sizeof(gFrameListMainMarks));
    __clear(&gFrameListMainValues1, sizeof(gFrameListMainValues1));
    __clear(&gFrameListMainValues2, sizeof(gFrameListMainValues2));
    __clear(&gFrameListMainValues3, sizeof(gFrameListMainValues3));
    gFrameListMainCount = 0;
    memset(gFrameListSubMarks, 0, sizeof(gFrameListSubMarks));
    __clear(&gFrameListSubValues1, sizeof(gFrameListSubValues1));
    __clear(&gFrameListSubValues2, sizeof(gFrameListSubValues2));
    __clear(&gFrameListSubValues3, sizeof(gFrameListSubValues3));
    gFrameListSubCount = 0;
}

/* 0x0207E2E4 Bytes of colours that a palette file really holds: unused palettes can be left out of the file, then its head says
 * how many there are */
u32 Palette_GetSize(void *file, void *palette)
{
    PaletteData *paletteData = palette;
    u16 *paletteCount = 0;
    s32 colorCount;

    if (NNS_G2dGetUnpackedPaletteCompressInfo(file, &paletteCount) != 0) {
        colorCount = 16;
        if (paletteData->format == GX_TEXFMT_PLTT256) {
            colorCount = 256;
        }
        return *paletteCount * colorCount * sizeof(u16);
    }
    return paletteData->size;
}

/* 0x0207E33C Marks all places for dials as free */
void Dial_InitAll(void)
{
    s32 i;

    for (i = 0; i < MAX_DIALS; i++) {
        gDialIds[i] = NO_TASK;
    }
}

/* 0x0207E360 Starts a dial from a DialSetup; returns its id, NO_TASK when there are MAX_DIALS already */
s32 Dial_Create(void *setup)
{
    DialSetup *settings = setup;
    s32 *place = 0;
    s32 i;
    Dial *dial;

    for (i = 0; i < MAX_DIALS; i++) {
        if (gDialIds[i] == NO_TASK) {
            place = &gDialIds[i];
            break;
        }
    }
    if (place == 0) {
        return NO_TASK;
    }
    dial = Task_Create(Dial_Task, 0xf00b);
    *place = Task_GetId(dial);
    dial->stopped = 0;
    dial->dragging = 0;
    dial->rolling = 0;
    dial->startY = 0;
    dial->startX = 0;
    dial->startDist = 0;
    dial->startAngle = 0;
    dial->oldAngle = 0;
    dial->centerX = settings->centerX;
    dial->centerY = settings->centerY;
    dial->outer = settings->outer;
    dial->inner = settings->inner;
    dial->angle = 0;
    dial->count = settings->count;
    dial->step = DIAL_TURN / settings->count;
    dial->notchWidth = settings->notchWidth;
    dial->shakeTime = 0;
    dial->shake = 0;
    dial->pressed = 0;
    Dial_Select(*place, settings->selected);
    return *place;
}

/* 0x0207E450 Ends a dial */
void Dial_Delete(s32 id)
{
    Dial_EndById(id);
}

/* 0x0207E45C The task of a dial */
void Dial_Task(void)
{
    Dial *dial = Task_GetCurrent();

    if (dial->stopped == 0) {
        Dial_Update(dial);
    }
}

/* 0x0207E478 One frame of a dial: it follows the stylus while that holds it between the two radii; let go, it rolls to the nearest
 * notch and shakes there for a moment. While the screen is not touched, x and y are -1 */
void Dial_Update(Dial *dial)
{
    s32 x = -1;
    s32 y = -1;
    s32 dist;
    s32 i;
    s32 found;
    s16 position;

    if (dial->shakeTime) {
        dial->shakeTime++;
        if (dial->shakeTime % 3) {
            dial->shake *= -1;
        }
        if (dial->shakeTime >= DIAL_SHAKE_FRAMES) {
            dial->shakeTime = 0;
            dial->shake = 0;
            dial->rolling = 0;
        }
    }

    if (dial->rolling == 1) {
        found = 0;
        dial->angle %= DIAL_TURN;
        position = (dial->angle + dial->step / 2) % DIAL_TURN;
        for (i = 0; i < dial->count; i++) {
            if (dial->step * i <= position && dial->step * i + dial->step / 2 > position) {
                dial->angle += DIAL_ROLL_SPEED;
                if ((dial->angle + dial->step / 2) % DIAL_TURN >= dial->step * i + dial->step / 2) {
                    dial->angle = dial->step * i;
                    dial->shakeTime = 1;
                    dial->shake = 1;
                }
                found = 1;
                break;
            } else if (dial->step * i + dial->step / 2 < position && dial->step * (i + 1) > position) {
                dial->angle -= DIAL_ROLL_SPEED;
                if ((dial->angle + dial->step / 2) % DIAL_TURN <= dial->step * i + dial->step / 2) {
                    dial->angle = dial->step * i;
                    dial->shakeTime = 1;
                    dial->shake = 1;
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            dial->rolling = 0;
        }
        dial->angle %= DIAL_TURN;
        if (dial->angle < 0) {
            dial->angle += DIAL_TURN;
        }
    }

    if (Touch_IsReleased()) {
        dial->rolling = 1;
        dial->dragging = 0;
        dial->pressed = 0;
        dial->selected = Dial_FindSelected(dial);
        return;
    }
    if (Touch_IsHeld()) {
        x = (s16)Touch_GetX();
        y = (s16)Touch_GetY();
    }
    dist = 256.0f * _fsqrt(((float)x - (float)dial->centerX) * ((float)x - (float)dial->centerX)
                                 + ((float)y - (float)dial->centerY) * ((float)y - (float)dial->centerY));
    if (dial->inner >= dist / 256 || dist / 256 >= dial->outer) {
        dial->dragging = 0;
        if (Touch_IsPressed()) {
            dial->pressed = 1;
        }
        dial->selected = Dial_FindSelected(dial);
        return;
    }
    if (dial->pressed == 1) {
        dial->selected = Dial_FindSelected(dial);
        return;
    }
    if (!dial->dragging) {
        dial->rolling = 0;
        dial->dragging = 1;
        dial->startX = x;
        dial->startY = y;
        dial->startDist = dist;
        dial->startAngle = Dial_AngleFromSinCos(((y - dial->centerY) << 16) / dist, ((x - dial->centerX) << 16) / dist);
        dial->oldAngle = dial->angle;
        return;
    }
    dial->angle = dial->oldAngle
               + (dial->startAngle
                  - Dial_AngleFromSinCos(((y - dial->centerY) << 16) / dist, ((x - dial->centerX) << 16) / dist));
    dial->angle %= DIAL_TURN;
    if (dial->angle < 0) {
        dial->angle += DIAL_TURN;
    }
    dial->selected = Dial_FindSelected(dial);
}

/* 0x0207E8E0 The dial with this id, or 0 */
void *Dial_Get(s32 id)
{
    return Dial_Find(id);
}

/* 0x0207E8EC The angle to draw a dial with, 0 to 255, with its shaking */
s16 Dial_GetAngle(s32 id)
{
    Dial *dial = Dial_Find(id);

    if (dial == 0) {
        return 0;
    }
    return (s16)(dial->angle + dial->shake);
}

/* 0x0207E918 The notch that the dial stands at, -1 when it is between two. The original asks for dial != 0 after it has used it */
s32 Dial_FindSelected(Dial *dial)
{
    s32 step;
    s32 position;
    s32 rest;
    s32 tolerance;

    step = dial->step;
    position = (s16)((s16)(dial->angle + step / 2) % DIAL_TURN);
    if (dial != 0) {
        rest = dial->angle % step;
        tolerance = dial->notchWidth / 2;
        if (rest <= tolerance || rest >= step - tolerance) {
            return (s16)(position / step);
        }
        return -1;
    }
    return -1;
}

/* 0x0207E99C Turns a dial to a notch at once */
void Dial_Select(s32 id, s16 notch)
{
    Dial *dial;
    s16 angle;

    dial = Dial_Find(id);
    if (dial == 0) {
        return;
    }
    angle = notch * dial->step;
    dial->angle = angle % DIAL_TURN;
    dial->selected = notch;
}

/* 0x0207E9D8 Turns a dial by an angle, as the buttons do */
void Dial_Turn(s32 id, s32 amount)
{
    Dial *dial = Dial_Find(id);

    if (dial == 0) {
        return;
    }
    dial->angle += amount;
    if (dial->angle < 0) {
        dial->angle += DIAL_TURN;
    }
    dial->angle %= DIAL_TURN;
    dial->selected = Dial_FindSelected(dial);
}

/* 0x0207EA2C The notch that a dial stands at, -1 when it is between two */
s16 Dial_GetSelected(s32 id)
{
    return Dial_Find(id)->selected;
}

/* 0x0207EA3C The angle, 0 to 255, with this sine and cosine (256 = 1.0), searched in the tables quarter by quarter */
s32 Dial_AngleFromSinCos(s16 sine, s16 cosine)
{
    s32 i;

    /* The second test of each pair is always true; the ROM has it all the same */
    if (sine >= 0) {
        if (cosine >= 0) {
            for (i = 0; i <= DIAL_TURN / 4; i++) {
                if (cosine >= gCosineTable[i] && sine <= gSineTable[i]) {
                    return (s16)i;
                }
            }
        } else if (cosine < 0) {
            for (i = DIAL_TURN / 4; i <= DIAL_TURN / 2; i++) {
                if (cosine >= gCosineTable[i] && sine >= gSineTable[i]) {
                    return (s16)i;
                }
            }
        }
    } else if (sine < 0) {
        if (cosine <= 0) {
            for (i = DIAL_TURN / 2; i <= DIAL_TURN * 3 / 4; i++) {
                if (cosine <= gCosineTable[i] && sine >= gSineTable[i]) {
                    return (s16)i;
                }
            }
        } else if (cosine >= 0) {
            for (i = DIAL_TURN * 3 / 4; i < DIAL_TURN; i++) {
                if (cosine <= gCosineTable[i] && sine <= gSineTable[i]) {
                    return (s16)i;
                }
            }
            if (cosine <= gCosineTable[0] && sine <= gSineTable[0]) {
                return (s16)i;
            }
        }
    }
    return 0;
}

/* 0x0207EB8C The dial with this id when it stands in the list, else 0 */
Dial *Dial_Find(s32 id)
{
    s32 i;

    if (id == NO_TASK) {
        return 0;
    }
    for (i = 0; i < MAX_DIALS; i++) {
        if (id == gDialIds[i]) {
            return Task_GetById(id);
        }
    }
    return 0;
}

/* 0x0207EBD4 Ends the dial with this id and frees its place in the list */
void Dial_EndById(s32 id)
{
    s32 i;

    if (id == NO_TASK) {
        return;
    }
    for (i = 0; i < MAX_DIALS; i++) {
        if (id == gDialIds[i]) {
            Task_EndById(id);
            gDialIds[i] = NO_TASK;
            return;
        }
    }
}

/* 0x0207EC20 Copies the part of a map that a screen shows, 33 x 32 tiles from tile x, y on; behind the map's edge it begins again at
 * the other side. The 33rd column goes to the second block of the screen's tile map (64 x 32 tiles) */
void Map_CopyVisibleTiles(const void *map, void *out, s32 x, s32 y, u16 mapWidth, u16 mapHeight)
{
    const u16 *src = map;
    u16 *dst = out;
    u16 *dst2;
    s32 endX;
    s32 srcY;
    s32 row;
    s32 lastX;
    long column;
    s32 srcX;

    lastX = x + BLOCK_SIDE;
    dst2 = dst + BLOCK_TILES;
    endX = (s16)(x + BLOCK_SIDE);
    srcY = y;
    for (row = y; row < (s16)(y + BLOCK_SIDE); row++, srcY++) {
        if (srcY >= mapHeight) {
            srcY %= mapHeight;
        }
        srcX = x;
        for (column = x; column < endX; column++, srcX++) {
            if (srcX >= mapWidth) {
                srcX %= mapWidth;
            }
            *dst++ = src[srcY * mapWidth + srcX];
        }
        srcX = lastX;
        for (column = lastX; column < endX + 1; column++, srcX++) {
            if (srcX >= mapWidth) {
                srcX %= mapWidth;
            }
            *dst2++ = src[srcY * mapWidth + srcX];
        }
        dst2 += BLOCK_SIDE - 1;
    }
}

/* 0x0207ED64 Where the main screen's map stands and how big it is; an address may be 0 */
void Map_GetScrollMain(void *x, void *y, void *width, void *height)
{
    s32 *outX = x;
    s32 *outY = y;
    u16 *outWidth = width;
    u16 *outHeight = height;

    if (outX != 0) {
        *outX = gMapScrollMain.x.w;
    }
    if (outY != 0) {
        *outY = gMapScrollMain.y.w;
    }
    if (outWidth != 0) {
        *outWidth = gMapScrollMain.w;
    }
    if (outHeight != 0) {
        *outHeight = gMapScrollMain.h;
    }
}

/* 0x0207EDAC The same for the sub screen */
void Map_GetScrollSub(void *x, void *y, void *width, void *height)
{
    s32 *outX = x;
    s32 *outY = y;
    u16 *outWidth = width;
    u16 *outHeight = height;

    if (outX != 0) {
        *outX = gMapScrollSub.x.w;
    }
    if (outY != 0) {
        *outY = gMapScrollSub.y.w;
    }
    if (outWidth != 0) {
        *outWidth = gMapScrollSub.w;
    }
    if (outHeight != 0) {
        *outHeight = gMapScrollSub.h;
    }
}

/* 0x0207EDF4 The task of Heap_FreeLater: frees the block and ends */
void Heap_FreeLaterTask(void)
{
    FreeTask *task;
    void *block;

    task = Task_GetCurrent();
    block = task->block;
    HeapFree(block);
    Task_End(task);
}

/* 0x0207EE30 Frees a block when the tasks run: until then the copies to video memory that were asked for can still read it */
void Heap_FreeLater(void *block)
{
    FreeTask *task;

    if (block == 0) {
        return;
    }
    task = Task_Create(Heap_FreeLaterTask, 0x101);
    task->onEnd = 0;
    task->block = block;
}

/* 0x0207EE60 Background of the main screen that the texts stand on */
s8 Window_GetTextLayerMain(void)
{
    return gTextLayerMain;
}

/* 0x0207EE70 Background of the sub screen that the texts stand on */
s8 Window_GetTextLayerSub(void)
{
    return gTextLayerSub;
}

/* 0x0207EE80 Empty; Game_InitModules calls it first */
void Game_InitNothing(void)
{
}

/* 0x0207EE84 Wipes a part of the main screen's text layer; all in tiles */
void Window_ClearTextLayerMain(s16 x, s16 y, s16 width, s16 height)
{
    ScreenCopy copy;

    copy.bg = Window_GetTextLayerMain();
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = x;
    copy.y = y;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = width;
    copy.height = height;
    copy.src = 0;
    copy.srcWidth = BLOCK_SIDE;
    copy.srcHeight = BLOCK_SIDE;
    Background_CopyScreenMain(&copy);
}

/* 0x0207EEE8 Wipes a part of the sub screen's text layer; all in tiles */
void Window_ClearTextLayerSub(s16 x, s16 y, s16 width, s16 height)
{
    ScreenCopy copy;

    copy.bg = Window_GetTextLayerSub();
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = x;
    copy.y = y;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = width;
    copy.height = height;
    copy.src = 0;
    copy.srcWidth = BLOCK_SIDE;
    copy.srcHeight = BLOCK_SIDE;
    Background_CopyScreenSub(&copy);
}

/* 0x0207EF4C Draws a text on the sub screen's text layer without keeping a window for it. x, y in tiles; its pixels go to the tiles
 * from tile + 1 on */
void Text_DrawLineSub(s16 x, s16 y, u16 *text, s32 font, u16 tile)
{
    TextWindow window;
    TextWindow *p = &window;
    s32 width;

    if (font != 0) {
        Text_StartWhite();
    }
    width = Text_GetLength(text);
    p->bg = Window_GetTextLayerSub();
    p->font = font;
    p->tile = tile + 1;
    if (font == 0) {
        width = Text_GetWidthInTiles(0, text) + 1;
    }
    p->width = width;
    p->height = 2;
    p->buffer = Video_AllocForFrame(p->width * (2 * TILE_SIZE));
    p->map = Video_AllocForFrame(p->width * (2 * MAP_ENTRY_SIZE));
    p->flags = DRAW_SUB;
    Text_Init(p);
    Text_Draw(p, text, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(x, y, p);
    if (font != 0) {
        Text_EndWhite();
    }
    if (window.width != 0 && window.height != 0) {
        Text_Free(&window);
        __clear(&window, sizeof(window));
    }
}

/* 0x0207F064 The same with the text's flags (DRAW_...) and its width in tiles from the caller. The layer number is the main
 * screen's in both cases */
void Text_DrawLine(s16 x, s16 y, void *text, s32 font, u16 tile, u32 flags, s16 width)
{
    TextWindow window;
    TextWindow *p = &window;

    if (font != 0) {
        Text_StartWhite();
    }
    p->bg = Window_GetTextLayerMain();
    p->tile = tile + 1;
    p->width = width;
    p->font = font;
    p->height = 2;
    p->buffer = Video_AllocForFrame(p->width * (2 * TILE_SIZE));
    p->map = Video_AllocForFrame(p->width * (2 * MAP_ENTRY_SIZE));
    p->flags = flags;
    Text_Init(p);
    Text_Draw(p, text, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(x, y, p);
    if (font != 0) {
        Text_EndWhite();
    }
    if (window.width != 0 && window.height != 0) {
        Text_Free(&window);
        __clear(&window, sizeof(window));
    }
}

/* 0x0207F158 Loads a background picture (number for 0x0205ADF0) and shows it on a layer of the main screen, 32 x 32 tiles. The
 * files stay in graphics until Background_Free */
void Background_LoadMain(void *graphics, s32 graphic, u16 layer, u16 palette)
{
    Background_LoadPartMain(graphics, graphic, layer, palette, 0, 0, 0, 0, BLOCK_SIDE, BLOCK_SIDE, BLOCK_SIDE, BLOCK_SIDE);
}

/* 0x0207F194 The same for the sub screen */
void Background_LoadSub(void *graphics, s32 graphic, s32 layer, s32 palette)
{
    Background_LoadPartSub(graphics, graphic, layer, palette, 0, 0, 0, 0, BLOCK_SIDE, BLOCK_SIDE, BLOCK_SIDE, BLOCK_SIDE);
}

/* 0x0207F1D0 Loads a background picture and shows a part of it on the main screen: width x height tiles from srcX, srcY of its tile
 * map (mapWidth x mapHeight) at x, y of the screen */
void Background_LoadPartMain(BgGraphics *graphics, s32 graphic, u16 layer, u16 paletteNumber, s16 x, s16 y,
                              s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight)
{
    static CharAddressFn sLoadPartMainChars[4] = { G2_GetBG0CharPtr, G2_GetBG1CharPtr, G2_GetBG2CharPtr, G2_GetBG3CharPtr };
    VramRequest charCopy = {0};
    ScreenCopy screenCopy = {0};
    char *const *paths;
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;

    paths = Background_GetFiles(graphic);
    graphics->paletteFile = File_LoadPalette(&graphics->palette, paths[0]);
    graphics->charFile = File_LoadChars(&graphics->chars, paths[1]);
    graphics->screenFile = File_LoadScreen(&graphics->screen, paths[2]);
    chars = graphics->chars;
    charCopy.src = chars->data;
    charCopy.dst = sLoadPartMainChars[layer]();
    charCopy.size = chars->size;
    Video_QueueCopy(&charCopy);
    palette = graphics->palette;
    Palette_LoadMain((u16)(paletteNumber * 16), (u16)(Palette_GetSize(graphics->paletteFile, palette) / 2), palette->data);
    screen = graphics->screen;
    screenCopy.bg = layer;
    screenCopy.firstTile = 0;
    screenCopy.palette = paletteNumber;
    screenCopy.x = x;
    screenCopy.y = y;
    screenCopy.srcX = srcX;
    screenCopy.srcY = srcY;
    screenCopy.width = width;
    screenCopy.height = height;
    screenCopy.src = screen->data;
    screenCopy.srcWidth = mapWidth;
    screenCopy.srcHeight = mapHeight;
    Background_CopyScreenMain(&screenCopy);
}

/* 0x0207F324 The same for the sub screen */
void Background_LoadPartSub(BgGraphics *graphics, s32 graphic, s32 layer, s32 paletteNumber, s16 x, s16 y,
                              s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight)
{
    static CharAddressFn sLoadPartSubChars[4] = { G2S_GetBG0CharPtr, G2S_GetBG1CharPtr, G2S_GetBG2CharPtr, G2S_GetBG3CharPtr };
    /* nothing in the ROM reads this table, so which function it belongs to cannot be decided */
    static CharAddressFn sUnusedSubChars1[4] = { G2S_GetBG0CharPtr, G2S_GetBG1CharPtr, G2S_GetBG2CharPtr, G2S_GetBG3CharPtr };
    VramRequest charCopy = {0};
    ScreenCopy screenCopy = {0};
    char *const *paths;
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;

    paths = Background_GetFiles(graphic);
    graphics->paletteFile = File_LoadPalette(&graphics->palette, paths[0]);
    graphics->charFile = File_LoadChars(&graphics->chars, paths[1]);
    graphics->screenFile = File_LoadScreen(&graphics->screen, paths[2]);
    chars = graphics->chars;
    charCopy.src = chars->data;
    charCopy.dst = sLoadPartSubChars[layer]();
    charCopy.size = chars->size;
    Video_QueueCopy(&charCopy);
    palette = graphics->palette;
    Palette_LoadSub((u16)(paletteNumber * 16), (u16)(Palette_GetSize(graphics->paletteFile, palette) / 2), palette->data);
    screen = graphics->screen;
    screenCopy.bg = layer;
    screenCopy.firstTile = 0;
    screenCopy.palette = paletteNumber;
    screenCopy.x = x;
    screenCopy.y = y;
    screenCopy.srcX = srcX;
    screenCopy.srcY = srcY;
    screenCopy.width = width;
    screenCopy.height = height;
    screenCopy.src = screen->data;
    screenCopy.srcWidth = mapWidth;
    screenCopy.srcHeight = mapHeight;
    Background_CopyScreenSub(&screenCopy);
}

/* 0x0207F478 As Background_LoadPartMain, with the characters behind the first firstTile tiles of the layer */
void Background_LoadPartAtTileMain(void *graphics, s32 graphic, s32 layer, s32 paletteNumber, s16 x, s16 y,
                                    s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight, s16 firstTile)
{
    BgGraphics *bgGraphics = graphics;
    /* nothing in the ROM reads this table, so which function it belongs to cannot be decided */
    static CharAddressFn sUnusedSubChars2[4] = { G2S_GetBG0CharPtr, G2S_GetBG1CharPtr, G2S_GetBG2CharPtr, G2S_GetBG3CharPtr };
    static CharAddressFn sLoadPartAtTileMainChars[4] = { G2_GetBG0CharPtr, G2_GetBG1CharPtr, G2_GetBG2CharPtr, G2_GetBG3CharPtr };
    VramRequest charCopy = {0};
    ScreenCopy screenCopy = {0};
    char *const *paths;
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;

    paths = Background_GetFiles(graphic);
    bgGraphics->paletteFile = File_LoadPalette(&bgGraphics->palette, paths[0]);
    bgGraphics->charFile = File_LoadChars(&bgGraphics->chars, paths[1]);
    bgGraphics->screenFile = File_LoadScreen(&bgGraphics->screen, paths[2]);
    chars = bgGraphics->chars;
    charCopy.src = chars->data;
    charCopy.dst = (u8 *)sLoadPartAtTileMainChars[layer]() + firstTile * TILE_SIZE;
    charCopy.size = chars->size;
    Video_QueueCopy(&charCopy);
    palette = bgGraphics->palette;
    Palette_LoadMain((u16)(paletteNumber * 16), (u16)(Palette_GetSize(bgGraphics->paletteFile, palette) / 2), palette->data);
    screen = bgGraphics->screen;
    screenCopy.bg = layer;
    screenCopy.firstTile = firstTile;
    screenCopy.palette = paletteNumber;
    screenCopy.x = x;
    screenCopy.y = y;
    screenCopy.srcX = srcX;
    screenCopy.srcY = srcY;
    screenCopy.width = width;
    screenCopy.height = height;
    screenCopy.src = screen->data;
    screenCopy.srcWidth = mapWidth;
    screenCopy.srcHeight = mapHeight;
    Background_CopyScreenMain(&screenCopy);
}

/* 0x0207F5D4 As Background_LoadPartMain for graphics that are loaded already; each of the three parts may be missing */
void Background_ShowPartMain(void *graphics, s32 layer, s32 paletteNumber, s32 x, s16 y,
                              s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight)
{
    BgGraphics *bgGraphics = graphics;
    /* nothing in the ROM reads this table, so which function it belongs to cannot be decided */
    static void (*const sUnusedScreenLoaders[8])(const void *, u32, u32) = {
        GX_LoadBG0Scr, GX_LoadBG1Scr, GX_LoadBG2Scr, GX_LoadBG3Scr,
        GXS_LoadBG0Scr, GXS_LoadBG1Scr, GXS_LoadBG2Scr, GXS_LoadBG3Scr,
    };
    static CharAddressFn sShowPartMainChars[4] = { G2_GetBG0CharPtr, G2_GetBG1CharPtr, G2_GetBG2CharPtr, G2_GetBG3CharPtr };
    VramRequest charCopy = {0};
    ScreenCopy screenCopy = {0};
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;
    u16 colorCount;

    if (bgGraphics == 0) {
        return;
    }
    chars = bgGraphics->chars;
    if (chars != 0) {
        charCopy.src = chars->data;
        charCopy.dst = sShowPartMainChars[layer]();
        charCopy.size = chars->size;
        Video_QueueCopy(&charCopy);
    }
    palette = bgGraphics->palette;
    if (palette != 0) {
        colorCount = Palette_GetSize(bgGraphics->paletteFile, palette) / 2;
        Palette_LoadMain((u16)(paletteNumber * 16), colorCount, palette->data);
    }
    screen = bgGraphics->screen;
    if (screen != 0) {
        screenCopy.bg = layer;
        screenCopy.firstTile = 0;
        screenCopy.palette = paletteNumber;
        screenCopy.x = x;
        screenCopy.y = y;
        screenCopy.srcX = srcX;
        screenCopy.srcY = srcY;
        screenCopy.width = width;
        screenCopy.height = height;
        screenCopy.src = screen->data;
        screenCopy.srcWidth = mapWidth;
        screenCopy.srcHeight = mapHeight;
        Background_CopyScreenMain(&screenCopy);
    }
}

/* 0x0207F710 The same for the sub screen */
void Background_ShowPartSub(void *graphics, s32 layer, s32 paletteNumber, s32 x, s16 y,
                              s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight)
{
    BgGraphics *bgGraphics = graphics;
    static CharAddressFn sShowPartSubChars[4] = { G2S_GetBG0CharPtr, G2S_GetBG1CharPtr, G2S_GetBG2CharPtr, G2S_GetBG3CharPtr };
    VramRequest charCopy = {0};
    ScreenCopy screenCopy = {0};
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;
    u16 colorCount;

    if (bgGraphics == 0) {
        return;
    }
    chars = bgGraphics->chars;
    if (chars != 0) {
        charCopy.src = chars->data;
        charCopy.dst = sShowPartSubChars[layer]();
        charCopy.size = chars->size;
        Video_QueueCopy(&charCopy);
    }
    palette = bgGraphics->palette;
    if (palette != 0) {
        colorCount = Palette_GetSize(bgGraphics->paletteFile, palette) / 2;
        Palette_LoadSub((u16)(paletteNumber * 16), colorCount, palette->data);
    }
    screen = bgGraphics->screen;
    if (screen != 0) {
        screenCopy.bg = layer;
        screenCopy.firstTile = 0;
        screenCopy.palette = paletteNumber;
        screenCopy.x = x;
        screenCopy.y = y;
        screenCopy.srcX = srcX;
        screenCopy.srcY = srcY;
        screenCopy.width = width;
        screenCopy.height = height;
        screenCopy.src = screen->data;
        screenCopy.srcWidth = mapWidth;
        screenCopy.srcHeight = mapHeight;
        Background_CopyScreenSub(&screenCopy);
    }
}

/* 0x0207F84C As Background_ShowPartMain, with the characters behind the first firstTile tiles of the layer */
void Background_ShowPartAtTileMain(void *graphics, s32 layer, s32 paletteNumber, s32 x, s16 y,
                                    s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight, s16 firstTile)
{
    BgGraphics *bgGraphics = graphics;
    static CharAddressFn sShowPartAtTileMainChars[4] = { G2_GetBG0CharPtr, G2_GetBG1CharPtr, G2_GetBG2CharPtr, G2_GetBG3CharPtr };
    VramRequest charCopy = {0};
    ScreenCopy screenCopy = {0};
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;
    u16 colorCount;

    if (bgGraphics == 0) {
        return;
    }
    chars = bgGraphics->chars;
    if (chars != 0) {
        charCopy.src = chars->data;
        charCopy.dst = sShowPartAtTileMainChars[layer]();
        charCopy.dst += firstTile * TILE_SIZE;
        charCopy.size = chars->size;
        Video_QueueCopy(&charCopy);
    }
    palette = bgGraphics->palette;
    if (palette != 0) {
        colorCount = Palette_GetSize(bgGraphics->paletteFile, palette) / 2;
        Palette_LoadMain((u16)(paletteNumber * 16), colorCount, palette->data);
    }
    screen = bgGraphics->screen;
    if (screen != 0) {
        screenCopy.bg = layer;
        screenCopy.firstTile = firstTile;
        screenCopy.palette = paletteNumber;
        screenCopy.x = x;
        screenCopy.y = y;
        screenCopy.srcX = srcX;
        screenCopy.srcY = srcY;
        screenCopy.width = width;
        screenCopy.height = height;
        screenCopy.src = screen->data;
        screenCopy.srcWidth = mapWidth;
        screenCopy.srcHeight = mapHeight;
        Background_CopyScreenMain(&screenCopy);
    }
}

/* 0x0207F990 Frees the three files of a background picture; what is on the screen stays */
void Background_Free(void *graphics)
{
    BgGraphics *bgGraphics = graphics;
    void *file;

    file = bgGraphics->paletteFile;
    if (file != 0) {
        HeapFree(file);
        bgGraphics->paletteFile = 0;
    }
    file = bgGraphics->charFile;
    if (file != 0) {
        HeapFree(file);
        bgGraphics->charFile = 0;
    }
    file = bgGraphics->screenFile;
    if (file != 0) {
        HeapFree(file);
        bgGraphics->screenFile = 0;
    }
}

/* 0x0207FA24 Sets up both screens for the renaming: video memory banks, sprites and eight backgrounds */
void DigimonRename_InitScreens(void)
{
    Video_ResetTilesMain(1, 0, 1, 1, 1);
    Video_ResetTilesSub(1, 0, 1, 1, 1);
    GX_SetDispSelect(1);
    GX_SetBankForBG(GX_VRAM_A);
    GX_SetBankForSubBG(GX_VRAM_C);
    GX_SetBankForOBJ(GX_VRAM_B);
    GX_SetBankForSubOBJ(GX_VRAM_D);
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_128K);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_128K);
    Video_SetLayersMain(DISPLAY_ALL >> 8);
    Video_SetLayersSub(DISPLAY_ALL >> 8);
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    GX_SetBankForBGExtPltt(GX_VRAM_E);
    GX_SetBankForOBJExtPltt(GX_VRAM_F);
    GX_SetBankForSubBGExtPltt(GX_VRAM_H);
    GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
    /* the four tile maps stand in the first 0x4000 bytes, the tiles of the layers from 0x4000, 0x8000, 0x10000 and 0x14000 on */
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & BG_CONTROL_KEEP) | BG_CONTROL_64X32 | 0 << BG_CONTROL_MAP | 1 << BG_CONTROL_TILES;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & BG_CONTROL_KEEP) | BG_CONTROL_64X32 | 2 << BG_CONTROL_MAP | 2 << BG_CONTROL_TILES;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & BG_CONTROL_KEEP) | BG_CONTROL_64X32 | 4 << BG_CONTROL_MAP | 4 << BG_CONTROL_TILES;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & BG_CONTROL_KEEP) | BG_CONTROL_64X32 | 6 << BG_CONTROL_MAP | 5 << BG_CONTROL_TILES;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & BG_CONTROL_KEEP) | BG_CONTROL_64X32 | 0 << BG_CONTROL_MAP | 1 << BG_CONTROL_TILES;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & BG_CONTROL_KEEP) | BG_CONTROL_64X32 | 2 << BG_CONTROL_MAP | 2 << BG_CONTROL_TILES;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & BG_CONTROL_KEEP) | BG_CONTROL_64X32 | 4 << BG_CONTROL_MAP | 4 << BG_CONTROL_TILES;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & BG_CONTROL_KEEP) | BG_CONTROL_64X32 | 6 << BG_CONTROL_MAP | 5 << BG_CONTROL_TILES;
}

/* 0x0207FC20 Opens the screen where the player types a new name for a Digimon (DigimonData) */
void DigimonRename_Start(void *digimon)
{
    RenameTask *task;
    void *backgrounds;
    u32 used;

    DigimonRename_InitScreens();
    task = Task_Create(DigimonRename_Task, 0x11e);
    gDigimonRenameTaskId = Task_GetId(task);
    gDigimonRenameTask = task;
    task->onEnd = DigimonRename_OnEnd;
    task->digimon = digimon;
    task->state = RENAME_LOAD;
    backgrounds = NNS_FndAllocFromExpHeapEx(gHeap, 2 * sizeof(BgGraphics), HEAP_ALIGN);
    if (backgrounds != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    task->backgrounds = backgrounds;
    memset(backgrounds, 0, 2 * sizeof(BgGraphics));
}

/* 0x0207FCD8 Called when the rename task is removed */
void DigimonRename_OnEnd(void)
{
    RenameTask *task = Task_GetCurrent();
    void *backgrounds = task->backgrounds;

    HeapFree(backgrounds);
    gDigimonRenameTaskId = NO_TASK;
    gDigimonRenameTask = 0;
}

/* 0x0207FD20 Stops the moving colours, frees both backgrounds and all sprites and clears both screens */
void DigimonRename_FreeGraphics(RenameTask *task)
{
    PaletteCycle_StopSub(task->subPaletteCycle);
    PaletteCycle_StopMain(task->mainPaletteCycle);
    Background_Free(task->backgrounds);
    Background_Free(task->backgrounds + 1);
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Video_ClearScreens();
}

/* 0x0207FD5C Is the renaming over? */
u8 DigimonRename_IsClosed(void)
{
    return gDigimonRenameTask == 0;
}

/* 0x0207FD7C The rename task: loads, fades in, lets the player type up to 8 letters into the Digimon's name, fades out and ends */
void DigimonRename_Task(void)
{
    RenameTask *task;

    task = Task_GetCurrent();
    switch (task->state) {
    case RENAME_LOAD:
        Background_LoadSub(task->backgrounds, 0x59, 3, 0);
        Background_LoadMain(task->backgrounds + 1, 0x59, 3, 0);
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        return;
    case RENAME_FADE_IN:
        if (Palette_IsFadingMain(-1) == 1) {
            return;
        }
        task->subPaletteCycle = PaletteCycle_StartSub(2, 14, 6, 1, 10000);
        task->mainPaletteCycle = PaletteCycle_StartMain(2, 14, 6, 1, 10000);
        task->state++;
        return;
    case RENAME_SET_UP_ENTRY:
        NameEntry_SetUp(1, 1, RENAME_LENGTH, task->digimon->name);
        NameEntry_UseSubScreen();
        NameEntry_SetPalettes(2, 1);
        NameEntry_SetDigimonId(task->digimon->id);
        task->state++;
        return;
    case RENAME_START_ENTRY:
        NameEntry_Start();
        task->state++;
        return;
    case RENAME_ENTRY_STARTED:
        task->state = RENAME_WAIT;
        return;
    case RENAME_WAIT:
        if (NameEntry_IsDone() == 0) {
            return;
        }
        task->state++;
        return;
    case RENAME_ENTERED:
        task->state = RENAME_FADE_OUT;
        return;
    case RENAME_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        return;
    case RENAME_FREE:
        if (Palette_IsFadingMain(-1) == 1) {
            return;
        }
        DigimonRename_FreeGraphics(task);
        task->state++;
        return;
    case RENAME_END:
        Task_End(task);
        return;
    }
}

/* 0x02080100 Clears the background, sprite and object memory of both screens and takes their banks and blending away */
void Video_ClearScreens(void)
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

/* 0x020801A8 Was there a tap in this rectangle (pixels)? */
s32 Touch_IsTapInside(s32 x, s32 y, s32 width, s32 height)
{
    s16 touchX;
    s16 touchY;

    touchX = Touch_GetX();
    touchY = Touch_GetY();
    if (Touch_IsTapped() != 0 && x <= touchX && x + width >= touchX && y <= touchY && y + height >= touchY) {
        return 1;
    }
    return 0;
}

/* 0x0208020C The row of gBattlePictureOffsets for a picture; the last row, 0 and 0, for all that do not stand there. All
 * callers give the number of a battle picture (Species_GetBattleSprite) */
void *BattlePicture_GetOffset(u16 picture)
{
    u32 i;
    PictureOffset *offset = gBattlePictureOffsets;

    for (i = 0; i < 95; i++) {
        if (picture == offset->picture) {
            break;
        }
        offset++;
    }
    return offset;
}

/* 0x0208023C Always 0. Its only caller, ov17 022A6694, says that the friend roster is full when the answer is 0x10 or more */
s32 Stub_GetFriendCount(void)
{
    return 0;
}

/* 0x02080244 Loads one part of a pack file into a block at the end of the heap. The head of a pack file has two words per part from
 * byte 4 on: where it starts, and its size with two flags on top */
u32 *Pak_LoadFileTemp(const char *path, s32 index)
{
    FileObj file;
    PakEntry entry;
    u32 *block;
    u32 used;

    FS_InitFile(&file);
    FS_OpenFile(&file, path);
    FS_SeekFile(&file, index * sizeof(PakEntry) + 4, 0);
    FS_ReadFile(&file, &entry, sizeof(PakEntry));
    entry.size &= ~PAK_FLAGS;
    FS_SeekFile(&file, entry.start, 0);
    block = NNS_FndAllocFromExpHeapEx(gHeap, entry.size, HEAP_FROM_END);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    FS_ReadFile(&file, block, entry.size);
    FS_CloseFile(&file);
    return block;
}

/* 0x0208031C Loads one compressed part of a pack file and unpacks it into a new block, *out. Returns the unpacked size, 0 if it
 * cannot */
s32 Pak_LoadCompressed(void *out, const char *path, s32 index)
{
    void **outBlock = out;
    u32 *packed;
    u32 size;
    void *block;
    u32 used;

    packed = Pak_LoadFileTemp(path, index);
    if (packed == 0) {
        return 0;
    }
    size = ((packed[0] >> 8) + 0xf) & ~0xf;
    block = NNS_FndAllocFromExpHeapEx(gHeap, size, HEAP_ALIGN_16);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    *outBlock = block;
    if (*outBlock == 0) {
        HeapFree(packed);
        return 0;
    }
    Uncompress(packed, *outBlock);
    HeapFree(packed);
    return size;
}

/* 0x02080434 Reads one part of a pack file into memory that the caller has */
void Pak_ReadFile(const char *path, s32 index, void *out)
{
    PakEntry entry;
    FileObj file;

    FS_InitFile(&file);
    FS_OpenFile(&file, path);
    FS_SeekFile(&file, index * sizeof(PakEntry) + 4, 0);
    FS_ReadFile(&file, &entry, sizeof(PakEntry));
    entry.size &= ~PAK_FLAGS;
    FS_SeekFile(&file, entry.start, 0);
    FS_ReadFile(&file, out, entry.size);
    FS_CloseFile(&file);
}

/* 0x020804BC How many tiles wide the first line of a text is, up to 32 letters */
u16 Text_GetWidthInTiles(u16 font, u16 *text)
{
    s32 i;
    u16 width;
    u16 letter;
    u16 rest;

    if (text == 0) {
        return 0;
    }
    width = 0;
    for (i = 0; i < 32; i++) {
        letter = text[i];
        if (letter == LETTER_END || letter == CODE_NEW_LINE) {
            break;
        }
        width += Font_GetLetterWidthSub(font, letter);
    }
    rest = width % 8;
    width /= 8;
    if (rest != 0) {
        width++;
    }
    return width;
}
