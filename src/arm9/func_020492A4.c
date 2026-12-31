#include "types.h"
#include "arm9_aa.h"

extern u16 *sub_020ce7ec(u16);
extern void func_022007AC(void);
extern void sub_020603f0(void);
extern void func_021FEE14(void);
extern void func_022009DC(u16, s32, s32);
extern void func_022037F8(u16);
extern void func_022037D8(s16);
extern void sub_0204cbb4(u16 a, u16 b, u8 *c);
extern u16 g_arm9_02207978[];
extern u8 g_arm9_0218A504[];
extern u8 g_arm9_0218A560[];
extern s32 g_arm9_0214B0C8[];
extern s32 g_arm9_0214B148[];

void func_arm9_020492A4(void)
{
    u16 id;
    u16 *p;
    s32 i;
    s32 j;

    id = func_arm9_02049800();
    p = sub_020ce7ec(id);
    if (func_arm9_0202EAFC(0xc1d) == 0) {
        func_022007AC();
        sub_020603f0();
        func_021FEE14();
        func_022009DC(id, 0, 0);
    }
    *(u16 *)(g_arm9_0218A504 + 0x5c) = g_arm9_02207978[p[2] - 1];
    sub_0204cbb4(0x4000, 1, g_arm9_0218A560);
    sub_0204c1b4();
    if (p[0] != 0xffff) {
        sub_022037c8(p[0]);
        func_022037F8(p[1]);
        func_022037D8(p[3]);
    }
    func_arm9_0202EA98(0xc1e);
    func_arm9_0202EA98(0xbc1);
    if (id < 0x35) {
        func_arm9_0202EA00(0xbce);
    } else {
        func_arm9_0202EA98(0xbce);
    }
    func_arm9_0202EA00(0xc2c);
    sub_0203e8ec(-0x7ff5, -0x7ff5 >> 15);
    for (i = 0; i < 0x20; i++) {
        g_arm9_0214B0C8[i] = 0;
    }
    for (j = 0; j < 0x30; j++) {
        g_arm9_0214B148[j] = 0;
    }
}
