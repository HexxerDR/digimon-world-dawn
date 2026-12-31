#ifndef SHARED_OV02_D_H
#define SHARED_OV02_D_H
/* Two functions of overlay 2 that its file 02227E20 calls and ov02.h does not declare (stage C). Include it
   behind ov02.h. */
#include "types.h"
#include "shared/structs_b.h"

u8 func_ov02_02250634(void); /* file 0224D8F8: byte 0x5b of 02180F9C, 1 when that is 0 */
/* file 02250650. x, y by value, one word each: the function pushes r0-r3 and adds both to 0218A870 and 0218A878. The
   definition has one struct; its two callers load r2 and r3 for other uses */
void func_ov02_022516DC(Split32 x, Split32 y);

#endif
