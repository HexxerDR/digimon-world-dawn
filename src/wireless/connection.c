/* arm9 0x020D5AA4-0x020D5C40, 10 functions: Connection_, one name for the two screens that connect two consoles (local wireless or
 * Wi-Fi Connection), the guard task of a job, and the start of the access counter by a script.
 * The data shows that the file ends at 0x020D5C40: its .bss (0x14) stands before the 4 bytes of the next one. */
#include "types.h"
#include "shared/graphics.h"
#include "shared/script.h"
#include "shared/wireless.h"

/* ---- constants ---- */

enum {
    SCENE_PARAMETER_NONE = 9999     /* map_000 sets it before the scene */
};

/* ---- types ---- */

/* The functions of the chosen screen: WifiConnection_ or LocalConnection_ */
typedef struct {
    void (*start)(s32 job, s32 partner, s32 value);
    s32 (*getState)(void);
    void (*resume)(s32 reason);
    void (*stop)(void);
    s32 (*isOver)(void);
} Connection;

/* ---- variables ---- */

/* 0x021F8168 the chosen screen */
Connection gConnection;

/* ---- functions ---- */

/* 0x020D5AA4 Chooses the screen for the functions below: CONNECTION_WIFI or CONNECTION_LOCAL */
void Connection_Select(s32 kind)
{
    if (kind == CONNECTION_WIFI) {
        gConnection.start = WifiConnection_Start;
        gConnection.getState = WifiConnection_GetState;
        gConnection.resume = WifiConnection_Resume;
        gConnection.stop = WifiConnection_Stop;
        gConnection.isOver = WifiConnection_IsClosed;
        return;
    }
    if (kind == CONNECTION_LOCAL) {
        gConnection.start = LocalConnection_Start;
        gConnection.getState = LocalConnection_GetState;
        gConnection.resume = LocalConnection_Resume;
        gConnection.stop = LocalConnection_Stop;
        gConnection.isOver = LocalConnection_IsClosed;
        return;     /* as in the ROM: without it the last two stores change places */
    }
}

/* 0x020D5B40 Opens the screen. job: LINK_JOB_, partner: LINK_WITH_, value: always 0 */
void Connection_Start(s32 job, s32 partner, s32 value)
{
    gConnection.start(job, partner, value);
}

/* 0x020D5B58 CONNECTION_BUSY, _READY, _OVER or _FAILED */
s32 Connection_GetState(void)
{
    return gConnection.getState();
}

/* 0x020D5B70 The job is over, the screen comes back: CONNECTION_HANG_UP or CONNECTION_SHOW_ERROR */
void Connection_Resume(s32 reason)
{
    gConnection.resume(reason);
}

/* 0x020D5B88 Closes the screen */
void Connection_Stop(void)
{
    gConnection.stop();
}

/* 0x020D5BA0 1 = the screen is closed */
s32 Connection_IsClosed(void)
{
    return gConnection.isOver();
}

/* 0x020D5BB8 Task beside a job: no reset by the keys, no sleep by the lid */
void LinkGuard_Task(void)
{
    Game_ForbidReset();
    Game_ForbidSleep();
}

/* 0x020D5BC8 Its end: both are allowed again */
void LinkGuard_End(void)
{
    Game_AllowReset();
    Game_AllowSleep();
}

/* 0x020D5BD8 Scene 5 of the scripts: opens the menu of the access counter ("Quit access counter?"). Both ways do the
 * same. */
void AccessCounter_StartByScript(void)
{
    if (Script_GetSceneParameter() == SCENE_PARAMETER_NONE) {
        AccessCounter_Start();
        return;
    }
    AccessCounter_Start();
}

/* 0x020D5C00 For the same scene: 1 = the menu is closed */
BOOL AccessCounter_IsOverForScript(void)
{
    if (Script_GetSceneParameter() == SCENE_PARAMETER_NONE) {
        if (AccessCounter_IsClosed() == 1) {
            return 1;
        }
        return 0;
    }
    return AccessCounter_IsClosed() == 1;
}
