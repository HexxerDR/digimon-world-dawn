/* arm9 0x020CB754-0x020CCEE8, 49 functions: the scene switch, the drifting Digimon and the sprite list of the menus, then small helpers
 * for screens, keys and icons. Functions are in ROM order.
 *   .data 0x0212CE80-0x0212CEA0, .bss 0x021F7C24-0x021F7F80
 * The file begins here because 0x020CC4C8 reaches list and count from 0x021F7C24, the start of this file's variables; with the word
 * 0x021F7C20 of the map scene in the same file it would reach them from there. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digilab.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"

/* SceneTask.step in Scene_Task */
enum {
    SCENE_FADE_OUT = 0,
    SCENE_SAVE_MAP = 1,
    SCENE_CLEAR_MAP = 2,
    SCENE_START_SCREEN = 3,
    SCENE_WAIT_FOR_SCREEN = 4,          /* then the map comes back */
    SCENE_WAIT_FOR_MAP = 5,
    SCENE_END = 6
};

enum {
    NO_SCRIPT_THREAD = 0xff             /* SceneTask.scriptThread */
};

/* DigiLabTask.status; the first three are in overlay 8 */
enum {
    DIGILAB_START = 0,
    DIGILAB_RUN = 1,
    DIGILAB_END = 2,
    DIGILAB_IDLE = 3,
    DIGILAB_DIGICONVERT_LIST = 4,
    DIGILAB_DIGIVOLUTION_SCREEN = 5
};

/* DigiLabTask.state while one of the last two runs */
enum {
    SUBSCREEN_OPEN = 0,
    SUBSCREEN_WAIT = 1,
    SUBSCREEN_CLOSE = 2
};

/* ScreenTask.step of the three screens of overlay 13 */
enum {
    SCREEN_STEP_INIT = 0,
    SCREEN_STEP_RUN = 1,
    SCREEN_STEP_END = 2,
    SCREEN_STEP_OVER = 3
};

/* sDrifterStep */
enum {
    DRIFTERS_STEP_CREATE = 0,
    DRIFTERS_STEP_WALK = 1,
    DRIFTERS_STEP_GONE = 2
};

/* the drifting Digimon, sizes in pixels */
enum {
    DRIFTER_COUNT = 16,
    DRIFTER_MARGIN = 32,                /* so far outside of the screen one is sent to another edge */
    DRIFTER_SIZE = 16                   /* two that are nearer than this in x and y meet */
};

enum {
    MENU_SPRITE_MAX = 56,
    NEW_ENTRIES_COPIED = 7,             /* Scene_SetNewEntries */
    FADE_SPEED_MAX = 0x1f               /* the picture is there or gone at once */
};

/* First species of each stage; Species_GetFormAtStage counts the stages from 1, 0 = people and things */
enum {
    SPECIES_FIRST_ROOKIE = 0x61,
    SPECIES_FIRST_CHAMPION = 0xa8,
    SPECIES_FIRST_ULTIMATE = 0x120,
    SPECIES_FIRST_MEGA = 0x191,
    SPECIES_MEGA_END = 0x1f6
};

/* Animations of the icons */
enum {
    FAMILY_COUNT = 10,
    FAMILY_ICON_UNKNOWN = 8,
    STAGE_COUNT = 6,
    STAGE_ICON_EGG = 17,                /* a DigiEgg out of Matching, also for a stage that does not exist */
    STATE_ICON_AWAY = 14,
    STATE_ICON_GUEST = 15,
    STATE_ICON_QUEST = 16,
    STATE_ICON_NONE = -1
};

/* MenuSpriteSlot.flags */
enum {
    MENU_SPRITE_SHOWN = 1,
    MENU_SPRITE_NEW_ANIM = 2
};

typedef struct MenuSpriteSlot {
    s32 sprite;
    u16 flags;          /* 0x04: MENU_SPRITE_... */
    u16 anim;           /* the new animation */
    u16 unread8;        /* set to 0xffff, nobody reads it */
    u8 padA[2];
} MenuSpriteSlot;

/* MapCharacter of characters.c, only the members used here */
typedef struct MapCharacterView {
    u16 xFraction;
    s16 x;
    u16 yFraction;
    s16 y;
    u8 pad8[0x12 - 8];
    s16 velX;           /* 0x12: high half, pixels in a frame */
    u8 pad14[2];
    s16 velY;           /* 0x16 */
    u8 pad18[0x84 - 0x18];
    u16 priority;       /* 0x84 */
} MapCharacterView;

/* work area of Scene_Task and Drifters_Task */
typedef struct SceneTask {
    u8 pad0[0x1c];
    s32 step;           /* 0x1c: SCENE_FADE_OUT to SCENE_END */
    s32 wait;           /* 0x20: frames before it goes on; it is only ever set to 0 */
    u8 pad24[0x64 - 0x24];
    u8 scriptThread;    /* 0x64: goes to Script_Wake at the end; it is only ever set to NO_SCRIPT_THREAD */
} SceneTask;

/* work area of the screens of overlay 13, only the members used here */
typedef struct NewEntryTask {
    u8 pad0[0x60];
    u16 phase;          /* 0x60: only set to 0 here; the task of ov13 has its phase there */
    u8 pad62[2];
    u16 step;           /* 0x64: SCREEN_STEP_... */
    u8 pad66[0x28];
    u16 done;           /* 0x8e: set by the screen */
} ScreenTask;

/* work area of the DigiLab PC (the scene of overlay 8), only the members used here */
typedef struct DigiLabTask {
    u8 pad0[0x7c];
    s32 slot;           /* 0x7c: place of the Digimon in SaveData.digimon */
    u8 pad80[0xc4 - 0x80];
    u16 timer;          /* 0xc4 */
    u8 padC6[2];
    u8 unreadC8;        /* these two and unreadD9 are set at the start, nobody reads them */
    u8 unreadC9;
    u8 padCA[0xd6 - 0xca];
    u8 step;            /* 0xd6 */
    u8 state;           /* 0xd7: SUBSCREEN_... */
    u8 status;          /* 0xd8: which of the screens runs, DIGILAB_... */
    u8 unreadD9;
} DigiLabTask;

/* All with a value: then the compiler puts them into one section and reaches them from its start. It sorts them by size; equal sizes come
 * out in an order of their own, which is why they do not stand here in the order of their addresses */
/* 0x021F7C25 the sprite list is shown */
static u8 sMenuSpritesOn = 0;
/* 0x021F7C24 state of the scene: SCENE_SCREEN_DONE, SCENE_OVER, 0 = it runs */
u8 gSceneState = 0;
/* 0x021F7C28 step of Drifters_Update, DRIFTERS_STEP_... */
static u16 sDrifterStep = 0;
/* 0x021F7C2A DRIFTERS_... */
static u16 sDrifterFlags = 0;
/* 0x021F7C26 kind of the scene, SCENE_DIGILAB to SCENE_NEW_GOODS */
static u16 sSceneKind = 0;
/* 0x021F7C34 the Digimon that learns the new moves, a DigimonData */
static void *sNewMovesDigimon = 0;
/* 0x021F7C2C entries of the sprite list */
static u32 sMenuSpriteCount = 0;
/* 0x021F7C30 the sprite list that the menu gave */
static MenuSprite *sMenuSpriteList = 0;
/* 0x021F7C38 what is new: moves, or the item or the goods. Overlay 13 reads them */
u16 gSceneNewEntries[4] = { 0 };
/* 0x021F7C40 the characters of the drifting Digimon */
static u16 sDrifterCharacters[DRIFTER_COUNT] = { 0 };
/* 0x021F7C60 their directions, 1 or -1 */
static s16 sDrifterDirY[DRIFTER_COUNT] = { 0 };
/* 0x021F7C80 */
static s16 sDrifterDirX[DRIFTER_COUNT] = { 0 };
/* 0x021F7CA0 bits: the others that each one has met since it came onto the screen */
static s32 sDrifterHits[DRIFTER_COUNT] = { 0 };
/* 0x021F7CE0 the sprites of the sprite list */
static MenuSpriteSlot sMenuSpriteSlots[MENU_SPRITE_MAX] = { 0 };

/* 0x0212CE80 animation of the icon by STAGE_...; the sixth stage looks like Ultimate */
static s16 sStageIconAnims[STAGE_COUNT] = { 18, 19, 20, 21, 22, 21 };
/* 0x0212CE8C animation of the icon by FAMILY_... */
static s16 sFamilyIconAnims[FAMILY_COUNT] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 8 };

void DigiLab_OpenTask(void);
void DigiLab_Task(void);
void DigiLab_RunDigiconvertList(DigiLabTask *task);
void DigiLab_RunDigivolutionScreen(DigiLabTask *task);
void Drifters_Task(void);
void MoveScreen_Task(void);
void EquipScreen_Start(void);
void EquipScreen_Task(void);
void GoodsScreen_Start(void);
void GoodsScreen_Task(void);

/* 0x020CB754 leaves the map for a screen and comes back to it. kind: SCENE_... */
void Scene_Start(s32 kind)
{
    SceneTask *task;

    sSceneKind = kind;
    task = Task_Create(Scene_Task, 0x119);
    task->step = SCENE_FADE_OUT;
    task->wait = 0;
    task->scriptThread = NO_SCRIPT_THREAD;
}

/* 0x020CB790 fades out, puts the map away, starts the screen, waits for SCENE_SCREEN_DONE and brings the map back */
void Scene_Task(void)
{
    SceneTask *task = Task_GetCurrent();
    s32 wait = task->wait;

    if (wait > 0) {
        task->wait = wait - 1;
        return;
    }
    switch (task->step) {
    case SCENE_FADE_OUT:
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        gSceneState = 0;
        task->step++;
        break;
    case SCENE_SAVE_MAP:
        if (Palette_IsAnyFading() != 0) {
            return;
        }
        Palette_LockMain();
        Palette_LockSub();
        Map_Save();
        Character_SaveAll();
        task->step++;
        break;
    case SCENE_CLEAR_MAP:
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_StopSub();
        MapSprite_EndSub();
        Map_EndTaskSub();
        task->step++;
        break;
    case SCENE_START_SCREEN:
        if (sSceneKind == SCENE_DIGILAB) {
            Overlay_Load(OVERLAY_OV08);
            DigiLab_OpenTask();
        } else if (sSceneKind == SCENE_NEW_MOVES) {
            MoveScreen_Start();
        } else if (sSceneKind == SCENE_NEW_EQUIP) {
            EquipScreen_Start();
        } else if (sSceneKind == SCENE_NEW_GOODS) {
            GoodsScreen_Start();
        }
        task->step++;
        break;
    case SCENE_WAIT_FOR_SCREEN:
        if (gSceneState != SCENE_SCREEN_DONE) {
            return;
        }
        Overlay_Load(OVERLAY_MAP);
        Overlay_Load(OVERLAY_OV06);
        Screen_ClearMain();
        Screen_ClearSub();
        Map_Restore();
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        task->step++;
        break;
    case SCENE_WAIT_FOR_MAP:
        if (Palette_IsAnyFading() != 0) {
            return;
        }
        Map_StartColorsSub();
        task->step++;
        break;
    case SCENE_END:
        Task_End(task);
        gSceneState = SCENE_OVER;
        sSceneKind = 0;
        if (task->scriptThread == NO_SCRIPT_THREAD) {
            return;
        }
        Script_Wake(task->scriptThread);
        break;
    }
}

/* 0x020CB970 is the map back? */
u8 Scene_IsOver(void)
{
    return gSceneState == SCENE_OVER;
}

/* 0x020CB990 SCENE_DIGILAB: starts the task of the DigiLab PC */
void DigiLab_OpenTask(void)
{
    DigiLabTask *task = Task_Create(DigiLab_Task, 0x118);

    task->step = 0;
    task->status = DIGILAB_START;
    task->unreadD9 = 0;
    task->timer = 0;
    task->unreadC8 = 9;
    task->unreadC9 = 0;
}

/* 0x020CB9C8 runs the screen that is open */
void DigiLab_Task(void)
{
    DigiLabTask *task = Task_GetCurrent();

    switch (task->status) {
    case DIGILAB_START:
        DigiLab_Start(task);
        break;
    case DIGILAB_RUN:
        DigiLab_Run(task);
        break;
    case DIGILAB_END:
        DigiLab_End(task);
        break;
    case DIGILAB_IDLE:
        break;
    case DIGILAB_DIGICONVERT_LIST:
        DigiLab_RunDigiconvertList(task);
        break;
    case DIGILAB_DIGIVOLUTION_SCREEN:
        DigiLab_RunDigivolutionScreen(task);
        break;
    }
}

/* 0x020CBA20 opens the species list of overlay 11 and comes back to the menu of the DigiLab PC */
void DigiLab_RunDigiconvertList(DigiLabTask *task)
{
    if (task->state == SUBSCREEN_OPEN) {
        Overlay_Load(OVERLAY_OV06);
        task->state++;
        Sound_PlayMusic(MUSIC_CHANGE);
        DigiconvertList_Open();
    } else if (task->state == SUBSCREEN_WAIT) {
        if (DigiconvertList_IsClosed() != 0) {
            task->state++;
        }
    } else if (task->state == SUBSCREEN_CLOSE) {
        Overlay_Load(OVERLAY_OV08);
        task->state = SUBSCREEN_OPEN;
        task->status = DIGILAB_START;
    }
}

/* 0x020CBA9C the status screen of the Digimon in task->slot, then back */
void DigiLab_RunDigivolutionScreen(DigiLabTask *task)
{
    if (task->state == SUBSCREEN_OPEN) {
        Overlay_Load(OVERLAY_OV07);
        Screen_SetMode(9);
        task->state++;
        MenuPanels_Start();
        Sound_PlayMusic(MUSIC_CHANGE);
        DigivolutionScreen_Open(&gSaveData.digimon[task->slot]);
    } else if (task->state == SUBSCREEN_WAIT) {
        if (DigivolutionScreen_IsClosed() == 1) {
            task->state++;
        }
    } else if (task->state == SUBSCREEN_CLOSE) {
        MenuPanels_Stop();
        Overlay_Load(OVERLAY_MAP);
        Overlay_Load(OVERLAY_OV08);
        task->state = SUBSCREEN_OPEN;
        task->status = DIGILAB_START;
    }
}

/* 0x020CBB44 the walk that belongs to a direction */
u8 Drifters_GetPose(s32 dirX, s32 dirY)
{
    u8 pose = POSE_WALK + POSE_UP;

    if (dirX < 0 && dirY < 0) {
        pose = POSE_WALK + POSE_UP_LEFT;
    } else if (dirX > 0 && dirY < 0) {
        pose = POSE_WALK + POSE_UP_RIGHT;
    } else if (dirX > 0 && dirY > 0) {
        pose = POSE_WALK + POSE_DOWN_RIGHT;
    } else if (dirX < 0 && dirY > 0) {
        pose = POSE_WALK + POSE_DOWN_LEFT;
    }
    return pose;
}

/* 0x020CBB94 character of a drifting Digimon */
MapCharacterView *Drifters_Get(u8 index)
{
    if ((sDrifterFlags & DRIFTERS_SUB) != 0) {
        return Character_GetSub(sDrifterCharacters[index]);
    }
    return Character_GetMain(sDrifterCharacters[index]);
}

/* 0x020CBBD8 makes the character of a drifting Digimon; index is also its palette row */
void Drifters_Create(s32 species, s16 x, s16 y, s16 dirX, s16 dirY, u16 index, u8 pose, u8 priority)
{
    MapCharacterView *character;

    if ((sDrifterFlags & DRIFTERS_SUB) != 0) {
        sDrifterCharacters[index] = Character_CreateSub(Species_GetCharacter(species), x, y, index);
        character = Character_GetSub(sDrifterCharacters[index]);
        character->priority = priority;
        character->velX = dirX;
        character->velY = dirY;
        Character_SetFlagsSub(sDrifterCharacters[index], CHARACTER_ON_SCREEN);
        Character_TurnOffSub(sDrifterCharacters[index]);
        Character_SetPose(character, pose);
    } else {
        sDrifterCharacters[index] = Character_CreateMain(Species_GetCharacter(species), x, y, index);
        character = Character_GetMain(sDrifterCharacters[index]);
        character->priority = priority;
        character->velX = dirX;
        character->velY = dirY;
        Character_SetFlagsMain(sDrifterCharacters[index], CHARACTER_ON_SCREEN);
        Character_TurnOffMain(sDrifterCharacters[index]);
        Character_SetPose(character, pose);
    }
}

/* 0x020CBCFC takes all characters off that screen, not only the drifting ones */
void Drifters_RemoveAll(void)
{
    if (sDrifterFlags & DRIFTERS_SUB) {
        Character_RemoveAllSub();
    } else {
        Character_RemoveAllMain();
    }
}

/* 0x020CBD24 species of one of the player's Digimon by chance. After 201 empty places it takes a number below 40, which is no species
 * of a Digimon of the player. */
u32 Drifters_ChooseSpecies(void)
{
    u32 tries = 0;

    do {
        u32 place = Random_Below(MAX_DIGIMON);

        if (gSaveData.digimon[place].id != 0) {
            return gSaveData.digimon[place].species;
        }
    } while (tries++ <= 200);
    return (u16)Random_Below(MAX_DIGIMON);
}

/* 0x020CBD84 for Drifters_Update. flags: DRIFTERS_... */
void Drifters_Init(u16 flags)
{
    sDrifterStep = DRIFTERS_STEP_CREATE;
    sDrifterFlags = flags;
    memset(sDrifterCharacters, 0, sizeof(sDrifterCharacters));
}

/* 0x020CBDB0 Drifters_Update takes them away with its next call */
void Drifters_RequestStop(void)
{
    sDrifterFlags |= DRIFTERS_STOP;
}

/* 0x020CBDC8 one frame: makes the Digimon, moves them, lets them come back from an edge when they have left the screen, and turns one
 * around in x when another meets it. Returns 1 when they are gone. Two mistakes of the original: Character_TurnOffMain is called for
 * the sub screen too, and one that shall come back over the lower edge gets the row 272, which counts as outside again. */
s32 Drifters_Update(void)
{
    /* 16 bits as the parameters of Drifters_Create: the ROM hands them over without narrowing */
    s16 x;
    s16 y;
    u16 i;
    u16 j;
    s32 curX;
    s32 curY;
    u8 pose;
    u8 priority;
    MapCharacterView *other;
    MapCharacterView *character;

    for (;;) {
        if (sDrifterStep == DRIFTERS_STEP_CREATE) {
            for (i = 0; i < DRIFTER_COUNT; i++) {
                x = (s16)Random_BelowSigned(SCREEN_WIDTH);
                y = (s16)Random_BelowSigned(SCREEN_HEIGHT);
                sDrifterDirX[i] = -1;
                if (x < SCREEN_WIDTH / 2) {
                    sDrifterDirX[i] = 1;
                }
                sDrifterDirY[i] = -1;
                if (y < SCREEN_HEIGHT / 2) {
                    sDrifterDirY[i] = 1;
                }
                Drifters_Get((u8)i);
                pose = Drifters_GetPose(sDrifterDirX[i], sDrifterDirY[i]);
                priority = 2;
                if (sDrifterFlags & DRIFTERS_PRIORITY_0) {
                    priority = 0;
                }
                if (sDrifterFlags & DRIFTERS_PRIORITY_1) {
                    priority = 1;
                }
                if (sDrifterFlags & DRIFTERS_PRIORITY_2) {
                    priority = 2;
                }
                if (sDrifterFlags & DRIFTERS_PRIORITY_3) {
                    priority = 3;
                }
                Drifters_Create(Drifters_ChooseSpecies(), x, y, sDrifterDirX[i], sDrifterDirY[i], (u8)i, pose, priority);
                sDrifterHits[i] = 0;
            }
            sDrifterStep++;
        } else if (sDrifterStep == DRIFTERS_STEP_WALK) {
            for (i = 0; i < DRIFTER_COUNT; i++) {
                other = Drifters_Get((u8)i);
                if (!(other->x >= -DRIFTER_MARGIN && other->x <= SCREEN_WIDTH + DRIFTER_MARGIN
                      && other->y >= -DRIFTER_MARGIN && other->y <= SCREEN_HEIGHT + DRIFTER_MARGIN)) {
                    /* one of the four edges by chance */
                    sDrifterHits[i] = 0;
                    if (Random_Below(255) > 128) {
                        other->x = SCREEN_WIDTH + DRIFTER_SIZE;
                        if (Random_Below(255) > 128) {
                            other->x = -DRIFTER_SIZE;
                        }
                        other->y = (s16)Random_BelowSigned(SCREEN_HEIGHT);
                    } else {
                        other->y = SCREEN_WIDTH + DRIFTER_SIZE;
                        if (Random_Below(255) > 128) {
                            other->y = -DRIFTER_SIZE;
                        }
                        other->x = (s16)Random_BelowSigned(SCREEN_WIDTH);
                    }
                    sDrifterDirX[i] = -1;
                    sDrifterDirY[i] = -1;
                    if (other->x < SCREEN_WIDTH / 2) {
                        sDrifterDirX[i] = 1;
                    }
                    if (other->y < SCREEN_HEIGHT / 2) {
                        sDrifterDirY[i] = 1;
                    }
                    character = Drifters_Get((u8)i);
                    pose = Drifters_GetPose(sDrifterDirX[i], sDrifterDirY[i]);
                    Character_TurnOffMain(sDrifterCharacters[i]);
                    Character_SetPose(character, pose);
                } else {
                    character = Drifters_Get((u8)i);
                    character->x = character->x + sDrifterDirX[i];
                    character->y = character->y + sDrifterDirY[i];
                }
                curX = character->x;
                curY = character->y;

                for (j = 0; j < DRIFTER_COUNT; j++) {
                    if (j == i) {
                        continue;
                    }
                    if (sDrifterHits[i] & (1 << j)) {
                        continue;
                    }
                    other = Drifters_Get((u8)j);
                    if (curX > other->x - DRIFTER_SIZE && curX < other->x + DRIFTER_SIZE
                        && curY > other->y - DRIFTER_SIZE && curY < other->y + DRIFTER_SIZE) {
                        sDrifterDirX[j] *= -1;
                        pose = Drifters_GetPose(sDrifterDirX[j], sDrifterDirY[j]);
                        Character_TurnOffMain(sDrifterCharacters[j]);
                        Character_SetPose(other, pose);
                        sDrifterHits[i] |= 1 << j;
                    }
                }
            }

            if ((sDrifterFlags & DRIFTERS_STOP) == 0) {
                break;
            }
            Drifters_RemoveAll();
            sDrifterStep++;
        } else if (sDrifterStep == DRIFTERS_STEP_GONE) {
            return 1;
        } else {
            break;
        }
    }
    return 0;
}

/* 0x020CC1C4 lets sixteen of the player's Digimon walk about behind a menu, with a task of their own. flags: DRIFTERS_... */
void Drifters_Start(u16 flags)
{
    SceneTask *task;

    Drifters_Init(flags);
    task = Task_Create(Drifters_Task, 0x11a);
    task->step = 0;
    task->wait = 0;
}

/* 0x020CC1F0 the task of Drifters_Start; it ends when they are gone */
void Drifters_Task(void)
{
    SceneTask *task;

    task = Task_GetCurrent();
    if (Drifters_Update() == 1) {
        Task_End(task);
    }
}

/* 0x020CC214 the task takes them away and ends */
void Drifters_Stop(void)
{
    Drifters_RequestStop();
}

/* 0x020CC220 the species that this one digivolves from, SPECIES_NONE = none */
s32 Species_GetPrevious(s32 species)
{
    s32 *record;

    record = Evolution_GetRecord(species);
    return *record;
}

/* 0x020CC230 goes back through the forms of a species to the one of a stage, or to the first form. The numbers of the species are in
 * the order of the stages; here they count from 0 (below SPECIES_FIRST) and In-Training is 1, Rookie 2, Champion 3, Ultimate 4, Mega 5 */
s32 Species_GetFormAtStage(s32 species, s32 wantedStage)
{
    s32 stage;
    s32 previous;

    for (;;) {
        if (species < SPECIES_FIRST) {
            stage = 0;
        } else if (species < SPECIES_FIRST_ROOKIE) {
            stage = 1;
        } else if (species < SPECIES_FIRST_CHAMPION) {
            stage = 2;
        } else if (species < SPECIES_FIRST_ULTIMATE) {
            stage = 3;
        } else if (species < SPECIES_FIRST_MEGA) {
            stage = 4;
        } else if (species < SPECIES_MEGA_END) {
            stage = 5;
        }
        if (stage == wantedStage) {
            break;
        }
        previous = Species_GetPrevious(species);
        if (previous == SPECIES_NONE) {
            break;
        }
        species = previous;
    }
    return species;
}

/* 0x020CC2BC SCENE_NEW_MOVES: which moves shall the Digimon keep? */
void MoveScreen_Start(void)
{
    ScreenTask *task = Task_Create(MoveScreen_Task, 0x11a);

    task->phase = 0;
    task->step = SCREEN_STEP_INIT;
}

/* 0x020CC2E4 the task of MoveScreen_Start */
void MoveScreen_Task(void)
{
    ScreenTask *task = Task_GetCurrent();

    switch (task->step) {
    case SCREEN_STEP_INIT:
        MoveScreen_Init(task, sNewMovesDigimon);
        task->step++;
        break;
    case SCREEN_STEP_RUN:
        MoveScreen_Run(task);
        if (task->done != 0) {
            task->step++;
        }
        break;
    case SCREEN_STEP_END:
        MoveScreen_End(task);
        gSceneState = SCENE_SCREEN_DONE;
        task->step++;
        break;
    case SCREEN_STEP_OVER:
        break;
    }
}

/* 0x020CC370 SCENE_NEW_EQUIP: the bag has no room for the piece of equipment */
void EquipScreen_Start(void)
{
    ScreenTask *task = Task_Create(EquipScreen_Task, 0x11a);

    task->phase = 0;
    task->step = SCREEN_STEP_INIT;
}

/* 0x020CC398 the task of EquipScreen_Start */
void EquipScreen_Task(void)
{
    ScreenTask *task = Task_GetCurrent();

    switch (task->step) {
    case SCREEN_STEP_INIT:
        EquipScreen_Init(task);
        task->step++;
        break;
    case SCREEN_STEP_RUN:
        EquipScreen_Run(task);
        if (task->done != 0) {
            task->step++;
        }
        break;
    case SCREEN_STEP_END:
        EquipScreen_End(task);
        gSceneState = SCENE_SCREEN_DONE;
        task->step++;
        break;
    case SCREEN_STEP_OVER:
        break;
    }
}

/* 0x020CC41C SCENE_NEW_GOODS: the player has SAVE_GOODS_COUNT farm goods already */
void GoodsScreen_Start(void)
{
    ScreenTask *task = Task_Create(GoodsScreen_Task, 0x11a);

    task->phase = 0;
    task->step = SCREEN_STEP_INIT;
}

/* 0x020CC444 the task of GoodsScreen_Start */
void GoodsScreen_Task(void)
{
    ScreenTask *task = Task_GetCurrent();

    switch (task->step) {
    case SCREEN_STEP_INIT:
        GoodsScreen_Init(task);
        task->step++;
        break;
    case SCREEN_STEP_RUN:
        GoodsScreen_Run(task);
        if (task->done != 0) {
            task->step++;
        }
        break;
    case SCREEN_STEP_END:
        GoodsScreen_End(task);
        gSceneState = SCENE_SCREEN_DONE;
        task->step++;
        break;
    case SCREEN_STEP_OVER:
        break;
    }
}

/* 0x020CC4C8 makes the sprites of a list (at most MENU_SPRITE_MAX of type MenuSprite, which must stay in memory), all hidden.
 * There is one list at a time. */
void MenuSprites_Create(void *list, u32 count)
{
    u16 i;
    MenuSprite *entry;
    MenuSpriteSlot *slot;

    if (sMenuSpritesOn != 0) {
        MenuSprites_Delete();
    }
    sMenuSpriteList = list;
    sMenuSpriteCount = count;
    for (i = 0; i < sMenuSpriteCount; i++) {
        entry = &sMenuSpriteList[i];
        if (entry->onSub == 0) {
            slot = &sMenuSpriteSlots[i];
            slot->sprite = Sprite_CreateMain(sMenuSpriteList[i].image, entry->x, entry->y, entry->palette, entry->paletteRow);
            Sprite_SetPriorityMain(slot->sprite, sMenuSpriteList[i].priority);
            Sprite_SetAnimMain(slot->sprite, sMenuSpriteList[i].anim, ANIM_FOREVER);
            Sprite_AddFlagsMain(slot->sprite, SPRITE_HIDDEN);
        } else {
            slot = &sMenuSpriteSlots[i];
            slot->sprite = Sprite_CreateSub(sMenuSpriteList[i].image, entry->x, entry->y, entry->palette, entry->paletteRow);
            Sprite_SetPrioritySub(slot->sprite, sMenuSpriteList[i].priority);
            Sprite_SetAnimSub(slot->sprite, sMenuSpriteList[i].anim, ANIM_FOREVER);
            Sprite_AddFlagsSub(slot->sprite, SPRITE_HIDDEN);
        }
        slot->unread8 = 0xffff;
    }
    sMenuSpritesOn = 1;
}

/* 0x020CC61C once per frame: what MenuSprites_Show and MenuSprites_SetAnim have asked for */
void MenuSprites_Update(void)
{
    u16 i;

    if (sMenuSpriteList == NULL || sMenuSpriteCount == 0) {
        return;
    }
    for (i = 0; i < sMenuSpriteCount; i++) {
        if (sMenuSpriteSlots[i].flags & MENU_SPRITE_SHOWN) {
            if (sMenuSpriteList[i].onSub == 0) {
                Sprite_ClearFlagsMain(sMenuSpriteSlots[i].sprite, SPRITE_HIDDEN);
            } else {
                Sprite_ClearFlagsSub(sMenuSpriteSlots[i].sprite, SPRITE_HIDDEN);
            }
        } else {
            if (sMenuSpriteList[i].onSub == 0) {
                Sprite_AddFlagsMain(sMenuSpriteSlots[i].sprite, SPRITE_HIDDEN);
            } else {
                Sprite_AddFlagsSub(sMenuSpriteSlots[i].sprite, SPRITE_HIDDEN);
            }
        }
        if (sMenuSpriteSlots[i].flags & MENU_SPRITE_NEW_ANIM) {
            sMenuSpriteSlots[i].flags &= ~MENU_SPRITE_NEW_ANIM;
            if (sMenuSpriteList[i].onSub == 0) {
                Sprite_SetAnimMain(sMenuSpriteSlots[i].sprite, sMenuSpriteSlots[i].anim, ANIM_FOREVER);
            } else {
                Sprite_SetAnimSub(sMenuSpriteSlots[i].sprite, sMenuSpriteSlots[i].anim, ANIM_FOREVER);
            }
        }
    }
}

/* 0x020CC730 deletes the sprites of the list */
void MenuSprites_Delete(void)
{
    s16 i;

    for (i = 0; i < sMenuSpriteCount; i++) {
        if (sMenuSpriteList[i].onSub == 0) {
            Sprite_DeleteMain(sMenuSpriteSlots[i].sprite);
        } else {
            Sprite_DeleteSub(sMenuSpriteSlots[i].sprite);
        }
        sMenuSpriteSlots[i].flags = 0;
    }
    sMenuSpriteList = 0;
    sMenuSpriteCount = 0;
    sMenuSpritesOn = 0;
}

/* 0x020CC7B4 animation of a sprite from the next update on. index: place in the list */
void MenuSprites_SetAnim(u16 index, u16 anim)
{
    sMenuSpriteSlots[index].anim = anim;
    sMenuSpriteSlots[index].flags |= MENU_SPRITE_NEW_ANIM;
}

/* 0x020CC7E0 shows (shown = 1) or hides a sprite from the next update on */
void MenuSprites_Show(u16 index, s32 shown)
{
    if (shown != 0) {
        sMenuSpriteSlots[index].flags |= MENU_SPRITE_SHOWN;
    } else {
        sMenuSpriteSlots[index].flags &= ~MENU_SPRITE_SHOWN;
    }
}

/* 0x020CC81C moves a sprite at once */
void MenuSprites_SetPos(u16 index, s16 x, s16 y)
{
    if (sMenuSpriteList[index].onSub == 0) {
        Sprite_SetPosMain(sMenuSpriteSlots[index].sprite, (u16)x, (u16)y);
    } else {
        Sprite_SetPosSub(sMenuSpriteSlots[index].sprite, (u16)x, (u16)y);
    }
}

/* 0x020CC888 what the next scene is about: the new moves of digimon, or the new item or goods with digimon = 0.
 * A mistake of the original: it writes 7 values, but only 4 fit; the last 3 go into sDrifterCharacters */
void Scene_SetNewEntries(u16 *entries, void *digimon)
{
    u8 i;

    for (i = 0; i < NEW_ENTRIES_COPIED; i++) {
        gSceneNewEntries[i] = entries[i];
    }
    sNewMovesDigimon = digimon;
}

/* 0x020CC8C4 which of the two versions of the game this is, VERSION_... */
s32 Game_GetVersion(void)
{
    return VERSION_DAWN;
}

/* 0x020CC8CC is it Dawn, not Dusk? */
s32 Game_IsDawn(void)
{
    s32 version = Game_GetVersion();

    return version == VERSION_DAWN;
}

/* 0x020CC8E4 is this screen the upper one? main: 1 = the main screen, 0 = the sub screen */
s32 Screen_IsUpper(s32 main)
{
    if ((s32)(reg_GX_POWCNT & POWCNT_MAIN_ON_TOP) >> 15 == 1) {
        if (main != 0) {
            return 1;
        }
    } else if (main == 0) {
        return 1;
    }
    return 0;
}

/* 0x020CC924 the middle of the two, or target when that is next to it: called once per frame, a movement that becomes slower */
s32 Value_StepHalfway(s32 value, s32 target)
{
    s32 middle;
    s32 distance;

    middle = (s16)((value + target) / 2);
    distance = middle - target;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance <= 1) {
        middle = target;
    }
    return middle;
}

/* 0x020CC948 are the two at most 1 apart? */
s32 Value_IsNear(s32 a, s32 b)
{
    s32 distance = a - b;

    if (distance < 0) {
        distance = -distance;
    }
    return distance <= 1;
}

/* 0x020CC960 lets a screen come up out of a colour. main: 1 = main screen, 0 = sub screen. speed: 1 (slow) to FADE_SPEED_MAX (at once),
 * steps of the brightness in a frame; every other number counts as FADE_SPEED_MAX */
void Screen_FadeIn(s32 main, u16 color, s32 speed)
{
    if (speed < 1 || speed > FADE_SPEED_MAX) {
        speed = FADE_SPEED_MAX;
    }
    if (main != 0) {
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, color, 0, speed);
        Palette_FadeInMain(COLORS_BG_EXT, EXT_PALETTE_COLORS, color, 0, speed);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, color, 0, speed);
        Palette_FadeInMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, color, 0, speed);
    } else {
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, color, 0, speed);
        Palette_FadeInSub(COLORS_BG_EXT, EXT_PALETTE_COLORS, color, 0, speed);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, color, 0, speed);
        Palette_FadeInSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, color, 0, speed);
    }
}

/* 0x020CCA80 lets a screen go down into a colour, the same way */
void Screen_FadeOut(s32 main, u16 color, s32 speed)
{
    if (speed < 1 || speed > FADE_SPEED_MAX) {
        speed = FADE_SPEED_MAX;
    }
    if (main != 0) {
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, color, 0, speed);
        Palette_FadeOutMain(COLORS_BG_EXT, EXT_PALETTE_COLORS, color, 0, speed);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, color, 0, speed);
        Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, color, 0, speed);
    } else {
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, color, 0, speed);
        Palette_FadeOutSub(COLORS_BG_EXT, EXT_PALETTE_COLORS, color, 0, speed);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, color, 0, speed);
        Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, color, 0, speed);
    }
}

/* 0x020CCBA0 is a screen still coming up or going down? */
s32 Screen_IsFading(s32 main)
{
    if (main != 0) {
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return 1;
        }
    } else {
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return 1;
        }
    }
    return 0;
}

/* 0x020CCBDC is the key (KEY_...) pressed or repeated by holding it? With atEnd, for a cursor at the end of a list, holding does not
 * count: it must be pressed anew. */
s32 Keys_RepeatedUntilEnd(u32 key, s32 atEnd)
{
    if (key == (key & Keys_Repeated())) {
        if (atEnd == 0) {
            return 1;
        }
        if (key == (key & Keys_Pressed())) {
            return 1;
        }
    }
    return 0;
}

/* 0x020CCC20 lets the colours first to last - 1 of a palette row change places, one place every interval frames, for ever. Its number,
 * -1 = none */
s32 Screen_StartPaletteCycle(s32 main, s32 row, s32 first, s32 last, s32 interval)
{
    if (last < first) {
        return -1;
    }
    if (main != 0) {
        return PaletteCycle_StartMain(first + row * 16, last - first, interval, 1, PALETTE_ENDLESS);
    }
    return PaletteCycle_StartSub(first + row * 16, last - first, interval, 1, PALETTE_ENDLESS);
}

/* 0x020CCCAC ends it; a number below 0 is allowed */
void Screen_StopPaletteCycle(s32 main, s32 cycle)
{
    if (cycle < 0) {
        return;
    }
    if (main != 0) {
        PaletteCycle_StopMain(cycle);
    } else {
        PaletteCycle_StopSub(cycle);
    }
}

/* 0x020CCCD4 does the player hold one of these? inputs: INPUT_PEN, INPUT_DIRECTIONS, INPUT_L_R */
s32 Input_IsHeld(s32 inputs)
{
    if ((inputs & INPUT_PEN) != 0 && Touch_IsHeld() != 0) {
        return 1;
    }
    if ((inputs & INPUT_DIRECTIONS) != 0 && (Keys_Held() & KEYS_ALL_DIRECTIONS) != 0) {
        return 1;
    }
    if ((inputs & INPUT_L_R) != 0 && (Keys_Held() & (KEY_L | KEY_R)) != 0) {
        return 1;
    }
    return 0;
}

/* 0x020CCD2C the row of a list that holds the point x, y (pixels), or -1. firstRow: the box of the first row in tiles of 8 pixels, the
 * others follow below it. */
s32 Rows_FindAt(Box8 firstRow, s32 count, s32 x, s32 y)
{
    Box8 row;
    s32 tileX;
    s32 tileY;
    s32 i;

    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) {
        return -1;
    }
    tileX = x / 8;
    tileY = y / 8;
    row = firstRow;
    for (i = 0; i < count; i++) {
        if (tileX >= row.x && tileX < row.x + row.w && tileY >= row.y && tileY < row.y + row.h) {
            return i;
        }
        row.y = row.y + row.h;
    }
    return -1;
}

/* 0x020CCE24 animation of the icon for a FAMILY_... */
s16 Family_GetIconAnim(s32 family)
{
    if (family < 0 || family >= FAMILY_COUNT) {
        return FAMILY_ICON_UNKNOWN;
    }
    return sFamilyIconAnims[family];
}

/* 0x020CCE50 animation of the icon for a STAGE_...; a DigiEgg out of Matching has its own. digimon: DigimonData or 0 */
s16 Stage_GetIconAnim(s32 stage, void *digimon)
{
    if (stage < 0 || stage >= STAGE_COUNT) {
        return STAGE_ICON_EGG;
    }
    if (digimon != 0 && (Digimon_GetFlags(digimon) & DIGIMON_MATCHING_EGG) != 0) {
        return STAGE_ICON_EGG;
    }
    return sStageIconAnims[stage];
}

/* 0x020CCE9C animation of the icon for a Digimon that takes part in a quest, is a friend's or is at a friend's */
s32 Digimon_GetStateIconAnim(void *digimon)
{
    if (digimon == 0) {
        return STATE_ICON_NONE;
    }
    if (Digimon_GetFlags(digimon) & DIGIMON_QUEST_CLIENT) {
        return STATE_ICON_QUEST;
    }
    if (Digimon_GetFlags(digimon) & DIGIMON_GUEST) {
        return STATE_ICON_GUEST;
    }
    if (Digimon_GetFlags(digimon) & DIGIMON_AWAY) {
        return STATE_ICON_AWAY;
    }
    return STATE_ICON_NONE;
}
