#ifndef SHARED_GLOBALS_J_H
#define SHARED_GLOBALS_J_H
/* Variables of other files that the script commands (arm9_0203e12c, queue O10 of merge wave 4) use and globals.h, _b to _h
   do not declare. One name, type and extent per address. */
#include "types.h"

/* Owner arm9_0204e458: id of the message box, sub screen (main screen: D_021699F0 in globals_e.h) */
extern s32 D_021699FC;

/* Owner arm9_0202e748 */
extern const u8 D_02100F4C[0x109];

/* Owner ov00_02203ee8. A place of the map, in units of 8 pixels, and the place where the player enters */
typedef struct MapArea {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 mask; /* 1, 2, 4, 8: directions, compared with the byte +0xa0 of the player (ov00_02203ee8); 0203FC64 turns them round (1 and
                 4, 2 and 8) for the player who comes out here. 0x10: only when the button A is pressed (02080ABC, bit 0) */
} MapArea;
/* Which screen: 022041A8, which reads 022174D4 and 02217348, is called by 02062C6C, the task of the characters of the main screen */
extern u16 D_02217346; /* sub screen */
extern u16 D_02217348; /* main screen */
extern MapArea D_02217394[32]; /* sub screen */
extern MapArea D_022174D4[32]; /* main screen */

/* Owner: the .rodata of overlay 0 */
extern const u16 D_02207978[10];

/* Overlay 4 holds no code, only the script file (0x8330 bytes): a list of offsets, then the commands. The overlays 2 to 8
   share the address */
extern s32 D_02227E20[];

#endif
