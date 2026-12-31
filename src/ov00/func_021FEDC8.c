#include "types.h"
#include "ov00_t.h"

extern struct { u16 a; u8 pad[8]; s16 b; u8 pad2[4]; s32 c; } D_022141F0;
extern u8 D_021FFEF0[];
extern u8 *func_02082320(void *, s32);
extern s32 func_020824B8(void);
extern s32 sub_0204b8e4(u8, s32);

void func_ov00_021FEDC8(void)
{
    u8 *e = func_02082320(D_021FFEF0, 0x121);
    D_022141F0.c = func_020824B8();
    *(s32 *)(e + 0x10) = 0;
    D_022141F0.a = sub_0204b8e4(4, D_022141F0.b);
}
