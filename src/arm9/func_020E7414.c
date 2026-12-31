#include "types.h"
#include "arm9_cb.h"

extern u8 g_arm9_0212FC6C[];
extern u8 g_arm9_0212FC8C[];
extern void sub_0204a3fc_r(s32, u8 *);
extern u16 sub_0204b184_r(u8 *, s8, s32, s8, s8, s8, u8, u8, u8, u8);
extern s32 sub_020cf314_r(void *, s32, s32, s32);
extern void sub_020cf668_r(s32, u8 *);

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    s32 w24;
    u8 pad28[8];
    s32 w30;
    u16 h34;
    u8 pad36[2];
    s32 w38;
} O020E7414;

void func_arm9_020E7414(O020E7414 *o)
{
    u8 buf[0x18];

    o->w24 = 0;
    sub_0204a3fc_r(0x71, buf);
    o->h34 = sub_0204b184_r(buf, 0, 0xffff, o->w1c + 2, 0, 0, 0x20, 0x18, 0, 0);
    o->w38 = 1;
    o->w30 = sub_020cf314_r(g_arm9_0212FC6C, 2, o->w20, 0);
    sub_020cf668_r(o->w30, g_arm9_0212FC8C);
}
