#include "types.h"
#include "arm9_cb.h"

extern void sub_02064548_r(u8 *, u8 *, u8, s32, s32, s8);

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0xe4];
    s32 wec;
    u8 padf0[0x1c];
    s32 w10c;
} O02064960;

void func_arm9_02064960(s32 idx, u8 a, s32 b, s32 c, s8 d)
{
    O02064960 *o = (O02064960 *)func_arm9_02062370(idx);

    if (o == 0 || o->wec == 5) {
        return;
    }
    o->w10c = -1;
    if ((u32)(o->wec - 1) <= 1) {
        o->w10c = o->wec;
    }
    o->wec = 5;
    sub_02064548_r((u8 *)o + 0xf0, (u8 *)o, a, (s16)(o->h2 + b), (s16)(o->h6 + c), d);
}



