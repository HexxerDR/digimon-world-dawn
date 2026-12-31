#include "types.h"
#include "ov00_t.h"

extern struct { s32 h; } D_022141E0;
extern s32 func_020537C8(s32);
extern u8 *func_02082478(s32);
extern void sub_0202b404(s32);
extern void sub_0204f25c(s32);
extern void sub_0204f99c(u8);
extern void sub_0204f384(s8);
extern void sub_020823d8(void *);
extern void sub_0203d524(void);
extern void sub_020537b4(s32);

void func_ov00_021FCE8C(void)
{
    u8 *e;
    s16 m;
    if (func_020537C8(0x11) == 0) return;
    e = func_02082478(D_022141E0.h);
    m = *(s16 *)(e + 0x2a);
    if (m != 0 && m != 1 && m == 2) {
        sub_0202b404(*(s32 *)(e + 0xcc));
    }
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(0);
    sub_0204f99c(e[0x29]);
    sub_0204f384(*(s8 *)(e + 0x28));
    sub_020823d8(e);
    sub_0203d524();
    D_022141E0.h = 0;
    sub_020537b4(0x11);
}
