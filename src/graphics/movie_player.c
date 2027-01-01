/* arm9 0x02074720-0x02075124, 18 functions: the movie player.
 * A movie is a row of full pictures: every frame has a packed character file, palette and tile map stay the same for the whole
 * movie. The five movies run on background 0 of the main screen, one new picture every four frames of the game. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/background_files.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/save.h"
#include "shared/sprites.h"
#include "shared/video.h"

/* MovieTask.state: a frame takes four steps, one per frame of the game */
enum {
    MOVIE_READ = 0,             /* start reading the packed frame */
    MOVIE_SET_TARGET = 1,
    MOVIE_UNPACK = 2,           /* wait until it is read, then unpack it */
    MOVIE_SHOW = 3,             /* copy it to the screen and choose the next frame */
    MOVIE_START = 0xff          /* show the first frame, that Movie_Load has loaded */
};

/* gMovieBuffer, 0x19800 bytes */
enum {
    BUFFER_PACKED = 0xc400,     /* in front of it: the unpacked frame */
    BUFFER_SCREEN = 0x18800,
    BUFFER_SPARE = 0x19000,     /* not used */
    BUFFER_SIZE = 0x19800
};

/* one frame of a movie: names of the character, palette and screen file in /dat/movie/; only the first frame has all three */
typedef struct MovieFrame {
    const char *chars;
    const char *palette;
    const char *screen;
} MovieFrame;

/* NitroSDK FSFile, the fields used here */
typedef struct {
    u8 pad0[0xc];
    u32 stat;                   /* bit 1: being read */
    u8 pad10[0x14];
    u32 top;
    u32 bottom;
    u8 pad2c[0x1c];
} FSFile;

/* the loaded files and the data in them */
typedef struct {
    void *paletteFile;
    CharacterData *charFile;
    void *screenFile;
    void *palette;              /* 0x0C */
    CharacterData *charData;
    ScreenData *screenData;
} MovieFiles;

/* the movie task: MovieTask in graphics.h */

/* NitroSDK FS_IsBusy: does the file still read? */
static inline u32 IsBusy(u32 stat)
{
    if (stat & 1) {
        return 1;
    }
    return 0;
}

s32 Movie_ReadFile(void *dst, const char *path);
void Movie_InitBuffer(void);
void Movie_StartTask(s16 movie, u16 first, u16 last, s32 rounds);
void Movie_Load(s32 movie);
void Movie_ShowFirstFrame(void);
void Movie_OnEnd(void);
void Movie_ClearScreen(void);
void Movie_InitTask(void);
void Movie_StartNextRange(u16 first, u16 last, s16 rounds);
void Movie_StartRangeAfterRound(u16 first, u16 last, s16 rounds);
void Movie_StartRangeAfterEnd(u16 first, u16 last, s16 rounds);
void Movie_Switch(u16 movie, s32 unusedFirst, s32 unusedLast, s16 rounds);
void Movie_Task(void);

/* 0x02126550 */
static MovieFrame sMovie0Frames[60] = {
    { "0_0c", "0p", "0s" },
    { "0_1c" },
    { "0_2c" },
    { "0_3c" },
    { "0_4c" },
    { "0_5c" },
    { "0_6c" },
    { "0_7c" },
    { "0_8c" },
    { "0_9c" },
    { "0_10c" },
    { "0_11c" },
    { "0_12c" },
    { "0_13c" },
    { "0_14c" },
    { "0_15c" },
    { "0_16c" },
    { "0_17c" },
    { "0_18c" },
    { "0_19c" },
    { "0_20c" },
    { "0_21c" },
    { "0_22c" },
    { "0_23c" },
    { "0_24c" },
    { "0_25c" },
    { "0_26c" },
    { "0_27c" },
    { "0_28c" },
    { "0_29c" },
    { "0_30c" },
    { "0_31c" },
    { "0_32c" },
    { "0_33c" },
    { "0_34c" },
    { "0_35c" },
    { "0_36c" },
    { "0_37c" },
    { "0_38c" },
    { "0_39c" },
    { "0_40c" },
    { "0_41c" },
    { "0_42c" },
    { "0_43c" },
    { "0_44c" },
    { "0_45c" },
    { "0_46c" },
    { "0_47c" },
    { "0_48c" },
    { "0_49c" },
    { "0_50c" },
    { "0_51c" },
    { "0_52c" },
    { "0_53c" },
    { "0_54c" },
    { "0_55c" },
    { "0_56c" },
    { "0_57c" },
    { "0_58c" },
    { "0_59c" },
};

/* 0x02125CE0 */
static MovieFrame sMovie1Frames[60] = {
    { "1_0c", "1p", "1s" },
    { "1_1c" },
    { "1_2c" },
    { "1_3c" },
    { "1_4c" },
    { "1_5c" },
    { "1_6c" },
    { "1_7c" },
    { "1_8c" },
    { "1_9c" },
    { "1_10c" },
    { "1_11c" },
    { "1_12c" },
    { "1_13c" },
    { "1_14c" },
    { "1_15c" },
    { "1_16c" },
    { "1_17c" },
    { "1_18c" },
    { "1_19c" },
    { "1_20c" },
    { "1_21c" },
    { "1_22c" },
    { "1_23c" },
    { "1_24c" },
    { "1_25c" },
    { "1_26c" },
    { "1_27c" },
    { "1_28c" },
    { "1_29c" },
    { "1_30c" },
    { "1_31c" },
    { "1_32c" },
    { "1_33c" },
    { "1_34c" },
    { "1_35c" },
    { "1_36c" },
    { "1_37c" },
    { "1_38c" },
    { "1_39c" },
    { "1_40c" },
    { "1_41c" },
    { "1_42c" },
    { "1_43c" },
    { "1_44c" },
    { "1_45c" },
    { "1_46c" },
    { "1_47c" },
    { "1_48c" },
    { "1_49c" },
    { "1_50c" },
    { "1_51c" },
    { "1_52c" },
    { "1_53c" },
    { "1_54c" },
    { "1_55c" },
    { "1_56c" },
    { "1_57c" },
    { "1_58c" },
    { "1_59c" },
};

/* 0x02126280 */
static MovieFrame sMovie2Frames[60] = {
    { "2_0c", "2p", "2s" },
    { "2_1c" },
    { "2_2c" },
    { "2_3c" },
    { "2_4c" },
    { "2_5c" },
    { "2_6c" },
    { "2_7c" },
    { "2_8c" },
    { "2_9c" },
    { "2_10c" },
    { "2_11c" },
    { "2_12c" },
    { "2_13c" },
    { "2_14c" },
    { "2_15c" },
    { "2_16c" },
    { "2_17c" },
    { "2_18c" },
    { "2_19c" },
    { "2_20c" },
    { "2_21c" },
    { "2_22c" },
    { "2_23c" },
    { "2_24c" },
    { "2_25c" },
    { "2_26c" },
    { "2_27c" },
    { "2_28c" },
    { "2_29c" },
    { "2_30c" },
    { "2_31c" },
    { "2_32c" },
    { "2_33c" },
    { "2_34c" },
    { "2_35c" },
    { "2_36c" },
    { "2_37c" },
    { "2_38c" },
    { "2_39c" },
    { "2_40c" },
    { "2_41c" },
    { "2_42c" },
    { "2_43c" },
    { "2_44c" },
    { "2_45c" },
    { "2_46c" },
    { "2_47c" },
    { "2_48c" },
    { "2_49c" },
    { "2_50c" },
    { "2_51c" },
    { "2_52c" },
    { "2_53c" },
    { "2_54c" },
    { "2_55c" },
    { "2_56c" },
    { "2_57c" },
    { "2_58c" },
    { "2_59c" },
};

/* 0x02126820 */
static MovieFrame sMovie3Frames[90] = {
    { "3_0c", "3p", "3s" },
    { "3_1c" },
    { "3_2c" },
    { "3_3c" },
    { "3_4c" },
    { "3_5c" },
    { "3_6c" },
    { "3_7c" },
    { "3_8c" },
    { "3_9c" },
    { "3_10c" },
    { "3_11c" },
    { "3_12c" },
    { "3_13c" },
    { "3_14c" },
    { "3_15c" },
    { "3_16c" },
    { "3_17c" },
    { "3_18c" },
    { "3_19c" },
    { "3_20c" },
    { "3_21c" },
    { "3_22c" },
    { "3_23c" },
    { "3_24c" },
    { "3_25c" },
    { "3_26c" },
    { "3_27c" },
    { "3_28c" },
    { "3_29c" },
    { "3_30c" },
    { "3_31c" },
    { "3_32c" },
    { "3_33c" },
    { "3_34c" },
    { "3_35c" },
    { "3_36c" },
    { "3_37c" },
    { "3_38c" },
    { "3_39c" },
    { "3_40c" },
    { "3_41c" },
    { "3_42c" },
    { "3_43c" },
    { "3_44c" },
    { "3_45c" },
    { "3_46c" },
    { "3_47c" },
    { "3_48c" },
    { "3_49c" },
    { "3_50c" },
    { "3_51c" },
    { "3_52c" },
    { "3_53c" },
    { "3_54c" },
    { "3_55c" },
    { "3_56c" },
    { "3_57c" },
    { "3_58c" },
    { "3_59c" },
    { "3_60c" },
    { "3_61c" },
    { "3_62c" },
    { "3_63c" },
    { "3_64c" },
    { "3_65c" },
    { "3_66c" },
    { "3_67c" },
    { "3_68c" },
    { "3_69c" },
    { "3_70c" },
    { "3_71c" },
    { "3_72c" },
    { "3_73c" },
    { "3_74c" },
    { "3_75c" },
    { "3_76c" },
    { "3_77c" },
    { "3_78c" },
    { "3_79c" },
    { "3_80c" },
    { "3_81c" },
    { "3_82c" },
    { "3_83c" },
    { "3_84c" },
    { "3_85c" },
    { "3_86c" },
    { "3_87c" },
    { "3_88c" },
    { "3_89c" },
};

/* 0x02125FB0 */
static MovieFrame sMovie4Frames[60] = {
    { "4_0c", "4p", "4s" },
    { "4_1c" },
    { "4_2c" },
    { "4_3c" },
    { "4_4c" },
    { "4_5c" },
    { "4_6c" },
    { "4_7c" },
    { "4_8c" },
    { "4_9c" },
    { "4_10c" },
    { "4_11c" },
    { "4_12c" },
    { "4_13c" },
    { "4_14c" },
    { "4_15c" },
    { "4_16c" },
    { "4_17c" },
    { "4_18c" },
    { "4_19c" },
    { "4_20c" },
    { "4_21c" },
    { "4_22c" },
    { "4_23c" },
    { "4_24c" },
    { "4_25c" },
    { "4_26c" },
    { "4_27c" },
    { "4_28c" },
    { "4_29c" },
    { "4_30c" },
    { "4_31c" },
    { "4_32c" },
    { "4_33c" },
    { "4_34c" },
    { "4_35c" },
    { "4_36c" },
    { "4_37c" },
    { "4_38c" },
    { "4_39c" },
    { "4_40c" },
    { "4_41c" },
    { "4_42c" },
    { "4_43c" },
    { "4_44c" },
    { "4_45c" },
    { "4_46c" },
    { "4_47c" },
    { "4_48c" },
    { "4_49c" },
    { "4_50c" },
    { "4_51c" },
    { "4_52c" },
    { "4_53c" },
    { "4_54c" },
    { "4_55c" },
    { "4_56c" },
    { "4_57c" },
    { "4_58c" },
    { "4_59c" },
};

/* 0x02125CC0 frames per movie */
static u16 sMovieFrameCounts[5] = { 60, 60, 60, 90, 60 };
/* 0x02125CCC */
static MovieFrame *sMovies[5] = { sMovie0Frames, sMovie1Frames, sMovie2Frames, sMovie3Frames, sMovie4Frames };

/* The ten variables of the file. The compiler (flag -ipa file) reaches them from the start of the .bss and sorts them, the tables and
 * the name strings by size in one run: the ROM's order needs eight variables of 4 bytes, one struct of 0x18 and the FSFile. Two of the
 * eight, 0x02180F88 and 0x02180F8C, are never used. */
/* 0x02180FBC reads one packed frame after the other */
FSFile gMovieFile = { 0 };
/* 0x02180F90 the tile map, 32 x 32 tiles, in gMovieBuffer */
u16 *gMovieScreen = 0;
/* 0x02180F98 as the next two: not used. Movie_Load sets them to 0, nothing reads them */
s32 gUnusedMovieWord1 = 0;
/* 0x02180F84 */
s32 gUnusedMovieWord2 = 0;
/* 0x02180F94 */
s32 gUnusedMovieWord3 = 0;
/* 0x02180FA4 */
MovieFiles gMovieGraphics = { 0 };

/* 0x02074720 starts to read a whole file to dst; Movie_Task waits for its end and closes it. 0 = the length is not what was asked
 * for; a file that can not be opened gives 1 too */
s32 Movie_ReadFile(void *dst, const char *path)
{
    static s32 sUnusedMovieWord4;   /* 0x02180F88: never used; that it belongs to this function is a guess */

    FS_InitFile(&gMovieFile);
    if (FS_OpenFile(&gMovieFile, path) != 0) {
        s32 size = gMovieFile.bottom - gMovieFile.top;

        if (size != FS_ReadFileAsync(&gMovieFile, dst, size)) {
            return 0;
        }
    }
    return 1;
}

/* 0x02180FA0 BUFFER_SIZE bytes: unpacked frame, packed frame, tile map */
u8 *gMovieBuffer = 0;

/* 0x02074784 clears the pointer to the buffer, only the first time */
void Movie_InitBuffer(void)
{
    static s32 sUnusedMovieWord5;   /* 0x02180F8C: never used; that it belongs to this function is a guess */

    if (Module_IsReady(MODULE_MOVIE_BUFFER) == 0) {
        Module_SetReady(MODULE_MOVIE_BUFFER);
        gMovieBuffer = 0;
    }
}

/* 0x02180F9C the running movie, 0 = none */
MovieTask *gMovieTask = 0;

/* 0x020747B4 plays the frames first to last of a movie (0 to 4), rounds times or ANIM_FOREVER */
void Movie_Play(s16 movie, u16 first, u16 last, s32 rounds)
{
    Screen_SetMode(3);
    Movie_StartTask(movie, first, last, rounds);
    Movie_Load((u16)movie);
}

/* 0x020747F4 starts the movie task, unless one runs */
void Movie_StartTask(s16 movie, u16 first, u16 last, s32 rounds)
{
    MovieTask *task;

    if (gMovieTask != 0) {
        return;
    }
    Movie_InitBuffer();
    Movie_InitTask();
    task = Task_Create(Movie_Task, 0x124);
    gMovieTask = task;
    task->state = MOVIE_START;
    task->movieNumber = movie;
    task->firstFrame = first;
    task->lastFrame = last;
    task->frame = first;
    task->frameCount = 0;
    task->rounds = rounds;
    task->roundsDone = 0;
    task->frames = 0;
    task->spareBuffer = 0;
    task->nextFirst = 0;
    task->nextLast = 0;
    task->nextRounds = 0;
    task->hasNext = 0;
    task->afterRoundFirst = 0;
    task->afterRoundLast = 0;
    task->afterRoundRounds = 0;
    task->hasAfterRound = 0;
    task->afterEndFirst = 0;
    task->afterEndLast = 0;
    task->afterEndRounds = 0;
    task->hasAfterEnd = 0;
    task->switchMovie = 0;
    task->switchFirst = 0;
    task->switchLast = 0;
    task->switchRounds = 0;
    task->hasSwitch = 0;
    task->stop = 0;
    task->roundDone = 0;
    task->onEnd = Movie_OnEnd;
}

/* 0x020748C8 the movie ends when its next frame would be read */
void Movie_Stop(void)
{
    MovieTask *task = gMovieTask;

    if (task != 0) {
        task->stop = 1;
    }
}

/* 0x020748E4 takes the buffer and loads palette, tile map and the first picture of a movie. The picture is unpacked at once, without
 * a look whether it is read completely. */
void Movie_Load(s32 movie)
{
    char path[0x40];
    MovieFrame *frames;
    u8 *oldBuffer;
    u8 *buffer;
    MovieTask *task;
    u16 *src;
    s32 srcTile;
    s32 column;
    s32 row;

    task = gMovieTask;
    frames = sMovies[movie];
    task->frames = frames;
    task->frameCount = sMovieFrameCounts[movie];
    oldBuffer = gMovieBuffer;
    if (oldBuffer != 0) {
        HeapFree(oldBuffer);
        gMovieBuffer = 0;
    }
    buffer = NNS_FndAllocFromExpHeapEx(gHeap, BUFFER_SIZE, 4);
    if (buffer != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        u32 peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    gMovieBuffer = buffer;
    task->spareBuffer = buffer + BUFFER_SPARE;
    gMovieGraphics.palette = 0;
    gMovieGraphics.charData = 0;
    gMovieGraphics.screenData = 0;
    gUnusedMovieWord3 = 0;
    gUnusedMovieWord2 = 0;
    gUnusedMovieWord1 = 0;
    String_Join(path, "/dat/movie/", frames->palette);
    gMovieGraphics.paletteFile = File_LoadPalette(&gMovieGraphics.palette, path);
    String_Join(path, "/dat/movie/", frames->chars);
    Movie_ReadFile(gMovieBuffer + BUFFER_PACKED, path);
    MI_UncompressRL16(gMovieBuffer + BUFFER_PACKED, gMovieBuffer);
    gMovieGraphics.charFile = (CharacterData *)gMovieBuffer;
    NNS_G2dGetUnpackedCharacterData(gMovieBuffer, &gMovieGraphics.charData);
    String_Join(path, "/dat/movie/", frames->screen);
    gMovieGraphics.screenFile = File_LoadScreen(&gMovieGraphics.screenData, path);
    gMovieScreen = (u16 *)(gMovieBuffer + BUFFER_SCREEN);
    MIi_CpuClear16(0x3ff, gMovieScreen, 0x800);
    src = gMovieGraphics.screenData->data;
    srcTile = 0;
    for (row = 0; row < SCREEN_TILES_Y; row++) {
        for (column = 0; column < SCREEN_TILES_X; column++) {
            gMovieScreen[row * SCREEN_TILES_X + column] = src[srcTile];
            srcTile++;
        }
    }
    *(u32 *)REG_BG2OFS_ADDR = 0;
    *(u32 *)REG_BG3OFS_ADDR = 0;
    *(u32 *)REG_BG1OFS_ADDR = 0;
    *(u32 *)REG_BG0OFS_ADDR = 0;
}

/* 0x02074B08 copies the loaded picture, palette and tile map to background 0 of the main screen */
void Movie_ShowFirstFrame(void)
{
    ScreenCopy copy;

    if (gMovieGraphics.charData != 0) {
        Background_LoadChars(LAYER_MAIN_BG0, gMovieGraphics.charData, 0, gMovieGraphics.charData->size);
    }
    if (gMovieGraphics.palette != 0) {
        Background_LoadPalette(LAYER_MAIN_BG0, gMovieGraphics.palette);
    }
    if (gMovieGraphics.screenData != 0) {
        copy.bg = 0;
        copy.firstTile = 0;
        copy.palette = 0;
        copy.x = 0;
        copy.y = 0;
        copy.srcX = 0;
        copy.srcY = 0;
        copy.width = 32;
        copy.height = 32;
        copy.src = gMovieScreen;
        copy.srcWidth = 32;
        copy.srcHeight = 32;
        Background_CopyScreenMain(&copy);
    }
}

/* 0x02074BAC end function of the movie task: frees the buffer and the files and clears the screen */
void Movie_OnEnd(void)
{
    void *block;

    gMovieTask = 0;
    block = gMovieBuffer;
    HeapFree(block);
    gMovieBuffer = 0;
    block = gMovieGraphics.paletteFile;
    if (block != 0) {
        HeapFree(block);
        gMovieGraphics.paletteFile = 0;
    }
    block = gMovieGraphics.screenFile;
    if (block != 0) {
        HeapFree(block);
        gMovieGraphics.screenFile = 0;
    }
    Movie_ClearScreen();
}

/* 0x02074C5C clears the memory of the main screen (backgrounds, sprites, OAM) and takes its video banks away */
void Movie_ClearScreen(void)
{
    MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
}

/* 0x02074CA4 clears the pointer to the task, only the first time */
void Movie_InitTask(void)
{
    if (Module_IsReady(MODULE_MOVIE_TASK) == 0) {
        Module_SetReady(MODULE_MOVIE_TASK);
        gMovieTask = 0;
    }
}

/* 0x02074CD4 the running movie goes on with this range after the frame that is being read */
void Movie_SetNextRange(u16 first, u16 last, s16 rounds)
{
    MovieTask *task = gMovieTask;

    if (task != 0) {
        task->nextFirst = first;
        task->nextLast = last;
        task->nextRounds = rounds;
        task->hasNext = 1;
    }
}

/* 0x02074D00 starts the range of Movie_SetNextRange */
void Movie_StartNextRange(u16 first, u16 last, s16 rounds)
{
    MovieTask *task = gMovieTask;

    if (task != 0) {
        task->firstFrame = first;
        task->lastFrame = last;
        task->frame = first;
        task->rounds = rounds;
        task->roundsDone = 0;
        task->stop = 0;
    }
}

/* 0x02074D34 the running movie goes on with this range when the present round is over */
void Movie_SetRangeAfterRound(u16 first, u16 last, s16 rounds)
{
    MovieTask *task = gMovieTask;

    if (task != 0) {
        task->afterRoundFirst = first;
        task->afterRoundLast = last;
        task->afterRoundRounds = rounds;
        task->hasAfterRound = 1;
    }
}

/* 0x02074D60 starts the range of Movie_SetRangeAfterRound */
void Movie_StartRangeAfterRound(u16 first, u16 last, s16 rounds)
{
    MovieTask *task = gMovieTask;

    if (task != 0) {
        task->firstFrame = first;
        task->lastFrame = last;
        task->frame = first;
        task->rounds = rounds;
        task->roundsDone = 0;
        task->stop = 0;
    }
}

/* 0x02074D94 starts the range that follows the last round. Nothing in the ROM fills that range. */
void Movie_StartRangeAfterEnd(u16 first, u16 last, s16 rounds)
{
    MovieTask *task = gMovieTask;

    if (task != 0) {
        task->firstFrame = first;
        task->lastFrame = last;
        task->frame = first;
        task->rounds = rounds;
        task->roundsDone = 0;
        task->stop = 0;
    }
}

/* 0x02074DC8 goes on with another movie. unusedFirst, unusedLast: the frames, as in the ranges; they are ignored. Nothing in
 * the ROM asks for a switch. */
void Movie_Switch(u16 movie, s32 unusedFirst, s32 unusedLast, s16 rounds)
{
    void *file;
    MovieTask *task = gMovieTask;

    task->state = MOVIE_START;
    task->frame = 0;
    task->frameCount = 30;      /* Movie_Load sets it again */
    task->rounds = rounds;
    file = gMovieGraphics.paletteFile;
    if (file != 0) {
        HeapFree(file);
        gMovieGraphics.paletteFile = 0;
    }
    file = gMovieGraphics.screenFile;
    if (file != 0) {
        HeapFree(file);
        gMovieGraphics.screenFile = 0;
    }
    Movie_Load(movie);
}

/* 0x02074E6C the task: reads, unpacks and shows one frame after the other and chooses what follows. After the last round it calls
 * Movie_Stop but stays in MOVIE_SHOW, so it does not end; every caller plays for ever, so that never happens. */
void Movie_Task(void)
{
    MovieTask *task = Task_GetCurrent();
    char path[0x20];
    CharacterData *chars;

    switch (task->state) {
    case MOVIE_START:
        Movie_ShowFirstFrame();
        task->state = MOVIE_READ;
        return;
    case MOVIE_READ:
        task->roundDone = 0;
        if (task->stop != 0) {
            Task_End(task);
            return;
        }
        task->packedFrame = gMovieBuffer + BUFFER_PACKED;
        String_Join(path, "/dat/movie/", task->frames[task->frame].chars);
        Movie_ReadFile(task->packedFrame, path);
        task->state++;
        return;
    case MOVIE_SET_TARGET:
        task->unpackedFrame = gMovieBuffer;
        task->state++;
        return;
    case MOVIE_UNPACK:
        if (IsBusy(gMovieFile.stat)) {
            return;
        }
        FS_CloseFile(&gMovieFile);
        MI_UncompressRL16(task->packedFrame, task->unpackedFrame);
        gMovieGraphics.charFile = (CharacterData *)task->unpackedFrame;
        task->state++;
        return;
    case MOVIE_SHOW:
        NNS_G2dGetUnpackedCharacterData(gMovieGraphics.charFile, &gMovieGraphics.charData);
        chars = gMovieGraphics.charData;
        if (chars != 0) {
            Background_LoadChars(LAYER_MAIN_BG0, chars, 0, chars->size);
        }
        task->frame++;
        if (task->hasNext != 0) {
            task->hasNext = 0;
            Movie_StartNextRange(task->nextFirst, task->nextLast, task->nextRounds);
        }
        if (task->hasSwitch != 0) {
            task->hasSwitch = 0;
            Movie_Switch(task->switchMovie, task->switchFirst, task->switchLast, task->switchRounds);
            return;
        }
        if (task->frame > task->lastFrame || task->frame >= task->frameCount) {
            if (task->rounds != ANIM_FOREVER) {
                task->roundsDone++;
                if (task->roundsDone >= task->rounds) {
                    if (task->hasAfterEnd != 0) {
                        task->hasAfterEnd = 0;
                        Movie_StartRangeAfterEnd(task->afterEndFirst, task->afterEndLast, task->afterEndRounds);
                    } else {
                        Movie_Stop();
                        return;
                    }
                }
            }
            if (task->hasAfterRound != 0) {
                task->hasAfterRound = 0;
                Movie_StartRangeAfterRound(task->afterRoundFirst, task->afterRoundLast, task->afterRoundRounds);
            }
            task->frame = task->firstFrame;
            task->roundDone = 1;
        }
        task->state = MOVIE_READ;
        break;
    }
}

/* 0x02075108 1 = the last frame of a round was just shown, or no movie runs */
s32 Movie_IsRoundDone(void)
{
    MovieTask *task = gMovieTask;

    return task != 0 ? task->roundDone : 1;
}
