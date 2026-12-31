#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad0[6]; s16 a; u8 pad1[2]; s16 b; } D_022141F0;

s32 func_ov00_022004D8(s16 x)
{
    s16 old = D_022141F0.a;
    D_022141F0.a = old + x;
    if (D_022141F0.a > D_022141F0.b) {
        D_022141F0.a = D_022141F0.a - x;
        return -1;
    }
    return old;
}
