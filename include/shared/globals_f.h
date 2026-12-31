#ifndef SHARED_GLOBALS_F_H
#define SHARED_GLOBALS_F_H
/* Data of merge wave 2, stage B (queues S11, S12, S13), that no other shared header declares.
   Owner = the file whose section holds the object. Widths are proven by the loads in the ROM. */
#include "types.h"

/* .rodata, 0x10 bytes; owner arm9_0202e748. Handed to the first argument of 0205014C. const: 020332D4 and 0203334C load it
   once per branch only with const */
extern const u16 D_02100F14[];

/* Five values that 0207D87C sets to 0xffff together; owner arm9_0202e748. Separate objects in the matched code: the ROM
   loads the address of each */
extern u16 D_02134BE2;
extern u16 D_02134BE4;
extern u16 D_02134BE6;
extern u16 D_02134BE8;
extern u16 D_02134BEA;

/* Owner arm9_0202e748, 8 bytes, cleared as one block (02075EE0, 02077334) */
typedef struct Unk02134BF0 {
    s32 unk0; /* signed: 02076A5C divides it */
    u16 unk4; /* 0xffff = none; index for 0203441C */
    u8 unk6; /* index for 0203DE28 */
} Unk02134BF0;
extern Unk02134BF0 D_02134BF0;

extern struct VramTransfer *D_0214C328; /* end of the queue of copies to video memory; owner arm9_020497b0, which moves it by one
                                          entry (0x0c bytes) in 02049F5C. 020811AC only compares it with 0 */
extern s8 D_021699E9; /* read by 0207EE70; owner arm9_0204e458 */
extern s8 D_021699EA; /* read by 0207EE60 */

/* State of the touch screen, 021EDB1C, 0x54 bytes; owner arm9_02080bac: every function that loads this address (02080BE0,
   0208112C to 0208119C) stands there. The accessors 0208113C to 0208119C read halfwords at these offsets. */
typedef struct TouchState {
    u16 held; /* 0x04 of the object */
    u16 pressed;
    u16 released;
    u16 fastRepeat;
    u16 longHeld;
    u16 repeat;
    u16 doubleTap;
    u16 tap;
    u16 flick;
    u16 prevHeld;
    u16 x; /* 0x18 */
    u16 y;
    s16 offsetX;
    s16 offsetY;
    u16 flickSpeed; /* 0x20 */
    u16 flickAngle;
    u16 prevX;
    u16 prevY;
    s16 xOffset; /* 0x28 */
    s16 yOffset;
    s32 holdFrames;
    s32 longHoldFrames;
    s32 repeatFrames;
    s32 doubleTapFrames;
    s32 doubleTapState;
    u16 doubleTapX; /* 0x40 */
    u16 doubleTapY;
    s32 tapFrames;
    s32 tapState;
    u16 tapX;
    u16 tapY;
    s16 tapOffsetX;
    s16 tapOffsetY;
} TouchState;

typedef struct TouchVars {
    s32 disabled;
    TouchState touch;
} TouchVars;
extern TouchVars D_021EDB1C;

#endif
