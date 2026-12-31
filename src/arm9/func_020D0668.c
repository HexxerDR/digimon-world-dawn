#include "types.h"

typedef struct {
    u8 pad0[0x30];
    s32 w30;
} O020D0668;

extern s16 *sub_020d05f8(s16 *);

s16 *func_arm9_020D0668(O020D0668 *o, s16 *p)
{
    o->w30 = 1;
    return sub_020d05f8(p);
}

