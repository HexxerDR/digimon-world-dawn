#include "types.h"

typedef struct {
    s16 h0;
} I02076CB0;

typedef struct {
    u8 pad0[0x20];
    u8 *p20;
    I02076CB0 *p24;
    u8 pad28[0x42 - 0x28];
    s16 h42;
} O02076CB0;

extern void sub_0207f84c(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s16);

void func_arm9_02076CB0(O02076CB0 *o)
{
    if (o->p24->h0 == 0) {
        sub_0207f84c(o->p20 + 0x48, 2, 3, 3, 0x10, 1, 0xb, 0x1a, 4, 0x40, 0x20, o->h42 + 1);
    } else {
        sub_0207f84c(o->p20 + 0x48, 2, 3, 3, 0x10, 1, 0x10, 0x1a, 4, 0x40, 0x20, o->h42 + 1);
    }
}
