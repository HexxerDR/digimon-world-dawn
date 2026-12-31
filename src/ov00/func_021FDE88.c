#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[4]; s32 h; } D_022141E0;
extern s32 func_020537C8(s32);
extern u8 *func_02082478(s32);
extern void sub_0204f99c(u8);
extern void sub_0204f384(s8);
extern void sub_0204f208(s32);
extern void sub_0203d524(void);
extern void sub_020823d8(void *);
extern void sub_020537b4(s32);

void func_ov00_021FDE88(void)
{
    u8 *e;
    if (func_020537C8(0x12) == 0) return;
    e = func_02082478(D_022141E0.h);
    sub_0204f99c(e[0x29]);
    sub_0204f384(*(s8 *)(e + 0x28));
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f208(0);
    sub_0203d524();
    sub_020823d8(e);
    D_022141E0.h = 0;
    sub_020537b4(0x12);
}
