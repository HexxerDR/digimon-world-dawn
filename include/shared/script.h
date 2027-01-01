/* The scripts: threads, variables, modes. */
#ifndef SHARED_SCRIPT_H
#define SHARED_SCRIPT_H
#include "types.h"

/* ---- constants ---- */

/* Variables of all scripts, for Script_SetVar and Script_GetVar. The scripts write the same numbers with 16 bits: 0x8009 for the first
 * one, so -0x7ff7 here. gScriptVars has them from 0 on */
enum {
    SCRIPT_VAR_OFFSET = 0x7ff7,         /* number + this = place in gScriptVars */
    SCRIPT_VAR_AREA_MAIN = -0x7ff6,     /* 0x800A area of the main screen that the player has touched */
    SCRIPT_VAR_TOUCHED = -0x7ff5,       /* 0x800B area, or character from 100 on, whose script call_touched runs; -1 = none */
    SCRIPT_VAR_ARRIVAL_MAIN = -0x7ff4,  /* 0x800C area where the player arrives, main screen */
    SCRIPT_VAR_ARRIVAL = -0x7ff3,       /* 0x800D the same on the sub screen */
    SCRIPT_VAR_MODE = -0x7fee,          /* 0x8012 SCRIPT_MODE_... */
    SCRIPT_VAR_ANSWER = -0x7fed,        /* 0x8013 answer of ask, ask_two: 0, 1, -1 = cancelled */
    SCRIPT_VAR_PACK = -0x7fe7,          /* 0x8019 the pack of Digimon that the player chose for the new game */
    SCRIPT_VAR_BATTLE_UNUSED = -0x7fe6, /* 0x801A set to 0 before every battle; no script reads it */
    SCRIPT_VAR_BATTLE_OUTCOME = -0x7fe5,        /* 0x801B 0 = won, 1 = lost, 2 = fled */
    SCRIPT_VAR_PARTY_SPOKE = -0x7fe3,   /* 0x801D 1 = a Digimon of the party has spoken: the quest does not go on by itself */
    SCRIPT_VAR_NOTICE_ANSWER = -0x7fe1, /* 0x801F answer of ask_notice, choose_place and notice_text */
    SCRIPT_VAR_MENU = -0x7fe0,          /* 0x8020 SCRIPT_MENU_..., with SCRIPT_MODE_MENU; load_game: 1 = there is a game, 0 = none, -1 = error */
    SCRIPT_VAR_FARM = -0x7fdf,          /* 0x8021 the farm that farm_new made */
    SCRIPT_VAR_TITLE_CHOICE = -0x7fde,  /* 0x8022 what the player chose in the title menu */
    SCRIPT_VAR_QUEST = -0x7fdd,         /* 0x8023 */
    SCRIPT_VAR_DESTINATION = -0x7fdc,   /* 0x8024 answer of choose_destination, -1 = none */
    SCRIPT_VAR_SCENE_PARAMETER = -0x7fd9        /* 0x8027 Script_GetSceneParameter */
};

/* SCRIPT_VAR_MODE: what the script that runs with every map does next */
enum {
    SCRIPT_MODE_MAP_BACK = 1,           /* a menu or battle is over, the map is there again */
    SCRIPT_MODE_WALK = 2,               /* the player walks about */
    SCRIPT_MODE_MENU = 0x13             /* it shall open the menu SCRIPT_VAR_MENU */
};

/* SCRIPT_VAR_MENU */
enum {
    SCRIPT_MENU_MAIN = 0,
    SCRIPT_MENU_BATTLE = 1,
    SCRIPT_MENU_SHOP = 2,
    SCRIPT_MENU_FARM_PC = 3,
    SCRIPT_MENU_NONE_4 = 4,             /* the script has nothing for this number */
    SCRIPT_MENU_FARM_TRAINING = 5,
    SCRIPT_MENU_LINK_BATTLE = 0xd,
    SCRIPT_MENU_NAME_ENTRY = 0xe,
    SCRIPT_MENU_CREDITS = 0xf,          /* command scene with 3, CreditsScene_Start */
    SCRIPT_MENU_DESTINATION = 0x10,
    SCRIPT_MENU_DIGILAB = 0x11,         /* scene with 0, SCENE_DIGILAB */
    SCRIPT_MENU_QUESTS = 0x12,          /* scene with 4, QuestMenu_StartByScript */
    SCRIPT_MENU_ACCESS_COUNTER = 0x13   /* scene with 5, AccessCounter_StartByScript */
};

/* gScriptBoxState: the message boxes of the two screens */
enum {
    SCRIPT_BOX_MAIN = 1,
    SCRIPT_BOX_SUB = 2,
    SCRIPT_BOX_OPENING_MAIN = 4,
    SCRIPT_BOX_OPENING_SUB = 8
};

/* ---- variables ---- */

extern s32 gScriptFileData[];       /* overlay 4, which holds only the script file: a list of offsets, then the commands */

extern u16 gScriptBoxState;         /* SCRIPT_BOX_... */
extern s32 gTypedTextTaskMain;      /* the task that types text into the box of the main screen */
extern s16 gScriptVars[0x40];       /* by number + SCRIPT_VAR_OFFSET */

/* ---- functions, by the file that defines them ---- */

/* script/script_commands.c */
void Script_Init(void);
/* id: number of a thread */
void *Script_GetTask(void);
void Script_Stop(void);
void Script_Resume(void);
u8 Script_Start(s32 map); /* returns the number of the thread */
s32 Script_FindMap(s32 script);
s32 Script_GetMapScript(s32 map);
void Script_SetPlace(void *p, s32 script); /* p: the thread */
s32 Script_StartFrom(s32 map, s32 i);
void Script_EndThread(u8 id);
void Script_SetVar(s32 number, s16 value); /* SCRIPT_VAR_... */
s32 Script_GetVar(s32 number);
s16 Script_IsRunning(u8 id);
void Script_Sleep(u8 id);
void Script_DarkenSub(void);
void Script_BrightenSub(void);
s32 Script_GetSceneParameter(void);
s32 Script_IsFadingMain(void);
void Script_Wake(u8 id);
void Script_SetReg(s32 id, s32 reg, s16 value);
void Script_SetSpriteSub(s32 id, u16 sprite);
void Script_SetNewItem(u16 item);

#endif
