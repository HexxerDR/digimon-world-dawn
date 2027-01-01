/* The title menu, the logo and the credits. */
#ifndef SHARED_TITLE_H
#define SHARED_TITLE_H
#include "types.h"

/* ---- constants ---- */

/* SCRIPT_VAR_TITLE_CHOICE */
enum {
    TITLE_CHOICE_BACK = -1,
    TITLE_CHOICE_NEW_GAME = 0,
    TITLE_CHOICE_CONTINUE = 1,
    TITLE_CHOICE_WIFI_SETUP = 100,      /* from here on the numbers of the script command stage: sStageStarts plus 100 */
    TITLE_CHOICE_FRIEND_ROSTER = 101,
    TITLE_CHOICE_SHOW_FRIEND_CODE = 102,
    TITLE_CHOICE_TRADE = 103,
    TITLE_CHOICE_ENTER_FRIEND_CODE = 104
};

/* ---- functions, by the file that defines them ---- */

/* title/credits_scene.c */
void CreditsScene_Start(void);
s32 CreditsScene_IsOver(void);

/* title/credits.c */
void Credits_Start(void);
void Credits_Stop(void);
s32 Credits_IsOver(void);
s32 Credits_AreAllShown(void);

/* title/logo_screen.c */
void LogoScreen_Open(void);
s32 LogoScreen_IsOpen(void);
void LogoScreen_Close(void);
s32 LogoScreen_IsClosed(void);

/* title/title_menu.c */
/* Script commands; thread: the script thread */
void PackChoice_StartByScript(void *thread);
void TitleMenu_StartByScript(void *thread);

#endif
