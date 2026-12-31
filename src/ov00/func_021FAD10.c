#include "types.h"
#include "ov00_t.h"

extern s32 D_022141E0;
extern u8 D_021FAD84[];
extern s32 func_020537C8(s32);
extern u8 *func_02082320(void *, s32);
extern s32 func_020824B8(void);
extern void func_020537A0(s32);

void func_ov00_021FAD10(s32 a, s32 b, s32 c, s32 d)
{
    u8 *e;
    if (func_020537C8(0x11) != 0) return;
    e = func_02082320(D_021FAD84, 0x116);
    D_022141E0 = func_020824B8();
    *(s16 *)(e + 0x1c) = 0;
    *(s16 *)(e + 0x1e) = 0;
    *(s16 *)(e + 0x2a) = a;
    *(s16 *)(e + 0x30) = b;
    e[0x26] = c;
    e[0x27] = d;
    func_020537A0(0x11);
}
