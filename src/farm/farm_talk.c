/* ov06 0x0228F140-0x0228FA88, 6 functions, variable at 0x02298B3C.
 * FarmTalk_: talking to the Digimon of a farm in the farm computer: the player chooses a member on the farm map, on the main screen
 * stands its data window. The talk itself is DigimonTalk_ (digimon_talk.c). A DigiEgg that is ready hatches here and gets its name. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/menu.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* FarmTalkTask.state */
enum {
    TALK_STATE_CHOOSE = 0,
    TALK_STATE_CLIENT = 10,             /* the member asks for the running quest: first its script */
    TALK_STATE_CLIENT_SPEAKS = 20,
    TALK_STATE_START = 30,
    TALK_STATE_TALKING = 40,
    TALK_STATE_FADING_OUT = 50,         /* from here to NAMED: the egg hatches */
    TALK_STATE_HATCH = 100,
    TALK_STATE_HATCHING = 110,
    TALK_STATE_NAME = 120,
    TALK_STATE_NAMED = 130,
    TALK_STATE_RELEASE = 9000,          /* the member goes on */
    TALK_STATE_REMEMBER = 9100,         /* DigimonData.farmEvents after the talk */
    TALK_STATE_AGAIN = 9200
};

/* Script that a member runs which asks for the running quest */
enum {
    SCRIPT_CLIENT = 504,
    CLIENT_REG_DIGIMON = 0,             /* registers: place of the Digimon in the save data, */
    CLIENT_REG_CHARACTER = 1            /* its character */
};

/* Script in which an egg hatches */
enum {
    SCRIPT_HATCH = 233,
    HATCH_REG_EGG = 0,                  /* registers: characters of the egg */
    HATCH_REG_DIGIMON = 1,              /* and of the Digimon, */
    HATCH_REG_X = 2,                    /* place */
    HATCH_REG_Y = 3
};

enum {
    ITEM_EGG_SHELL = 0x83,              /* "The empty shell of a hatched DigiEgg", as its help text says */

    NO_CHARACTER = -1,
    NO_SCRIPT = 0xff,
    TASK_PRIORITY = 0x110
};

/* ---- types ---- */

/* The task */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 state;                          /* 0x1c: TALK_STATE_... */
    SaveFarm *farm;                     /* 0x20 */
    DigimonData *digimonList;           /* 0x24: only stored */
    s32 backButton;                     /* 0x28: sprite */
    s32 lastSelected;                   /* 0x2c: place of the member that was under the cursor one frame ago */
    s32 shownMember;                    /* 0x30: place of the member in the data window */
    u8 script;                          /* 0x34: thread of SCRIPT_CLIENT */
    u8 unused35;                        /* 0x35: only set to 0 */
    u8 pad36[2];
    s32 character;                      /* 0x38: of the member that is being talked to */
    s32 farmId;                         /* 0x3c */
    s32 digimonId;                      /* 0x40 */
    s16 talk;                           /* 0x44: TALK_... */
    u8 pad46[2];
    s32 eggSpecies;                     /* 0x48 */
    s32 hatchedSpecies;                 /* 0x4c */
    s16 x;                              /* 0x50: place of the egg on the map */
    s16 y;
    u8 hatchScript;                     /* 0x54: thread of SCRIPT_HATCH */
} FarmTalkTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

void *FarmTalk_GetTask(void);
void FarmTalk_Init(FarmTalkTask *task);
void FarmTalk_End(void);

/* ---- variable ---- */

/* 0x02298B3C 0 = nobody talks */
s32 sFarmTalkTaskId;

/* ---- functions ---- */

/* 0x0228F140 the task, 0 if there is none */
void *FarmTalk_GetTask(void)
{
    if (sFarmTalkTaskId != 0) {
        return Task_GetById(sFarmTalkTaskId);
    }
    return 0;
}

/* 0x0228F164 starts it for a farm, whose map is open already */
void FarmTalk_Open(void *farm, void *digimonList)
{
    FarmTalkTask *task = Task_Create(FarmTalk_Task, TASK_PRIORITY);

    task->onEnd = FarmTalk_End;
    task->farm = farm;
    task->digimonList = digimonList;
    task->backButton = -1;
    task->lastSelected = -1;
    task->shownMember = -1;
    task->script = NO_SCRIPT;
    task->unused35 = 0;
    task->character = NO_CHARACTER;
    task->farmId = 0;
    task->digimonId = 0;
    task->talk = 0;
    FarmTalk_Init(task);
    sFarmTalkTaskId = Task_GetId(task);
}

/* 0x0228F1E4 1 when the player has gone back */
s32 FarmTalk_IsClosed(void)
{
    return sFarmTalkTaskId == 0;
}

/* 0x0228F200 fonts, back button, cursor on the map, empty data window */
void FarmTalk_Init(FarmTalkTask *task)
{
    Font_LoadMain(FONT_S, -1, 31);
    Font_LoadMain(FONT_S2, -1, 15);
    Font_LoadMain(FONT_DG, -1, 15);
    Font_LoadMain(FONT_00, -1, 15);
    Font_LoadSub(FONT_00, -1, 8);
    Font_LoadSub(FONT_DG, -1, 9);
    task->state = TALK_STATE_CHOOSE;
    task->backButton = Sprite_CreateSub(IMAGE_BACK, 16, 192, 10, 0);
    Sprite_SetOrderSub(task->backButton, 3);
    Character_StartSizedMain(0x100);
    FarmMap_ShowCursor(FARM_MAP_USUAL_CURSOR, -1, -1);
    DigimonInfo_OpenByIdMain(0, 13, DIGIMON_INFO_FULL);
}

/* 0x0228F2CC runs when the task ends */
void FarmTalk_End(void)
{
    FarmTalkTask *task = Task_GetCurrent();

    DigimonInfo_CloseMain();
    FarmMap_HideCursor();
    if (task->backButton >= 0) {
        Sprite_DeleteSub(task->backButton);
        task->backButton = -1;
    }
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Character_StopMain();
    sFarmTalkTaskId = 0;
}

/* 0x0228F340 choose a member, talk, hatch an egg, and note in the farmEvents what the Digimon have said */
void FarmTalk_Task(void)
{
    FarmTalkTask *task;
    s32 confirmed;
    s32 cancelled;
    s32 selected;
    s32 x;
    s32 y;
    CharacterPlace *place;
    DigimonData *digimon;
    SaveFarm *farm;

    task = FarmTalk_GetTask();
    confirmed = 0;
    cancelled = 0;
    selected = FarmMap_GetSelected();

    switch (task->state) {
    case TALK_STATE_CHOOSE:
        if (Touch_IsHeld() != 0) {
            if (Screen_IsUpper(1) == 1 && Touch_IsPressed() != 0) {
                x = Touch_GetX();
                y = Touch_GetY();
                if (Sprite_ContainsSub((u16)task->backButton, (s16)x, (s16)y) == 1) {
                    cancelled = 1;
                } else if (selected >= 0 && selected == task->lastSelected) {
                    confirmed = 1;
                }
            }
        } else if (Keys_Pressed() & KEY_B) {
            cancelled = 1;
        } else if ((Keys_Pressed() & KEY_A) && selected >= 0) {
            confirmed = 1;
        }
        if (confirmed == 1) {
            task->script = NO_SCRIPT;
            task->character = FarmMap_HoldMember(selected);
            if (task->character != NO_CHARACTER) {
                task->farmId = task->farm->id;
                task->digimonId = task->farm->members[selected];
                task->talk = DigimonTalk_Choose(task->digimonId, task->farmId);
                if (task->backButton >= 0) {
                    Sprite_SetFlagsSub(task->backButton, SPRITE_HIDDEN);
                }
                Flag_Clear(FLAG_EGG_HATCHES);
                if (Digimon_GetFlagsById(task->digimonId) & DIGIMON_QUEST_CLIENT) {
                    task->state = TALK_STATE_CLIENT;
                } else {
                    task->state = TALK_STATE_START;
                }
                break;
            }
        }
        if (cancelled == 1) {
            Sound_PlayEffect(SOUND_CANCEL);
            Task_EndById(sFarmTalkTaskId);
        }
        break;

    case TALK_STATE_CLIENT:
        TextInsert_SetText(0, Digimon_GetNameById(task->digimonId));
        task->script = Script_Start(SCRIPT_CLIENT);
        Script_SetReg(task->script, CLIENT_REG_DIGIMON, (s16)Digimon_FindIndex(task->digimonId));
        Script_SetReg(task->script, CLIENT_REG_CHARACTER, (s16)task->character);
        task->state = TALK_STATE_CLIENT_SPEAKS;
        break;

    case TALK_STATE_CLIENT_SPEAKS:
        if (Script_IsRunning(task->script) == 1) {
            break;
        }
        if (Script_GetVar(SCRIPT_VAR_PARTY_SPOKE) == 1) {
            task->state = TALK_STATE_RELEASE;
        } else {
            task->state = TALK_STATE_START;
        }
        break;

    case TALK_STATE_START:
        DigimonTalk_Start((u16)task->character, task->digimonId, task->farmId, task->talk);
        task->state = TALK_STATE_TALKING;
        break;

    case TALK_STATE_TALKING:
        if (DigimonTalk_IsRunning() == 1) {
            break;
        }
        if (Flag_Test(FLAG_EGG_HATCHES) == 0) {
            task->state = TALK_STATE_RELEASE;
            break;
        }
        if ((Digimon_GetFlagsById(task->digimonId) & DIGIMON_MATCHING_EGG) == 0) {
            task->state = TALK_STATE_RELEASE;
            break;
        }
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = TALK_STATE_FADING_OUT;
        break;

    case TALK_STATE_FADING_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1) {
            break;
        }
        FarmMap_ReleaseMember();
        place = Character_GetSub(task->character);
        task->x = place->x;
        task->y = place->y;
        task->eggSpecies = ((DigimonData *)Digimon_Find(task->digimonId))->species;
        Egg_Hatch(Digimon_Find(task->digimonId));
        task->hatchedSpecies = ((DigimonData *)Digimon_Find(task->digimonId))->species;
        FarmMap_HideCursor();
        FarmMap_HideMembers();
        FarmMap_HideGoods();
        task->state = TALK_STATE_HATCH;
        break;

    case TALK_STATE_HATCH:
        task->hatchScript = Script_Start(SCRIPT_HATCH);
        Script_SetReg(task->hatchScript, HATCH_REG_EGG, (s16)Species_GetCharacter(task->eggSpecies));
        Script_SetReg(task->hatchScript, HATCH_REG_DIGIMON, (s16)Species_GetCharacter(task->hatchedSpecies));
        Script_SetReg(task->hatchScript, HATCH_REG_X, task->x);
        Script_SetReg(task->hatchScript, HATCH_REG_Y, task->y);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = TALK_STATE_HATCHING;
        break;

    case TALK_STATE_HATCHING:
        if (Script_IsRunning(task->hatchScript) == 1) {
            break;
        }
        DigimonInfo_ReloadMain(task->digimonId);
        Font_ReleaseSub(FONT_DG);
        Font_ReleaseSub(FONT_00);
        task->state = TALK_STATE_NAME;
        break;

    case TALK_STATE_NAME:
        digimon = Digimon_Find(task->digimonId);
        NameEntry_SetDigimonId(digimon->id);
        NameEntry_SetUp(NAME_ENTRY_DIGIMON, NAME_ENTRY_FROM_MENU, 8, digimon->name);
        NameEntry_UseSubScreen();
        NameEntry_SetPalettes(8, 3);
        NameEntry_Start();
        task->state = TALK_STATE_NAMED;
        break;

    case TALK_STATE_NAMED:
        if (NameEntry_IsDone() == 0) {
            break;
        }
        Font_LoadSub(FONT_00, -1, 8);
        Font_LoadSub(FONT_DG, -1, 9);
        DigimonInfo_ReloadMain(task->digimonId);
        Bag_AddItems(ITEM_EGG_SHELL, 1);
        FarmMap_ShowGoods(task->farm->goods, gSaveData.farmGoods);
        FarmMap_ShowMembers(task->farm->members, gSaveData.digimon, FARM_MAP_SHUFFLED);
        FarmMap_ShowCursor(FARM_MAP_USUAL_CURSOR, -1, -1);
        task->state = TALK_STATE_REMEMBER;
        break;

    case TALK_STATE_RELEASE:
        FarmMap_ReleaseMember();
        /* fall through */
    case TALK_STATE_REMEMBER:
        switch (task->talk) {
        case 0x3a:                      /* new farm; the game never chooses these */
        case 0x3b:
            Digimon_ClearFarmEventsOfAll(FARM_TALK_NEW_FARM);
            break;
        case TALK_NEW_MEMBER_SAME_FAMILY:
        case 0x3e:
        case TALK_NEW_MEMBER:
            Farm_ClearMemberEvents(task->farmId, FARM_TALK_NEW_MEMBER);
            break;
        case TALK_GOODS_HP_MP:
        case TALK_GOODS_EXP:
        case TALK_GOODS_ATTACK:
        case TALK_GOODS_DEFENSE:
        case TALK_GOODS_SPEED:
        case 0x45:
        case TALK_GOODS_FRIENDSHIP:
        case TALK_GOODS_FOOD:
        case 0x48:
        case 0x49:
            Farm_ClearMemberEvents(task->farmId, FARM_TALK_NEW_GOODS);
            break;
        case TALK_GIFT:
            Digimon_AddFarmEvents(task->digimonId, FARM_TALK_GIFT);
            break;
        case TALK_QUIZ_ROOKIE:
        case TALK_QUIZ_CHAMPION:
        case TALK_QUIZ_ULTIMATE:
        case TALK_QUIZ_MEGA:
            Digimon_AddFarmEvents(task->digimonId, FARM_TALK_QUIZ);
            break;
        case TALK_QUESTION:
            Digimon_AddFarmEvents(task->digimonId, FARM_TALK_QUESTION);
            break;
        case TALK_EGG_READY:            /* a hatched Digimon is new here for the others */
            farm = Farm_FindByMember(task->digimonId);
            if (Farm_AddMemberEvents(farm->id, task->digimonId, FARM_TALK_NEW_MEMBER) != 0) {
                farm->newMember = task->digimonId;
            }
            Digimon_ClearFarmEvents(task->digimonId, 0xffff);
            Digimon_AddFarmEvents(task->digimonId, FARM_TALK_MOVED_IN);
            break;
        default:
            break;
        }
        if (task->talk != TALK_EGG_READY) {
            Digimon_AddFarmEvents(task->digimonId, FARM_TALK_INTRODUCTION);
        }
        task->state = TALK_STATE_AGAIN;
        break;

    case TALK_STATE_AGAIN:
        Flag_Clear(FLAG_EGG_HATCHES);
        if (task->backButton >= 0) {
            Sprite_ClearFlagsSub(task->backButton, SPRITE_HIDDEN);
        }
        task->state = TALK_STATE_CHOOSE;
        break;

    default:
        break;
    }

    if (Input_IsHeld(INPUT_PEN | INPUT_DIRECTIONS | INPUT_L_R) == 0 && task->shownMember != selected
        && Flag_Test(FLAG_EGG_HATCHES) == 0) {
        if (selected == -1) {
            DigimonInfo_ShowByIdMain(0);
        } else {
            DigimonInfo_ShowByIdMain(task->farm->members[selected]);
        }
        task->shownMember = selected;
    }
    task->lastSelected = selected;
}
