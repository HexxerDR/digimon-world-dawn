#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[0x84]; s16 v; } D_021397C8;

s32 func_ov00_021FAC88(void)
{
    return D_021397C8.v;
}
