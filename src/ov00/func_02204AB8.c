#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[0x50]; u16 v; } D_0218A504;

u16 func_ov00_02204AB8(void)
{
    return D_0218A504.v;
}
