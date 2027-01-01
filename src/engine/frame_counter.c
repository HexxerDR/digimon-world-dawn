/* arm9 0x02080B84-0x02080BAC, 2 functions: a counter of the frames.
 * Not part of the sound file in front of it (whose .bss ends with an object of 0x5F000 bytes). Whether it was the start of
 * touch_screen.c cannot be decided: nothing in the ROM separates or joins the two. */
#include "types.h"
#include "shared/engine.h"

/* The compiler gives uninitialised variables their places from the last one up: the first one here has the highest address */
/* 0x021EDB18 no function of the ROM reads it; only its place is known */
s32 gUnusedFrameWord;
/* 0x021EDB14 vertical blanks since the start */
s32 gFrameCount;

/* 0x02080B84 One more frame; the vertical blank interrupt calls it */
void FrameCounter_Add(void)
{
    gFrameCount++;
}

/* 0x02080B9C Frames since the start, for blinking and other rhythms */
s32 FrameCounter_Get(void)
{
    return gFrameCount;
}
