/* arm9 0x02080B84-0x02080BAC, 2 functions: a counter. 02080B9C from src/arm9, 02080B84 written from the ROM.
 * Not part of the sound file in front (its .bss ends with an object of 0x5F000 bytes). UNDECIDABLE: whether it is the start of
 * arm9_02080bac; nothing in the ROM separates or joins the two. */
#include "types.h"

/* uninitialised variables are defined from the highest address down */
s32 D_021EDB18;          /* no function of the ROM reads it; only its place is known */
s32 D_021EDB14;          /* frames counted by 02080B84 */

/* 0x02080B84: no C in src, written from the ROM */
void func_arm9_02080B84(void)
{
    D_021EDB14++;
}

/* 0x02080B9C */
s32 func_arm9_02080B9C(void)
{
    return D_021EDB14;
}
