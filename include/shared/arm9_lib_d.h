#ifndef SHARED_ARM9_LIB_D_H
#define SHARED_ARM9_LIB_D_H
/* Library function in the arm9 module that ov02 file 02227E20 calls and arm9_lib.h, _b and _c do not declare (d1,
   stage C). Recognised by its bytes; type from the SDK header. */
#include "types.h"

void sub_02000e20(s32 mode); /* GXS_SetGraphicsMode; SDK: GXBGMode (enum). ROM: DISPCNT_SUB = (DISPCNT_SUB & ~7) | mode */

#endif
