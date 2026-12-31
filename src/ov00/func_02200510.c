#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[6]; s16 v; } D_022141F0;

void func_ov00_02200510(s32 x)
{
    if (D_022141F0.v > x) {
        D_022141F0.v = x;
    }
}
