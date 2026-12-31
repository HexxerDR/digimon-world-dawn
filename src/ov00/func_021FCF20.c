#include "types.h"
#include "ov00_t.h"

extern s32 D_022141E0;
extern s32 func_020537C8(s32);
extern u8 *func_02082478(s32);
extern void sub_021fc908(u8, s16, s16, s16, void *, s32, void *);

void func_ov00_021FCF20(s32 a)
{
    u8 *e;
    if (func_020537C8(0x11) == 0) return;
    e = func_02082478(D_022141E0);
    *(s16 *)(e + 0x2a) = a;
    sub_021fc908(e[0x29], *(s16 *)(e + 0x2a), *(s16 *)(e + 0x2c), *(s16 *)(e + 0x2e), e + 0x38, *(s16 *)(e + 0x30), e + 0x64);
}
