/* ov06 0x02286BD8-0x02288574, 18 functions. Tables at 0x02297EF4-0x02297F18, variable at 0x02298A58.
 * FarmView_: the farm on the main screen while the player walks about on the sub screen: the camera goes from place to place, the gauge
 * fills up, and now and then a member uses goods, finds something or complains. The farm itself is drawn by FarmMap_ (0x0228C7E8), an
 * event is played by FarmEvent_ (0x02288574). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/background_files.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sprites.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* FarmViewTask.state */
enum {
    VIEW_START = 0,
    VIEW_SHOW_FARM = 5,
    VIEW_FADE_IN = 10,
    VIEW_RUNS = 20,
    VIEW_CLOSE = 9000,
    VIEW_WAIT_FOR_MAP = 9010,
    VIEW_OVER = 9999
};

enum {
    TASK_PRIORITY = 0x111,

    PROGRESS_GOAL = 0xf000,             /* SaveData.trainingProgress: then the round is over and the farms can train */
    PROGRESS_BATTLE = 0xf00,            /* a battle counts as much as so many frames */
    GAUGE_STEPS = 8,
    GAUGE_COLOR_LIT = 0x88,             /* colours of the main screen: first of the eight steps */
    GAUGE_COLOR_UNLIT = 0x98,

    GRAPHIC_GAUGE = 0x93,
    GRAPHIC_VIEW = 0x91,
    IMAGE_GAUGE_SIGN = 0xdf,            /* animation 1 when the round is over */

    NO_FARM = -1,

    CANNOT_ACT = DIGIMON_AWAY | DIGIMON_MATCHING_EGG
};

/* FarmView_ChooseAction: what is drawn */
enum {
    DRAWN_SMALL_FIND = 0,
    DRAWN_NICE_FIND = 1,
    DRAWN_TREASURE_FIND = 2,
    DRAWN_DIGIMON_BOND = 3,
    DRAWN_GRATITUDE = 4,
    DRAWN_FOOD_ALARM = 5,
    DRAWN_GOODS = -1
};

/* ---- types ---- */

/* The task */
typedef struct FarmViewTask {
    u8 pad0[0x10];
    void *onEnd;                /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 state;                  /* 0x1c: VIEW_... */
    s32 farm;                   /* 0x20: place of the farm among the farms, NO_FARM */
    s32 closing;                /* 0x24: 1 = FarmView_Close was called */
    s32 memberCount;            /* 0x28: Digimon on all farms */
    BgGraphics background;      /* 0x2c: the gauge */
    s32 gaugeSign;              /* 0x44: sprite */
    s8 graphic;                 /* 0x48 */
    u8 window;                  /* 0x49 */
    u16 unlitColors[GAUGE_STEPS];   /* 0x4a */
    u16 litColors[GAUGE_STEPS];     /* 0x5a */
    u16 gaugeColors[GAUGE_STEPS];   /* 0x6a: what goes to the palette */
    u16 goal;                   /* 0x7a: PROGRESS_GOAL */
    u16 step;                   /* 0x7c: an eighth of it; with every step comes an event */
    u8 pad7e[2];
    s32 membersHidden;          /* 0x80: 1 = an event has taken members and gauge away */
} FarmViewTask;

/* What happens: FarmView_ChooseAction fills it in, FarmView_ApplyEffect gets it by value */
typedef struct FarmChoice {
    s32 digimonId;              /* the member that does it */
    s32 goodsId;                /* what it uses, 0 = none */
    s32 goodsKind;              /* kind of the goods or FARM_EVENT_... */
} FarmChoice;

/* Limits of a draw below 100: up to the first one the first thing, up to the next one the next */
typedef struct ThanksLimits {
    u8 bond;
    u8 gratitude;
} ThanksLimits;

typedef struct FindLimits {
    u8 small;
    u8 nice;
    u8 treasure;
} FindLimits;

/* ---- tables and variable ---- */

/* 0x02297EF4 which event: find, thanks, food alarm; the rest of the hundred is for the goods */
u8 sEventLimits[4] = { 3, 6, 9, 100 };

/* 0x02297EF8 a ThanksLimits for each tamer rank */
u8 sThanksLimits[12] = {
    100, 100,
    80, 100,
    60, 100,
    40, 100,
    20, 100,
    0, 100,
};

/* 0x02297F04 a FindLimits for each tamer rank; two bytes are left over at the end */
u8 sFindLimits[20] = {
    90, 100, 100,
    55, 95, 100,
    30, 90, 100,
    10, 70, 100,
    5, 45, 100,
    0, 10, 100,
};

/* 0x02298A58 the id of the task */
s32 sFarmViewTaskId;

/* ---- functions of this file (the others stand in the shared headers) ---- */

void FarmView_ShowGauge(FarmViewTask *task);
void FarmView_HideGauge(FarmViewTask *task);
void FarmView_Init(FarmViewTask *task, s32 farm);
void FarmView_End(void);
s32 FarmView_ChooseFarm(s32 farm);
void FarmView_LoadGaugeColors(FarmViewTask *task);
s32 FarmView_AddProgress(FarmViewTask *task);
void FarmView_DrawGauge(FarmViewTask *task);
s32 FarmView_FindGoods(s32 farm, s32 goodsId);
void FarmView_RunEvent(FarmViewTask *task);
s32 FarmView_DrawMemberWith(s32 farm, u32 events);
void FarmView_AddMemberEvents(s32 digimonId, u32 events);
s32 FarmView_DrawMember(s32 farm);
s32 FarmView_ChooseAction(FarmViewTask *task, FarmChoice *choice);
void FarmView_ApplyEffect(FarmChoice choice, s32 result);

/* ---- functions ---- */

/* 0x02286BD8 opens the farm view. farm: place among the farms, -1 = one is drawn */
void FarmView_Open(s32 farm)
{
    FarmViewTask *task = Task_Create(FarmView_Task, TASK_PRIORITY);

    task->graphic = -1;
    task->window = NO_WINDOW;
    task->goal = PROGRESS_GOAL;
    /* An eighth of the goal. volatile is an exception for this one place: the ROM reads goal back right after storing it, and no form
     * without volatile does that. The field itself is not volatile: FarmView_Task tests and copies it with a single load. */
    task->step = *(volatile u16 *)&task->goal / GAUGE_STEPS;
    task->membersHidden = 0;
    FarmView_Init(task, farm);
    sFarmViewTaskId = Task_GetId(task);
}

/* 0x02286C44 asks the task to close the view; it fades out first */
void FarmView_Close(void)
{
    if (sFarmViewTaskId != 0) {
        FarmViewTask *task = Task_GetById(sFarmViewTaskId);

        task->closing = 1;
    }
}

/* 0x02286C6C shows the gauge and its sign; the sign stays hidden if no farm has a member */
void FarmView_ShowGauge(FarmViewTask *task)
{
    if (task->farm < 0) {
        return;
    }
    Background_LoadMain(&task->background, GRAPHIC_GAUGE, 1, 11);
    Blend_SetLevelMain(2, 0x23);
    task->gaugeSign = Sprite_CreateMain(IMAGE_GAUGE_SIGN, 0xff, 12, 0, 0);
    Sprite_SetPriorityMain(task->gaugeSign, 1);
    Sprite_SetOrderMain(task->gaugeSign, 0);
    Sprite_SetAnimMain(task->gaugeSign, Flag_Test(FLAG_FARM_ROUND_DONE) != 0, ANIM_FOREVER);
    if (task->memberCount <= 0) {
        Sprite_SetFlagsMain(task->gaugeSign, SPRITE_HIDDEN);
    } else {
        Sprite_ClearFlagsMain(task->gaugeSign, SPRITE_HIDDEN);
    }
}

/* 0x02286D28 takes the gauge and its sign away */
void FarmView_HideGauge(FarmViewTask *task)
{
    if (task->farm < 0) {
        return;
    }
    Background_Free(&task->background);
    Background_FillMain(1, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    if (task->gaugeSign >= 0) {
        Sprite_DeleteMain(task->gaugeSign);
        task->gaugeSign = -1;
    }
}

/* 0x02286D8C prepares the main screen, chooses the farm and counts the members of all farms */
void FarmView_Init(FarmViewTask *task, s32 farm)
{
    s32 i;

    task->state = VIEW_START;
    Screen_ClearMain();
    Screen_SetMode(1);
    for (i = 0; i < 4; i++) {
        Background_SetScrollMain(i, 0, 0);
    }
    Window_SetLayersMain(0, 1);
    task->farm = FarmView_ChooseFarm(farm);
    task->closing = 0;
    task->onEnd = FarmView_End;
    Font_LoadMain(FONT_00, -1, 15);
    Font_LoadMain(FONT_DG, -1, 14);
    task->memberCount = 0;
    for (i = 0; i < SAVE_FARM_COUNT; i++) {
        if (gSaveData.farms[i].id != 0) {
            task->memberCount += Farm_CountMembers(&gSaveData.farms[i]);
        }
    }
}

/* 0x02286E70 runs when the task ends: clears the main screen */
void FarmView_End(void)
{
    s32 i;

    Task_GetCurrent();
    for (i = 0; i < 4; i++) {
        Background_SetScrollMain(i, 0, 0);
    }
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_DG);
    Screen_ClearMain();
    sFarmViewTaskId = 0;
}

/* 0x02286EC4 the view: opens the map of the farm, then counts every frame until an event is due, until the round is over or somebody
 * closes the view */
void FarmView_Task(void)
{
    WindowDesc desc;
    FarmViewTask *task;
    s32 graphicX;

    task = Task_GetCurrent();
    switch (task->state) {
    case VIEW_START:
        task->gaugeSign = -1;
        if (task->farm >= 0) {
            FarmMap_Open(Farm_GetTerrain(Farm_Get(task->farm)), 0, 0);
        }
        FarmView_ShowGauge(task);
        task->graphic = WindowGraphic_LoadTextLayerMain(GRAPHIC_VIEW, -1, 8);

        desc.flags = WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT;
        desc.x = 0;
        desc.y = 0;
        desc.graphic = task->graphic;
        if (task->farm < 0) {
            graphicX = 32;              /* the picture for a player without a farm */
        } else {
            graphicX = 0;
        }
        graphicX = (s16)graphicX;       /* on a line of its own: the ROM shortens it before the next fields are stored */
        desc.graphicX = graphicX;
        desc.graphicY = 0;
        desc.width = SCREEN_TILES_X;
        desc.height = SCREEN_TILES_Y;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.textTiles = 20;
        desc.frameTiles = NO_TILES;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->window = Window_Open(&desc);

        if (task->farm >= 0) {
            Window_DrawTextGraphicPalette(task->window, 21, 21, 9, 2, Farm_GetName(Farm_Get(task->farm)), 0, 0, 3, FONT_00,
                                          DRAW_CENTERED);
        }

        if (gSaveData.trainingProgress > task->goal) {
            gSaveData.trainingProgress = task->goal;
            Sprite_SetAnimMain(task->gaugeSign, 1, ANIM_FOREVER);
        }
        FarmView_LoadGaugeColors(task);
        FarmView_DrawGauge(task);
        reg_GX_DISPCNT &= ~0x1f00;      /* no layer is shown until the farm is there */
        Video_SetLayersMain(0);
        task->state = VIEW_SHOW_FARM;
        return;

    case VIEW_SHOW_FARM:
        if (task->farm >= 0) {
            FarmMap_ShowGoods(((SaveFarm *)Farm_Get(task->farm))->goods, gSaveData.farmGoods);
            FarmMap_ShowMembers(((SaveFarm *)Farm_Get(task->farm))->members, gSaveData.digimon, FARM_MAP_SHUFFLED);
        }
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Video_SetLayersMain(0x1f);      /* the four backgrounds and the sprites */
        task->state = VIEW_FADE_IN;
        return;

    case VIEW_FADE_IN:
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        FarmMap_StartTour();
        Script_Resume();
        task->state = VIEW_RUNS;
        return;

    case VIEW_RUNS:
        if (task->closing == 1) {
            Screen_FadeOut(SCREEN_MAIN, 0, 4);
            task->state = VIEW_CLOSE;
            return;
        }
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        if (Flag_Test(FLAG_FARM_EVENT_RUNS) != 0 || Flag_Test(FLAG_FARM_ROUND_DONE) != 0 || Flag_Test(FLAG_FARM_VIEW_PAUSED) != 0) {
            return;
        }
        if (task->membersHidden == 1) {
            if (task->memberCount > 0 && task->farm >= 0) {
                FarmMap_ShowMembers(((SaveFarm *)Farm_Get(task->farm))->members, gSaveData.digimon, FARM_MAP_SHUFFLED);
                FarmMap_StartTour();
                FarmView_ShowGauge(task);
            }
            task->membersHidden = 0;
        }
        if (task->memberCount <= 0) {
            return;
        }
        if (FarmView_AddProgress(task) == 1) {
            Sprite_SetAnimMain(task->gaugeSign, 1, ANIM_FOREVER);
            Flag_Set(FLAG_FARM_ROUND_DONE);
            return;
        }
        FarmView_RunEvent(task);
        return;

    case VIEW_CLOSE:
        if (Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        if (task->farm >= 0) {
            FarmMap_HideGoods();
            FarmMap_HideMembers();
            FarmMap_Close();
        }
        FarmView_HideGauge(task);
        if (task->window != NO_WINDOW) {
            Window_Close(task->window);
            task->window = NO_WINDOW;
        }
        if (task->graphic >= 0) {
            WindowGraphic_Release(task->graphic);
            task->graphic = -1;
        }
        task->state = VIEW_WAIT_FOR_MAP;
        /* fall through */

    case VIEW_WAIT_FOR_MAP:
        if (FarmMap_IsClosed() == 0) {
            return;
        }
        Task_EndById(sFarmViewTaskId);
        task->state = VIEW_OVER;
        return;
    }
}

/* 0x02287334 which farm is shown: with more than one farm that of a member that is drawn, without members any farm. -1 = there is
 * none. With two or more farms a wanted farm that exists gives -1 and one that does not exist gives itself: as the code is written it
 * looks like a mistake */
s32 FarmView_ChooseFarm(s32 farm)
{
    s32 members[SAVE_FARM_COUNT * FARM_MEMBER_PLACES];
    s32 farmCount;
    s32 i;
    s32 place;
    u16 memberCount;
    s32 digimonId;
    SaveFarm *found;            /* first every farm, then the one of the member */

    farmCount = Farm_Count();
    if (farmCount == 0) {
        return NO_FARM;
    }
    if (farmCount == 1) {
        return 0;
    }
    if (farm >= 0) {
        if (farm < farmCount) {
            farm = NO_FARM;
        }
        return farm;
    }
    for (i = 0; i < SAVE_FARM_COUNT * FARM_MEMBER_PLACES; i++) {
        members[i] = 0;
    }
    memberCount = 0;
    for (i = 0; i < farmCount; i++) {
        found = Farm_Get(i);
        for (place = 0; place < FARM_MEMBER_PLACES; place++) {
            digimonId = found->members[place];
            if (digimonId == 0) {
                break;
            }
            members[memberCount] = digimonId;
            memberCount++;
        }
    }
    if (memberCount != 0) {
        found = Farm_FindByMember(members[Random_Below(memberCount)]);
        for (i = 0; i < farmCount; i++) {
            if (Farm_Get(i) == found) {
                return i;
            }
        }
        return NO_FARM;
    }
    return Random_Below((u16)farmCount);
}

/* 0x02287464 reads the two rows of colours of the gauge out of its picture: lit and unlit */
void FarmView_LoadGaugeColors(FarmViewTask *task)
{
    MIi_CpuCopy16(Palette_GetLoadedMain(GAUGE_COLOR_LIT), task->litColors, sizeof(task->litColors));
    MIi_CpuCopy16(Palette_GetLoadedMain(GAUGE_COLOR_UNLIT), task->unlitColors, sizeof(task->unlitColors));
}

/* 0x02287498 counts SaveData.trainingProgress on: by one, after a battle by PROGRESS_BATTLE, but never past the next step. At every step
 * an event is due. 1 = the goal is reached */
s32 FarmView_AddProgress(FarmViewTask *task)
{
    u32 progress;
    u32 step;
    u32 steps;

    if (gSaveData.trainingProgress > task->goal) {
        return 1;
    }
    if (Flag_Test(FLAG_AFTER_BATTLE) == 0) {
        gSaveData.trainingProgress++;
    } else {
        progress = gSaveData.trainingProgress;
        gSaveData.trainingProgress = progress + PROGRESS_BATTLE;
        step = task->step;
        steps = (progress + PROGRESS_BATTLE) / step;
        if (steps > progress / step) {
            gSaveData.trainingProgress = step * steps;
        }
    }
    Flag_Clear(FLAG_AFTER_BATTLE);
    step = task->step;
    progress = gSaveData.trainingProgress;
    if (progress % step == 0) {
        gSaveData.trainingProgress = step * (progress / step);
        Flag_Set(FLAG_FARM_EVENT_DUE);
    }
    return 0;
}

/* 0x02287574 colours the steps of the gauge that are reached with the lit colours, the rest with the unlit ones */
void FarmView_DrawGauge(FarmViewTask *task)
{
    s32 steps = gSaveData.trainingProgress / task->step;

    if (steps >= GAUGE_STEPS) {
        steps = GAUGE_STEPS;
    } else if (steps <= 0) {
        steps = 0;
    }
    MIi_CpuCopy16(task->unlitColors, task->gaugeColors, sizeof(task->gaugeColors));
    MIi_CpuCopy16(task->litColors, task->gaugeColors, steps * sizeof(u16));
    Palette_LoadMain(GAUGE_COLOR_LIT, GAUGE_STEPS, task->gaugeColors);
}

/* 0x022875DC at which place of the farm the goods stand, -1 = nowhere */
s32 FarmView_FindGoods(s32 farm, s32 goodsId)
{
    SaveFarm *record = Farm_Get(farm);
    s32 i;

    if (goodsId == 0) {
        return -1;
    }
    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        if (goodsId == record->goods[i]) {
            return i;
        }
    }
    return -1;
}

/* 0x02287620 if an event is due, chooses it, applies its effect to the Digimon, keeps it for the report and starts FarmEvent_ to show it */
void FarmView_RunEvent(FarmViewTask *task)
{
    FarmChoice choice;
    s8 reported;
    s32 result;
    void *farm;
    s32 place;
    void *goodsCharacters;

    if (Flag_Test(FLAG_FARM_EVENT_DUE) == 0) {
        return;
    }
    FarmView_DrawGauge(task);
    if (FarmView_ChooseAction(task, &choice) == 1) {
        FarmView_HideGauge(task);
        FarmMap_StopTour();
        FarmMap_HideMembers();
        task->membersHidden = 1;
        Flag_Set(FLAG_FARM_EVENT_RUNS);
        place = FarmView_FindGoods(task->farm, choice.goodsId);
        result = Goods_DrawResult(choice.goodsKind);
        goodsCharacters = FarmMap_LookAtGoods(place);
        reported = result;
        if (Effect_GetGroup(((FarmEffect *)Goods_GetEffect(choice.goodsKind))->kind) == EFFECT_GROUP_EVENT) {
            reported = -1;
        }
        FarmView_ApplyEffect(choice, result);
        FarmActions_Add(task->farm, choice.digimonId, choice.goodsKind, reported);
        farm = Farm_Get(task->farm);
        FarmEvent_Start(farm, choice.goodsKind, result, Digimon_Find(choice.digimonId), goodsCharacters);
    }
    Flag_Clear(FLAG_FARM_EVENT_DUE);
}

/* 0x02287734 draws one of the members that have one of these bits in farmEvents and that have not acted in this round. 0 = none */
s32 FarmView_DrawMemberWith(s32 farm, u32 events)
{
    s32 candidates[FARM_MEMBER_PLACES];
    SaveFarm *record = Farm_Get(farm);
    s32 i;
    s32 memberCount;
    s32 count;

    memberCount = Farm_CountMembers(record);
    for (i = 0, count = 0; i < memberCount; i++) {
        DigimonData *digimon = Digimon_Find(record->members[i]);

        if ((digimon->flags & CANNOT_ACT) == 0 && (digimon->farmEvents & events) != 0
            && (digimon->farmEvents & FARM_TALK_USED) == 0) {
            candidates[count] = record->members[i];
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    return candidates[Random_Below((u16)count)];
}

/* 0x022877DC sets bits in DigimonData.farmEvents */
void FarmView_AddMemberEvents(s32 digimonId, u32 events)
{
    DigimonData *digimon = Digimon_Find(digimonId);

    digimon->farmEvents |= events;
}

/* 0x022877F8 draws one of the members that are there and no DigiEgg. 0 = none */
s32 FarmView_DrawMember(s32 farm)
{
    s32 candidates[FARM_MEMBER_PLACES];
    s32 i;
    s32 maxMembers;
    SaveFarm *record;
    s32 count;

    record = Farm_Get(farm);
    maxMembers = Farm_GetMaxMembers(record);
    for (i = 0, count = 0; i < maxMembers; i++) {
        if (record->members[i] == 0) {
            break;
        }
        if ((Digimon_GetFlags(Digimon_Find(record->members[i])) & CANNOT_ACT) == 0) {
            candidates[count] = record->members[i];
            count++;
        }
    }
    if (count <= 0) {
        return 0;
    }
    return candidates[Random_Below((u16)(count * 100)) / 100];
}

/* 0x022878A8 chooses the event: anger and discontent come first, then by chance a find, thanks (both better with the tamer rank) or the
 * food alarm (once for each farm and round), else a member uses one of the goods. 0 = nothing happens */
s32 FarmView_ChooseAction(FarmViewTask *task, FarmChoice *choice)
{
    s32 digimonId;
    s32 draw;                   /* later the kind of the goods: the ROM has one variable for both */
    s32 eventDraw;
    s32 drawn;
    s32 goodsId;
    s32 goodsCount;
    SaveFarm *farm;
    SaveItem *goods;
    s16 *chances;               /* the first number: percent that a member uses the goods at all */

    digimonId = FarmView_DrawMemberWith(task->farm, FARM_TALK_ANGER);
    if (digimonId != 0) {
        choice->digimonId = digimonId;
        choice->goodsId = 0;
        choice->goodsKind = FARM_EVENT_ANGER;
        FarmView_AddMemberEvents(digimonId, FARM_TALK_USED);
        return 1;
    }
    digimonId = FarmView_DrawMemberWith(task->farm, FARM_TALK_DISCONTENT);
    if (digimonId != 0) {
        choice->digimonId = digimonId;
        choice->goodsId = 0;
        choice->goodsKind = FARM_EVENT_DISCONTENT;
        FarmView_AddMemberEvents(digimonId, FARM_TALK_USED);
        return 1;
    }
    digimonId = FarmView_DrawMember(task->farm);
    if (digimonId == 0) {
        return 0;
    }
    drawn = DRAWN_GOODS;
    eventDraw = Random_Below((s16)sEventLimits[3] * 100) / 100;
    if (eventDraw < sEventLimits[0]) {
        draw = Random_Below((s16)((FindLimits *)sFindLimits)[gSaveData.tamerRank].treasure * 100) / 100;
        if (draw < ((FindLimits *)sFindLimits)[gSaveData.tamerRank].small) {
            drawn = DRAWN_SMALL_FIND;
        } else if (draw < ((FindLimits *)sFindLimits)[gSaveData.tamerRank].nice) {
            drawn = DRAWN_NICE_FIND;
        } else {
            drawn = DRAWN_TREASURE_FIND;
        }
    } else if (eventDraw < sEventLimits[1]) {
        draw = Random_Below((s16)((ThanksLimits *)sThanksLimits)[gSaveData.tamerRank].gratitude * 100) / 100;
        if (draw < ((ThanksLimits *)sThanksLimits)[gSaveData.tamerRank].bond) {
            drawn = DRAWN_DIGIMON_BOND;
        } else {
            drawn = DRAWN_GRATITUDE;
        }
    } else if (eventDraw < sEventLimits[2]) {
        drawn = DRAWN_FOOD_ALARM;
    }
    if (drawn == DRAWN_SMALL_FIND) {
        choice->digimonId = digimonId;
        choice->goodsId = 0;
        choice->goodsKind = FARM_EVENT_SMALL_FIND;
        return 1;
    }
    if (drawn == DRAWN_NICE_FIND) {
        choice->digimonId = digimonId;
        choice->goodsId = 0;
        choice->goodsKind = FARM_EVENT_NICE_FIND;
        return 1;
    }
    if (drawn == DRAWN_TREASURE_FIND) {
        choice->digimonId = digimonId;
        choice->goodsId = 0;
        choice->goodsKind = FARM_EVENT_TREASURE_FIND;
        return 1;
    }
    if (drawn == DRAWN_DIGIMON_BOND) {
        choice->digimonId = digimonId;
        choice->goodsId = 0;
        choice->goodsKind = FARM_EVENT_DIGIMON_BOND;
        return 1;
    }
    if (drawn == DRAWN_GRATITUDE) {
        choice->digimonId = digimonId;
        choice->goodsId = 0;
        choice->goodsKind = FARM_EVENT_GRATITUDE;
        return 1;
    }
    if (drawn == DRAWN_FOOD_ALARM && Flag_Test(task->farm + FLAG_FOOD_ALARM_GIVEN) == 0 && Farm_HasEnoughFood(task->farm) == 0) {
        choice->digimonId = digimonId;
        choice->goodsId = 0;
        choice->goodsKind = FARM_EVENT_FOOD_ALARM;
        Flag_Set(task->farm + FLAG_FOOD_ALARM_GIVEN);
        return 1;
    }
    farm = Farm_Get(task->farm);
    goodsCount = Farm_CountGoods(farm);
    if (goodsCount == 0) {
        return 0;
    }
    goodsId = farm->goods[Random_Below((u16)(goodsCount * 100)) / 100];
    goods = Goods_Find(gSaveData.farmGoods, goodsId);
    draw = goods->kind;
    chances = Goods_GetChances(draw);
    if (Random_Below(10000) / 100 < *chances) {
        choice->digimonId = digimonId;
        choice->goodsId = goodsId;
        choice->goodsKind = draw;
        return 1;
    }
    return 0;
}

/* 0x02287C0C gives the Digimon what the goods or the event bring with this result (TRAINING_...); food is counted elsewhere. A Digimon
 * whose anger erupts (TRAINING_FAILED) loses a tenth of its HP, MP and stats for good */
void FarmView_ApplyEffect(FarmChoice choice, s32 result)
{
    s32 change;
    s32 max;
    s32 i;
    FarmEffect *effect;
    DigimonData *digimon;

    effect = Goods_GetEffect(choice.goodsKind);
    if (effect == 0) {
        return;
    }
    digimon = Digimon_Find(choice.digimonId);
    if (digimon == 0) {
        return;
    }
    max = effect->max;
    change = 0;
    switch (result) {
    case TRAINING_FAILED_BADLY:
        change = effect->failedBadly;
        break;
    case TRAINING_FAILED:
        change = effect->failed;
        break;
    case TRAINING_SUCCESS:
        change = effect->success;
        break;
    case TRAINING_GREAT_SUCCESS:
        change = effect->greatSuccess;
        break;
    }
    switch (effect->kind) {
    case EFFECT_MAX_HP:
        Digimon_ChangeMaxHp(digimon, change, max, 0, 0);
        return;
    case EFFECT_MAX_MP:
        Digimon_ChangeMaxMp(digimon, change, max, 0, 0);
        return;
    case EFFECT_ATTACK:
        Digimon_ChangeValue(VALUE_ATTACK, digimon, change, max, 0, 0);
        return;
    case EFFECT_DEFENSE:
        Digimon_ChangeValue(VALUE_DEFENSE, digimon, change, max, 0, 0);
        return;
    case EFFECT_SPIRIT:
        Digimon_ChangeValue(VALUE_SPIRIT, digimon, change, max, 0, 0);
        return;
    case EFFECT_APTITUDE:
        Digimon_ChangeValue(VALUE_APTITUDE, digimon, change, max, 0, 0);
        return;
    case EFFECT_SPEED:
        Digimon_ChangeValue(VALUE_SPEED, digimon, change, max, 0, 0);
        return;
    case EFFECT_FRIENDSHIP:
        Digimon_ChangeValue(VALUE_FRIENDSHIP, digimon, change, max, 0, 0);
        return;
    case EFFECT_RESIST_HOLY:
        Digimon_ChangeResist(ELEMENT_HOLY, digimon, change, max, 0, 0);
        return;
    case EFFECT_RESIST_DARK:
        Digimon_ChangeResist(ELEMENT_DARK, digimon, change, max, 0, 0);
        return;
    case EFFECT_RESIST_FIRE:
        Digimon_ChangeResist(ELEMENT_FIRE, digimon, change, max, 0, 0);
        return;
    case EFFECT_RESIST_EARTH:
        Digimon_ChangeResist(ELEMENT_EARTH, digimon, change, max, 0, 0);
        return;
    case EFFECT_RESIST_WIND:
        Digimon_ChangeResist(ELEMENT_WIND, digimon, change, max, 0, 0);
        return;
    case EFFECT_RESIST_STEEL:
        Digimon_ChangeResist(ELEMENT_STEEL, digimon, change, max, 0, 0);
        return;
    case EFFECT_RESIST_WATER:
        Digimon_ChangeResist(ELEMENT_WATER, digimon, change, max, 0, 0);
        return;
    case EFFECT_RESIST_THUNDER:
        Digimon_ChangeResist(ELEMENT_THUNDER, digimon, change, max, 0, 0);
        return;
    case EFFECT_RESIST_ALL:
        for (i = 0; i < 8; i++) {
            Digimon_ChangeResist(i, digimon, change, max, 0, 0);
        }
        return;
    case EFFECT_EXP_HOLY:
        Digimon_AddFarmExp(FAMILY_HOLY, digimon, change);
        return;
    case EFFECT_EXP_DARK:
        Digimon_AddFarmExp(FAMILY_DARK, digimon, change);
        return;
    case EFFECT_EXP_DRAGON:
        Digimon_AddFarmExp(FAMILY_DRAGON, digimon, change);
        return;
    case EFFECT_EXP_BEAST:
        Digimon_AddFarmExp(FAMILY_BEAST, digimon, change);
        return;
    case EFFECT_EXP_BIRD:
        Digimon_AddFarmExp(FAMILY_BIRD, digimon, change);
        return;
    case EFFECT_EXP_MACHINE:
        Digimon_AddFarmExp(FAMILY_MACHINE, digimon, change);
        return;
    case EFFECT_EXP_AQUAN:
        Digimon_AddFarmExp(FAMILY_AQUAN, digimon, change);
        return;
    case EFFECT_EXP_INSECT_PLANT:
        Digimon_AddFarmExp(FAMILY_INSECT_PLANT, digimon, change);
        return;
    case EFFECT_EXP_ALL:
        for (i = 0; i < 8; i++) {
            Digimon_AddFarmExp(i, digimon, change);
        }
        return;
    case EFFECT_FOOD:
    case EFFECT_FOOD_ALARM:
    case EFFECT_DISCONTENT:
        return;
    case EFFECT_MONEY:
        if (change > 0) {
            Money_Add(change);
        }
        return;
    case EFFECT_ANGER:
        if (result != TRAINING_FAILED) {
            return;
        }
        digimon->hpMax = digimon->hpMax * 90 / 100;
        if (digimon->hpMax >= MAX_HP_MP) {
            digimon->hpMax = MAX_HP_MP;
        } else if (digimon->hpMax <= 1) {
            digimon->hpMax = 1;
        }
        digimon->hp = digimon->hpMax;
        digimon->mpMax = digimon->mpMax * 90 / 100;
        if (digimon->mpMax >= MAX_HP_MP) {
            digimon->mpMax = MAX_HP_MP;
        } else if (digimon->mpMax <= 1) {
            digimon->mpMax = 1;
        }
        digimon->mp = digimon->mpMax;
        digimon->stat[STAT_ATTACK] = digimon->stat[STAT_ATTACK] * 90 / 100;
        if (digimon->stat[STAT_ATTACK] >= MAX_STAT) {
            digimon->stat[STAT_ATTACK] = MAX_STAT;
        } else if (digimon->stat[STAT_ATTACK] <= 1) {
            digimon->stat[STAT_ATTACK] = 1;
        }
        digimon->stat[STAT_DEFENSE] = digimon->stat[STAT_DEFENSE] * 90 / 100;
        if (digimon->stat[STAT_DEFENSE] >= MAX_STAT) {
            digimon->stat[STAT_DEFENSE] = MAX_STAT;
        } else if (digimon->stat[STAT_DEFENSE] <= 1) {
            digimon->stat[STAT_DEFENSE] = 1;
        }
        digimon->stat[STAT_SPIRIT] = digimon->stat[STAT_SPIRIT] * 90 / 100;
        if (digimon->stat[STAT_SPIRIT] >= MAX_STAT) {
            digimon->stat[STAT_SPIRIT] = MAX_STAT;
        } else if (digimon->stat[STAT_SPIRIT] <= 1) {
            digimon->stat[STAT_SPIRIT] = 1;
        }
        digimon->stat[STAT_SPEED] = digimon->stat[STAT_SPEED] * 90 / 100;
        if (digimon->stat[STAT_SPEED] >= MAX_STAT) {
            digimon->stat[STAT_SPEED] = MAX_STAT;
        } else if (digimon->stat[STAT_SPEED] <= 1) {
            digimon->stat[STAT_SPEED] = 1;
        }
        return;
    }
}
