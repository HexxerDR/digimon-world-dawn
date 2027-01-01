/* arm9 0x020D3598-0x020D3A04, 5 functions: saving the game from another screen, with a question before and a message
 * after it. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/sound.h"
#include "shared/text.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* SaveDialogTask.state */
enum {
    STATE_ASK = 0,
    STATE_ANSWER = 1,
    STATE_START = 10,
    STATE_SAVE = 11,
    STATE_SAVING = 12,
    STATE_SAVED = 13,
    STATE_SAVED_WAIT = 14,
    STATE_DONE = 15,
    STATE_END = 20,
    STATE_FAILED = 1000,
    STATE_FAILED_WAIT = 1001
};

enum {
    REQUEST_GOES_ON = 1         /* SaveRequest_Update; any other answer is an error */
};

/* gSaveDialog */
enum {
    DIALOG_TASK = 0,
    DIALOG_RESULT = 1
};

/* ---- types ---- */

/* The task of SaveDialog_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    u32 flags;                  /* 0x1c: SAVE_DIALOG_ */
    s32 spritePriority;         /* 0x20: for Dialog_Open, as the next one */
    s32 paletteSlot;            /* 0x24 */
    s32 messageFrames;          /* 0x28: how long "Saved!" stays, 0 = until the player confirms it */
    s32 state;                  /* 0x2c */
    s32 result;                 /* 0x30: SAVE_DIALOG_RUNNING and the others */
    s32 framesLeft;             /* 0x34 */
    u16 dialogFlags;            /* 0x38: DIALOG_MAIN or 0 */
} SaveDialogTask;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void SaveDialog_Init(SaveDialogTask *task);
void SaveDialog_End(void);
void SaveDialog_Task(void);

/* ---- variables ---- */

/* 0x021F814C [DIALOG_TASK] number of the task, 0 = none; [DIALOG_RESULT] its result */
s32 gSaveDialog[2];

/* ---- functions ---- */

/* 0x020D3598 Saves the game in a task of its own. flags: SAVE_DIALOG_; messageFrames: how long "Saved!" stays, 0 = until the player
 * confirms it. SaveDialog_GetResult tells when it is over. */
void SaveDialog_Start(s32 flags, s32 spritePriority, s32 paletteSlot, s32 messageFrames)
{
    SaveDialogTask *task = Task_Create(SaveDialog_Task, 0x110);

    task->onEnd = SaveDialog_End;
    task->flags = flags;
    task->spritePriority = spritePriority;
    task->paletteSlot = paletteSlot;
    task->messageFrames = messageFrames;
    task->result = SAVE_DIALOG_RUNNING;
    gSaveDialog[DIALOG_RESULT] = SAVE_DIALOG_RUNNING;
    task->state = STATE_ASK;
    task->framesLeft = task->messageFrames;
    SaveDialog_Init(task);
    gSaveDialog[DIALOG_TASK] = Task_GetId(task);
}

/* 0x020D3618 SAVE_DIALOG_RUNNING while the task is there, then how it ended */
s32 SaveDialog_GetResult(void)
{
    if (gSaveDialog[DIALOG_TASK] == 0) {
        return gSaveDialog[DIALOG_RESULT];
    }
    return SAVE_DIALOG_RUNNING;
}

/* 0x020D3634 Takes screen and first state from the flags */
void SaveDialog_Init(SaveDialogTask *task)
{
    task->dialogFlags = (task->flags & SAVE_DIALOG_SUB) ? 0 : DIALOG_MAIN;
    if (task->flags & SAVE_DIALOG_ASK) {
        task->state = STATE_ASK;
    } else {
        task->state = STATE_START;
    }
}

/* 0x020D3660 Runs when the task ends: keeps its result */
void SaveDialog_End(void)
{
    SaveDialogTask *task = Task_GetCurrent();
    s32 result = task->result;

    gSaveDialog[DIALOG_TASK] = 0;
    gSaveDialog[DIALOG_RESULT] = result;
}

/* 0x020D3680 The task: question, saving, message. After an error the message stays and the task never ends, so the game stops here. */
void SaveDialog_Task(void)
{
    SaveDialogTask *task = Task_GetCurrent();
    s32 answer;
    u16 *text;
    u16 textId;

    switch (task->state) {
    case STATE_ASK:
        if (task->flags & SAVE_DIALOG_SILENT) {
            task->state = STATE_START;
            return;
        }
        textId = WIRELESS_TEXT_ASK_SAVE;
        if (task->flags & SAVE_DIALOG_FOR_LINK) {
            textId = WIRELESS_TEXT_ASK_SAVE_FOR_LINK;
        }
        if (task->flags & SAVE_DIALOG_START_ON_YES) {
            answer = ANSWER_YES;
        } else {
            answer = ANSWER_NO;
        }
        text = Wireless_GetText(textId);
        Dialog_Open(text, answer, task->paletteSlot, task->spritePriority, task->dialogFlags | DIALOG_WIDE_TEXT);
        task->state = STATE_ANSWER;
        return;
    case STATE_ANSWER:
        answer = Dialog_GetAnswer();
        if (Dialog_IsWindowMoving() == 0 && (Keys_Pressed() & KEY_B)) {
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->state = STATE_START;
            return;
        }
        task->result = SAVE_DIALOG_REFUSED;
        task->state = STATE_END;
        return;
    case STATE_START:
        if (task->flags & SAVE_DIALOG_SILENT) {
            task->state = STATE_SAVE;
            return;
        }
        text = Wireless_GetText(WIRELESS_TEXT_SAVING);
        Dialog_Open(text, 1, task->paletteSlot, task->spritePriority,
                    task->dialogFlags | (DIALOG_WIDE_TEXT | DIALOG_NO_QUESTION));
        task->state = STATE_SAVE;
        return;
    case STATE_SAVE:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        SaveRequest_Update();
        SaveRequest_Save();
        task->state = STATE_SAVING;
        return;
    case STATE_SAVING:
        if (SaveRequest_Update() != REQUEST_GOES_ON) {
            task->state = STATE_FAILED;
            return;
        }
        if (SaveRequest_IsDone() == 0) {
            return;
        }
        Dialog_Close();
        if (task->flags & SAVE_DIALOG_SILENT) {
            task->state = STATE_DONE;
            return;
        }
        task->state = STATE_SAVED;
        return;
    case STATE_SAVED:
        gSaveInfo.playTime = gSaveData.playTime;
        gSaveInfo.map = gSaveData.map.map;
        gSaveInfo.tamerRank = gSaveData.tamerRank;
        text = Wireless_GetText(WIRELESS_TEXT_SAVED);
        Dialog_Open(text, 1, task->paletteSlot, task->spritePriority,
                    task->dialogFlags | (DIALOG_WIDE_TEXT | DIALOG_NO_QUESTION));
        Sound_PlayEffect(SOUND_SAVED);
        task->state = STATE_SAVED_WAIT;
        return;
    case STATE_SAVED_WAIT:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        if ((task->flags & SAVE_DIALOG_NO_CONFIRM) == 0) {
            answer = Dialog_GetAnswer();
        }
        if (task->messageFrames > 0) {
            if (task->framesLeft <= 0) {
                answer = ANSWER_YES;
            } else {
                task->framesLeft--;
            }
        }
        /* original bug: with SAVE_DIALOG_NO_CONFIRM the answer was never set as long as the frames are not over */
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_DONE;
        return;
    case STATE_DONE:
        task->result = SAVE_DIALOG_SAVED;
        task->state = STATE_END;
        return;
    case STATE_END:
        Task_EndById(gSaveDialog[DIALOG_TASK]);
        return;
    case STATE_FAILED:
        task->result = SAVE_DIALOG_FAILED;
        text = Wireless_GetText(WIRELESS_TEXT_SAVE_FAILED);
        Dialog_Open(text, 1, task->paletteSlot, task->spritePriority,
                    task->dialogFlags | (DIALOG_WIDE_TEXT | DIALOG_NO_QUESTION));
        task->state = STATE_FAILED_WAIT;
        return;
    case STATE_FAILED_WAIT:
        gSaveDialog[DIALOG_RESULT] = task->result;
        break;
    }
}
