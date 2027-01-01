/* arm9 0x020E5CBC-0x020E5F94, 5 functions: CreditsScene_, the task around the credits of 0x020E5F94: music, backdrop, a sprite on the sub
 * screen. The script command scene 3 starts it. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/save.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/title.h"

/* CreditsSceneTask.state. Nobody sets STATE_NOTHING. */
enum {
    STATE_OPEN = 0,
    STATE_FADE_IN = 10,
    STATE_CREDITS = 20,
    STATE_CLOSE = 30,
    STATE_END = 40,
    STATE_NOTHING = 50
};

enum {
    MUSIC_CREDITS = 0x1e,
    BACKDROP_CREDITS = 7,       /* Backdrop_Start */
    IMAGE_SUB_SCREEN = 0x653    /* a moving Digimon with the looks of Gatomon */
};

/* the task 0x020E5D88 (0x110 bytes) */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    s32 state;
    s32 sprite;                 /* on the sub screen, -1 = none */
} CreditsSceneTask;

void CreditsScene_Init(void);
void CreditsScene_End(void);
void CreditsScene_Task(void);

/* 0x021FA8CC Number of the task, 0 = none */
u32 gCreditsSceneTask;

/* 0x020E5CBC Starts the scene (script command scene 3) */
void CreditsScene_Start(void)
{
    CreditsSceneTask *task = Task_Create(CreditsScene_Task, 0x110);

    task->onEnd = CreditsScene_End;
    CreditsScene_Init();
    task->sprite = -1;
    gCreditsSceneTask = Task_GetId(task);
}

/* 0x020E5D04 1 = the scene is over, the script goes on */
s32 CreditsScene_IsOver(void)
{
    return gCreditsSceneTask == 0;
}

/* 0x020E5D20 Screens and characters */
void CreditsScene_Init(void)
{
    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(0x13);
    Character_StartMain();
    Character_StartSub();
}

/* 0x020E5D40 End function of the task: takes that back */
void CreditsScene_End(void)
{
    CreditsSceneTask *task = Task_GetCurrent();

    Character_StopMain();
    Character_StopSub();
    if (task->sprite >= 0) {
        Sprite_DeleteSub(task->sprite);
        task->sprite = -1;
    }
    Screen_ClearMain();
    Screen_ClearSub();
    gCreditsSceneTask = 0;
}

/* 0x020E5D88 Runs the credits. The sprite stands on the sub screen, but priority, order and animation are set with the functions of the
 * main screen; the original does it so. */
void CreditsScene_Task(void)
{
    CreditsSceneTask *task = Task_GetCurrent();
    s32 sprite;

    switch (task->state) {
    case STATE_OPEN:
        Sound_PlayMusic(MUSIC_CREDITS);
        Backdrop_Start(BACKDROP_CREDITS, 0, 0);
        Credits_Start();
        sprite = Sprite_CreateSub(IMAGE_SUB_SCREEN, 128, 168, 0, 0);
        task->sprite = sprite;
        Sprite_SetPriorityMain(sprite, 0);
        Sprite_SetOrderMain(task->sprite, 0);
        Sprite_SetAnimMain(task->sprite, 0, ANIM_FOREVER);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_FADE_IN;
        break;
    case STATE_FADE_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        task->state = STATE_CREDITS;
        /* goes on with the next state at once */
    case STATE_CREDITS:
        if (Credits_AreAllShown() == 0) {
            return;
        }
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_CLOSE;
        break;
    case STATE_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Credits_Stop();
        Backdrop_Stop();
        if (task->sprite >= 0) {
            Sprite_DeleteSub(task->sprite);
            task->sprite = -1;
        }
        Sound_StopMusic();
        task->state = STATE_END;
        break;
    case STATE_END:
        if (Credits_IsOver() == 0 || Backdrop_IsOver() == 0 || Sound_GetMusic() != -1) {
            return;
        }
        Task_End(Task_GetCurrent());
        break;
    case STATE_NOTHING:
        break;
    }
}
