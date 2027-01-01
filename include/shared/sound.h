/* Music and sounds: the functions, and the numbers of what they play. */
#ifndef SHARED_SOUND_H
#define SHARED_SOUND_H
#include "types.h"

/* ---- constants ---- */

/* Sound_PlayEffect: the sounds of the menus */
enum {
    SOUND_CURSOR = 0,
    SOUND_CONFIRM = 1,
    SOUND_CANCEL = 3,
    SOUND_ERROR = 4,
    SOUND_BATTLE_START = 0x23,
    SOUND_CODE_ACCEPTED = 0x8c      /* the code of the name entry screen; other menus use it too */
};

/* Sound_PlayMusic, named from the places that play them, not heard */
enum {
    MUSIC_MENU = 0x1c,              /* 27 places, all of them menus */
    MUSIC_CHANGE = 0x1f,            /* the nine scenes in which a Digimon changes */
    MUSIC_RESULT = 0x20             /* the result of a battle won, and of the training */
};

/* Sound_PlayEffect, named from the places, not heard */
enum {
    SOUND_SLIDING_TEXT = 9,         /* guess: played with every text that slides in; other files play it for other things */
    SOUND_TURN_PAGE = 0xd,          /* another page or tab */
    SOUND_SORT = 0xe,               /* guess: the list gets another order; other files play it for other things */
    SOUND_PLAYER_FOUND = 0x14,      /* guess */
    SOUND_SAVED = 0x8a              /* guess */
};

/* ---- variables ---- */

extern s32 gSoundHeap;

/* ---- functions, by the file that defines them ---- */

/* graphics/display.c */
void SoundPlayer_Start(void);
void Sound_PlayMusic(s32 music);
void Sound_StopMusic(void);
void Sound_PauseAll(void);
void Sound_ResumeAll(void);
s32 Sound_GetMusic(void);
void Sound_PlayEffect(s32 effect);
/* Empty brackets on purpose: in the ROM one caller hands over a number and the others nothing, and the function reads none. Only a
   function declared without a parameter list allows both */
void Sound_StopEffect();

/* engine/sound_init.c */
void Sound_Init(void);
void Sound_Task(void);

#endif
