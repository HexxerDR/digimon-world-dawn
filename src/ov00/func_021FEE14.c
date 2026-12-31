#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad0[2]; s16 b; u8 pad1[4]; u16 c; u8 pad2[14]; s32 d; } D_022141F0;
extern u8 D_02200138[];
extern u8 *func_02082320(void *, s32);
extern s32 func_020824B8(void);
extern s32 sub_0204b90c(u8, s32);

void func_ov00_021FEE14(void)
{
    u8 *e = func_02082320(D_02200138, 0x121);
    D_022141F0.d = func_020824B8();
    *(s32 *)(e + 0x10) = 0;
    D_022141F0.c = sub_0204b90c(4, D_022141F0.b);
}
