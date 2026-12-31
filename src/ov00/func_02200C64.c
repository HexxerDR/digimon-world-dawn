#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[0x60]; s32 v; } D_0218A4A0;
extern void func_020823E8(s32);

void func_ov00_02200C64(void)
{
    if (D_0218A4A0.v != -1) {
        func_020823E8(D_0218A4A0.v);
        D_0218A4A0.v = -1;
    }
}
