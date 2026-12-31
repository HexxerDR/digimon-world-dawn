#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Truncates the second argument to u8, then tail-calls 0x02007528. */
extern void sub_02007528(u8 *, s32, s32);

void func_ov03_02228004(u8 *dst, s32 val, s32 extra) {
    sub_02007528(dst, (u8)val, extra);
}
