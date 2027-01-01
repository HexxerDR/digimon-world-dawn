/* ov06 0x02288574-0x02288CD8, 4 functions, variable at 0x02298A5C.
 * FarmEvent_: plays one event of the farm view: a member uses goods, finds something or complains. Two scripts one after the other, then
 * a note with what has changed. FarmView_RunEvent (farm_view.c) has made the change before. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* FarmEventTask.state */
enum {
    EVENT_START_OPENING = 0,
    EVENT_OPENING = 1,
    EVENT_START_SCRIPT = 2,
    EVENT_SCRIPT = 3,
    EVENT_REPORT = 4,
    EVENT_REPORTING = 5,
    EVENT_END = 6
};

/* Scripts that run before the script of the goods, chosen by GoodsScripts.opening; what they show is not known */
enum {
    SCRIPT_OPENING_0 = 501,
    SCRIPT_OPENING_1 = 502,
    SCRIPT_OPENING_2 = 503,
    SCRIPT_OPENING_3 = 505
};

/* Registers that the scripts get */
enum {
    REG_X = 0,
    REG_Y = 1,
    REG_GOODS_CHARACTER_A = 2,
    REG_GOODS_CHARACTER_B = 3,
    REG_DIGIMON = 4,
    REG_SUCCESS = 5,
    REG_DIGIMON_BASE = 10000            /* REG_DIGIMON: this plus the place in the list of the Digimon */
};

/* System texts; insert 0 = name, 1 = value, 2 = number */
enum {
    TEXT_ERROR = 0xcb,
    TEXT_VALUE_UP = 0x187,
    TEXT_VALUE_DOWN = 0x188,
    TEXT_RESIST_UP = 0x189,
    TEXT_RESIST_DOWN = 0x18a,
    TEXT_EXP_UP = 0x18b,
    TEXT_FOOD_UP = 0x18c,
    TEXT_MONEY = 0x18d,
    TEXT_FOOD_ALARM = 0x18e,
    TEXT_DISCONTENT = 0x18f,
    TEXT_ANGER_COMING = 0x190,
    TEXT_ANGER_ERUPTED = 0x191,
    NO_TEXT = -1
};

enum {
    NO_CHARACTER = -1,
    TASK_PRIORITY = 0x110
};

/* ---- types ---- */

/* What Goods_GetScripts gives */
typedef struct {
    u16 script;
    u16 opening;
} GoodsScripts;

/* The two characters of a kind of goods on the map, NO_CHARACTER = none */
typedef struct {
    s32 characterA;
    s32 characterB;
} GoodsCharacters;

/* The task */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                    /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 goodsKind;                  /* 0x1c: or FARM_EVENT_... */
    GoodsScripts *scripts;          /* 0x20 */
    s32 result;                     /* 0x24: TRAINING_... */
    DigimonData *digimon;           /* 0x28 */
    GoodsCharacters *goodsCharacters; /* 0x2c: 0 = an event without goods */
    SaveFarm *farm;                 /* 0x30 */
    s32 state;                      /* 0x34: EVENT_... */
    u8 thread;                      /* 0x38: running script */
} FarmEventTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

void FarmEvent_Init(FarmEventTask *task);
void FarmEvent_End(void);

/* ---- variable ---- */

/* 0x02298A5C the id of the task */
s32 sFarmEventTaskId;

/* ---- functions ---- */

/* 0x02288574 starts an event. goodsKind: goods or FARM_EVENT_...; result: TRAINING_...; digimon: the member; goodsCharacters: characters
 * of the goods, 0 = none, then it plays at the place that the terrain has for events */
void FarmEvent_Start(void *farm, s32 goodsKind, s32 result, void *digimon, void *goodsCharacters)
{
    FarmEventTask *task = Task_Create(FarmEvent_Task, TASK_PRIORITY);

    task->onEnd = FarmEvent_End;
    task->goodsKind = goodsKind;
    task->scripts = Goods_GetScripts(goodsKind);
    task->result = result;
    task->digimon = digimon;
    task->goodsCharacters = goodsCharacters;
    task->farm = farm;
    task->thread = NO_THREAD;
    FarmEvent_Init(task);
    sFarmEventTaskId = Task_GetId(task);
}

/* 0x022885F4 first state, and the flag that an event plays */
void FarmEvent_Init(FarmEventTask *task)
{
    task->state = EVENT_START_OPENING;
    Flag_Set(FLAG_FARM_EVENT_PLAYS);
}

/* 0x02288610 runs when the task ends: clears the flags, so that the farm view goes on */
void FarmEvent_End(void)
{
    Task_GetCurrent();
    Flag_Clear(FLAG_FARM_EVENT_RUNS);
    Flag_Clear(FLAG_FARM_EVENT_STOP);
    Flag_Clear(FLAG_FARM_EVENT_PLAYS);
    sFarmEventTaskId = 0;
}

/* 0x02288650 the event: opening script, script of the goods, then the note, but only while the player walks about and nobody else needs
 * the box. FLAG_FARM_EVENT_STOP ends it at once with script, box and the characters 4 to 7 of the main screen */
void FarmEvent_Task(void)
{
    FarmEventTask *task;
    struct {
        s16 x;
        s16 y;
    } place;
    s16 success;
    s32 answer;
    s32 message;
    s32 effectNumber;
    s32 value;
    FarmEffect *effect;
    u16 *number;
    s32 opening;
    CharacterPlace *character;

    task = Task_GetCurrent();
    if (Flag_Test(FLAG_FARM_EVENT_STOP) != 0) {
        if (task->thread != NO_THREAD) {
            Script_EndThread(task->thread);
            if (gTypedTextTaskMain != 0) {
                TypedText_End(gTypedTextTaskMain);
                gTypedTextTaskMain = 0;
            }
            MessageBox_CloseMain();
            Flag_Clear(FLAG_BOX_OF_DIGIMON);
            Character_RemoveMain(4);
            Character_RemoveMain(5);
            Character_RemoveMain(6);
            Character_RemoveMain(7);
        }
        if (task->goodsCharacters != 0) {
            if (task->goodsCharacters->characterA != NO_CHARACTER) {
                Character_StopBlinkMain(task->goodsCharacters->characterA);
            }
            if (task->goodsCharacters->characterB != NO_CHARACTER) {
                Character_StopBlinkMain(task->goodsCharacters->characterB);
            }
        }
        Task_EndById(sFarmEventTaskId);
        return;
    }

    if (task->goodsCharacters != 0) {
        character = Character_GetMain(task->goodsCharacters->characterA);
        place.x = character->x;
        place.y = character->y;
    } else {
        Terrain_GetEventPos(Farm_GetTerrain(task->farm), &place);
    }

    switch (task->state) {
    case EVENT_START_OPENING:
        opening = task->scripts->opening;
        if (opening == 0) {
            task->thread = (u8)Script_Start(SCRIPT_OPENING_0);
        } else if (opening == 1) {
            task->thread = (u8)Script_Start(SCRIPT_OPENING_1);
        } else if (opening == 2) {
            task->thread = (u8)Script_Start(SCRIPT_OPENING_2);
        } else if (opening == 3) {
            task->thread = (u8)Script_Start(SCRIPT_OPENING_3);
        } else {
            task->thread = (u8)Script_Start(SCRIPT_OPENING_0);
        }
        Script_SetReg(task->thread, REG_X, place.x);
        Script_SetReg(task->thread, REG_Y, place.y);
        if (task->goodsCharacters != 0) {
            Script_SetReg(task->thread, REG_GOODS_CHARACTER_A, (s16)task->goodsCharacters->characterA);
            Script_SetReg(task->thread, REG_GOODS_CHARACTER_B, (s16)task->goodsCharacters->characterB);
        }
        Script_SetReg(task->thread, REG_DIGIMON, (s16)(Digimon_FindIndex(task->digimon->id) + REG_DIGIMON_BASE));
        task->state = EVENT_OPENING;
        return;
    case EVENT_OPENING:
        if (Script_IsRunning(task->thread) != 1) {
            task->state = EVENT_START_SCRIPT;
        }
        return;
    case EVENT_START_SCRIPT:
        task->thread = (u8)Script_Start(task->scripts->script);
        Script_SetReg(task->thread, REG_X, place.x);
        Script_SetReg(task->thread, REG_Y, place.y);
        if (task->goodsCharacters != 0) {
            Script_SetReg(task->thread, REG_GOODS_CHARACTER_A, (s16)task->goodsCharacters->characterA);
            Script_SetReg(task->thread, REG_GOODS_CHARACTER_B, (s16)task->goodsCharacters->characterB);
        }
        Script_SetReg(task->thread, REG_DIGIMON, (s16)(Digimon_FindIndex(task->digimon->id) + REG_DIGIMON_BASE));
        if (task->result == TRAINING_FAILED_BADLY) {
            success = 0;
            Flag_Set(FLAG_FARM_RESULT_EXTREME);
        } else if (task->result == TRAINING_FAILED) {
            success = 0;
            Flag_Clear(FLAG_FARM_RESULT_EXTREME);
        } else if (task->result == TRAINING_SUCCESS) {
            success = 1;
            Flag_Clear(FLAG_FARM_RESULT_EXTREME);
        } else if (task->result == TRAINING_GREAT_SUCCESS) {
            success = 1;
            Flag_Set(FLAG_FARM_RESULT_EXTREME);
        } else {
            success = 0;
            Flag_Clear(FLAG_FARM_RESULT_EXTREME);
        }
        Script_SetReg(task->thread, REG_SUCCESS, success);
        task->state = EVENT_SCRIPT;
        return;
    case EVENT_SCRIPT:
        if (Script_IsRunning(task->thread) == 1) {
            return;
        }
        task->thread = NO_THREAD;
        task->state = EVENT_REPORT;
        return;
    case EVENT_REPORT:
        if (Script_GetVar(SCRIPT_VAR_MODE) != SCRIPT_MODE_WALK) {
            task->state = EVENT_END;
            return;
        }
        if (Flag_Test(FLAG_EVENT_NEEDS_BOX) != 0) {
            task->state = EVENT_END;
            return;
        }
        if (Flag_Test(FLAG_FARM_EVENT_STOP) != 0) {
            task->state = EVENT_END;
            return;
        }
        effect = Goods_GetEffect(task->goodsKind);
        effectNumber = effect->kind & 0xff;
        value = 0;
        if (task->result == TRAINING_FAILED_BADLY) {
            value = effect->failedBadly;
        } else if (task->result == TRAINING_FAILED) {
            value = effect->failed;
        } else if (task->result == TRAINING_SUCCESS) {
            value = effect->success;
        } else if (task->result == TRAINING_GREAT_SUCCESS) {
            value = effect->greatSuccess;
        }
        message = NO_TEXT;
        switch (Effect_GetGroup(effect->kind)) {
        case EFFECT_GROUP_VALUE:
            if (value > 0) {
                message = TEXT_VALUE_UP;
            } else if (value < 0) {
                message = TEXT_VALUE_DOWN;
            }
            break;
        case EFFECT_GROUP_RESIST:
            if (value > 0) {
                message = TEXT_RESIST_UP;
            } else if (value < 0) {
                message = TEXT_RESIST_DOWN;
            }
            break;
        case EFFECT_GROUP_EXP:
            if (value > 0) {
                message = TEXT_EXP_UP;
            } else if (value < 0) {
                message = TEXT_ERROR;
            }
            break;
        case EFFECT_GROUP_FOOD:
            if (value > 0) {
                message = TEXT_FOOD_UP;
            } else if (value < 0) {
                message = TEXT_ERROR;
            }
            break;
        case EFFECT_GROUP_EVENT:
            if (effect->kind == EFFECT_MONEY) {
                message = TEXT_MONEY;
            } else if (effect->kind == EFFECT_FOOD_ALARM) {
                message = TEXT_FOOD_ALARM;
            } else if (effect->kind == EFFECT_DISCONTENT) {
                message = TEXT_DISCONTENT;
            } else if (effect->kind == EFFECT_ANGER) {
                if (task->result == TRAINING_FAILED) {
                    message = TEXT_ANGER_ERUPTED;
                } else if (task->result == TRAINING_SUCCESS) {
                    message = TEXT_ANGER_COMING;
                } else {
                    message = TEXT_ERROR;
                }
            }
            break;
        default:
            break;
        }
        if (message == NO_TEXT) {
            task->state = EVENT_END;
            return;
        }
        TextInsert_SetText(0, Digimon_GetName(task->digimon));
        TextInsert_SetText(1, Text_GetSystemText((u16)(effectNumber + TEXT_EFFECT_WORDS)));
        number = Video_AllocForFrame(8 * sizeof(u16));
        if (value <= 0) {
            value = -value;
        }
        *Text_FromNumberShort(value, number, 0) = LETTER_END;
        TextInsert_SetText(2, number);
        Dialog_Open(Text_GetSystemText((u16)message), ANSWER_YES, 13, 8,
                    DIALOG_NO_QUESTION | DIALOG_MAIN | DIALOG_PASSING_NOTE | DIALOG_WIDE_TEXT);
        task->state = EVENT_REPORTING;
        return;
    case EVENT_REPORTING:
        answer = Dialog_GetAnswer();
        if (Flag_Test(FLAG_EVENT_NEEDS_BOX) != 0) {
            answer = ANSWER_YES;
        }
        if (Flag_Test(FLAG_FARM_EVENT_STOP) != 0) {
            answer = ANSWER_YES;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = EVENT_END;
        return;
    case EVENT_END:
        Task_EndById(sFarmEventTaskId);
        return;
    default:
        return;
    }
}
