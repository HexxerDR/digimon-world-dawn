#include "types.h"
#include "ov00_t.h"

extern struct { u16 a; u8 pad[0xE]; s32 h; } D_022141F0;
extern void func_020823E8(s32);
extern void func_0204B934(u8, u16);

void func_ov00_021FEE60(void)
{
    if (D_022141F0.h != -1) {
        func_020823E8(D_022141F0.h);
        D_022141F0.h = -1;
        func_0204B934(4, D_022141F0.a);
    }
}
