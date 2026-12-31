#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    u8 pad24[0x44];
    s16 h68;
    s16 h6a;
    s16 h6c;
    u8 b6e;
} O0203EB5C;

void func_arm9_0203EB5C(void)
{
    O0203EB5C *o = (O0203EB5C *)sub_02082320(g_arm9_0203EA9C, 0xf000);

    o->w1c = 0;
    o->w20 = 0;

    o->h6c = 4;
    o->h68 = -(o->h6c << 2);
    o->h6a = 0;
    o->b6e = 0xff;
}
