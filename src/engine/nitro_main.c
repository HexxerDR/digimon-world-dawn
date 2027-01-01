/* arm9 0x02000C34-0x02000D40, 1 function: NitroMain, the start of the game.
 * It stands here because the linker script of the SDK puts OBJECT(NitroMain,*) behind crt0.o and the version strings; the
 * source file it belongs to has its other functions elsewhere. No variables of its own. */
#include "types.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/wireless.h"

enum {
    GAME_FLAG_LID_WAS_CLOSED = 0x10     /* in gGameFlags; nothing asks for it */
};

/* PM_GoSleepMode of the SDK: what wakes the console up */
enum {
    PM_TRIGGER_COVER_OPEN = 4,          /* the lid is opened */
    PM_TRIGGER_CARD = 8                 /* the game card is taken out */
};

void PM_GoSleepMode(u32 trigger, u32 logic, u16 keyIntrPlus);

/* PAD_DetectFold of the SDK: is the lid closed */
static inline s32 PAD_DetectFold(void)
{
    return (s32)((*(volatile u16 *)HW_BUTTON_XY_BUF & PAD_DETECT_FOLD_MASK) >> 15);
}

/* 0x02000C34 Starts everything, then runs all tasks once per frame. Between two frames it looks after the keys that start the game
 * again and after the closed lid */
void NitroMain(void)
{
    Game_InitHardware();
    Task_Create(OS_WaitVBlankIntr, 0xf006);
    Wireless_Start(0x10);
    Task_Create(Sound_Task, 0xf009);
    Task_Create(Keys_Task, 0xf009);
    Video_SetReady();
    SoundPlayer_Start();
    Script_Init();
    Overlay_LoadFirst();
    Game_InitModules();
    Video_StartTasks();
    Game_InitData();
    SpriteGroup_StartTask();
    Script_StartFrom(0, 1);
    Game_AllowReset();

    for (;;) {
        Task_RunAll();
        if (Keys_Held() == KEYS_RESET) {
            if ((gGameFlags & GAME_FLAG_RESET_ALLOWED) && (gGameFlags & GAME_FLAG_RESET_KEYS)) {
                Game_Restart();
            }
        }
        if (!(gGameFlags & GAME_FLAG_LID_IGNORED) && !(gGameFlags & GAME_FLAG_LID_PAUSE) && PAD_DetectFold()) {
            gGameFlags |= GAME_FLAG_LID_WAS_CLOSED;
            if (gGameFlags & GAME_FLAG_SLEEP_ALLOWED) {
                PM_GoSleepMode(PM_TRIGGER_COVER_OPEN | PM_TRIGGER_CARD, 0, 0);
            } else {
                Lid_Pause();
            }
        }
    }
}
