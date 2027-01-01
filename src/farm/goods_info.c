/* ov06 0x02290034-0x02290DCC, 13 functions. Table at 0x02297E6C, variable at 0x02298B44.
 * GoodsInfo_: the panel about farm goods on the main screen: at the left the farm (name, members, space, terrain), at the right one kind
 * of goods (pictures, name, rank, size, effect), at the bottom what it does. FarmGoodsScreen_ (farm_goods_screen.c) uses it with a farm,
 * TrainingFarms_ (training_farms.c) without one. */
#include "types.h"
#include "shared/background_files.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* places of sGoodsInfoBoxes */
enum {
    BOX_LABELS = 0,                     /* the first of the four labels */
    BOX_SPACE = 1,
    BOX_MEMBERS = 2,
    BOX_FARM_NAME = 3
};

enum {
    /* system texts */
    TEXT_RANK = 0x101,
    TEXT_SIZE = 0x102,
    TEXT_EFFECT = 0x103,
    TEXT_MAX_POINTS = 0x104,
    TEXT_VALUE_UP = 0x10c,              /* insert 0 = word of the effect, insert 1 = by how much */
    TEXT_RESIST_UP = 0x10d,
    TEXT_EXP_UP = 0x10e,
    TEXT_FOOD_UP = 0x10f,
    TEXT_ALL_TYPES = 0x134,             /* the word of EFFECT_RESIST_ALL, */
    TEXT_ALL_TYPES_AGAIN = 0x142,       /* for which this one with the same words is taken */

    GRAPHIC_PANEL = 0x97,
    IMAGE_TRANSLUCENT = 0x1e4,

    NO_GOODS = -1,
    NO_PICTURE = -1,
    TASK_PRIORITY = 0x110
};

/* ---- types ---- */

/* The task */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 backgroundPalette;              /* 0x1c */
    s32 spritePalette;                  /* 0x20: this one for the frame, the next for the pen, the next for the translucent sprite */
    s32 characterPalette;               /* 0x24: this one for the terrain, + 2 and + 3 for the characters */
    s32 unused28;                       /* 0x28: only set to 0 */
    SaveFarm *farm;                     /* 0x2c: 0 = no part about the farm */
    u8 textLayer;                       /* 0x30 */
    s8 frameLayer;
    u8 pad32[2];
    BgGraphics background;              /* 0x34 */
    s32 terrainSprite;                  /* 0x4c: picture of the terrain */
    s32 shownKind;                      /* 0x50: goods whose pictures are there, NO_GOODS */
    s32 characters[2];                  /* 0x54: goods have one or two pictures */
    s32 trainingPenSprite;              /* 0x5c: IMAGE_TRAINING_PEN */
    s32 penSprite;                      /* 0x60: the Training Pen that comes with the goods */
    s32 translucentSprite;              /* 0x64: over the whole panel */
} GoodsInfoTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

GoodsInfoTask *GoodsInfo_GetTask(void);
void GoodsInfo_Init(GoodsInfoTask *task);
void GoodsInfo_End(void);
void GoodsInfo_DrawFarm(GoodsInfoTask *task);
void GoodsInfo_ShowPictures(GoodsInfoTask *task, s32 kind);
void GoodsInfo_HidePictures(GoodsInfoTask *task);
void GoodsInfo_DrawGoods(GoodsInfoTask *task, s32 kind);

/* ---- table and variable ---- */

/* 0x02297E6C. The four bytes behind it, the last of the file's .rodata, are the start value of noText in GoodsInfo_DrawGoods */
const Box8 sGoodsInfoBoxes[4] = { { 19, 6, 8, 2 }, { 3, 17, 5, 2 }, { 4, 13, 3, 2 }, { 1, 1, 9, 2 } };
/* 0x02298B44 0 = no panel */
s32 sGoodsInfoTaskId;

/* ---- functions ---- */

/* 0x02290034 the task, 0 if there is none */
GoodsInfoTask *GoodsInfo_GetTask(void)
{
    if (sGoodsInfoTaskId != 0) {
        return Task_GetById(sGoodsInfoTaskId);
    }
    return 0;
}

/* 0x02290058 opens the panel, still without goods. farm: SaveFarm or 0; the others are the first palettes */
void GoodsInfo_Open(void *farm, s32 backgroundPalette, s32 spritePalette, s32 characterPalette)
{
    GoodsInfoTask *task = Task_Create(GoodsInfo_Task, TASK_PRIORITY);

    task->onEnd = GoodsInfo_End;
    task->farm = farm;
    task->backgroundPalette = backgroundPalette;
    task->spritePalette = spritePalette;
    task->characterPalette = characterPalette;
    task->terrainSprite = -1;
    Window_GetLayersMain(&task->textLayer, &task->frameLayer);
    task->shownKind = NO_GOODS;
    task->characters[1] = -1;
    task->characters[0] = -1;
    task->penSprite = -1;
    task->trainingPenSprite = -1;
    task->translucentSprite = -1;
    GoodsInfo_Init(task);
    sGoodsInfoTaskId = Task_GetId(task);
}

/* 0x022900EC closes the panel */
void GoodsInfo_Close(void)
{
    if (sGoodsInfoTaskId != 0) {
        Task_EndById(sGoodsInfoTaskId);
    }
}

/* 0x0229010C 1 when the panel is gone */
s32 GoodsInfo_IsClosed(void)
{
    return sGoodsInfoTaskId == 0;
}

/* 0x02290128 draws the part about the farm again, after goods were set or removed */
void GoodsInfo_UpdateFarm(void)
{
    GoodsInfo_DrawFarm(GoodsInfo_GetTask());
}

/* 0x02290138 shows goods. kind: row of the table of goods, NO_GOODS = none; the events FARM_EVENT_... count as none */
void GoodsInfo_Show(s32 kind)
{
    GoodsInfoTask *task = GoodsInfo_GetTask();

    if (kind >= FARM_EVENT_DIGIMON_BOND) {
        kind = NO_GOODS;
    }
    GoodsInfo_DrawGoods(task, kind);
}

/* 0x02290158 background, farm and the translucent sprite */
void GoodsInfo_Init(GoodsInfoTask *task)
{
    task->unused28 = 0;
    Character_StartSizedMain(0x100);
    Background_LoadPartMain(&task->background, GRAPHIC_PANEL, task->frameLayer, task->backgroundPalette, 0, 0, 32, 0,
                            SCREEN_TILES_X, SCREEN_TILES_Y, 64, 48);
    GoodsInfo_DrawFarm(task);
    task->translucentSprite = Sprite_CreateMain(IMAGE_TRANSLUCENT, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, task->spritePalette + 2, 0);
    Sprite_SetPriorityMain(task->translucentSprite, 1);
    Sprite_SetTranslucentMain(task->translucentSprite);
    Blend_SetLevelMain(0, 30);
}

/* 0x0229021C runs when the task ends */
void GoodsInfo_End(void)
{
    GoodsInfoTask *task = Task_GetCurrent();

    if (task->translucentSprite >= 0) {
        Sprite_DeleteMain(task->translucentSprite);
        task->translucentSprite = -1;
    }
    GoodsInfo_HidePictures(task);
    if (task->terrainSprite >= 0) {
        Sprite_DeleteMain(task->terrainSprite);
        task->terrainSprite = -1;
    }
    Background_Free(&task->background);
    Background_FillMain(task->textLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillMain((u8)task->frameLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Character_StopMain();
    sGoodsInfoTaskId = 0;
}

/* 0x022902C0 the panel has nothing to do by itself */
void GoodsInfo_Task(void)
{
    GoodsInfo_GetTask();
}

/* 0x022902CC name of the farm, its members and space ("n/n"), picture of its terrain, and the four labels for the goods */
void GoodsInfo_DrawFarm(GoodsInfoTask *task)
{
    s32 tile;                           /* every text gives the tile for the next one */
    u16 members[8];
    u16 space[8];
    u16 *end;
    Box8 firstLabel;
    Box8 box;

    tile = 0;
    if (task->farm != 0) {
        s32 now;
        s32 most;

        if (task->terrainSprite >= 0) {
            Sprite_DeleteMain(task->terrainSprite);
            task->terrainSprite = -1;
        }
        tile = Text_DrawInBox(Farm_GetName(task->farm), DRAW_CENTERED, sGoodsInfoBoxes[BOX_FARM_NAME], 0);

        now = Farm_CountMembers(task->farm);
        most = Farm_GetMaxMembers(task->farm);
        end = Text_FromNumber(now, 1, members, 0);
        *end++ = LETTER_SLASH;
        end = Text_FromNumber(most, 1, end, 0);
        *end = LETTER_END;
        tile = Text_DrawInBox(members, DRAW_FIXED_WIDTH, sGoodsInfoBoxes[BOX_MEMBERS], tile);

        now = Farm_GetUsedSpace(task->farm, gSaveData.farmGoods);
        most = Farm_GetMaxSpace(task->farm);
        end = Text_FromNumber(now, 2, space, 0);
        *end++ = LETTER_SLASH;
        end = Text_FromNumber(most, 2, end, 0);
        *end = LETTER_END;
        tile = Text_DrawInBox(space, DRAW_FIXED_WIDTH, sGoodsInfoBoxes[BOX_SPACE], tile);

        task->terrainSprite = Sprite_CreateMain(Terrain_GetPicture(Farm_GetTerrain(task->farm)), 12, 28, task->characterPalette, 0);
        Sprite_SetOrderMain(task->terrainSprite, 1);
        Sprite_SetPriorityMain(task->terrainSprite, 1);
    } else {
        Background_FillMain((u8)task->frameLayer, 0, 0, 11, 20, 0);
    }

    firstLabel = sGoodsInfoBoxes[BOX_LABELS];
    box = firstLabel;
    tile = Text_DrawInBox(Text_GetSystemText(TEXT_RANK), DRAW_NORMAL, firstLabel, tile);
    box.y += box.h;
    tile = Text_DrawInBox(Text_GetSystemText(TEXT_SIZE), DRAW_NORMAL, box, tile);
    box.y += box.h;
    tile = Text_DrawInBox(Text_GetSystemText(TEXT_EFFECT), DRAW_NORMAL, box, tile);
    box.y += box.h;
    box.y += box.h;
    Text_DrawInBox(Text_GetSystemText(TEXT_MAX_POINTS), DRAW_NORMAL, box, tile);
}

/* 0x02290660 the goods as they stand on the farm, and the Training Pen that they bring */
void GoodsInfo_ShowPictures(GoodsInfoTask *task, s32 kind)
{
    s16 *pictures;
    s16 pos[2];
    s32 training;
    s32 image;

    if (task->shownKind == kind) {
        return;
    }
    GoodsInfo_HidePictures(task);
    if (kind < 0) {
        return;
    }
    pictures = Goods_GetPictures(kind);
    Goods_GetPicturePos(kind, pos);
    if (pictures[0] != NO_PICTURE) {
        task->characters[0] = Character_CreateMain((u16)pictures[0], pos[0] + 120, pos[1] + 140, task->characterPalette + 2);
        Character_SetMapPriorityMain(task->characters[0], 0);
        Character_SetOrderMain(task->characters[0], 64);
    }
    if (pictures[1] != NO_PICTURE) {
        task->characters[1] = Character_CreateMain((u16)pictures[1], pos[0] + 120, pos[1] + 140, task->characterPalette + 3);
        Character_SetMapPriorityMain(task->characters[1], 0);
        Character_SetOrderMain(task->characters[1], 60);
    }
    training = Goods_GetTraining(kind);
    if ((training != NO_TRAINING) & (training != -1)) {     /* a single &: the ROM works out both tests first */
        image = Training_GetPicture(training);
        task->trainingPenSprite = Sprite_CreateMain(IMAGE_TRAINING_PEN, 128, 104, task->spritePalette, 0);
        Sprite_SetPriorityMain(task->trainingPenSprite, 0);
        Sprite_SetOrderMain(task->trainingPenSprite, 1);
        task->penSprite = Sprite_CreateMain(image, 224, 154, task->spritePalette + 1, 0);
        Sprite_SetPriorityMain(task->penSprite, 0);
        Sprite_SetOrderMain(task->penSprite, 0);
    }
    task->shownKind = kind;
}

/* 0x02290834 takes these pictures away */
void GoodsInfo_HidePictures(GoodsInfoTask *task)
{
    if (task->shownKind == NO_GOODS) {
        return;
    }
    if (task->characters[0] != -1) {
        Character_RemoveMain(task->characters[0]);
        task->characters[0] = -1;
    }
    if (task->characters[1] != -1) {
        Character_RemoveMain(task->characters[1]);
        task->characters[1] = -1;
    }
    if (task->trainingPenSprite != -1) {
        Sprite_DeleteMain(task->trainingPenSprite);
        task->trainingPenSprite = -1;
    }
    if (task->penSprite != -1) {
        Sprite_DeleteMain(task->penSprite);
        task->penSprite = -1;
    }
    task->shownKind = NO_GOODS;
}

/* 0x022908C4 pictures and texts of the goods; NO_GOODS writes empty texts over the old ones */
void GoodsInfo_DrawGoods(GoodsInfoTask *task, s32 kind)
{
    Box8 box;
    Box8 boxCopy;
    u16 noText[2] = { LETTER_SPACE, LETTER_END };
    u16 *size;
    u16 *points;
    u16 *sizeEnd;
    u16 *changeEnd;
    FarmEffect *effect;
    s32 sentence;
    u16 *change;
    u16 *text;
    s32 word;
    s32 tileAfterPoints;
    s32 tileAfterEffect;
    u16 *pointsEnd;
    s32 tileAfterSize;
    s32 tileAfterRank;
    s32 tileAfterName;
    u16 *rank;
    s16 value;                          /* highest points, later what a success brings */
    u16 group;

    GoodsInfo_ShowPictures(task, kind);
    box.x = 19;
    box.y = 2;
    box.w = 8;
    box.h = 2;
    boxCopy = box;
    if (kind < 0) {
        text = noText;
    } else {
        text = Goods_GetName((u16)Goods_GetNameNumber(kind));
    }
    tileAfterName = Text_DrawInBox(text, DRAW_NORMAL, boxCopy, 128);

    rank = Video_AllocForFrame(4 * sizeof(u16));
    if (kind < 0) {
        rank[0] = LETTER_SPACE;
    } else {
        switch (Goods_GetRank(kind)) {
        case 0:
            rank[0] = LETTER_A + 'S' - 'A';
            break;
        case 1:
            rank[0] = LETTER_A;
            break;
        case 2:
            rank[0] = LETTER_A + 'B' - 'A';
            break;
        case 3:
            rank[0] = LETTER_A + 'C' - 'A';
            break;
        case 4:
            rank[0] = LETTER_A + 'D' - 'A';
            break;
        default:
            rank[0] = LETTER_X;
            break;
        }
    }
    rank[1] = LETTER_END;
    box.x = 28;
    box.y = 6;
    box.w = 2;
    box.h = 2;
    tileAfterRank = Text_DrawInBox(rank, DRAW_FIXED_WIDTH | DRAW_RIGHT, box, tileAfterName);

    size = Video_AllocForFrame(8 * sizeof(u16));
    if (kind < 0) {
        size[0] = LETTER_SPACE;
        sizeEnd = size + 1;
    } else {
        sizeEnd = Text_FromNumberShort(Goods_GetSpace(kind), size, 0);
        sizeEnd[0] = LETTER_A + 'G' - 'A';
        sizeEnd++;
    }
    sizeEnd[0] = LETTER_END;
    box.x = 26;
    box.y = 8;
    box.w = 4;
    box.h = 2;
    tileAfterSize = Text_DrawInBox(size, DRAW_FIXED_WIDTH | DRAW_RIGHT, box, tileAfterRank);

    if (kind < 0) {
        text = noText;
    } else {
        effect = Goods_GetEffect(kind);
        word = (effect->kind & 0xff) + TEXT_EFFECT_WORDS;
        if (word == TEXT_ALL_TYPES) {
            word = TEXT_ALL_TYPES_AGAIN;
        }
        text = Text_GetSystemText((u16)word);
    }
    box.x = 19;
    box.y = 12;
    box.w = 11;
    box.h = 2;
    tileAfterEffect = Text_DrawInBox(text, DRAW_RIGHT, box, tileAfterSize);

    points = Video_AllocForFrame(8 * sizeof(u16));
    pointsEnd = points;
    if (kind < 0) {
        points[0] = LETTER_SPACE;
        pointsEnd++;
    } else {
        effect = Goods_GetEffect(kind);
        group = effect->kind & 0xff00;
        effect = Goods_GetEffect(kind);
        value = effect->max;
        if (group == EFFECT_GROUP_EXP << 8 || group == EFFECT_GROUP_FOOD << 8 || value < 0) {
            points[0] = LETTER_MINUS;
            points[1] = LETTER_MINUS;
            points[2] = LETTER_MINUS;
            points[3] = LETTER_MINUS;
            pointsEnd += 4;
        } else {
            pointsEnd = Text_FromNumberShort(value, points, 0);
        }
    }
    pointsEnd[0] = LETTER_END;
    box.x = 26;
    box.y = 14;
    box.w = 4;
    box.h = 2;
    tileAfterPoints = Text_DrawInBox(points, DRAW_FIXED_WIDTH | DRAW_RIGHT, box, tileAfterEffect);

    box.x = 0;
    box.y = 22;
    box.w = 31;
    box.h = 2;
    if (kind < 0) {
        boxCopy = box;
        Text_DrawInBox(noText, DRAW_RIGHT, boxCopy, tileAfterPoints);
        return;
    }

    change = Video_AllocForFrame(5 * sizeof(u16));
    effect = Goods_GetEffect(kind);
    switch (effect->kind & 0xff00) {
    case EFFECT_GROUP_VALUE << 8:
    default:
        sentence = TEXT_VALUE_UP;
        break;
    case EFFECT_GROUP_RESIST << 8:
        sentence = TEXT_RESIST_UP;
        break;
    case EFFECT_GROUP_EXP << 8:
        sentence = TEXT_EXP_UP;
        break;
    case EFFECT_GROUP_FOOD << 8:
        sentence = TEXT_FOOD_UP;
        break;
    case EFFECT_GROUP_EVENT << 8:
        sentence = 0;
        break;
    }

    effect = Goods_GetEffect(kind);
    word = (effect->kind & 0xff) + TEXT_EFFECT_WORDS;
    text = Text_GetSystemText((u16)word);
    TextInsert_SetText(0, text);
    effect = Goods_GetEffect(kind);
    value = effect->success;
    changeEnd = Text_FromNumberShort(value, change, 0);
    changeEnd[0] = LETTER_END;
    TextInsert_SetText(1, change);
    text = Text_Expand(Text_GetSystemText((u16)sentence));
    boxCopy = box;
    Text_DrawInBox(text, DRAW_RIGHT, boxCopy, tileAfterPoints);
}
