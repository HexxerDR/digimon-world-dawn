#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[8]; s32 h; } D_022141E0;
extern u8 *func_02082478(s32);
extern void sub_0204d030(u8);
extern void sub_0204d044(u8);
extern void func_0204B934(u8, u16);
extern void func_0204B99C(u8, u16);
extern void sub_020823d8(void *);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_020537b4(s32);

void func_ov00_021FE660(void)
{
    u8 *e = func_02082478(D_022141E0.h);
    sub_0204d030(e[0x28]);
    sub_0204d044(e[0x29]);
    func_0204B934(3, e[0x26]);
    func_0204B99C(3, e[0x27]);
    sub_020823d8(e);
    sub_0202de40();
    sub_0202de5c();
    D_022141E0.h = 0;
    sub_020537b4(0x10);
}
