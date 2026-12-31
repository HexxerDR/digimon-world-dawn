#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[0x60]; s32 v; } D_0218A504;
extern void func_ov00_021FEC4C(void);
extern void func_020823E8(s32);

void func_ov00_02200C94(void)
{
    if (D_0218A504.v != -1) {
        func_ov00_021FEC4C();
        func_020823E8(D_0218A504.v);
        D_0218A504.v = -1;
    }
}
