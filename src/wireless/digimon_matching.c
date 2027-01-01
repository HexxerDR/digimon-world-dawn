/* arm9 0x020E2078-0x020E3814, 16 functions: two things.
 * - "Send out to train" (Wireless Training), LINK_JOB_SEND_TO_TRAINING: the step before the connection (SendTrainingCheck_) and the
 *   one while it stands (SendTraining_)
 * - Matching_, Digimon Matching itself: the player walks over the partner's farms, matches one of the Digimon there with an own one
 *   and gets a DigiEgg. It needs no connection any more, only the farms that have been sent (link_matching.c). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* SendTrainingTask.state. Nothing sets STATE_OLD_OPEN: SendTraining_Init begins with STATE_PROFILES. The five OLD states are a waiting
 * screen whose text is empty. */
enum {
    STATE_OLD_OPEN = 0,
    STATE_OLD_FADE_IN = 1,
    STATE_OLD_SHOW_TEXT = 2,
    STATE_OLD_WAIT = 3,
    STATE_OLD_CLOSE = 4,
    STATE_PROFILES = 100,
    STATE_PROFILES_WAIT = 101,
    STATE_TRAINING = 200,
    STATE_TRAINING_WAIT = 300,
    STATE_END = 400
};

/* SendTrainingCheckTask.state */
enum {
    CHECK_FADE_IN = 0,
    CHECK_SHOW_TEXT = 10,
    CHECK_TEXT = 20,
    CHECK_FADE_OUT = 30,
    CHECK_END = 40
};

/* SendTrainingCheckTask.reason: why nobody can be sent */
enum {
    REASON_NONE = -1,
    REASON_ALREADY_TRAINING = 0,
    REASON_TOO_MANY_DIGIMON = 1
};

/* places in gSendTrainingTasks */
enum {
    TASK_MAIN = 0,
    TASK_CHECK = 1
};

/* MatchingTask.state. ..._CLOSE = waits until the screen is dark, ..._CLOSED = until all parts of it are gone. */
enum {
    MATCHING_START = 0,

    MATCHING_FARMS_OPEN = 1000,         /* choice of the farm, with data about it on both screens */
    MATCHING_FARMS_FADE_IN = 1010,
    MATCHING_FARMS = 1020,
    MATCHING_ASK_END = 1050,            /* "End Match Up?" */
    MATCHING_ANSWER_END = 1060,
    MATCHING_FARMS_FADE_OUT = 1100,
    MATCHING_FARMS_CLOSE = 1110,
    MATCHING_FARMS_CLOSED = 1120,

    MATCHING_VISIT_FARM = 2000,         /* PartnerFarm_ */
    MATCHING_VISIT_FARM_WAIT = 2001,

    MATCHING_OWN_DIGIMON = 3000,        /* "My Digimon" in the menu of the farm */
    MATCHING_OWN_DIGIMON_WAIT = 3001,

    MATCHING_LIST_OPEN = 5000,          /* choice of the own Digimon */
    MATCHING_LIST_FADE_IN = 5001,
    MATCHING_LIST = 5002,
    MATCHING_ASK_MATCH = 5003,          /* "Matching ... and ... Proceed?" */
    MATCHING_ANSWER_MATCH = 5004,
    MATCHING_REFUSE_EGG = 5005,         /* "DigiEggs cannot be matched with." */
    MATCHING_REFUSE_AWAY = 5006,        /* the Digimon is out for training */
    MATCHING_REFUSE_WAIT = 5007,
    MATCHING_LIST_FADE_OUT = 5010,
    MATCHING_LIST_CLOSE = 5011,
    MATCHING_LIST_CLOSED = 5012,

    MATCHING_EGG_OPEN = 6000,           /* the DigiEgg comes into being */
    MATCHING_EGG_START_SCENE = 6001,
    MATCHING_EGG_SCENE = 6002,
    MATCHING_EGG_CLOSE = 6003,
    MATCHING_EGG_CLOSED = 6004,

    MATCHING_AGAIN_OPEN = 7000,         /* "Continue Digimon Matching?" */
    MATCHING_AGAIN_ASK = 7001,
    MATCHING_AGAIN_ANSWER = 7002,
    MATCHING_AGAIN_CLOSE = 7003,
    MATCHING_AGAIN_CLOSED = 7004,

    MATCHING_END = 8000
};

/* MatchingTask.farmChoice */
enum {
    FARM_CHOICE_NONE = -1,
    FARM_CHOICE_VISIT = 0,
    FARM_CHOICE_BACK = 1
};

/* Answers of PartnerFarm_GetResult */
enum {
    PARTNER_FARM_RUNNING = 0,
    PARTNER_FARM_CHANGE = 1,            /* "Change Farms" */
    PARTNER_FARM_OWN_DIGIMON = 2,       /* "My Digimon" */
    PARTNER_FARM_CHOSEN = 4             /* a Digimon to match */
};

/* Registers of SCRIPT_MATCHING; the four between them are set to 0, their meaning is not known */
enum {
    SCRIPT_REG_PARTNER_DIGIMON = 0,     /* characters of the three */
    SCRIPT_REG_OWN_DIGIMON = 1,
    SCRIPT_REG_EGG = 6
};

enum {
    OLD_WAIT_TIME = 300,                /* frames */
    SCRIPT_MATCHING = 0xe8,             /* the two Digimon and the DigiEgg */

    SYSTEM_TEXT_NOT_WHILE_AWAY = 0x46,
    SYSTEM_TEXT_END_MATCHING = 0xc0,
    SYSTEM_TEXT_MATCH_THESE = 0x185,
    SYSTEM_TEXT_MATCH_AGAIN = 0x186
};

/* ---- types ---- */

/* the task SendTraining_Task */
typedef struct SendTrainingTask {
    u8 task[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    s32 wait;                   /* 0x20: frames, only for STATE_OLD_WAIT */
} SendTrainingTask;

/* the task SendTrainingCheck_Task */
typedef struct SendTrainingCheckTask {
    u8 task[0x1c];
    s32 state;                  /* 0x1c */
    s32 reason;                 /* 0x20: REASON_ */
} SendTrainingCheckTask;

/* the task Matching_Task */
typedef struct MatchingTask {
    u8 task[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    s32 farm;                   /* 0x20: number of the farm that is shown */
    s32 farmCount;              /* 0x24 */
    s32 farmChoice;             /* 0x28: FARM_CHOICE_ */
    s32 visitResult;            /* 0x2c: of PartnerFarm_GetResult; the next PartnerFarm_Start gets it, but makes no use of it */
    u16 *partnerName;           /* 0x30 */
    DigimonData *digimon;       /* 0x34: the three lists of the partner */
    SaveFarm *farms;            /* 0x38 */
    SaveItem *goods;            /* 0x3c */
    DigimonData *partnerDigimon; /* 0x40: the two that are matched, NULL = not chosen */
    DigimonData *ownDigimon;    /* 0x44 */
    DigimonListState list;      /* 0x48 */
    s16 eggKind;                /* 0x5c */
    s16 eggSize;                /* 0x5e */
    u8 script;                  /* 0x60: thread of SCRIPT_MATCHING */
} MatchingTask;

/* ---- the functions of this file ---- */

void SendTraining_Init(SendTrainingTask *task);
void SendTraining_End(void);
void SendTraining_Task(void);
void SendTrainingCheck_Task(void);
void Matching_SetUpScreens(void);
void Matching_LoadFonts(void);
void Matching_ReleaseFonts(void);
void Matching_Init(MatchingTask *task);
void Matching_End(void);
void Matching_Task(void);

/* ---- variables ---- */

/* 0x021FA8B4 Number of the task Matching_Task, 0 = none */
u32 gMatchingTask;
/* 0x021FA8AC Numbers of the two other tasks, TASK_..., 0 = none */
u32 gSendTrainingTasks[2];

/* ---- functions: Wireless Training, a Digimon is sent ---- */

/* 0x020E2078 Main step of the job: starts it with the connected player */
void SendTraining_Start(void)
{
    SendTrainingTask *task = Task_Create(SendTraining_Task, 0x110);

    task->onEnd = SendTraining_End;
    SendTraining_Init(task);
    gSendTrainingTasks[TASK_MAIN] = Task_GetId(task);
}

/* 0x020E20B8 1 = the main step is over */
s32 SendTraining_IsOver(void)
{
    return gSendTrainingTasks[TASK_MAIN] == 0;
}

/* 0x020E20D4 First state */
void SendTraining_Init(SendTrainingTask *task)
{
    task->state = STATE_PROFILES;
    task->wait = OLD_WAIT_TIME;
}

/* 0x020E20E8 End function of the task */
void SendTraining_End(void)
{
    Task_GetCurrent();
    Screen_ClearMain();
    Screen_ClearSub();
    gSendTrainingTasks[TASK_MAIN] = 0;
}

/* 0x020E210C Exchange of the profiles, then the screen of overlay 12 on which each player chooses a Digimon to send */
void SendTraining_Task(void)
{
    SendTrainingTask *task = Task_GetCurrent();
    s32 i;

    switch (task->state) {
    case STATE_OLD_OPEN:
        Sound_PlayMusic(MUSIC_MENU);
        Screen_ClearMain();
        Screen_ClearSub();
        Screen_SetMode(11);
        reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
        for (i = 0; i < 4; i++) {
            Background_SetScrollMain(i, 0, 0);
            Background_SetScrollSub(i, 0, 0);
        }
        Window_SetLayersMain(0, 1);
        Window_SetLayersSub(0, 1);
        LinkDialog_SetStyle(1, 0, 2);
        LinkDialog_SetTextTable(LINK_TEXTS_WIRELESS);
        Font_LoadSub(FONT_00, -1, 15);
        task->state = STATE_OLD_FADE_IN;
        break;
    case STATE_OLD_FADE_IN:
        Backdrop_Start(0, 0, 0);
        LinkIcon_Create(LINK_ICON_SAME, LINK_ICON_BOTTOM_RIGHT, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_OLD_SHOW_TEXT;
        break;
    case STATE_OLD_SHOW_TEXT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        LinkDialog_ShowFull(WIRELESS_TEXT_EMPTY, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_OLD_WAIT;
        break;
    case STATE_OLD_WAIT:
        if (Link_GetErrors() != 0) {
            Link_SetFailed();
            task->wait = 0;
        }
        if (task->wait > 0) {
            task->wait--;
            return;
        }
        LinkDialog_Close();
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_OLD_CLOSE;
        break;
    case STATE_OLD_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Backdrop_Stop();
        LinkIcon_Delete();
        Font_ReleaseSub(FONT_00);
        Screen_ClearMain();
        Screen_ClearSub();
        if (Link_GetErrors() == 0) {
            task->state = STATE_PROFILES;
            return;
        }
        Link_SetFailed();
        task->state = STATE_END;
        break;
    case STATE_PROFILES:
        Sound_PlayMusic(MUSIC_MENU);
        ProfileExchange_Start(LINK_JOB_SEND_TO_TRAINING);
        task->state = STATE_PROFILES_WAIT;
        break;
    case STATE_PROFILES_WAIT:
        if (ProfileExchange_IsOver() == 0) {
            return;
        }
        if (Link_HasFailed() == 1) {
            task->state = STATE_END;
        } else {
            task->state = STATE_TRAINING;
        }
        break;
    case STATE_TRAINING:
        Sound_PlayMusic(MUSIC_MENU);
        TradeScreen_StartTraining(TRAINING_SEND);
        task->state = STATE_TRAINING_WAIT;
        break;
    case STATE_TRAINING_WAIT:
        if (TradeScreen_IsClosed() != 0) {
            task->state = STATE_END;
        }
        break;
    case STATE_END:
        Task_End(Task_GetCurrent());
        break;
    }
}

/* 0x020E23EC Step before the connection: with a Digimon in Wireless Training already, or without a free place for the guest, starts
 * the task that says so and breaks the job off */
void SendTrainingCheck_Start(void)
{
    SendTrainingCheckTask *task;
    s32 i;
    s32 reason = REASON_NONE;

    if (Digimon_CountInWirelessTraining() > 0) {
        reason = REASON_ALREADY_TRAINING;
    }
    if (reason == REASON_NONE && Digimon_CountOwned() == MAX_DIGIMON) {
        reason = REASON_TOO_MANY_DIGIMON;
    }
    if (reason == REASON_NONE) {
        return;
    }
    task = Task_Create(SendTrainingCheck_Task, 0x110);
    gSendTrainingTasks[TASK_CHECK] = Task_GetId(task);
    task->reason = reason;
    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(11);
    reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
    for (i = 0; i < 4; i++) {
        Background_SetScrollMain(i, 0, 0);
        Background_SetScrollSub(i, 0, 0);
    }
    Window_SetLayersMain(0, 1);
    Window_SetLayersSub(0, 1);
    LinkDialog_SetStyle(1, 0, 2);
    LinkDialog_SetTextTable(LINK_TEXTS_WIRELESS);
    Font_LoadSub(FONT_00, -1, 15);
    task->state = CHECK_FADE_IN;
}

/* 0x020E24F4 1 = the message is gone, or none was needed */
s32 SendTrainingCheck_IsOver(void)
{
    return gSendTrainingTasks[TASK_CHECK] == 0;
}

/* 0x020E2510 Shows the message until the player confirms it and marks the job as failed */
void SendTrainingCheck_Task(void)
{
    SendTrainingCheckTask *task = Task_GetCurrent();

    switch (task->state) {
    case CHECK_FADE_IN:
        Backdrop_Start(0, 0, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = CHECK_SHOW_TEXT;
        return;
    case CHECK_SHOW_TEXT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        if (task->reason == REASON_ALREADY_TRAINING) {
            LinkDialog_Show(WIRELESS_TEXT_ALREADY_TRAINING, LINK_DIALOG_NO_QUESTION);
        } else {
            LinkDialog_Show(WIRELESS_TEXT_TOO_MANY_DIGIMON, LINK_DIALOG_NO_QUESTION);
        }
        task->state = CHECK_TEXT;
        return;
    case CHECK_TEXT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            return;
        }
        LinkDialog_Close();
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = CHECK_FADE_OUT;
        return;
    case CHECK_FADE_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Backdrop_Stop();
        task->state = CHECK_END;
        return;
    case CHECK_END:
        if (Backdrop_IsOver() == 0) {
            return;
        }
        Font_ReleaseSub(FONT_00);
        Screen_ClearMain();
        Screen_ClearSub();
        Link_SetFailed();
        Task_EndById(gSendTrainingTasks[TASK_CHECK]);
        gSendTrainingTasks[TASK_CHECK] = 0;
        return;
    }
}

/* ---- functions: Digimon Matching ---- */

/* 0x020E26A8 Empties both screens and sets them up for the next part of the matching; its questions come from the system texts */
void Matching_SetUpScreens(void)
{
    s32 bg;

    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(11);
    reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
    for (bg = 0; bg < 4; bg++) {
        Background_SetScrollMain(bg, 0, 0);
        Background_SetScrollSub(bg, 0, 0);
    }
    Window_SetLayersMain(0, 1);
    Window_SetLayersSub(0, 1);
    LinkDialog_SetStyle(1, 14, 13);
    LinkDialog_SetTextTable(LINK_TEXTS_SYSTEM);
    Sound_PlayMusic(MUSIC_MENU);
}

/* 0x020E2744 Fonts for the list of the own Digimon */
void Matching_LoadFonts(void)
{
    Font_LoadMain(FONT_S, -1, 31);
    Font_LoadMain(FONT_S2, -1, 15);
    Font_LoadMain(FONT_DG, -1, 14);
    Font_LoadMain(FONT_00, -1, 15);
    Font_LoadSub(FONT_S, -1, 15);
    Font_LoadSub(FONT_S2, -1, 15);
    Font_LoadSub(FONT_DG, -1, 14);
    Font_LoadSub(FONT_00, -1, 15);
}

/* 0x020E27CC Releases the fonts of Matching_LoadFonts */
void Matching_ReleaseFonts(void)
{
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
}

/* 0x020E2814 Starts the matching with the farms of the partner; does nothing if they have not arrived */
void Matching_Start(void)
{
    MatchingTask *task;

    if (LinkPartner_GetFarms() == NULL) {
        return;
    }
    if (((WirelessParty *)LinkPartner_GetFarms())->received != 1) {
        return;
    }
    task = Task_Create(Matching_Task, 0x110);
    task->onEnd = Matching_End;
    task->state = MATCHING_START;
    task->farm = 0;
    task->farmCount = 0;
    task->farmChoice = FARM_CHOICE_NONE;
    task->visitResult = PARTNER_FARM_RUNNING;
    task->partnerName = NULL;
    task->digimon = NULL;
    task->farms = NULL;
    task->goods = NULL;
    task->partnerDigimon = NULL;
    task->ownDigimon = NULL;
    Matching_Init(task);
    gMatchingTask = Task_GetId(task);
}

/* 0x020E28A4 1 = the matching is over */
s32 Matching_IsOver(void)
{
    return gMatchingTask == 0;
}

/* 0x020E28C0 Name and lists of the partner, number of farms the partner has */
void Matching_Init(MatchingTask *task)
{
    task->partnerName = NULL;
    if (((WirelessProfile *)LinkPartner_GetProfile())->received == 1) {
        task->partnerName = (u16 *)((WirelessProfile *)LinkPartner_GetProfile())->name;
    }
    task->digimon = ((WirelessParty *)LinkPartner_GetFarms())->digimon;
    task->farms = ((WirelessParty *)LinkPartner_GetFarms())->farms;
    task->goods = ((WirelessParty *)LinkPartner_GetFarms())->goods;
    task->farm = 0;
    for (task->farmCount = 0; task->farmCount < SAVE_FARM_COUNT; task->farmCount++) {
        if (task->farms[task->farmCount].id == 0) {
            break;
        }
    }
    task->farmChoice = FARM_CHOICE_NONE;
    task->state = MATCHING_START;
}

/* 0x020E296C End function of the task */
void Matching_End(void)
{
    Task_GetCurrent();
    gMatchingTask = 0;
}

/* 0x020E2988 Choice of a farm of the partner, visit there, choice of the own Digimon, the DigiEgg, and all that again if the player
 * likes */
void Matching_Task(void)
{
    MatchingTask *task = Task_GetCurrent();
    s32 answer;                 /* of the part of the screen that the state is about */

    switch (task->state) {
    case MATCHING_START:
        task->farmChoice = FARM_CHOICE_NONE;
        task->state = MATCHING_FARMS_OPEN;
        return;
    case MATCHING_FARMS_OPEN:
        /* after "No" to "End Match Up?" the backdrop is still there */
        if (task->farmChoice != FARM_CHOICE_BACK) {
            Matching_SetUpScreens();
            Font_LoadMain(FONT_00, -1, 15);
            Font_LoadSub(FONT_00, -1, 15);
            Backdrop_Start(4, 0, 0);
        }
        FarmStats_Open(FARM_STATS_MAIN | FARM_STATS_PARTNER, 2, task->partnerName);
        FarmInfo_Open(FARM_INFO_BACK | FARM_INFO_OK | FARM_INFO_OTHER_FARMS | FARM_INFO_OTHER_BACK_IMAGE, 0);
        FarmInfo_Set(&task->farms[task->farm], task->digimon, task->goods);
        FarmInfo_SetActive(FARM_INFO_PAUSED);
        if (task->farmChoice != FARM_CHOICE_BACK) {
            Screen_FadeIn(SCREEN_MAIN, 0, 4);
            Screen_FadeIn(SCREEN_SUB, 0, 4);
        }
        task->state = MATCHING_FARMS_FADE_IN;
        return;
    case MATCHING_FARMS_FADE_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        FarmInfo_SetActive(FARM_INFO_ACTIVE);
        task->farmChoice = FARM_CHOICE_NONE;
        task->state = MATCHING_FARMS;
        return;
    case MATCHING_FARMS:
        FarmStats_Set(FarmInfo_GetTab(), &task->farms[task->farm], task->digimon, task->goods);
        FarmInfo_Set(&task->farms[task->farm], task->digimon, task->goods);
        FarmInfo_SetPage(task->farm + 1, task->farmCount);
        answer = FarmInfo_GetInput();
        if (answer == FARM_INFO_PREVIOUS_FARM) {
            if (task->farmCount > 1) {
                task->farm = (task->farm + task->farmCount - 1) % task->farmCount;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            return;
        }
        if (answer == FARM_INFO_NEXT_FARM) {
            if (task->farmCount > 1) {
                task->farm = (task->farm + task->farmCount + 1) % task->farmCount;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            return;
        }
        if (answer == FARM_INFO_CONFIRMED) {
            task->farmChoice = FARM_CHOICE_VISIT;
            Sound_PlayEffect(SOUND_CONFIRM);
            FarmStats_Close(1, 0);
            FarmInfo_Close();
            task->state = MATCHING_FARMS_FADE_OUT;
            return;
        }
        if (answer == FARM_INFO_CANCELLED) {
            task->farmChoice = FARM_CHOICE_BACK;
            Sound_PlayEffect(SOUND_CANCEL);
            FarmStats_Close(1, 0);
            FarmInfo_Close();
            task->state = MATCHING_ASK_END;
        }
        return;
    case MATCHING_ASK_END:
        if (FarmStats_IsClosed() == 0 || FarmInfo_IsClosed() == 0) {
            return;
        }
        LinkDialog_Show(SYSTEM_TEXT_END_MATCHING, ANSWER_NO);
        task->state = MATCHING_ANSWER_END;
        return;
    case MATCHING_ANSWER_END:
        if (LinkDialog_IsMoving() == 1) {
            return;
        }
        answer = LinkDialog_GetAnswer(1);
        if (answer == ANSWER_WAITING) {
            return;
        }
        LinkDialog_Close();
        if (answer == ANSWER_YES) {
            task->state = MATCHING_FARMS_FADE_OUT;
        } else if (answer == ANSWER_NO) {
            task->state = MATCHING_FARMS_OPEN;
        }
        return;
    case MATCHING_FARMS_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = MATCHING_FARMS_CLOSE;
        return;
    case MATCHING_FARMS_CLOSE:
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        Backdrop_Stop();
        Font_ReleaseMain(FONT_00);
        Font_ReleaseSub(FONT_00);
        task->state = MATCHING_FARMS_CLOSED;
        return;
    case MATCHING_FARMS_CLOSED:
        if (Backdrop_IsOver() == 0 || FarmStats_IsClosed() == 0 || FarmInfo_IsClosed() == 0) {
            return;
        }
        if (task->farmChoice == FARM_CHOICE_BACK) {
            task->state = MATCHING_END;
            return;
        }
        task->state = MATCHING_VISIT_FARM;
        return;
    case MATCHING_VISIT_FARM:
        task->partnerDigimon = NULL;
        task->ownDigimon = NULL;
        PartnerFarm_Start(task->visitResult, &task->partnerDigimon, &task->farms[task->farm], task->digimon, task->goods);
        task->state = MATCHING_VISIT_FARM_WAIT;
        return;
    case MATCHING_VISIT_FARM_WAIT:
        answer = PartnerFarm_GetResult();
        task->visitResult = answer;
        if (answer == PARTNER_FARM_RUNNING) {
            return;
        }
        Matching_SetUpScreens();
        if (task->visitResult == PARTNER_FARM_CHANGE) {
            task->state = MATCHING_START;
        } else if (task->visitResult == PARTNER_FARM_OWN_DIGIMON) {
            task->state = MATCHING_OWN_DIGIMON;
        } else if (task->visitResult == PARTNER_FARM_CHOSEN) {
            if (task->partnerDigimon == NULL) {
                task->state = MATCHING_START;
            } else {
                task->state = MATCHING_LIST_OPEN;
            }
        }
        return;
    case MATCHING_OWN_DIGIMON:
        Matching_SetUpScreens();
        MoveDigimon_Open(gSaveData.digimon, gSaveData.farms, gSaveData.farmGoods, MOVE_DIGIMON_FAMILY_TREE);
        task->state = MATCHING_OWN_DIGIMON_WAIT;
        return;
    case MATCHING_OWN_DIGIMON_WAIT:
        if (MoveDigimon_IsClosed() != 0) {
            task->state = MATCHING_VISIT_FARM;
        }
        return;
    case MATCHING_LIST_OPEN:
        Matching_SetUpScreens();
        Character_StartSizedMain(256);
        Matching_LoadFonts();
        Backdrop_Start(4, 0, 0);
        task->list.pages = DIGIMON_LIST_EVERY_PAGE;
        task->list.page = DIGIMON_LIST_ALL;
        task->list.sort = DIGIMON_LIST_BY_PLACE;
        task->list.cursor = 0;
        task->list.top = 0;
        task->list.row = 0;
        DigimonList_Open(task->list, 2, 2, 0);
        DigimonList_SetMode(DIGIMON_LIST_PAUSED);
        DigimonInfo_OpenByIdMain(0, 7, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = MATCHING_LIST_FADE_IN;
        return;
    case MATCHING_LIST_FADE_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        task->ownDigimon = NULL;
        DigimonList_SetMode(DIGIMON_LIST_ACTIVE);
        task->state = MATCHING_LIST;
        return;
    case MATCHING_LIST:
        answer = DigimonList_GetAnswer();
        if (answer == DIGIMON_LIST_NOTHING) {
            return;
        }
        DigimonList_SetMode(DIGIMON_LIST_PAUSED);
        task->ownDigimon = NULL;
        if (answer == DIGIMON_LIST_CHOSEN) {
            task->ownDigimon = DigimonList_GetDigimon();
        }
        if (task->ownDigimon == NULL) {
            task->state = MATCHING_LIST_FADE_OUT;
        } else if (Digimon_GetFlags(task->ownDigimon) & DIGIMON_MATCHING_EGG) {
            Sound_PlayEffect(SOUND_ERROR);
            task->state = MATCHING_REFUSE_EGG;
        } else if (Digimon_GetFlags(task->ownDigimon) & DIGIMON_AWAY) {
            Sound_PlayEffect(SOUND_ERROR);
            task->state = MATCHING_REFUSE_AWAY;
        } else {
            task->state = MATCHING_ASK_MATCH;
        }
        return;
    case MATCHING_ASK_MATCH:
        TextInsert_SetText(0, Digimon_GetName(task->partnerDigimon));
        TextInsert_SetText(1, Digimon_GetName(task->ownDigimon));
        LinkDialog_Show(SYSTEM_TEXT_MATCH_THESE, ANSWER_YES);
        task->state = MATCHING_ANSWER_MATCH;
        return;
    case MATCHING_ANSWER_MATCH:
        if (LinkDialog_IsMoving() == 1) {
            return;
        }
        answer = LinkDialog_GetAnswer(1);
        if (answer == ANSWER_WAITING) {
            return;
        }
        LinkDialog_Close();
        if (answer == ANSWER_YES) {
            task->state = MATCHING_LIST_FADE_OUT;
            return;
        }
        task->state = MATCHING_LIST_FADE_IN;
        return;
    case MATCHING_REFUSE_EGG:
        LinkDialog_Show(SYSTEM_TEXT_NOT_WITH_EGG, LINK_DIALOG_NO_QUESTION);
        task->state = MATCHING_REFUSE_WAIT;
        return;
    case MATCHING_REFUSE_AWAY:
        LinkDialog_Show(SYSTEM_TEXT_NOT_WHILE_AWAY, LINK_DIALOG_NO_QUESTION);
        task->state = MATCHING_REFUSE_WAIT;
        return;
    case MATCHING_REFUSE_WAIT:
        if (LinkDialog_IsMoving() == 1 || LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            return;
        }
        LinkDialog_Close();
        task->state = MATCHING_LIST_FADE_IN;
        return;
    case MATCHING_LIST_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = MATCHING_LIST_CLOSE;
        return;
    case MATCHING_LIST_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        DigimonInfo_CloseMain();
        DigimonList_Close();
        Backdrop_Stop();
        Character_StopMain();
        Matching_ReleaseFonts();
        task->state = MATCHING_LIST_CLOSED;
        return;
    case MATCHING_LIST_CLOSED:
        if (DigimonList_IsClosed() == 0 || Backdrop_IsOver() == 0) {
            return;
        }
        if (task->ownDigimon == NULL) {
            task->state = MATCHING_VISIT_FARM;
            return;
        }
        task->state = MATCHING_EGG_OPEN;
        return;
    case MATCHING_EGG_OPEN:
        Matching_SetUpScreens();
        Character_StartSub();
        Backdrop_Start(5, 0, 0);
        task->eggKind = Egg_ChooseKind(task->ownDigimon, task->partnerDigimon);
        task->eggSize = Egg_DrawSize(task->ownDigimon, task->partnerDigimon);
        Egg_Create(task->eggKind, task->eggSize, task->ownDigimon, (u16 *)gSaveData.name, task->partnerDigimon,
                   task->partnerName);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = MATCHING_EGG_START_SCENE;
        return;
    case MATCHING_EGG_START_SCENE:
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        task->script = Script_Start(SCRIPT_MATCHING);
        Script_SetReg(task->script, SCRIPT_REG_PARTNER_DIGIMON, Species_GetCharacter(task->partnerDigimon->species));
        Script_SetReg(task->script, SCRIPT_REG_OWN_DIGIMON, Species_GetCharacter(task->ownDigimon->species));
        Script_SetReg(task->script, 2, 0);
        Script_SetReg(task->script, 3, 0);
        Script_SetReg(task->script, 4, 0);
        Script_SetReg(task->script, 5, 0);
        Script_SetReg(task->script, SCRIPT_REG_EGG, Species_GetCharacter(task->eggKind));
        EggSize_Start(task->eggSize, Species_GetName(task->eggKind));
        task->state = MATCHING_EGG_SCENE;
        return;
    case MATCHING_EGG_SCENE:
        if (Script_IsRunning(task->script) == 1) {
            return;
        }
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = MATCHING_EGG_CLOSE;
        return;
    case MATCHING_EGG_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Backdrop_Stop();
        task->state = MATCHING_EGG_CLOSED;
        return;
    case MATCHING_EGG_CLOSED:
        if (Backdrop_IsOver() == 0) {
            return;
        }
        Character_StopSub();
        task->state = MATCHING_AGAIN_OPEN;
        return;
    case MATCHING_AGAIN_OPEN:
        Matching_SetUpScreens();
        Font_LoadSub(FONT_00, -1, 15);
        Backdrop_Start(0, 0, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = MATCHING_AGAIN_ASK;
        return;
    case MATCHING_AGAIN_ASK:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        LinkDialog_Show(SYSTEM_TEXT_MATCH_AGAIN, ANSWER_YES);
        task->state = MATCHING_AGAIN_ANSWER;
        return;
    case MATCHING_AGAIN_ANSWER:
        if (LinkDialog_IsMoving() == 1) {
            return;
        }
        answer = LinkDialog_GetAnswer(0);
        if (answer == ANSWER_WAITING) {
            return;
        }
        LinkDialog_Close();
        /* both NULL = again */
        if (answer == ANSWER_YES) {
            task->partnerDigimon = NULL;
            task->ownDigimon = NULL;
        }
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = MATCHING_AGAIN_CLOSE;
        return;
    case MATCHING_AGAIN_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Backdrop_Stop();
        Font_ReleaseSub(FONT_00);
        task->state = MATCHING_AGAIN_CLOSED;
        return;
    case MATCHING_AGAIN_CLOSED:
        if (Backdrop_IsOver() == 0) {
            return;
        }
        if (task->partnerDigimon == NULL && task->ownDigimon == NULL) {
            task->state = MATCHING_START;
        } else {
            task->state = MATCHING_END;
        }
        return;
    case MATCHING_END:
        Task_EndById(gMatchingTask);
        return;
    }
}
