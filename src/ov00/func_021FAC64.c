#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[0x84]; s16 v; } D_021397C8;
extern void func_0203E8EC(s32, s16);

void func_ov00_021FAC64(s16 x)
{
    D_021397C8.v = x;
    func_0203E8EC(0xFFFF8023, x);
}
