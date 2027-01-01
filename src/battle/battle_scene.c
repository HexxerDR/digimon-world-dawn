/* The two tasks around a battle: they save the map, start overlay 2, wait for the result and go back to the map; and the data of the
 * other player's team for wireless battles.
 *
 * arm9 0x020537DC-0x020540A4, 20 functions. No compiler flag. The 84 functions behind them are a file of their own, battle_values.c:
 * here every variable is loaded by its own address, there every variable is reached from 0x0216C5A8, the start of its .bss (-ipa file). */
#include "types.h"
#include "shared/battle.h"
#include "shared/battle_work.h"
#include "shared/characters.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/maps.h"
#include "shared/menu.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"

/* states of BattleScene_Task */
enum {
    BATTLE_SCENE_FADE_OUT = 0,
    BATTLE_SCENE_SAVE_MAP = 1,
    BATTLE_SCENE_CLEAR = 2,
    BATTLE_SCENE_LOAD = 3,
    BATTLE_SCENE_START = 4,
    BATTLE_SCENE_WAIT = 5,
    BATTLE_SCENE_RETURN = 10,
    BATTLE_SCENE_END = 1000
};

/* states of LinkBattleScene_Task */
enum {
    LINK_SCENE_FADE_OUT = 0,
    LINK_SCENE_SAVE_MAP = 1,
    LINK_SCENE_CLEAR = 2,
    LINK_SCENE_LOAD = 3,
    LINK_SCENE_CONNECT = 4,
    LINK_SCENE_WAIT_CONNECTED = 5,
    LINK_SCENE_CHOOSE_TEAM = 6,
    LINK_SCENE_WAIT_TEAM = 7,           /* when both are ready it starts the battle */
    LINK_SCENE_WAIT_BATTLE = 8,
    LINK_SCENE_DISCONNECT = 1000,
    LINK_SCENE_RETURN = 1001,
    LINK_SCENE_END = 1002
};

/* what the other player brings to a wireless battle */
enum {
    LINK_OPPONENT_DIGIMON = 3,
    LINK_OPPONENT_PLACES = 5            /* of the formation */
};

/* two lists that are only cleared */
enum {
    BATTLE_SCENE_WORDS = 6,
    BATTLE_SCENE_DROPS = 5
};

enum {
    FLAG_BATTLE_LOST = 0xc25,           /* guess: only set here, after a defeat */
    COLOR_WHITE = 0x7fff
};

typedef struct {
    u8 pad0[0x1c];
    s32 state;                          /* 0x1c: BATTLE_SCENE_... */
    s32 wait;                           /* 0x20: frames */
} BattleSceneTask;
typedef struct {
    u8 pad0[0x1c];
    s32 state;                          /* 0x1c: LINK_SCENE_... */
    s32 wait;                           /* 0x20: frames */
} LinkBattleSceneTask;

/* one piece of equipment of the opponent */
typedef struct {
    s32 digimonId;                      /* who wears it, 0 = free entry */
    u16 kind;                           /* NO_ITEM = none */
    u16 pad6;
} LinkOpponentEquip;

/* 0216C0F8 */
typedef struct {
    u8 cleared;                         /* only set to 0 before a battle, nothing reads it */
    u8 result;                          /* BATTLE_RUNNING, BATTLE_ENDED, BATTLE_BROKEN_OFF */
} BattleResultBytes;

typedef struct {
    u8 side[4];                         /* 0 = player, 1 = opponent; two more bytes that nothing uses */
} LinkHandicaps;

/* own function that is used before its definition */
void BattleScene_ClearDrops(void);

/* .bss, in reverse address order */
/* 0x0216C5A4 */
LinkHandicaps gLinkHandicaps;
/* 0x0216C178 */
DigimonData gLinkOpponentDigimon[LINK_OPPONENT_DIGIMON];
/* 0x0216C160 */
LinkOpponentEquip gLinkOpponentEquip3[LINK_OPPONENT_DIGIMON];
/* 0x0216C148 cleared before a battle, nothing reads them */
u32 gBattleSceneWords[BATTLE_SCENE_WORDS];
/* 0x0216C130 */
LinkOpponentEquip gLinkOpponentEquip1[LINK_OPPONENT_DIGIMON];
/* 0x0216C118 */
LinkOpponentEquip gLinkOpponentEquip2[LINK_OPPONENT_DIGIMON];
/* 0x0216C104 ids by battle position, 0 = empty */
u32 gLinkOpponentFormation[LINK_OPPONENT_PLACES];
/* 0x0216C0FA set to "no item" before a battle, nothing reads them */
u16 gBattleSceneDrops[BATTLE_SCENE_DROPS];
/* 0x0216C0F8 */
BattleResultBytes gBattleResult;

/* 0x020537DC task of a battle against enemies, made by a script command: fades out, saves the map, runs the battle of overlay 2 and
   goes back to the map. A lost battle sets four event flags, except with BATTLE_FLAG_LOSS_ALLOWED. */
void BattleScene_Task(void)
{
    BattleSceneTask *task;
    Battle *battle;
    u8 i;
    u32 isDefeat;

    task = Task_GetCurrent();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case BATTLE_SCENE_FADE_OUT:
        if (Palette_IsAnyFading() == 0) {
            Script_Stop();
            Overlay_Load(OVERLAY_BATTLE);
            Sound_PlayEffect(SOUND_BATTLE_START);
            Screen_FadeOutMain(COLOR_WHITE, 0, 4);
            Screen_FadeOutSub(COLOR_WHITE, 0, 4);
            task->state++;
        }
        return;
    case BATTLE_SCENE_SAVE_MAP:
        if (Palette_IsFadingMain(-1) == 1) {
            return;
        }
        if (Palette_IsFadingSub(-1) == 1) {
            return;
        }
        Palette_LockMain();
        Palette_LockSub();
        Map_Save();
        Character_SaveAll();
        task->state++;
        return;
    case BATTLE_SCENE_CLEAR:
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        for (i = 0; i < BATTLE_SCENE_WORDS; i++) {
            gBattleSceneWords[i] = 0;
        }
        gBattleResult.cleared = 0;
        BattleScene_ClearDrops();
        task->state++;
        return;
    case BATTLE_SCENE_LOAD:
        Overlay_Load(OVERLAY_OV01);
        task->state++;
        /* fall through */
    case BATTLE_SCENE_START:
        Battle_Start(0);
        task->state++;
        return;
    case BATTLE_SCENE_WAIT:
        if (gBattleResult.result != BATTLE_RUNNING) {
            task->state = BATTLE_SCENE_RETURN;
        }
        return;
    case BATTLE_SCENE_RETURN:
        Screen_ClearMain();
        Screen_ClearSub();
        battle = Battle_Get();
        Script_SetVar(SCRIPT_VAR_BATTLE_OUTCOME, battle->result);
        isDefeat = 0;
        /* "? 1 : ..": the ROM makes a 0 or 1 of both tests of the flags and then tests that */
        if (battle->result == BATTLE_LOST && ((BattleSetup_GetFlags() & BATTLE_FLAG_LOSS_ALLOWED) == 0 ? 1 : isDefeat)) {
            Flag_Set(FLAG_BATTLE_LOST);
            Flag_Set(FLAG_PLAYER_STOPPED);
            Flag_Set(FLAG_FOLLOWERS_STOPPED);
            Flag_Set(FLAG_NO_MENU);
            isDefeat = 1;
        }
        Overlay_Load(OVERLAY_MAP);
        Overlay_Load(OVERLAY_OV04_ALIAS);
        Map_Restore();
        if (isDefeat == 0 && ((BattleSetup_GetFlags() & BATTLE_FLAG_NO_FADE_IN) != 0 ? 1 : 0)) {
            Palette_LockSub();
        } else {
            if (isDefeat == 1) {
                Character_HideSub(3);
                Character_HideSub(2);
                Character_HideSub(1);
            }
            Screen_FadeInMain(0, 0, 4);
            Screen_FadeInSub(0, 0, 4);
            task->wait = 32;
        }
        task->state = BATTLE_SCENE_END;
        return;
    case BATTLE_SCENE_END:
        Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MAP_BACK);
        Task_End(task);
        Script_Resume();
        Map_StartColorsSub();
        BattleSetup_SetLockedCommands(0);
        return;
    }
}

/* 0x02053ABC task of a wireless battle, made by a script command: overlay 2 makes the connection and lets the player choose the team;
   after the battle it starts again with the team when both want that */
void LinkBattleScene_Task(void)
{
    LinkBattleSceneTask *task;
    s32 answer;
    Battle *battle;

    task = Task_GetCurrent();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case LINK_SCENE_FADE_OUT:
        Script_Stop();
        Overlay_Load(OVERLAY_BATTLE);
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        task->wait = 32;
        task->state++;
        break;
    case LINK_SCENE_SAVE_MAP:
        Map_Save();
        Character_SaveAll();
        task->state++;
        break;
    case LINK_SCENE_CLEAR:
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        task->state++;
        break;
    case LINK_SCENE_LOAD:
        Overlay_Load(OVERLAY_OV01);
        task->state++;
        /* fall through */
    case LINK_SCENE_CONNECT:
        LinkBattleSetup_Connect();
        task->state++;
        break;
    case LINK_SCENE_WAIT_CONNECTED:
        answer = LinkBattleSetup_GetConnectResult();
        if (answer == 1) {
            Screen_ClearVideoMain();
            Screen_ClearVideoSub();
            task->state++;
        } else if (answer == 2) {
            task->state = LINK_SCENE_DISCONNECT;
        }
        break;
    case LINK_SCENE_CHOOSE_TEAM:
        Palette_LockMain();
        Palette_LockSub();
        LinkBattleSetup_Start();
        task->state++;
        break;
    case LINK_SCENE_WAIT_TEAM:
        answer = LinkBattleSetup_GetResult();
        if (answer == 1) {
            BattleSetup_SetFlags(BATTLE_FLAG_LINK | BATTLE_FLAG_ACTIVE_ONLY | BATTLE_FLAG_NOT_RANDOM | BATTLE_FLAG_NO_REWARDS);
            BattleSetup_SetBackground(0x41);
            BattleSetup_SetMusic(0xf);
            Palette_LockMain();
            Palette_LockSub();
            Battle_Start(0);
            task->state++;
        } else if (answer == 2) {
            task->state = LINK_SCENE_DISCONNECT;
        }
        break;
    case LINK_SCENE_WAIT_BATTLE:
        answer = gBattleResult.result;
        if (answer == BATTLE_ENDED) {
            Screen_ClearMain();
            Screen_ClearSub();
            battle = Battle_Get();
            if (battle->playAgain[0] == 1) {
                task->state = LINK_SCENE_CHOOSE_TEAM;
                return;
            }
            Script_SetVar(SCRIPT_VAR_BATTLE_OUTCOME, battle->result);
            task->state = LINK_SCENE_DISCONNECT;
        } else if (answer == BATTLE_BROKEN_OFF) {
            task->state = LINK_SCENE_DISCONNECT;
        }
        break;
    case LINK_SCENE_DISCONNECT:
        LinkStub_Close();
        Palette_LockMain();
        Palette_LockSub();
        task->state++;
        break;
    case LINK_SCENE_RETURN:
        if (LinkStub_IsClosed() == 0) {
            return;
        }
        Screen_ClearMain();
        Screen_ClearSub();
        Overlay_Load(OVERLAY_MAP);
        Overlay_Load(OVERLAY_OV04_ALIAS);
        Map_Restore();
        Palette_UnlockMain();
        Palette_UnlockSub();
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        task->wait = 32;
        task->state = LINK_SCENE_END;
        break;
    case LINK_SCENE_END:
        Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MAP_BACK);
        Task_End(task);
        Script_Resume();
        Map_StartColorsSub();
        break;
    }
}

/* 0x02053D9C writes what the two tasks above wait for: BATTLE_ENDED or BATTLE_BROKEN_OFF */
void Battle_SetResult(u8 result)
{
    gBattleResult.result = result;
}

/* 0x02053DAC BATTLE_RUNNING while the battle goes on */
u8 Battle_GetResult(void)
{
    return gBattleResult.result;
}

/* 0x02053DBC forgets the opponent of the last wireless battle */
void LinkOpponent_Clear(void)
{
    s32 i;

    for (i = 0; i < LINK_OPPONENT_PLACES; i++) {
        gLinkOpponentFormation[i] = 0;
    }
    for (i = 0; i < LINK_OPPONENT_DIGIMON; i++) {
        gLinkOpponentEquip1[i].digimonId = 0;
        gLinkOpponentDigimon[i].id = 0;
        gLinkOpponentEquip2[i].digimonId = 0;
        gLinkOpponentEquip3[i].digimonId = 0;
    }
}

/* 0x02053E28 the ids of the opponent's Digimon by battle position */
void *LinkOpponent_GetFormation(void)
{
    return gLinkOpponentFormation;
}

/* 0x02053E34 takes the five ids by battle position; 0 = empty */
void LinkOpponent_SetFormation(const void *ids) {
    const u32 *src = ids;
    s32 i;

    for (i = 0; i < LINK_OPPONENT_PLACES; i++, src++) {
        gLinkOpponentFormation[i] = *src;
    }
}

/* 0x02053E58 the opponent's Digimon number 0 to 2 */
void *LinkOpponent_GetDigimon(s8 index)
{
    return &gLinkOpponentDigimon[index];
}

/* 0x02053E6C the opponent's Digimon with this id, or 0 */
void *LinkOpponent_FindDigimon(s32 id)
{
    s32 i;

    for (i = 0; i < LINK_OPPONENT_DIGIMON; i++) {
        if (id == gLinkOpponentDigimon[i].id) {
            return &gLinkOpponentDigimon[i];
        }
    }
    return 0;
}

/* 0x02053EAC takes a copy of the opponent's Digimon number 0 to 2 */
void LinkOpponent_SetDigimon(s8 index, const void *digimon)
{
    memcpy(&gLinkOpponentDigimon[index], digimon, sizeof(DigimonData));
}

/* 0x02053EC8 kind of the first equipment of one of the opponent's Digimon, or NO_ITEM */
u16 LinkOpponent_GetEquip1(s32 digimonId)
{
    s32 i;
    LinkOpponentEquip *equip = gLinkOpponentEquip1;

    for (i = 0; i < LINK_OPPONENT_DIGIMON; i++, equip++) {
        if (equip->digimonId == digimonId) {
            return equip->kind;
        }
    }
    return NO_ITEM;
}

/* 0x02053F00 stores the first equipment of one of the opponent's Digimon; 0 = no free entry */
s32 LinkOpponent_AddEquip1(s32 digimonId, u16 kind)
{
    s32 i;
    LinkOpponentEquip *equip = gLinkOpponentEquip1;

    for (i = 0; i < LINK_OPPONENT_DIGIMON; i++, equip++) {
        if (equip->digimonId == 0) {
            equip->digimonId = digimonId;
            equip->kind = kind;
            return 1;
        }
    }
    return 0;
}

/* 0x02053F40 LinkOpponent_GetEquip1 for the second equipment */
u16 LinkOpponent_GetEquip2(s32 digimonId)
{
    s32 i;
    LinkOpponentEquip *equip = gLinkOpponentEquip2;

    for (i = 0; i < LINK_OPPONENT_DIGIMON; i++, equip++) {
        if (equip->digimonId == digimonId) {
            return equip->kind;
        }
    }
    return NO_ITEM;
}

/* 0x02053F78 LinkOpponent_AddEquip1 for the second equipment */
s32 LinkOpponent_AddEquip2(s32 digimonId, u16 kind)
{
    s32 i;
    LinkOpponentEquip *equip = gLinkOpponentEquip2;

    for (i = 0; i < LINK_OPPONENT_DIGIMON; i++, equip++) {
        if (equip->digimonId == 0) {
            equip->digimonId = digimonId;
            equip->kind = kind;
            return 1;
        }
    }
    return 0;
}

/* 0x02053FB8 LinkOpponent_GetEquip1 for the third equipment */
u16 LinkOpponent_GetEquip3(s32 digimonId)
{
    s32 i;
    LinkOpponentEquip *equip = gLinkOpponentEquip3;

    for (i = 0; i < LINK_OPPONENT_DIGIMON; i++, equip++) {
        if (equip->digimonId == digimonId) {
            return equip->kind;
        }
    }
    return NO_ITEM;
}

/* 0x02053FF0 LinkOpponent_AddEquip1 for the third equipment */
s32 LinkOpponent_AddEquip3(s32 digimonId, u16 kind)
{
    s32 i;
    LinkOpponentEquip *equip = gLinkOpponentEquip3;

    for (i = 0; i < LINK_OPPONENT_DIGIMON; i++, equip++) {
        if (equip->digimonId == 0) {
            equip->digimonId = digimonId;
            equip->kind = kind;
            return 1;
        }
    }
    return 0;
}

/* 0x02054030 handicap of a side of the wireless battle (0 = player, 1 = opponent): 0 to 3 for 100, 90, 70 and 50 percent */
u8 LinkBattle_GetHandicap(s32 side)
{
    return gLinkHandicaps.side[side];
}

/* 0x02054040 */
void LinkBattle_SetHandicap(s32 side, u8 handicap)
{
    gLinkHandicaps.side[side] = handicap;
}

/* 0x02054050 puts an item into the bag; when it does not fit, the script gets its number (Script_SetNewItem), and item_show lets the
   player choose */
void Bag_AddOrOffer(u16 item) {
    if (Bag_AddItems(item, 1) != 0) {
        Script_SetNewItem(item);
    }
}

/* 0x02054074 empties a list of dropped items that nothing reads */
void BattleScene_ClearDrops(void)
{
    u8 i;

    for (i = 0; i < BATTLE_SCENE_DROPS; i++) {
        gBattleSceneDrops[i] = NO_ITEM;
    }
}
