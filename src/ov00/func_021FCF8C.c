#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[4]; s32 h; } D_022141E0;
extern u8 D_021FD018[];
extern s32 func_020537C8(s32);
extern u8 *func_02082320(void *, s32);
extern s32 func_020824B8(void);
extern void func_020537A0(s32);
extern void sub_021fde30(s32, s32);

void func_ov00_021FCF8C(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    u8 *o;
    if (func_020537C8(0x12) != 0) {
        sub_021fde30(a, b);
        return;
    }
    o = func_02082320(D_021FD018, 0x116);
    D_022141E0.h = func_020824B8();
    *(s16 *)(o + 0x1c) = 0;
    *(s16 *)(o + 0x1e) = 0;
    *(s16 *)(o + 0x20) = a;
    *(s16 *)(o + 0x24) = b;
    o[0x22] = c;
    o[0x23] = d;
    *(s16 *)(o + 0x26) = e;
    func_020537A0(0x12);
}
