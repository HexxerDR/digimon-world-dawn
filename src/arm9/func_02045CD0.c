#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u16 h0;
    u16 h2;
} A02045CD0;

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    u8 pad24[0x40];
    u8 b64;
} O02045CD0;

void func_arm9_02045CD0(A02045CD0 *a)
{
    O02045CD0 *o = (O02045CD0 *)sub_02082320(g_arm9_020CB790, 0x118);
    o->w1c = 0;
    o->w20 = 0;
    o->b64 = a->h2;
    sub_0203e950(a->h2);
    func_arm9_0203EC50(a);
}
