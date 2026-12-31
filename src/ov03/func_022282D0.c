#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Calls 0x02228290 with ~0, both args, 0 and &data_0225184C; returns the low byte of the complement. */
extern u8 data_0225184c[];
s32 func_02228290(s32 a, s32 b, s32 c, s32 d, void *e);

u8 func_ov03_022282D0(s32 x, s32 y) {
    return (u8)(func_02228290(-1, x, y, 0, data_0225184c) ^ -1);
}
