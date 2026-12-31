#include "types.h"

typedef struct {
    u8 pad0[2];
    s16 h2;
    s16 h4;
    s16 h6;
    
    u8 pad8[0x18];
    s32 w20;
    u32 w24;
    u8 pad28[2];
    s16 h2a;
    s16 h2c;
} O02062748;

extern void func_02205AA0(s32 *);
extern void func_02206448(s32);

void func_arm9_02062748(O02062748 *o)
{
    s32 a[4];
    u32 f;

    a[0] = o->h2;
    a[1] = o->h6 - o->h2c;
    a[2] = o->h2a;
    a[3] = o->h2c;
    f = o->w24;
    if ((f & 0x100) == 0) return;
    if ((f & 0xf0) == 0x50) {
        func_02206448(o->w20);
        return;
    }
    if ((f & 0x400) == 0) {
        func_02205AA0(a);
    }
}
