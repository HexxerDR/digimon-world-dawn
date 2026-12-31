#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[2];
    s16 h2;
    s16 h4;
} B0205D360;

typedef struct {
    u8 pad0[0x18];
    u16 h18;
    u8 pad1a[0x34 - 0x1a];
    s32 *w34;
    u8 pad38[0x54 - 0x38];
    u32 w54;
} O0205D360;

extern s32 sub_020306dc(s32);
extern B0205D360 *sub_0208020c_r(u16);
extern void sub_021fcd24_r(u16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_021fec18(s32, s32, s32);

void func_arm9_0205D360(O0205D360 *o)
{
    s32 id;
    B0205D360 *b;

    if ((o->w54 & 1) != 0) {
        o->w54 = o->w54 & ~1;
        id = sub_020306dc(o->w34[1]);
        b = sub_0208020c_r(id);
        sub_021fcd24_r(id, b->h2 + 0xc0, b->h4 + b->h4 / 2 + 0xa6, 0, 0, 0, 0, 0, 5, o->h18, 1, 0x40);
    }
    sub_021fec18(0, 1, 0x40);
}

